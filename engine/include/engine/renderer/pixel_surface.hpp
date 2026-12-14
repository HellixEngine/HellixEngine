#pragma once

#include <functional>
#include <memory>

#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    /** @brief Alvo de cor com resolução interna fixa e filtragem nearest na apresentação. */
    class PixelSurface {
    public:
        virtual ~PixelSurface() = default;

        /** @brief Aloca um alvo GPU para a resolução interna solicitada.
         * @param resolution Dimensões em pixels internos.
         * @return Superfície que deve ser usada e destruída com o contexto gráfico ativo.
         */
        [[nodiscard]] static std::unique_ptr<PixelSurface> create(math::Vec2u resolution);
        /** @return Dimensões em pixels internos. */
        [[nodiscard]] virtual math::Vec2u getResolution() const noexcept = 0;

        /**
         * @brief Desenha na resolução interna e apresenta no framebuffer de cor atual sem MSAA.
         * @param framebufferSize Dimensões físicas do destino. Zero suspende o desenho.
         * @param draw Comando que limpa o alvo interno e desenha a cena.
         */
        virtual void renderAndPresent(math::Vec2u framebufferSize, const std::function<void()>& draw) const = 0;
    };

}
