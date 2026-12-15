#include "engine/renderer/camera2d.hpp"

#include <cmath>
#include <stdexcept>

namespace hellix::renderer {

    Camera2D::Camera2D(float verticalSize) : m_verticalSize(verticalSize) {
        updateProjection(m_aspectRatio, verticalSize);
        updateViewProjection();
    }

    void Camera2D::setViewportSize(math::Vec2u size) {
        if (size.x == 0 || size.y == 0 || size == m_viewportSize) return;
        const auto aspectRatio = static_cast<float>(size.x) / static_cast<float>(size.y);
        if (aspectRatio != m_aspectRatio) updateProjection(aspectRatio, m_verticalSize);
        m_viewportSize = size;
        updateViewProjection();
    }

    void Camera2D::setVerticalSize(float verticalSize) {
        if (verticalSize == m_verticalSize) return;
        updateProjection(m_aspectRatio, verticalSize);
        updateViewProjection();
    }

    void Camera2D::setPixelPerfect(bool enabled) noexcept {
        if (m_pixelPerfect == enabled) return;
        m_pixelPerfect = enabled;
        updateViewProjection();
    }

    std::optional<math::Vec2> Camera2D::getPixelGridScale() const noexcept {
        if (!m_pixelPerfect || !m_viewportSize.x || !m_viewportSize.y) return std::nullopt;

        const math::Vec2 scale{m_projection(0, 0) * (0.5f * m_viewportSize.x),
                               m_projection(1, 1) * (0.5f * m_viewportSize.y)};
        if (!std::isfinite(scale.x) || !std::isfinite(scale.y) || scale.x <= 0.0f || scale.y <= 0.0f) {
            return std::nullopt;
        }
        return scale;
    }

    void Camera2D::setPosition(math::Vec2 position) {
        if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
            throw std::invalid_argument("Camera position must be finite");
        }
        if (m_position == position) return;

        m_position = position;
        updateViewProjection();
    }

    std::optional<math::Vec2> Camera2D::windowToWorld(math::Vec2 position, math::Vec2u windowSize) const noexcept {
        if (windowSize.x == 0 || windowSize.y == 0) return std::nullopt;

        const float clipX = 2.0f * (position.x / static_cast<float>(windowSize.x)) - 1.0f;
        const float clipY = 1.0f - 2.0f * (position.y / static_cast<float>(windowSize.y));
        return math::Vec2{m_renderPosition.x + clipX / m_projection(0, 0),
                          m_renderPosition.y + clipY / m_projection(1, 1)};
    }

    std::optional<math::Vec2> Camera2D::worldToWindow(math::Vec2 position, math::Vec2u windowSize) const noexcept {
        if (windowSize.x == 0 || windowSize.y == 0) return std::nullopt;

        const auto offset = position - m_renderPosition;
        return math::Vec2{(1.0f + offset.x * m_projection(0, 0)) * (0.5f * windowSize.x),
                          (1.0f - offset.y * m_projection(1, 1)) * (0.5f * windowSize.y)};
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
    }

    void Camera2D::updateViewProjection() noexcept {
        m_renderPosition = m_position;
        if (const auto scale = getPixelGridScale()) {
            // Alinha a borda da vista, pois dimensões ímpares colocam o centro em meio pixel.
            const auto alignCenter = [](float center, float pixels_per_unit, unsigned extent) {
                const double half_extent = extent * 0.5;
                const double edge = static_cast<double>(center) * pixels_per_unit - half_extent;
                return static_cast<float>((std::floor(edge + 0.5) + half_extent) / pixels_per_unit);
            };
            m_renderPosition = {alignCenter(m_position.x, scale->x, m_viewportSize.x),
                                alignCenter(m_position.y, scale->y, m_viewportSize.y)};
        }
        m_viewProjection = math::Mat4::translate(m_projection, {-m_renderPosition.x, -m_renderPosition.y, 0.0f});
    }

}
