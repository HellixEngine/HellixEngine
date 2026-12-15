#pragma once

#include <memory>
#include <optional>

#include "engine/math/vec2.hpp"
#include "engine/math/vec4.hpp"
#include "engine/renderer/texture_region.hpp"
#include "engine/scene/component.hpp"

namespace hellix::renderer { class Texture2D; }

namespace hellix::scene {

    /** @brief Desenha um quad centrado na origem da entidade. */
    class SpriteRendererComponent final : public Component {
    public:
        math::Vec4 color{1.0f, 1.0f, 1.0f, 1.0f}; ///< Cor sólida ou multiplicador RGBA da textura.
        std::shared_ptr<renderer::Texture2D> texture; ///< Textura opcional do sprite.
        float tiling = 1.0f; ///< Fator de repetição da textura.
        math::Vec2 size{1.0f, 1.0f}; ///< Dimensões locais do desenho em pixels lógicos.
        std::optional<renderer::TextureRegion> region; ///< Recorte opcional da textura em texels.

        /**
         * @brief Submete o sprite ao lote de renderização da cena.
         * @param renderer Renderer 2D com a cena ativa.
         * @param worldTransform Transformação mundial da entidade proprietária.
         */
        void onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform) override;
    };

}
