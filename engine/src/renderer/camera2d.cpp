#include "engine/renderer/camera2d.hpp"

#include <cmath>
#include <stdexcept>

namespace hellix::renderer {

    Camera2D::Camera2D(float verticalSize) : m_verticalSize(verticalSize) {
        updateProjection(m_aspectRatio, verticalSize);
    }

    void Camera2D::setViewportSize(math::Vec2u size) {
        if (size.x == 0 || size.y == 0) return;
        const auto aspectRatio = static_cast<float>(size.x) / static_cast<float>(size.y);
        if (aspectRatio != m_aspectRatio) updateProjection(aspectRatio, m_verticalSize);
    }

    void Camera2D::setVerticalSize(float verticalSize) {
        if (verticalSize != m_verticalSize) updateProjection(m_aspectRatio, verticalSize);
    }

    void Camera2D::setPosition(math::Vec2 position) {
        if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
            throw std::invalid_argument("Camera position must be finite");
        }
        if (m_position == position) return;

        m_position = position;
        updateViewProjection();
    }

    void Camera2D::updateProjection(float aspectRatio, float verticalSize) {
        const float halfHeight = verticalSize * 0.5f;
        const float halfWidth = halfHeight * aspectRatio;
        if (!(halfHeight > 0.0f) || !(halfWidth > 0.0f) || !std::isfinite(halfWidth)) {
            throw std::invalid_argument("Camera viewport must have a positive, finite world size");
        }

        const auto projection = math::Mat4::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight);
        if (!(projection[0] > 0.0f) || !(projection[5] > 0.0f)
            || !std::isfinite(projection[0]) || !std::isfinite(projection[5])) {
            throw std::invalid_argument("Camera world size is outside the projection range");
        }

        m_projection = projection;
        m_aspectRatio = aspectRatio;
        m_verticalSize = verticalSize;
        updateViewProjection();
    }

    void Camera2D::updateViewProjection() noexcept {
        // The view translates the world by the inverse of the camera position.
        m_viewProjection = math::Mat4::translate(m_projection, {-m_position.x, -m_position.y, 0.0f});
    }

}
