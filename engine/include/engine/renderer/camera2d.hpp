#pragma once

#include <optional>

#include "engine/math/mat4.hpp"
#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    /** @brief Câmera ortográfica cujo centro e altura são definidos em pixels lógicos. */
    class Camera2D {
    public:
        /** @brief Cria uma câmera ortográfica.
         * @param verticalSize Altura visível em pixels lógicos.
         */
        explicit Camera2D(float verticalSize = 2.0f);

        /** @brief Atualiza a proporção da projeção.
         * @param size Dimensões físicas da superfície. Zero preserva a projeção anterior.
         */
        void setViewportSize(math::Vec2u size);
        /** @brief Define a altura visível. A largura acompanha a proporção da superfície.
         * @param verticalSize Altura positiva em pixels lógicos.
         */
        void setVerticalSize(float verticalSize);
        /** @brief Move o centro da visão.
         * @param position Posição no mundo em pixels lógicos.
         */
        void setPosition(math::Vec2 position);

        /** @brief Ativa o alinhamento da projeção e dos quads à grade da superfície de renderização.
         * @param enabled Indica se a projeção deve usar a grade de pixels.
         */
        void setPixelPerfect(bool enabled) noexcept;
        /** @return Indica se o alinhamento foi configurado. */
        [[nodiscard]] bool isPixelPerfect() const noexcept { return m_pixelPerfect; }
        /** @return Pixels por unidade mundial em cada eixo, quando o alinhamento está ativo. */
        [[nodiscard]] std::optional<math::Vec2> getPixelGridScale() const noexcept;

        /** @return Centro visível em coordenadas de mundo. */
        [[nodiscard]] math::Vec2 getPosition() const noexcept { return m_position; }
        /** @return Altura visível em pixels lógicos. */
        [[nodiscard]] float getVerticalSize() const noexcept { return m_verticalSize; }
        /** @return Matriz que converte do mundo ao espaço de recorte. */
        [[nodiscard]] const math::Mat4& getViewProjection() const noexcept { return m_viewProjection; }

        /**
         * @brief Converte da área cliente para o mundo usando a projeção atual.
         * @param position Coordenadas com origem no canto superior esquerdo e Y para baixo.
         * @param windowSize Dimensões da área cliente no mesmo espaço de position.
         * @return Posição no mundo, ou valor vazio se uma dimensão for zero.
         */
        [[nodiscard]] std::optional<math::Vec2> windowToWorld(math::Vec2 position, math::Vec2u windowSize) const noexcept;
        /**
         * @brief Converte do mundo para a área cliente usando a projeção atual.
         * @param position Posição no mundo em pixels lógicos.
         * @param windowSize Dimensões da área cliente.
         * @return Posição relativa ao canto superior esquerdo, ou valor vazio se uma dimensão for zero.
         */
        [[nodiscard]] std::optional<math::Vec2> worldToWindow(math::Vec2 position, math::Vec2u windowSize) const noexcept;

    private:
        void updateProjection(float aspectRatio, float verticalSize);
        void updateViewProjection() noexcept;

        math::Vec2 m_position{};
        math::Vec2 m_renderPosition{};
        math::Vec2u m_viewportSize{};
        float m_aspectRatio = 1.0f;
        float m_verticalSize;
        bool m_pixelPerfect = false;
        math::Mat4 m_projection;
        math::Mat4 m_viewProjection;
    };

}
