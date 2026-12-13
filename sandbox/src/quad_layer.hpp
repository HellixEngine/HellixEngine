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
        auto texture = hlx::Texture2D::load("assets://icon/icon.png");
        constexpr float halfHeight = 0.5f;
        const float halfWidth = halfHeight * static_cast<float>(texture->getWidth()) / texture->getHeight();
        const float vertices[] = {
             halfWidth,  halfHeight, 0.0f, 1.0f, 1.0f,
             halfWidth, -halfHeight, 0.0f, 1.0f, 0.0f,
            -halfWidth, -halfHeight, 0.0f, 0.0f, 0.0f,
            -halfWidth,  halfHeight, 0.0f, 0.0f, 1.0f
        };
        constexpr uint32_t indices[] = {0, 1, 3, 1, 2, 3};
        constexpr auto vertexSource = R"(
            #version 330 core
            layout(location = 0) in vec3 aPosition;
            layout(location = 1) in vec2 aTexCoord;
            uniform mat4 u_ViewProjection;
            out vec2 v_TexCoord;

            void main() {
                v_TexCoord = aTexCoord;
                gl_Position = u_ViewProjection * vec4(aPosition, 1.0);
            }
        )";
        constexpr auto fragmentSource = R"(
            #version 330 core
            in vec2 v_TexCoord;
            uniform sampler2D u_Texture;
            out vec4 fragColor;

            void main() {
                fragColor = texture(u_Texture, v_TexCoord);
            }
        )";

        auto shader = hlx::Shader::create(vertexSource, fragmentSource);
        shader->bind();
        shader->setInt("u_Texture", 0);
        auto vertexBuffer = hlx::VertexBuffer::create(vertices, sizeof(vertices));
        vertexBuffer->setLayout({
            {hlx::ShaderDataType::Float3, "aPosition"},
            {hlx::ShaderDataType::Float2, "aTexCoord"}
        });

        auto vertexArray = hlx::VertexArray::create();
        vertexArray->addVertexBuffer(vertexBuffer);
        vertexArray->setIndexBuffer(hlx::IndexBuffer::create(indices, std::size(indices)));

        m_shader = std::move(shader);
        m_texture = std::move(texture);
        m_vertexArray = std::move(vertexArray);
    }

    void onDetach() override {
        m_vertexArray.reset();
        m_shader.reset();
        m_texture.reset();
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
        m_texture->bind(0);
        hlx::RenderCommand::setAlphaBlending(true);
        hlx::RenderCommand::drawIndexed(*m_vertexArray);
        hlx::RenderCommand::setAlphaBlending(false);
    }

private:
    hlx::Camera2D m_camera;
    std::unique_ptr<hlx::Shader> m_shader;
    std::shared_ptr<hlx::Texture2D> m_texture;
    std::unique_ptr<hlx::VertexArray> m_vertexArray;
};
