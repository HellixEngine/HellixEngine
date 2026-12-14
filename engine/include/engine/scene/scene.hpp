#pragma once

#include <optional>

#include "engine/renderer/camera2d.hpp"
#include "engine/scene/entity.hpp"

namespace hellix::scene {

    /** @brief Possui as raízes da cena. O percurso visita o pai antes dos filhos, na ordem de inserção. */
    class Scene {
    public:
        Scene() = default;
        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;

        /**
         * @brief Adiciona uma entidade à cena, inclusive quando ela veio de um arquivo JSON.
         * @param name Nome da entidade.
         * @param parent Entidade pai desta cena. Um ponteiro vazio cria uma raiz.
         * @return Referência compartilhada à entidade inserida ao fim da lista de irmãos.
         * @throws std::invalid_argument Se o pai pertencer a outra cena ou estiver desacoplado.
         */
        [[nodiscard]] std::shared_ptr<Entity> createEntity(std::string name = "Entity",
                                                           const std::shared_ptr<Entity>& parent = {});
        /**
         * @brief Troca o pai preservando a transformação local.
         * @param entity Entidade desta cena.
         * @param parent Novo pai desta cena ou ponteiro vazio para torná-la raiz.
         * @throws std::invalid_argument Se a mudança criar um ciclo ou envolver outra cena.
         */
        void setParent(const std::shared_ptr<Entity>& entity, const std::shared_ptr<Entity>& parent);
        /**
         * @brief Remove uma subárvore. Referências externas podem manter as entidades vivas.
         * @param entity Entidade desta cena que inicia a subárvore.
         * @throws std::invalid_argument Se a entidade estiver fora da cena.
         */
        void removeEntity(const std::shared_ptr<Entity>& entity);

        /** @return Raízes da cena na ordem de inserção. */
        [[nodiscard]] const std::vector<std::shared_ptr<Entity>>& getRoots() const noexcept { return m_roots; }
        /** @return Câmera ativa para edição. */
        [[nodiscard]] renderer::Camera2D& getCamera() noexcept { return m_camera; }
        /** @return Câmera ativa para consulta. */
        [[nodiscard]] const renderer::Camera2D& getCamera() const noexcept { return m_camera; }
        /** @return Resolução interna configurada ou valor vazio para renderização direta. */
        [[nodiscard]] std::optional<math::Vec2u> getInternalResolution() const noexcept { return m_internalResolution; }
        /**
         * @brief Configura a resolução interna da cena.
         * @param resolution Dimensões positivas ou valor vazio para renderização direta.
         * @throws std::invalid_argument Se uma dimensão for zero.
         */
        void setInternalResolution(std::optional<math::Vec2u> resolution);

        /** @brief Atualiza os componentes da hierarquia ativa no início da fase.
         * @param timestep Tempo em segundos desde o quadro anterior.
         */
        void onUpdate(core::Timestep timestep);
        /** @brief Submete os componentes visuais ativos no início da fase.
         * @param renderer Renderer 2D usado para desenhar a cena.
         */
        void onRender(renderer::Renderer2D& renderer);

    private:
        void requireMember(const std::shared_ptr<Entity>& entity) const;
        std::vector<std::shared_ptr<Entity>>& siblingsOf(const Entity& entity);

        std::vector<std::shared_ptr<Entity>> m_roots;
        renderer::Camera2D m_camera;
        std::optional<math::Vec2u> m_internalResolution;
    };

}
