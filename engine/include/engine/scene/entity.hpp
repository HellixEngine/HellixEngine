#pragma once

#include <concepts>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <utility>
#include <vector>

#include "engine/math/mat4.hpp"
#include "engine/math/vec2.hpp"
#include "engine/scene/component.hpp"

namespace hellix::scene {

    class Scene;

    /** @brief Transformação local aplicada à entidade e herdada pelos filhos. */
    struct Transform {
        math::Vec2 position{}; ///< Pixels lógicos locais, com X para a direita e Y para cima.
        float rotation = 0.0f; ///< Rotação em radianos ao redor de Z.
        math::Vec2 scale{1.0f, 1.0f}; ///< Escala adimensional.

        /** @return Matriz local composta por translação, rotação e escala. */
        [[nodiscard]] math::Mat4 getMatrix() const noexcept;
    };

    /** @brief Nó da cena com transformação própria, filhos e componentes. */
    class Entity {
    public:
        ~Entity();
        Entity(const Entity&) = delete;
        Entity& operator=(const Entity&) = delete;

        /** @return Identificador único durante a execução. */
        [[nodiscard]] uint64_t getId() const noexcept { return m_id; }
        /** @return Nome da entidade. */
        [[nodiscard]] const std::string& getName() const noexcept { return m_name; }
        /** @return Pai da entidade, ou um ponteiro vazio quando ela for raiz. */
        [[nodiscard]] std::shared_ptr<Entity> getParent() const noexcept { return m_parent.lock(); }
        /** @return Filhos na ordem em que foram inseridos. */
        [[nodiscard]] const std::vector<std::shared_ptr<Entity>>& getChildren() const noexcept { return m_children; }
        /** @return Transformação local para edição. */
        [[nodiscard]] Transform& getTransform() noexcept { return m_transform; }
        /** @return Transformação local para consulta. */
        [[nodiscard]] const Transform& getTransform() const noexcept { return m_transform; }
        /** @return Matriz que combina a transformação local com a de cada ancestral. */
        [[nodiscard]] math::Mat4 getWorldTransform() const noexcept;

        /** @return Estado ativo local. A cena também considera o estado dos ancestrais. */
        [[nodiscard]] bool isActive() const noexcept { return m_active; }
        /** @return Quantidade de componentes associados à entidade. */
        [[nodiscard]] std::size_t getComponentCount() const noexcept { return m_components.size(); }
        /**
         * @brief Define o estado ativo local.
         * @param active Indica se a subárvore participa dos próximos percursos da cena.
         */
        void setActive(bool active) noexcept { m_active = active; }

        /**
         * @brief Cria o componente e o associa à entidade antes de chamar onAttach().
         * @tparam T Tipo concreto do componente.
         * @tparam Args Tipos dos argumentos do construtor de T.
         * @param args Argumentos encaminhados ao construtor.
         * @return Referência ao componente associado.
         * @throws std::logic_error Se a entidade já tiver um componente do mesmo tipo.
         */
        template<std::derived_from<Component> T, typename... Args>
        T& addComponent(Args&&... args) {
            if (findComponent(typeid(T))) throw std::logic_error("Entity already has this component type");
            auto component = std::make_unique<T>(std::forward<Args>(args)...);
            auto& result = *component;
            attachComponent(std::move(component));
            return result;
        }

        /** @tparam T Tipo concreto procurado.
         * @return Componente para edição, ou nullptr se o tipo estiver ausente.
         */
        template<std::derived_from<Component> T>
        [[nodiscard]] T* getComponent() noexcept {
            return const_cast<T*>(std::as_const(*this).getComponent<T>());
        }

        /** @tparam T Tipo concreto procurado.
         * @return Componente para consulta, ou nullptr se o tipo estiver ausente.
         */
        template<std::derived_from<Component> T>
        [[nodiscard]] const T* getComponent() const noexcept {
            return dynamic_cast<const T*>(findComponent(typeid(T)));
        }

    private:
        friend class Scene;
        explicit Entity(std::string name);

        void attachComponent(std::unique_ptr<Component> component);
        [[nodiscard]] const Component* findComponent(const std::type_info& type) const noexcept;
        void onUpdate(core::Timestep timestep);
        void onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform);

        const uint64_t m_id;
        std::string m_name;
        Transform m_transform;
        std::weak_ptr<Entity> m_parent;
        std::vector<std::shared_ptr<Entity>> m_children;
        std::vector<std::unique_ptr<Component>> m_components;
        bool m_active = true;
        bool m_detaching = false;
    };

}
