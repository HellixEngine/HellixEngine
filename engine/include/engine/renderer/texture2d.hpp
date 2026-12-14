#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <string_view>

namespace hellix::renderer {

    class Texture2D {
    public:
        virtual ~Texture2D() = default;

        [[nodiscard]] virtual uint32_t getWidth() const noexcept = 0;
        [[nodiscard]] virtual uint32_t getHeight() const noexcept = 0;
        virtual void bind(uint32_t slot = 0) const = 0;
        [[nodiscard]] std::string_view getAssetPath() const noexcept { return m_assetPath; }

        // Uploads tightly packed RGBA8 pixels. The first row is at texture coordinate v = 0.
        [[nodiscard]] static std::shared_ptr<Texture2D> create(
            uint32_t width, uint32_t height, std::span<const uint8_t> rgbaPixels);
        // Loads through the VFS and flips file rows to match the UV origin.
        [[nodiscard]] static std::shared_ptr<Texture2D> load(std::string_view virtualPath);

    private:
        std::string m_assetPath;
    };

}
