#pragma once

#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    /** @brief Recorte em texels com origem no canto superior esquerdo da textura. */
    struct TextureRegion {
        math::Vec2u origin{}; ///< Deslocamento horizontal e vertical em texels.
        math::Vec2u size{}; ///< Largura e altura positivas em texels.

        /**
         * @brief Verifica se o recorte cabe inteiramente na textura.
         * @param texture_size Dimensões da textura em texels.
         * @return Verdadeiro para um recorte de área positiva dentro dos limites.
         */
        [[nodiscard]] constexpr bool fits(math::Vec2u texture_size) const noexcept {
            return size.x != 0 && size.y != 0 && origin.x <= texture_size.x && origin.y <= texture_size.y
                && size.x <= texture_size.x - origin.x && size.y <= texture_size.y - origin.y;
        }
    };

}
