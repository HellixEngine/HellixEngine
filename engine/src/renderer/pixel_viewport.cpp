#include "engine/renderer/pixel_viewport.hpp"

#include <algorithm>
#include <cstdint>

namespace hellix::renderer {

    PixelViewport::PixelViewport(math::Vec2u internalSize, math::Vec2u framebufferSize) noexcept
        : m_internalSize(internalSize), m_framebufferSize(framebufferSize) {
        if (!internalSize.x || !internalSize.y || !framebufferSize.x || !framebufferSize.y) return;

        const auto integerScale = std::min(framebufferSize.x / internalSize.x, framebufferSize.y / internalSize.y);
        if (integerScale != 0) {
            m_size = internalSize * integerScale;
        } else {
            const auto heightAtFullWidth = static_cast<uint64_t>(framebufferSize.x) * internalSize.y;
            const auto widthAtFullHeight = static_cast<uint64_t>(framebufferSize.y) * internalSize.x;
            if (heightAtFullWidth <= widthAtFullHeight) {
                m_size = {framebufferSize.x, std::max(1u, static_cast<unsigned>(heightAtFullWidth / internalSize.x))};
            } else {
                m_size = {std::max(1u, static_cast<unsigned>(widthAtFullHeight / internalSize.y)), framebufferSize.y};
            }
        }
        m_origin = (framebufferSize - m_size) / 2u;
    }

    std::optional<math::Vec2> PixelViewport::windowToInternal(math::Vec2 position,
                                                             math::Vec2u windowSize) const noexcept {
        if (!windowSize.x || !windowSize.y || !m_size.x || !m_size.y) return std::nullopt;

        const double x = static_cast<double>(position.x) * m_framebufferSize.x / windowSize.x - m_origin.x;
        const double y = static_cast<double>(position.y) * m_framebufferSize.y / windowSize.y - m_origin.y;
        if (!(x >= 0 && x < m_size.x && y >= 0 && y < m_size.y)) return std::nullopt;

        return math::Vec2{static_cast<float>(x * m_internalSize.x / m_size.x),
                          static_cast<float>(y * m_internalSize.y / m_size.y)};
    }

}
