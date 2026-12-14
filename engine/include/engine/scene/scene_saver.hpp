#pragma once

#include <string_view>

namespace hellix::scene {

    class Scene;

    /** @brief Persiste cenas no formato JSON v1. */
    class SceneSaver {
    public:
        /**
         * @brief Grava a hierarquia e os dados serializáveis da cena pelo VFS.
         * @param scene Cena a salvar, incluindo entidades criadas em tempo de execução.
         * @param virtualPath Caminho de destino resolvido pelo VFS.
         * @throws std::runtime_error Se houver dados incompatíveis com o formato ou falha na gravação.
         */
        static void save(const Scene& scene, std::string_view virtualPath);
    };

}
