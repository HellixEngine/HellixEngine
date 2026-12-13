#pragma once

#include <array>

#include "engine/client/core.hpp"
#include "engine/client/input.hpp"
#include "engine/client/renderer.hpp"
#include "engine/client/scene.hpp"

class QuadLayer final : public hlx::Layer {
public:
    QuadLayer() : Layer("QuadLayer") {}

    void onAttach() override {
        const auto icon = hlx::Texture2D::load("assets://icon/icon.png");
        constexpr std::array<uint8_t, 16> checker{
             40, 100, 170, 255,  180, 220, 245, 255,
            180, 220, 245, 255,   40, 100, 170, 255
        };
        const auto checkerTexture = hlx::Texture2D::create(2, 2, checker);
        m_renderer = std::make_unique<hlx::Renderer2D>();
        m_scene = std::make_unique<hlx::Scene>();

        const auto demo = m_scene->createEntity("Quad demo");
        const auto panel = m_scene->createEntity("Panel", demo);
        panel->getTransform().scale = {1.64f, 1.12f};
        panel->addComponent<hlx::SpriteRendererComponent>().color = {0.19f, 0.24f, 0.30f, 1.0f};

        const float iconWidth = static_cast<float>(icon->getWidth()) / icon->getHeight();
        const auto largeIcon = m_scene->createEntity("Large icon", demo);
        largeIcon->getTransform() = {{-0.40f, 0.0f}, 0.0f, {0.64f * iconWidth, 0.64f}};
        largeIcon->addComponent<hlx::SpriteRendererComponent>().texture = icon;

        const auto tiles = m_scene->createEntity("Tiles", demo);
        tiles->getTransform() = {{0.40f, 0.22f}, 0.0f, {0.43f, 0.43f}};
        auto& tiledSprite = tiles->addComponent<hlx::SpriteRendererComponent>();
        tiledSprite.texture = checkerTexture;
        tiledSprite.tiling = 3.0f;

        const auto emblem = m_scene->createEntity("Emblem pivot", demo);
        emblem->getTransform() = {{0.36f, -0.23f}, 0.25f};
        const auto badge = m_scene->createEntity("Badge", emblem);
        badge->getTransform().scale = {0.36f, 0.23f};
        badge->addComponent<hlx::SpriteRendererComponent>().color = {0.89f, 0.47f, 0.24f, 1.0f};

        const auto smallIcon = m_scene->createEntity("Small icon", emblem);
        smallIcon->getTransform() = {{0.11f, 0.0f}, 0.0f, {0.36f * iconWidth, 0.36f}};
        smallIcon->addComponent<hlx::SpriteRendererComponent>().texture = icon;
    }

    void onDetach() override {
        m_scene.reset();
        m_renderer.reset();
    }

    void onUpdate(hlx::TimeStep timestep) override {
        using namespace hlx::input;
        const auto panDirection = Input::getInstance().getInputValueF2D(H_LEFT, H_RIGHT, H_UP, H_DOWN);
        auto& camera = m_scene->getCamera();
        if (panDirection.lengthSquared() > 0.0f) {
            constexpr float panSpeed = 1.0f;
            const auto panOffset = panDirection.normalized() * (panSpeed * timestep.GetSeconds());
            // The arrows pan the scene on screen, so the camera moves against the pan offset.
            camera.setPosition(camera.getPosition() - panOffset);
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
