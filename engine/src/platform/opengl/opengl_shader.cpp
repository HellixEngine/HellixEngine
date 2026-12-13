#include "engine/renderer/shader.hpp"

#include <glad/glad.h>
#include <map>
#include <stdexcept>
#include <string>

#include "engine/math/mat4.hpp"

namespace hellix::renderer {
    namespace {
        struct CompiledShader {
            GLuint id;

            explicit CompiledShader(GLenum type, const std::string& source) : id(glCreateShader(type)) {
                if (!id) throw std::runtime_error("Could not create OpenGL shader");
                const auto* code = source.c_str();
                glShaderSource(id, 1, &code, nullptr);
                glCompileShader(id);
            }

            ~CompiledShader() { glDeleteShader(id); }
            CompiledShader(const CompiledShader&) = delete;
            CompiledShader& operator=(const CompiledShader&) = delete;
        };

        void checkCompilation(GLuint shader, const char* stage) {
            GLint compiled = GL_FALSE;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
            if (compiled) return;

            GLint length = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
            std::string log(length > 0 ? length : 1, '\0');
            GLsizei written = 0;
            glGetShaderInfoLog(shader, static_cast<GLsizei>(log.size()), &written, log.data());
            log.resize(written);
            throw std::runtime_error(std::string(stage) + " shader compilation failed: " + log);
        }

        class OpenGLShader final : public Shader {
        public:
            ~OpenGLShader() override { glDeleteProgram(m_id); }

            void link(std::string_view vertexSource, std::string_view fragmentSource) {
                const CompiledShader vertex(GL_VERTEX_SHADER, std::string(vertexSource));
                checkCompilation(vertex.id, "Vertex");
                const CompiledShader fragment(GL_FRAGMENT_SHADER, std::string(fragmentSource));
                checkCompilation(fragment.id, "Fragment");

                m_id = glCreateProgram();
                if (!m_id) throw std::runtime_error("Could not create OpenGL program");
                glAttachShader(m_id, vertex.id);
                glAttachShader(m_id, fragment.id);
                glLinkProgram(m_id);
                glDetachShader(m_id, vertex.id);
                glDetachShader(m_id, fragment.id);

                GLint linked = GL_FALSE;
                glGetProgramiv(m_id, GL_LINK_STATUS, &linked);
                if (linked) return;

                GLint length = 0;
                glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &length);
                std::string log(length > 0 ? length : 1, '\0');
                GLsizei written = 0;
                glGetProgramInfoLog(m_id, static_cast<GLsizei>(log.size()), &written, log.data());
                log.resize(written);
                throw std::runtime_error("Shader link failed: " + log);
            }

            void bind() const override { glUseProgram(m_id); }

            void setInt(std::string_view name, int value) const override {
                const GLint location = getUniformLocation(name);
                if (location != -1) glUniform1i(location, value);
            }

            void setMat4(std::string_view name, const math::Mat4& value) const override {
                const GLint location = getUniformLocation(name);
                if (location != -1) glUniformMatrix4fv(location, 1, GL_FALSE, value.valuePtr());
            }

        private:
            GLint getUniformLocation(std::string_view name) const {
                auto uniform = m_uniformLocations.find(name);
                if (uniform == m_uniformLocations.end()) {
                    const std::string uniformName(name);
                    const GLint location = glGetUniformLocation(m_id, uniformName.c_str());
                    uniform = m_uniformLocations.emplace(uniformName, location).first;
                }
                return uniform->second;
            }

            GLuint m_id = 0;
            mutable std::map<std::string, GLint, std::less<>> m_uniformLocations;
        };
    }

    std::unique_ptr<Shader> Shader::create(std::string_view vertexSource, std::string_view fragmentSource) {
        auto shader = std::make_unique<OpenGLShader>();
        shader->link(vertexSource, fragmentSource);
        return shader;
    }
}
