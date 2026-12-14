#pragma once

#include <string_view>

namespace hellix::scene {

    class Scene;

    class SceneSaver {
    public:
        // Writes a version 1 scene through the VFS. Throws on unsupported data or a write failure.
        static void save(const Scene& scene, std::string_view virtualPath);
    };

}
