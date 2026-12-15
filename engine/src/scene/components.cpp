#include "engine/scene/components.hpp"

#include "engine/renderer/renderer2d.hpp"

namespace hellix::scene {

    void SpriteRendererComponent::onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform) {
        const auto spriteTransform = math::Mat4::scale(worldTransform, {size.x, size.y, 1.0f});
        if (region) {
            renderer.drawRegion(spriteTransform, texture, *region, tiling, color);
        } else if (texture) {
            renderer.drawQuad(spriteTransform, texture, tiling, color);
        } else {
            renderer.drawQuad(spriteTransform, color);
        }
    }

}
