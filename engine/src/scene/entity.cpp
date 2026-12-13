#include "engine/scene/entity.hpp"

#include <algorithm>
#include <atomic>

namespace hellix::scene {
    namespace {
        std::atomic<uint64_t> nextEntityId{1};
    }

    Entity& Component::getOwner() const {
        if (!m_owner) throw std::logic_error("Component is not attached to an entity");
        return *m_owner;
    }

    math::Mat4 Transform::getMatrix() const noexcept {
        const auto translation = math::Mat4::translate(math::Mat4::identity(), {position, 0.0f});
        const auto rotated = math::Mat4::rotate(translation, rotation, {0.0f, 0.0f, 1.0f});
        return math::Mat4::scale(rotated, {scale, 1.0f});
    }

    Entity::Entity(std::string name)
        : m_id(nextEntityId.fetch_add(1, std::memory_order_relaxed)), m_name(std::move(name)) {}

    Entity::~Entity() {
        m_detaching = true;
        for (auto it = m_components.rbegin(); it != m_components.rend(); ++it) {
            (*it)->onDetach();
        }
    }

    math::Mat4 Entity::getWorldTransform() const noexcept {
        auto world = m_transform.getMatrix();
        for (auto ancestor = getParent(); ancestor; ancestor = ancestor->getParent()) {
            world = ancestor->m_transform.getMatrix() * world;
        }
        return world;
    }

    const Component* Entity::findComponent(const std::type_info& type) const noexcept {
        const auto match = std::ranges::find_if(m_components, [&type](const auto& component) {
            return typeid(*component) == type;
        });
        return match == m_components.end() ? nullptr : match->get();
    }

    void Entity::attachComponent(std::unique_ptr<Component> component) {
        if (m_detaching) throw std::logic_error("Cannot attach a component during entity teardown");
        auto* attachment = component.get();
        m_components.push_back(std::move(component));
        attachment->m_owner = this;
        try {
            attachment->onAttach();
        } catch (...) {
            std::erase_if(m_components, [attachment](const auto& entry) { return entry.get() == attachment; });
            throw;
        }
    }

    void Entity::onUpdate(core::Timestep timestep) {
        const auto componentCount = m_components.size();
        for (std::size_t index = 0; index < componentCount; ++index) m_components[index]->onUpdate(timestep);
    }

    void Entity::onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform) {
        const auto componentCount = m_components.size();
        for (std::size_t index = 0; index < componentCount; ++index) {
            m_components[index]->onRender(renderer, worldTransform);
        }
    }

}
