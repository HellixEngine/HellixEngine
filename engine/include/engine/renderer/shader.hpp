#pragma once

#include <memory>
#include <string_view>

namespace hellix::math { struct Mat4; }

namespace hellix::renderer {

    class Shader {
    public:
        virtual ~Shader() = default;

        virtual void bind() const = 0;
        // Bind the shader before uploading uniforms. Inactive uniforms are ignored.
        virtual void setInt(std::string_view name, int value) const = 0;
        virtual void setMat4(std::string_view name, const math::Mat4& value) const = 0;

        // Creates a program from source and throws with the compiler/linker log on failure.
        [[nodiscard]] static std::unique_ptr<Shader> create(
            std::string_view vertexSource, std::string_view fragmentSource);
    };

}
