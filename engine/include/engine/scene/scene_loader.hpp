#pragma once

#include <memory>
#include <string_view>

#include "engine/scene/scene.hpp"

namespace hellix::scene {

    class SceneLoader {
    public:
        // Reads a versioned JSON scene through the VFS. Textured scenes require an active graphics context.
        // Throws with the file path and the invalid field when loading fails.
        [[nodiscard]] static std::unique_ptr<Scene> load(std::string_view virtualPath);
    };

}
