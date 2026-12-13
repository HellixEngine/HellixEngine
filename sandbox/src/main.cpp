#include <engine/client/core.hpp>
#include <exception>
#include <iostream>

#include "./example_layer.hpp"
#include "quad_layer.hpp"


class SandboxApp : public hlx::Application {
public:
    SandboxApp() : Application("Hellix Sandbox - Teste de Render 2D") {
        hlx::FileSystem::unmount("engine://");
        hlx::FileSystem::mount("engine://", "../engine");
        HLX_INFO("Sandbox iniciado com sucesso!");
        pushLayer(new ExampleLayer());
        pushLayer(new QuadLayer());



        //auto iconPath = hlx::FileSystem::resolve("assets://icon/icon.png");
       // getWindow().setIcon(iconPath.string().c_str());
        getWindow().setIcon("assets://icon/icon.png");

    }

    ~SandboxApp() override {
        HLX_INFO("Sandbox finalizado com sucesso!");
    }


};


int main() {
    hlx::Platform::enableUTF8();
    //hlx::Platform::setLocale(hlx::Locale::PtBR);


    try {
        SandboxApp app;
        app.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
