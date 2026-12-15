#pragma once

#include <memory>
#include <optional>
#include <span>
#include <vector>

#include "engine/math/vec2.hpp"
#include "engine/math/vec4.hpp"
#include "engine/renderer/texture_region.hpp"
#include "engine/scene/component.hpp"

namespace hellix::renderer { class Texture2D; }

namespace hellix::scene {

    /** @brief Quadro de uma animação que usa o atlas do sprite. */
    struct SpriteAnimationFrame {
        renderer::TextureRegion region; ///< Recorte que será exibido.
        float duration; ///< Duração positiva em segundos.
    };

    /** @brief Desenha um quad centrado na origem da entidade. */
    class SpriteRendererComponent final : public Component {
    public:
        math::Vec4 color{1.0f, 1.0f, 1.0f, 1.0f}; ///< Cor sólida ou multiplicador RGBA da textura.
        std::shared_ptr<renderer::Texture2D> texture; ///< Textura opcional do sprite.
        float tiling = 1.0f; ///< Fator de repetição da textura.
        math::Vec2 size{1.0f, 1.0f}; ///< Dimensões locais do desenho em pixels lógicos.
        std::optional<renderer::TextureRegion> region; ///< Recorte opcional da textura em texels.

        /**
         * @brief Configura e inicia a animação no primeiro quadro.
         * @param frames Quadros com recortes válidos na textura atual.
         * @param loop Indica se a animação repete. Uma animação sem repetição mantém o último quadro.
         * @throws std::invalid_argument Se faltar textura ou se um quadro for inválido.
         */
        void setAnimation(std::vector<SpriteAnimationFrame> frames, bool loop = true);
        /** @brief Remove a animação e volta ao recorte estático ou à textura inteira. */
        void clearAnimation() noexcept;
        /** @brief Reinicia a reprodução a partir do primeiro quadro. */
        void restartAnimation() noexcept { m_elapsed = 0; }
        /** @return Quadros configurados em ordem de reprodução. */
        [[nodiscard]] std::span<const SpriteAnimationFrame> getAnimationFrames() const noexcept { return m_frames; }
        /** @return Indica se a configuração da animação é cíclica. */
        [[nodiscard]] bool isAnimationLooping() const noexcept { return m_loop; }
        /** @return Quadro selecionado pelo tempo de reprodução, ou nullptr sem animação. */
        [[nodiscard]] const SpriteAnimationFrame* getCurrentAnimationFrame() const noexcept;
        /** @brief Avança o tempo de reprodução da animação.
         * @param timestep Tempo decorrido desde o último quadro.
         */
        void onUpdate(core::Timestep timestep) override;

        /**
         * @brief Submete o sprite ao lote de renderização da cena.
         * @param renderer Renderer 2D com a cena ativa.
         * @param worldTransform Transformação mundial da entidade proprietária.
         */
        void onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform) override;

    private:
        std::vector<SpriteAnimationFrame> m_frames;
        double m_duration = 0;
        double m_elapsed = 0;
        bool m_loop = true;
    };

}
