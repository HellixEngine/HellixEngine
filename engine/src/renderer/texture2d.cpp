#include "engine/renderer/texture2d.hpp"

#include <stdexcept>
#include <string>

#include "engine/core/image.hpp"

namespace hellix::renderer {

    std::shared_ptr<Texture2D> Texture2D::load(std::string_view virtualPath) {
        const auto image = core::ImageLoader::load(virtualPath, true, 4);
        if (!image.isValid()) {
            throw std::runtime_error("Could not load texture: " + std::string(virtualPath));
        }

        auto texture = create(static_cast<uint32_t>(image.width), static_cast<uint32_t>(image.height),
                              {image.pixels, static_cast<std::size_t>(image.getSizeInBytes())});
        texture->m_assetPath = virtualPath;
        return texture;
    }

}
