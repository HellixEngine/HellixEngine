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

    struct Transform {
        math::Vec2 position{}; // Local logical pixels, with X right and Y up.
        float rotation = 0.0f; // Radians around Z.
        math::Vec2 scale{1.0f, 1.0f}; // Dimensionless scale inherited by children.

        [[nodiscard]] math::Mat4 getMatrix() const noexcept;
    };

    class Entity {
    public:
        ~Entity();
        Entity(const Entity&) = delete;
        Entity& operator=(const Entity&) = delete;

        // IDs are unique within the running process.
        [[nodiscard]] uint64_t getId() const noexcept { return m_id; }
        [[nodiscard]] const std::string& getName() const noexcept { return m_name; }
        [[nodiscard]] std::shared_ptr<Entity> getParent() const noexcept { return m_parent.lock(); }
        [[nodiscard]] const std::vector<std::shared_ptr<Entity>>& getChildren() const noexcept { return m_children; }
        [[nodiscard]] Transform& getTransform() noexcept { return m_transform; }
        [[nodiscard]] const Transform& getTransform() const noexcept { return m_transform; }
        [[nodiscard]] math::Mat4 getWorldTransform() const noexcept;

        [[nodiscard]] bool isActive() const noexcept { return m_active; }
        [[nodiscard]] std::size_t getComponentCount() const noexcept { return m_components.size(); }
        void setActive(bool active) noexcept { m_active = active; }

        template<std::derived_from<Component> T, typename... Args>
        T& addComponent(Args&&... args) {
            if (findComponent(typeid(T))) throw std::logic_error("Entity already has this component type");
            auto component = std::make_unique<T>(std::forward<Args>(args)...);
            auto& result = *component;
            attachComponent(std::move(component));
            return result;
        }

        template<std::derived_from<Component> T>
        [[nodiscard]] T* getComponent() noexcept {
            return const_cast<T*>(std::as_const(*this).getComponent<T>());
        }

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
