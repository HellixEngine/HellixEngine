#pragma once

#include <functional>
#include <memory>

#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    // A fixed-resolution color target. Keep the graphics context active during its lifetime.
    class PixelSurface {
    public:
        virtual ~PixelSurface() = default;

        [[nodiscard]] static std::unique_ptr<PixelSurface> create(math::Vec2u resolution);
        [[nodiscard]] virtual math::Vec2u getResolution() const noexcept = 0;

        // Draws at the internal resolution and presents to the current single-sample color framebuffer.
        // A zero destination skips the draw. Clear the internal target in the callback before drawing a scene.
        virtual void renderAndPresent(math::Vec2u framebufferSize, const std::function<void()>& draw) const = 0;
    };

}
