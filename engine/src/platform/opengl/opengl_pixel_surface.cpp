#include "engine/renderer/pixel_surface.hpp"

#include <glad/glad.h>
#include <stdexcept>

#include "engine/renderer/pixel_viewport.hpp"

namespace hellix::renderer {
    namespace {
        struct PresentationState {
            GLint drawFramebuffer = 0;
            GLint readFramebuffer = 0;
            GLint viewport[4]{};
            GLfloat clearColor[4]{};
            const bool scissorEnabled = glIsEnabled(GL_SCISSOR_TEST) == GL_TRUE;

            PresentationState() {
                glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &drawFramebuffer);
                glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer);
                glGetIntegerv(GL_VIEWPORT, viewport);
                glGetFloatv(GL_COLOR_CLEAR_VALUE, clearColor);
            }

            ~PresentationState() {
                glBindFramebuffer(GL_DRAW_FRAMEBUFFER, drawFramebuffer);
                glBindFramebuffer(GL_READ_FRAMEBUFFER, readFramebuffer);
                glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
                glClearColor(clearColor[0], clearColor[1], clearColor[2], clearColor[3]);
                if (scissorEnabled) glEnable(GL_SCISSOR_TEST);
                else glDisable(GL_SCISSOR_TEST);
            }
        };

        class OpenGLPixelSurface final : public PixelSurface {
        public:
            explicit OpenGLPixelSurface(math::Vec2u resolution) : m_resolution(resolution) {}

            ~OpenGLPixelSurface() override {
                glDeleteFramebuffers(1, &m_framebuffer);
                glDeleteRenderbuffers(1, &m_color);
            }

            void allocate() {
                GLint maxSize = 0;
                glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &maxSize);
                if (!m_resolution.x || !m_resolution.y || m_resolution.x > static_cast<unsigned>(maxSize)
                    || m_resolution.y > static_cast<unsigned>(maxSize)) {
                    throw std::invalid_argument("Internal resolution is outside the OpenGL renderbuffer limits");
                }

                GLint previousFramebuffer = 0;
                GLint previousRenderbuffer = 0;
                glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousFramebuffer);
                glGetIntegerv(GL_RENDERBUFFER_BINDING, &previousRenderbuffer);
                glGenFramebuffers(1, &m_framebuffer);
                glGenRenderbuffers(1, &m_color);
                if (!m_framebuffer || !m_color) throw std::runtime_error("Could not allocate pixel surface objects");

                glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_framebuffer);
                glBindRenderbuffer(GL_RENDERBUFFER, m_color);
                glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, m_resolution.x, m_resolution.y);
                glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, m_color);
                const auto status = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER);
                glBindRenderbuffer(GL_RENDERBUFFER, previousRenderbuffer);
                glBindFramebuffer(GL_DRAW_FRAMEBUFFER, previousFramebuffer);

                if (status != GL_FRAMEBUFFER_COMPLETE) throw std::runtime_error("Could not allocate the pixel surface color buffer");
            }

            math::Vec2u getResolution() const noexcept override { return m_resolution; }

            void renderAndPresent(math::Vec2u framebufferSize, const std::function<void()>& draw) const override {
                if (!framebufferSize.x || !framebufferSize.y) return;
                const PixelViewport viewport(m_resolution, framebufferSize);
                const PresentationState previous;

                glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
                glViewport(0, 0, m_resolution.x, m_resolution.y);
                glDisable(GL_SCISSOR_TEST);
                draw();

                glBindFramebuffer(GL_DRAW_FRAMEBUFFER, previous.drawFramebuffer);
                glBindFramebuffer(GL_READ_FRAMEBUFFER, m_framebuffer);
                glDisable(GL_SCISSOR_TEST);

                const auto origin = viewport.getOrigin();
                const auto size = viewport.getSize();
                if (size != framebufferSize) {
                    constexpr GLfloat black[4]{0.0f, 0.0f, 0.0f, 1.0f};
                    glClearBufferfv(GL_COLOR, 0, black);
                }

                // O retângulo é medido a partir do topo, enquanto o OpenGL usa a borda inferior.
                const auto bottom = framebufferSize.y - (origin.y + size.y);
                glBlitFramebuffer(0, 0, m_resolution.x, m_resolution.y,
                                  origin.x, bottom, origin.x + size.x, bottom + size.y,
                                  GL_COLOR_BUFFER_BIT, GL_NEAREST);
            }

        private:
            math::Vec2u m_resolution;
            GLuint m_framebuffer = 0;
            GLuint m_color = 0;
        };
    }

    std::unique_ptr<PixelSurface> PixelSurface::create(math::Vec2u resolution) {
        auto surface = std::make_unique<OpenGLPixelSurface>(resolution);
        surface->allocate();
        return surface;
    }

}
