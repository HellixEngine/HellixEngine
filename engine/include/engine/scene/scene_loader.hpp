#pragma once

#include <memory>
#include <string_view>

#include "engine/scene/scene.hpp"

namespace hellix::scene {

    /** @brief Carrega cenas JSON pelo VFS. */
    class SceneLoader {
    public:
        /**
         * @brief Lê uma cena e monta sua hierarquia, câmera e sprites.
         * @param virtualPath Caminho da cena resolvido pelo VFS.
         * @return Cena pronta para uso e edição pela API C++.
         * @pre Cenas com texturas exigem um contexto gráfico ativo.
         * @throws std::runtime_error Se a leitura, a validação ou o carregamento de um asset falhar.
         */
        [[nodiscard]] static std::unique_ptr<Scene> load(std::string_view virtualPath);
    };

}
