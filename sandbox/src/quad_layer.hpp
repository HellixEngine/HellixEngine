#pragma once

#include <iterator>
#include <utility>

#include "engine/client/core.hpp"
#include "engine/client/input.hpp"
#include "engine/client/renderer.hpp"

class QuadLayer final : public hlx::Layer {
public:
    QuadLayer() : Layer("QuadLayer") {}

    void onAttach() override {
        constexpr float vertices[] = {
             0.5f,  0.5f, 0.0f,
             0.5f, -0.5f, 0.0f,
            -0.5f, -0.5f, 0.0f,
            -0.5f,  0.5f, 0.0f
        };
        constexpr uint32_t indices[] = {0, 1, 3, 1, 2, 3};
        constexpr auto vertexSource = R"(
            #version 330 core
            layout(location = 0) in vec3 aPosition;
            uniform mat4 u_ViewProjection;

            void main() {
                gl_Position = u_ViewProjection * vec4(aPosition, 1.0);
            }
        )";
        constexpr auto fragmentSource = R"(
            #version 330 core
            out vec4 fragColor;

            void main() {
                fragColor = vec4(0.2, 0.65, 0.85, 1.0);
            }
        )";

        auto shader = hlx::Shader::create(vertexSource, fragmentSource);
        auto vertexBuffer = hlx::VertexBuffer::create(vertices, sizeof(vertices));
        vertexBuffer->setLayout({{hlx::ShaderDataType::Float3, "aPosition"}});

        auto vertexArray = hlx::VertexArray::create();
        vertexArray->addVertexBuffer(vertexBuffer);
        vertexArray->setIndexBuffer(hlx::IndexBuffer::create(indices, std::size(indices)));

        m_shader = std::move(shader);
        m_vertexArray = std::move(vertexArray);
    }

    void onDetach() override {
        m_vertexArray.reset();
        m_shader.reset();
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
        m_shader->bind();
        m_shader->setMat4("u_ViewProjection", m_camera.getViewProjection());
        hlx::RenderCommand::drawIndexed(*m_vertexArray);
    }

private:
    hlx::Camera2D m_camera;
    std::unique_ptr<hlx::Shader> m_shader;
    std::unique_ptr<hlx::VertexArray> m_vertexArray;
};
