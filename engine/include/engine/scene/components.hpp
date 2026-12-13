#pragma once

#include <memory>

#include "engine/math/vec4.hpp"
#include "engine/scene/component.hpp"

namespace hellix::renderer { class Texture2D; }

namespace hellix::scene {

    // Draws a unit quad using the owner's world transform.
    class SpriteRendererComponent final : public Component {
    public:
        math::Vec4 color{1.0f, 1.0f, 1.0f, 1.0f};
        std::shared_ptr<renderer::Texture2D> texture;
        float tiling = 1.0f;

        void onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform) override;
    };

}
