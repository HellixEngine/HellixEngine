#include "engine/core/application.hpp"

#include <iostream>
#include <GLFW/glfw3.h>

#include "engine/core/file_system.hpp"
#include "engine/core/input_manager.hpp"
#include "engine/core/log.hpp"
#include "engine/core/timestep.hpp"
#include "engine/events/mouse_event.hpp"
#include "engine/renderer/render_command.hpp"

namespace hellix::core {

    Application* Application::s_instance = nullptr;

    const char* const banner = R"(
 █║   █║ █████╗ █║     █║     █████╗ █║   █║
 █║   █║ █║╚══╝ █║     █║       █║   ╚█╗ █╔╝
 ██████║ █████╗ █║     █║       █║    ╚███╔╝
 █║╚═╝█║ █║╚══╝ █║     █║       █║    █╔╝╚█╗
 █║   █║ █████╗ █████╗ █████╗ █████╗ █║   █║  █╗
 ╚╝   ╚╝ ╚════╝ ╚════╝ ╚════╝ ╚════╝ ╚╝   ╚╝  ╚╝

                 E N G I N E
)";

    Application::Application(const std::string& name) {

        Log::init();
        m_window = std::make_unique<Window>(WindowProps(name, 1280, 720));
        m_window->setEventCallback([this](events::Event& event) { onEvent(event); });
        FileSystem::init();
        HELLIX_INFO("HellixEngine initialized successfully!");
        s_instance = this;

        std::cout << banner << '\n';
    }


    void Application::onEvent(events::Event& e) {
        events::EventDispatcher dispatcher(e);

        // Trata o fechamento nativo antes de encaminhar eventos às camadas.
        dispatcher.dispatch<events::WindowCloseEvent>([this](events::WindowCloseEvent& event) {
            return onWindowClose(event);
        });

        // Se tiver um evento MouseScrolledEvent registrado:
        dispatcher.dispatch<events::MouseScrolledEvent>([](events::MouseScrolledEvent& event) {
            input::InputManager::getInstance().setMouseWheel(static_cast<int>(event.getYOffset()));
            return false; // Permite que o evento continue para as camadas
        });

        for (auto it = m_layerStack.rbegin(); it != m_layerStack.rend(); ++it) {
            if (e.handled) break;
            (*it)->onEvent(e);
        }


    }

    bool Application::onWindowClose(events::WindowCloseEvent& e) {
        m_running = false;
        return true;
    }

    Application::~Application() {
        m_layerStack.clear();
        m_window.reset();
        FileSystem::shutdown();
        s_instance = nullptr;
    }

    void Application::close() {
        m_running = false;
    }

    void Application::run() {
        double lastFrameTime = glfwGetTime();
        while (m_running) {
            m_window->pollEvents();
            if (!m_running || m_window->shouldClose()) {
                m_running = false;
                break;
            }

            const double time = glfwGetTime();
            const Timestep timestep = static_cast<float>(time - lastFrameTime);
            lastFrameTime = time;
            input::InputManager::getInstance().update(m_window->getNativeWindow());

            for (Layer* layer : m_layerStack) {
                layer->onUpdate(timestep);
            }
            onUpdate(timestep);
            if (!m_running) break;

            renderer::RenderCommand::clear(0.12f, 0.12f, 0.14f);
            for (Layer* layer : m_layerStack) {
                layer->onRender();
            }
            onRender();
            m_window->swapBuffers();
        }
    }

    void Application::pushLayer(Layer* layer) {
        m_layerStack.pushLayer(layer);
    }

    void Application::pushOverlay(Layer* overlay) {
        m_layerStack.pushOverlay(overlay);
    }

}
