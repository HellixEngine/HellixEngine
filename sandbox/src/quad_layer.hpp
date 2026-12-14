#pragma once

#include <optional>

#include "engine/client/core.hpp"
#include "engine/client/input.hpp"
#include "engine/client/renderer.hpp"
#include "engine/client/scene.hpp"

class QuadLayer final : public hlx::Layer {
public:
    QuadLayer() : Layer("QuadLayer") {}

    void onAttach() override {
        m_scene = hlx::SceneLoader::load("assets://scenes/default_scene.json");
        m_renderer = std::make_unique<hlx::Renderer2D>();
        if (const auto resolution = m_scene->getInternalResolution()) {
            m_pixelSurface = hlx::PixelSurface::create(*resolution);
        }
    }

    void onDetach() override {
        m_pixelSurface.reset();
        m_scene.reset();
        m_renderer.reset();
    }

    void onUpdate(hlx::TimeStep timestep) override {
        using namespace hlx::input;
        auto& input = Input::getInstance();
        const auto panDirection = input.getInputValueF2D(H_LEFT, H_RIGHT, H_UP, H_DOWN);
        auto& camera = m_scene->getCamera();
        if (panDirection.lengthSquared() > 0.0f) {
            constexpr float panSpeed = 200.0f; // Logical pixels per second.
            const auto panOffset = panDirection.normalized() * (panSpeed * timestep.GetSeconds());
            // The arrows pan the scene on screen, so the camera moves against the pan offset.
            camera.setPosition(camera.getPosition() + panOffset);
        }
        if (input.isMouseLeftPressed()) {
            const auto& window = hlx::Application::get().getWindow();
            const auto framebufferSize = window.getFramebufferSize();
            const hellix::math::Vec2u windowSize{window.getWidth(), window.getHeight()};
            const auto surfaceSize = m_pixelSurface ? m_pixelSurface->getResolution() : framebufferSize;
            const auto cursor = input.getMousePositionF();
            camera.setViewportSize(surfaceSize);
            const auto mouse = m_pixelSurface
                ? hlx::PixelViewport(surfaceSize, framebufferSize).windowToInternal(cursor, windowSize)
                : std::optional{cursor};
            const auto cameraInputSize = m_pixelSurface ? surfaceSize : windowSize;
            if (const auto world = mouse ? camera.windowToWorld(*mouse, cameraInputSize) : std::nullopt) {
                HLX_INFO("Mouse world position: ({:.2f}, {:.2f}) logical px", world->x, world->y);
            }
        }
        m_scene->onUpdate(timestep);
    }

    void onRender() override {
        const auto framebufferSize = hlx::Application::get().getWindow().getFramebufferSize();
        auto& camera = m_scene->getCamera();
        if (m_pixelSurface) {
            camera.setViewportSize(m_pixelSurface->getResolution());
            m_pixelSurface->renderAndPresent(framebufferSize, [this] {
                hlx::RenderCommand::clear(0.12f, 0.12f, 0.14f);
                m_scene->onRender(*m_renderer);
            });
        } else {
            camera.setViewportSize(framebufferSize);
            m_scene->onRender(*m_renderer);
        }
    }

private:
    std::unique_ptr<hlx::Renderer2D> m_renderer;
    std::unique_ptr<hlx::Scene> m_scene;
    std::unique_ptr<hlx::PixelSurface> m_pixelSurface;
};
