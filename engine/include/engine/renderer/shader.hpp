#pragma once

#include <memory>
#include <string_view>

namespace hellix::renderer {

    class Shader {
    public:
        virtual ~Shader() = default;

        virtual void bind() const = 0;

        // Creates a program from source and throws with the compiler/linker log on failure.
        [[nodiscard]] static std::unique_ptr<Shader> create(
            std::string_view vertexSource, std::string_view fragmentSource);
    };

}
