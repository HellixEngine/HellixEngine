#pragma once

#include <optional>

#include "engine/renderer/camera2d.hpp"
#include "engine/scene/entity.hpp"

namespace hellix::scene {

    // Owns the roots. Traversal order is parent-first, with siblings in insertion order.
    class Scene {
    public:
        Scene() = default;
        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;

        [[nodiscard]] std::shared_ptr<Entity> createEntity(std::string name = "Entity",
                                                           const std::shared_ptr<Entity>& parent = {});
        // Attach to another parent in this scene, or use nullptr to make a root. The local transform is preserved.
        void setParent(const std::shared_ptr<Entity>& entity, const std::shared_ptr<Entity>& parent);
        // Detaches the entire subtree from this scene. Shared handles can keep detached entities alive.
        void removeEntity(const std::shared_ptr<Entity>& entity);

        [[nodiscard]] const std::vector<std::shared_ptr<Entity>>& getRoots() const noexcept { return m_roots; }
        [[nodiscard]] renderer::Camera2D& getCamera() noexcept { return m_camera; }
        [[nodiscard]] const renderer::Camera2D& getCamera() const noexcept { return m_camera; }
        [[nodiscard]] std::optional<math::Vec2u> getInternalResolution() const noexcept { return m_internalResolution; }
        void setInternalResolution(std::optional<math::Vec2u> resolution);

        // Each phase uses the active hierarchy as it was at the start of that phase.
        void onUpdate(core::Timestep timestep);
        void onRender(renderer::Renderer2D& renderer);

    private:
        void requireMember(const std::shared_ptr<Entity>& entity) const;
        std::vector<std::shared_ptr<Entity>>& siblingsOf(const Entity& entity);

        std::vector<std::shared_ptr<Entity>> m_roots;
        renderer::Camera2D m_camera;
        std::optional<math::Vec2u> m_internalResolution;
    };

}
