#pragma once

#include <iterator>
#include <utility>

#include "engine/client/core.hpp"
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

            void main() {
                gl_Position = vec4(aPosition, 1.0);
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

    void onRender() override {
        m_shader->bind();
        hlx::RenderCommand::drawIndexed(*m_vertexArray);
    }

private:
    std::unique_ptr<hlx::Shader> m_shader;
    std::unique_ptr<hlx::VertexArray> m_vertexArray;
};
