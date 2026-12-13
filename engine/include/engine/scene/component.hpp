#pragma once

#include "engine/core/timestep.hpp"

namespace hellix::math { struct Mat4; }
namespace hellix::renderer { class Renderer2D; }

namespace hellix::scene {

    class Entity;

    class Component {
    public:
        Component() = default;
        virtual ~Component() = default;
        Component(const Component&) = delete;
        Component& operator=(const Component&) = delete;

        [[nodiscard]] Entity& getOwner() const;

        virtual void onAttach() {}
        virtual void onDetach() noexcept {}
        virtual void onUpdate(core::Timestep) {}
        virtual void onRender(renderer::Renderer2D&, const math::Mat4&) {}

    private:
        friend class Entity;
        Entity* m_owner = nullptr;
    };

}
