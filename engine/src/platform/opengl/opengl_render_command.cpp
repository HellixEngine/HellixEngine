#include "engine/renderer/render_command.hpp"

#include <glad/glad.h>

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
        if (!indexBuffer || indexBuffer->getCount() == 0) return;

        vertexArray.bind();
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexBuffer->getCount()), GL_UNSIGNED_INT, nullptr);
    }

}
