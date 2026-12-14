#pragma once

#include <optional>

#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    /** @brief Retângulo centralizado que apresenta a imagem na maior escala inteira que couber. */
    class PixelViewport {
    public:
        /** @brief Calcula a área de apresentação, com redução proporcional quando necessário.
         * @param internalSize Dimensões da imagem interna.
         * @param framebufferSize Dimensões físicas do framebuffer de destino.
         */
        PixelViewport(math::Vec2u internalSize, math::Vec2u framebufferSize) noexcept;

        /** @return Origem em pixels físicos, relativa ao canto superior esquerdo. */
        [[nodiscard]] math::Vec2u getOrigin() const noexcept { return m_origin; }
        /** @return Dimensões da área em pixels físicos. */
        [[nodiscard]] math::Vec2u getSize() const noexcept { return m_size; }

        /** @brief Converte coordenadas da área cliente para a imagem interna.
         * @param position Posição na área cliente com origem no canto superior esquerdo.
         * @param windowSize Dimensões da área cliente.
         * @return Posição interna ou valor vazio nas barras e quando a área for inválida.
         */
        [[nodiscard]] std::optional<math::Vec2> windowToInternal(math::Vec2 position,
                                                                 math::Vec2u windowSize) const noexcept;

    private:
        math::Vec2u m_internalSize;
        math::Vec2u m_framebufferSize;
        math::Vec2u m_origin{};
        math::Vec2u m_size{};
    };

}
