#pragma once

#include <optional>

#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    class PixelViewport {
    public:
        PixelViewport(math::Vec2u internalSize, math::Vec2u framebufferSize) noexcept;

        // Origin and size are physical framebuffer pixels, with the origin measured from the top-left.
        [[nodiscard]] math::Vec2u getOrigin() const noexcept { return m_origin; }
        [[nodiscard]] math::Vec2u getSize() const noexcept { return m_size; }

        // Maps client coordinates to the internal image, with the same top-left origin.
        [[nodiscard]] std::optional<math::Vec2> windowToInternal(math::Vec2 position,
                                                                 math::Vec2u windowSize) const noexcept;

    private:
        math::Vec2u m_internalSize;
        math::Vec2u m_framebufferSize;
        math::Vec2u m_origin{};
        math::Vec2u m_size{};
    };

}
