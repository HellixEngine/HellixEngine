#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <string_view>

namespace hellix::renderer {

    /** @brief Textura bidimensional criada de pixels em memória ou carregada por um caminho do VFS. */
    class Texture2D {
    public:
        virtual ~Texture2D() = default;

        /** @return Largura em texels. */
        [[nodiscard]] virtual uint32_t getWidth() const noexcept = 0;
        /** @return Altura em texels. */
        [[nodiscard]] virtual uint32_t getHeight() const noexcept = 0;
        /** @brief Vincula a textura para leitura pelo shader.
         * @param slot Unidade de textura selecionada.
         */
        virtual void bind(uint32_t slot = 0) const = 0;
        /** @return Caminho original usado no carregamento, ou uma string vazia para texturas criadas em memória. */
        [[nodiscard]] std::string_view getAssetPath() const noexcept { return m_assetPath; }

        /**
         * @brief Cria uma textura a partir de pixels RGBA8 contíguos.
         * @param width Largura em texels.
         * @param height Altura em texels.
         * @param rgbaPixels Dados contíguos cuja primeira linha corresponde a v = 0.
         * @return Textura criada no contexto gráfico ativo.
         */
        [[nodiscard]] static std::shared_ptr<Texture2D> create(
            uint32_t width, uint32_t height, std::span<const uint8_t> rgbaPixels);
        /**
         * @brief Carrega uma textura pelo VFS e ajusta a ordem das linhas à origem UV.
         * @param virtualPath Caminho do asset pelo VFS.
         * @return Textura com o caminho original preservado para serialização.
         */
        [[nodiscard]] static std::shared_ptr<Texture2D> load(std::string_view virtualPath);

    private:
        std::string m_assetPath;
    };

}
