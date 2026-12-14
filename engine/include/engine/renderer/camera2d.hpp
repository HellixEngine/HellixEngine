#pragma once

#include <optional>

#include "engine/math/mat4.hpp"
#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    class Camera2D {
    public:
        explicit Camera2D(float verticalSize = 2.0f);

        // Viewport dimensions are framebuffer pixels. A zero dimension keeps the last projection.
        void setViewportSize(math::Vec2u size);
        // Height of the visible area in logical pixels. The width follows the framebuffer aspect ratio.
        void setVerticalSize(float verticalSize);
        void setPosition(math::Vec2 position);

        [[nodiscard]] math::Vec2 getPosition() const noexcept { return m_position; }
        [[nodiscard]] float getVerticalSize() const noexcept { return m_verticalSize; }
        [[nodiscard]] const math::Mat4& getViewProjection() const noexcept { return m_viewProjection; }

        // Window coordinates are relative to the top-left of the client area, with Y down.
        // Use the window's client dimensions here and its framebuffer dimensions in setViewportSize().
        [[nodiscard]] std::optional<math::Vec2> windowToWorld(math::Vec2 position, math::Vec2u windowSize) const noexcept;
        [[nodiscard]] std::optional<math::Vec2> worldToWindow(math::Vec2 position, math::Vec2u windowSize) const noexcept;

    private:
        void updateProjection(float aspectRatio, float verticalSize);
        void updateViewProjection() noexcept;

        math::Vec2 m_position{};
        float m_aspectRatio = 1.0f;
        float m_verticalSize;
        math::Mat4 m_projection;
        math::Mat4 m_viewProjection;
    };

}
