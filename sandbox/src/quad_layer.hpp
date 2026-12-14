#pragma once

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
    }

    void onDetach() override {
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
            camera.setPosition(camera.getPosition() - panOffset);
        }
        if (input.isMouseLeftPressed()) {
            const auto& window = hlx::Application::get().getWindow();
            camera.setViewportSize(window.getFramebufferSize());
            if (const auto world = camera.windowToWorld(input.getMousePositionF(), {window.getWidth(), window.getHeight()})) {
                HLX_INFO("Mouse world position: ({:.2f}, {:.2f}) logical px", world->x, world->y);
            }
        }
        m_scene->onUpdate(timestep);
    }

    void onRender() override {
        m_scene->getCamera().setViewportSize(hlx::Application::get().getWindow().getFramebufferSize());
        m_scene->onRender(*m_renderer);
    }

private:
    std::unique_ptr<hlx::Renderer2D> m_renderer;
    std::unique_ptr<hlx::Scene> m_scene;
};
