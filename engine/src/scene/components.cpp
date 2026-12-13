#include "engine/scene/components.hpp"

#include "engine/renderer/renderer2d.hpp"

namespace hellix::scene {

    void SpriteRendererComponent::onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform) {
        if (texture) {
            renderer.drawQuad(worldTransform, texture, tiling, color);
        } else {
            renderer.drawQuad(worldTransform, color);
        }
    }

}
