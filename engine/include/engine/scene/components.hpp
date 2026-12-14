#pragma once

#include <memory>

#include "engine/math/vec2.hpp"
#include "engine/math/vec4.hpp"
#include "engine/scene/component.hpp"

namespace hellix::renderer { class Texture2D; }

namespace hellix::scene {

    // Draws a quad centered at the owner's origin.
    class SpriteRendererComponent final : public Component {
    public:
        math::Vec4 color{1.0f, 1.0f, 1.0f, 1.0f};
        std::shared_ptr<renderer::Texture2D> texture;
        float tiling = 1.0f;
        math::Vec2 size{1.0f, 1.0f}; // Local dimensions in logical pixels.

        void onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform) override;
    };

}
