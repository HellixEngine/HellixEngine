#include "engine/scene/scene.hpp"

#include <algorithm>

#include "engine/renderer/renderer2d.hpp"

namespace hellix::scene {
    namespace {
        struct RenderEntry {
            std::shared_ptr<Entity> entity;
            math::Mat4 worldTransform;
        };

        void collectActiveEntities(const std::shared_ptr<Entity>& entity,
                                   std::vector<std::shared_ptr<Entity>>& entries) {
            if (!entity->isActive()) return;
            entries.push_back(entity);
            for (const auto& child : entity->getChildren()) collectActiveEntities(child, entries);
        }

        void collectRenderEntries(const std::shared_ptr<Entity>& entity, const math::Mat4& parentTransform,
                                  std::vector<RenderEntry>& entries) {
            if (!entity->isActive()) return;
            const auto world = parentTransform * entity->getTransform().getMatrix();
            entries.push_back({entity, world});
            for (const auto& child : entity->getChildren()) collectRenderEntries(child, world, entries);
        }
    }

    std::shared_ptr<Entity> Scene::createEntity(std::string name, const std::shared_ptr<Entity>& parent) {
        if (parent) requireMember(parent);
        auto entity = std::shared_ptr<Entity>(new Entity(std::move(name)));
        auto& siblings = parent ? parent->m_children : m_roots;
        siblings.push_back(entity);
        entity->m_parent = parent;
        return entity;
    }

    void Scene::setParent(const std::shared_ptr<Entity>& entity, const std::shared_ptr<Entity>& parent) {
        // Keep a strong reference even when the caller supplied a reference to a vector entry.
        const auto node = entity;
        const auto newParent = parent;
        requireMember(node);
        if (newParent) requireMember(newParent);
        if (node->getParent() == newParent) return;

        for (auto ancestor = newParent; ancestor; ancestor = ancestor->getParent()) {
            if (ancestor == node) throw std::invalid_argument("An entity cannot be parented to its own subtree");
        }

        auto& previousSiblings = siblingsOf(*node);
        auto& nextSiblings = newParent ? newParent->m_children : m_roots;
        nextSiblings.push_back(node);
        std::erase(previousSiblings, node);
        node->m_parent = newParent;
    }

    void Scene::removeEntity(const std::shared_ptr<Entity>& entity) {
        const auto node = entity;
        requireMember(node);
        std::erase(siblingsOf(*node), node);
        node->m_parent.reset();
    }

    void Scene::setInternalResolution(std::optional<math::Vec2u> resolution) {
        if (resolution && (!resolution->x || !resolution->y)) {
            throw std::invalid_argument("Internal resolution must have positive dimensions");
        }
        m_internalResolution = resolution;
    }

    void Scene::onUpdate(core::Timestep timestep) {
        std::vector<std::shared_ptr<Entity>> entries;
        for (const auto& root : m_roots) collectActiveEntities(root, entries);
        for (const auto& entity : entries) entity->onUpdate(timestep);
    }

    void Scene::onRender(renderer::Renderer2D& renderer) {
        std::vector<RenderEntry> entries;
        for (const auto& root : m_roots) collectRenderEntries(root, math::Mat4::identity(), entries);
        renderer.beginScene(m_camera);
        try {
            for (const auto& [entity, world] : entries) entity->onRender(renderer, world);
            renderer.endScene();
        } catch (...) {
            renderer.cancelScene();
            throw;
        }
    }

    void Scene::requireMember(const std::shared_ptr<Entity>& entity) const {
        auto root = entity;
        while (root) {
            auto parent = root->getParent();
            if (!parent) break;
            root = std::move(parent);
        }
        if (!root || std::ranges::find(m_roots, root) == m_roots.end()) {
            throw std::invalid_argument("Entity does not belong to this scene");
        }
    }

    std::vector<std::shared_ptr<Entity>>& Scene::siblingsOf(const Entity& entity) {
        if (const auto parent = entity.getParent()) return parent->m_children;
        return m_roots;
    }

}
