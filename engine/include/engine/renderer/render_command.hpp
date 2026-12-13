#pragma once

#include <cstdint>

namespace hellix::renderer {

    class VertexArray;

    class RenderCommand {
    public:
        static void clear(float red, float green, float blue, float alpha = 1.0f);
        static void setAlphaBlending(bool enabled);
        static void drawIndexed(const VertexArray& vertexArray);
        static void drawIndexed(const VertexArray& vertexArray, uint32_t indexCount);
        [[nodiscard]] static uint32_t getFragmentTextureUnitCount();
    };

}
