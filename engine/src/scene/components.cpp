#include "engine/scene/components.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

#include "engine/renderer/renderer2d.hpp"
#include "engine/renderer/texture2d.hpp"

namespace hellix::scene {

    void SpriteRendererComponent::setAnimation(std::vector<SpriteAnimationFrame> frames, bool loop) {
        if (!texture || frames.empty()) throw std::invalid_argument("Animation requires a texture and at least one frame");

        double total_duration = 0;
        for (std::size_t index = 0; index < frames.size(); ++index) {
            const auto& frame = frames[index];
            const auto frame_path = "frames[" + std::to_string(index) + "]";
            if (!frame.region.fits({texture->getWidth(), texture->getHeight()})) {
                throw std::invalid_argument(frame_path + ".region: region exceeds the texture bounds");
            }
            const double end = total_duration + frame.duration;
            if (!std::isfinite(end) || end <= total_duration) {
                throw std::invalid_argument(frame_path + ".duration: expected a positive finite duration within timeline precision");
            }
            total_duration = end;
        }

        m_frames = std::move(frames);
        m_duration = total_duration;
        m_loop = loop;
        restartAnimation();
    }

    void SpriteRendererComponent::clearAnimation() noexcept {
        m_frames.clear();
        m_duration = 0;
        m_elapsed = 0;
        m_loop = true;
    }

    const SpriteAnimationFrame* SpriteRendererComponent::getCurrentAnimationFrame() const noexcept {
        double end = 0;
        for (const auto& frame : m_frames) {
            end += frame.duration;
            if (m_elapsed < end) return &frame;
        }
        return m_frames.empty() ? nullptr : &m_frames.back();
    }

    void SpriteRendererComponent::onUpdate(core::Timestep timestep) {
        const double seconds = timestep.GetSeconds();
        if (m_frames.empty() || !std::isfinite(seconds) || seconds <= 0) return;
        // Reduz avanços longos ao ciclo atual sem depender do número de quadros pulados.
        m_elapsed = m_loop ? std::fmod(m_elapsed + std::fmod(seconds, m_duration), m_duration)
                          : std::min(m_elapsed + seconds, m_duration);
    }

    void SpriteRendererComponent::onRender(renderer::Renderer2D& renderer, const math::Mat4& worldTransform) {
        const auto spriteTransform = math::Mat4::scale(worldTransform, {size.x, size.y, 1.0f});
        if (const auto* frame = getCurrentAnimationFrame()) {
            renderer.drawRegion(spriteTransform, texture, frame->region, tiling, color);
        } else if (region) {
            renderer.drawRegion(spriteTransform, texture, *region, tiling, color);
        } else if (texture) {
            renderer.drawQuad(spriteTransform, texture, tiling, color);
        } else {
            renderer.drawQuad(spriteTransform, color);
        }
    }

}
