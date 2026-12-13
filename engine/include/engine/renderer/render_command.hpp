#pragma once

namespace hellix::renderer {

    class VertexArray;

    class RenderCommand {
    public:
        static void clear(float red, float green, float blue, float alpha = 1.0f);
        static void setAlphaBlending(bool enabled);
        static void drawIndexed(const VertexArray& vertexArray);
    };

}
