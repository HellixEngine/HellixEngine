#include "engine/renderer/vertex_array.hpp"

#include <stdexcept>
#include <utility>

#include "opengl_utils.hpp"

namespace hellix::renderer {
    namespace {
        GLuint attributeLocations(ShaderDataType type) {
            switch (type) {
                case ShaderDataType::Mat3: return 3;
                case ShaderDataType::Mat4: return 4;
                default: return 1;
            }
        }

        class OpenGLVertexArray final : public VertexArray {
        public:
            OpenGLVertexArray() {
                glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &m_maxAttributes);
                glGenVertexArrays(1, &m_id);
            }

            ~OpenGLVertexArray() override { glDeleteVertexArrays(1, &m_id); }

            void bind() const override { glBindVertexArray(m_id); }

            void addVertexBuffer(std::shared_ptr<VertexBuffer> buffer) override {
                if (!buffer || buffer->getLayout().getElements().empty()) {
                    throw std::invalid_argument("Vertex buffer requires a nonempty layout");
                }

                const auto& layout = buffer->getLayout();
                GLuint nextLocation = m_nextLocation;
                for (const auto& element : layout) {
                    if (!shaderDataTypeToOpenGLBaseType(element.type)) {
                        throw std::invalid_argument("Vertex attribute has an unsupported type");
                    }
                    nextLocation += attributeLocations(element.type);
                    if (nextLocation > static_cast<GLuint>(m_maxAttributes)) {
                        throw std::invalid_argument("Vertex layout exceeds the OpenGL attribute limit");
                    }
                }

                m_vertexBuffers.push_back(buffer);
                bind();
                buffer->bind();

                for (const auto& element : layout) {
                    const auto locations = attributeLocations(element.type);
                    const auto components = static_cast<GLint>(element.getComponentCount() / locations);
                    const auto stride = static_cast<GLsizei>(layout.getStride());
                    const auto type = shaderDataTypeToOpenGLBaseType(element.type);

                    for (GLuint column = 0; column < locations; ++column) {
                        const auto location = m_nextLocation++;
                        const auto offset = element.offset + column * (element.size / locations);
                        const auto* pointer = reinterpret_cast<const void*>(offset);
                        glEnableVertexAttribArray(location);
                        if (type == GL_FLOAT || element.normalized) {
                            glVertexAttribPointer(location, components, type, element.normalized, stride, pointer);
                        } else {
                            glVertexAttribIPointer(location, components, type, stride, pointer);
                        }
                    }
                }
            }

            void setIndexBuffer(std::shared_ptr<IndexBuffer> buffer) override {
                if (!buffer) throw std::invalid_argument("Index buffer is required");
                bind();
                buffer->bind();
                m_indexBuffer = std::move(buffer);
            }

            const IndexBuffer* getIndexBuffer() const override { return m_indexBuffer.get(); }

        private:
            GLuint m_id = 0;
            GLuint m_nextLocation = 0;
            GLint m_maxAttributes = 0;
            std::vector<std::shared_ptr<VertexBuffer>> m_vertexBuffers;
            std::shared_ptr<IndexBuffer> m_indexBuffer;
        };
    }

    std::unique_ptr<VertexArray> VertexArray::create() {
        return std::make_unique<OpenGLVertexArray>();
    }
}
