#include "engine/renderer/texture2d.hpp"

#include <glad/glad.h>
#include <stdexcept>

namespace hellix::renderer {
    namespace {
        // Client pixels require a CPU pointer and tightly packed rows regardless of previous uploads.
        class PixelUnpackState {
        public:
            PixelUnpackState() {
                glGetIntegerv(GL_TEXTURE_BINDING_2D, &m_texture);
                glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING, &m_buffer);
                glGetIntegerv(GL_UNPACK_ALIGNMENT, &m_alignment);
                glGetIntegerv(GL_UNPACK_ROW_LENGTH, &m_rowLength);
                glGetIntegerv(GL_UNPACK_SKIP_ROWS, &m_skipRows);
                glGetIntegerv(GL_UNPACK_SKIP_PIXELS, &m_skipPixels);

                glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
                glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
                glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
                glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
                glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
            }

            ~PixelUnpackState() {
                glPixelStorei(GL_UNPACK_SKIP_PIXELS, m_skipPixels);
                glPixelStorei(GL_UNPACK_SKIP_ROWS, m_skipRows);
                glPixelStorei(GL_UNPACK_ROW_LENGTH, m_rowLength);
                glPixelStorei(GL_UNPACK_ALIGNMENT, m_alignment);
                glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_buffer);
                glBindTexture(GL_TEXTURE_2D, m_texture);
            }

            PixelUnpackState(const PixelUnpackState&) = delete;
            PixelUnpackState& operator=(const PixelUnpackState&) = delete;

        private:
            GLint m_texture = 0;
            GLint m_buffer = 0;
            GLint m_alignment = 4;
            GLint m_rowLength = 0;
            GLint m_skipRows = 0;
            GLint m_skipPixels = 0;
        };

        class OpenGLTexture2D final : public Texture2D {
        public:
            OpenGLTexture2D(uint32_t width, uint32_t height) : m_width(width), m_height(height) {
                glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &m_textureUnits);
                glGenTextures(1, &m_id);
                if (!m_id) throw std::runtime_error("Could not create OpenGL texture");
            }

            ~OpenGLTexture2D() override { glDeleteTextures(1, &m_id); }

            void upload(std::span<const uint8_t> rgbaPixels) {
                const PixelUnpackState unpackState;
                glBindTexture(GL_TEXTURE_2D, m_id);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, static_cast<GLsizei>(m_width),
                             static_cast<GLsizei>(m_height), 0, GL_RGBA, GL_UNSIGNED_BYTE, rgbaPixels.data());

                GLint uploadedWidth = 0;
                glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &uploadedWidth);
                if (uploadedWidth != static_cast<GLint>(m_width)) {
                    throw std::runtime_error("Could not upload OpenGL texture pixels");
                }
            }

            uint32_t getWidth() const noexcept override { return m_width; }
            uint32_t getHeight() const noexcept override { return m_height; }

            void bind(uint32_t slot) const override {
                if (slot >= static_cast<uint32_t>(m_textureUnits)) {
                    throw std::out_of_range("Texture slot exceeds the OpenGL limit");
                }
                glActiveTexture(GL_TEXTURE0 + slot);
                glBindTexture(GL_TEXTURE_2D, m_id);
            }

        private:
            uint32_t m_width;
            uint32_t m_height;
            GLint m_textureUnits = 0;
            GLuint m_id = 0;
        };
    }

    std::shared_ptr<Texture2D> Texture2D::create(
        uint32_t width, uint32_t height, std::span<const uint8_t> rgbaPixels) {
        GLint maxSize = 0;
        glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxSize);
        if (width == 0 || height == 0 || width > static_cast<uint32_t>(maxSize)
            || height > static_cast<uint32_t>(maxSize)) {
            throw std::invalid_argument("Texture dimensions are outside the OpenGL limits");
        }
        if (rgbaPixels.size() != static_cast<uint64_t>(width) * height * 4) {
            throw std::invalid_argument("RGBA8 texture requires exactly four bytes per pixel");
        }

        auto texture = std::make_shared<OpenGLTexture2D>(width, height);
        texture->upload(rgbaPixels);
        return texture;
    }

}
