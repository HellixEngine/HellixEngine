#pragma once

#include <array>

#include "engine/client/core.hpp"
#include "engine/client/input.hpp"
#include "engine/client/renderer.hpp"

class QuadLayer final : public hlx::Layer {
public:
    QuadLayer() : Layer("QuadLayer") {}

    void onAttach() override {
        m_icon = hlx::Texture2D::load("assets://icon/icon.png");
        constexpr std::array<uint8_t, 16> checker{
             40, 100, 170, 255,  180, 220, 245, 255,
            180, 220, 245, 255,   40, 100, 170, 255
        };
        m_checker = hlx::Texture2D::create(2, 2, checker);
        m_renderer = std::make_unique<hlx::Renderer2D>();
    }

    void onDetach() override {
        m_renderer.reset();
        m_checker.reset();
        m_icon.reset();
    }

    void onUpdate(hlx::TimeStep timestep) override {
        using namespace hlx::input;
        const auto direction = Input::getInstance().getInputValueF2D(H_LEFT, H_RIGHT, H_UP, H_DOWN);
        if (direction.lengthSquared() > 0.0f) {
            constexpr float speed = -1.0f;
            //@todo: movement camera it is inverted with speed positive, need to fix it
            m_camera.setPosition(m_camera.getPosition() + direction.normalized() * (speed * timestep.GetSeconds()));
        }
    }

    void onRender() override {
        m_camera.setViewportSize(hlx::Application::get().getWindow().getFramebufferSize());
        const float iconWidth = static_cast<float>(m_icon->getWidth()) / m_icon->getHeight();

        m_renderer->beginScene(m_camera);
        m_renderer->drawQuad({0.0f, 0.0f, 0.0f}, {1.64f, 1.12f}, {0.19f, 0.24f, 0.30f, 1.0f});
        m_renderer->drawQuad({-0.40f, 0.0f, 0.0f}, {0.64f * iconWidth, 0.64f}, m_icon);
        m_renderer->drawQuad({0.40f, 0.22f, 0.0f}, {0.43f, 0.43f}, m_checker, 3.0f);
        m_renderer->drawRotatedQuad({0.36f, -0.23f, 0.0f}, {0.36f, 0.23f}, 0.25f,
                                    {0.89f, 0.47f, 0.24f, 1.0f});
        m_renderer->drawQuad({0.47f, -0.22f, 0.0f}, {0.36f * iconWidth, 0.36f}, m_icon);
        m_renderer->endScene();
    }

private:
    hlx::Camera2D m_camera;
    std::unique_ptr<hlx::Renderer2D> m_renderer;
    std::shared_ptr<hlx::Texture2D> m_icon;
    std::shared_ptr<hlx::Texture2D> m_checker;
};
