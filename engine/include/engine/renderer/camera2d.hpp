#pragma once

#include "engine/math/mat4.hpp"
#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    class Camera2D {
    public:
        explicit Camera2D(float verticalSize = 2.0f);

        // Viewport dimensions are framebuffer pixels. A zero dimension keeps the last projection.
        void setViewportSize(math::Vec2u size);
        // Height of the visible area in world units. The width follows the viewport aspect ratio.
        void setVerticalSize(float verticalSize);
        void setPosition(math::Vec2 position);

        [[nodiscard]] math::Vec2 getPosition() const noexcept { return m_position; }
        [[nodiscard]] const math::Mat4& getViewProjection() const noexcept { return m_viewProjection; }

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
