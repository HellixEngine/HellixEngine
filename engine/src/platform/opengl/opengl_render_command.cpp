#include "engine/renderer/render_command.hpp"

#include <glad/glad.h>
#include <limits>
#include <stdexcept>

#include "engine/renderer/vertex_array.hpp"

namespace hellix::renderer {

    void RenderCommand::clear(float red, float green, float blue, float alpha) {
        glClearColor(red, green, blue, alpha);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void RenderCommand::setAlphaBlending(bool enabled) {
        if (enabled) {
            glEnable(GL_BLEND);
            glBlendEquation(GL_FUNC_ADD);
            glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        } else {
            glDisable(GL_BLEND);
        }
    }

    void RenderCommand::drawIndexed(const VertexArray& vertexArray) {
        const auto* indexBuffer = vertexArray.getIndexBuffer();
        if (indexBuffer) drawIndexed(vertexArray, indexBuffer->getCount());
    }

    void RenderCommand::drawIndexed(const VertexArray& vertexArray, uint32_t indexCount) {
        if (indexCount == 0) return;
        const auto* indexBuffer = vertexArray.getIndexBuffer();
        if (!indexBuffer || indexCount > indexBuffer->getCount()
            || indexCount > static_cast<uint32_t>(std::numeric_limits<GLsizei>::max())) {
            throw std::out_of_range("Indexed draw exceeds the available index count");
        }

        vertexArray.bind();
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount), GL_UNSIGNED_INT, nullptr);
    }

    uint32_t RenderCommand::getFragmentTextureUnitCount() {
        GLint count = 0;
        glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &count);
        return static_cast<uint32_t>(count);
    }

}
