#include <engine/client/core.hpp>
#include <exception>
#include <filesystem>
#include <iostream>

#include "./example_layer.hpp"
#include "quad_layer.hpp"


class SandboxApp : public hlx::Application {
public:
    explicit SandboxApp(const std::filesystem::path& executablePath) : Application("Hellix Sandbox - Teste de Render 2D") {
        hlx::FileSystem::unmount("engine://");
        hlx::FileSystem::mount("engine://", "../engine");
        if (executablePath.has_parent_path()) {
            const auto assets = std::filesystem::absolute(executablePath).parent_path() / "assets";
            if (std::filesystem::is_directory(assets)) hlx::FileSystem::mount("assets://", assets);
        }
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


int main(int argc, char* argv[]) {
    hlx::Platform::enableUTF8();
    //hlx::Platform::setLocale(hlx::Locale::PtBR);


    try {
        SandboxApp app(argc > 0 ? argv[0] : "");
        app.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
