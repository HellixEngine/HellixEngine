#pragma once

#include "engine/renderer/buffer.hpp"

namespace hellix::renderer {

    class VertexArray {
    public:
        virtual ~VertexArray() = default;

        virtual void bind() const = 0;

        // Attributes use consecutive locations in layout order across vertex buffers.
        virtual void addVertexBuffer(std::shared_ptr<VertexBuffer> buffer) = 0;
        virtual void setIndexBuffer(std::shared_ptr<IndexBuffer> buffer) = 0;
        [[nodiscard]] virtual const IndexBuffer* getIndexBuffer() const = 0;

        [[nodiscard]] static std::unique_ptr<VertexArray> create();
    };

}
