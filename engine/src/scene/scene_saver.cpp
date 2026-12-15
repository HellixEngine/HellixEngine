#include "engine/scene/scene_saver.hpp"

#include <cmath>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

#include "engine/core/file_system.hpp"
#include "engine/renderer/texture2d.hpp"
#include "engine/scene/components.hpp"
#include "engine/scene/scene.hpp"

namespace hellix::scene {
    namespace {
        using Json = nlohmann::json;

        Json writeNumbers(std::initializer_list<float> values, const std::string& path) {
            auto result = Json::array();
            for (const float value : values) {
                if (!std::isfinite(value)) throw std::runtime_error(path + ": expected finite numbers");
                result.push_back(value);
            }
            return result;
        }

        Json writeSprite(const SpriteRendererComponent& sprite, const std::string& path) {
            if (sprite.size.x <= 0.0f || sprite.size.y <= 0.0f) {
                throw std::runtime_error(path + ".size: expected positive dimensions");
            }
            if (!std::isfinite(sprite.tiling) || sprite.tiling <= 0.0f) {
                throw std::runtime_error(path + ".tiling: expected a positive finite number");
            }

            Json result{
                {"size", writeNumbers({sprite.size.x, sprite.size.y}, path + ".size")},
                {"color", writeNumbers({sprite.color.x, sprite.color.y, sprite.color.z, sprite.color.w}, path + ".color")},
                {"tiling", sprite.tiling}
            };
            if (sprite.region) {
                const auto& region = *sprite.region;
                if (!sprite.texture || !region.fits({sprite.texture->getWidth(), sprite.texture->getHeight()})) {
                    throw std::runtime_error(path + ".region: a region must fit inside the sprite texture");
                }
                result["region"] = {region.origin.x, region.origin.y, region.size.x, region.size.y};
            }
            if (sprite.texture) {
                const auto texturePath = sprite.texture->getAssetPath();
                if (texturePath.empty()) {
                    throw std::runtime_error(path + ".texture: scene format version 1 requires a texture loaded from an asset");
                }
                result["texture"] = texturePath;
            }
            const auto frames = sprite.getAnimationFrames();
            if (!frames.empty()) {
                if (!sprite.texture) throw std::runtime_error(path + ".animation: an animation requires a texture");
                const math::Vec2u dimensions{sprite.texture->getWidth(), sprite.texture->getHeight()};
                auto entries = Json::array();
                for (std::size_t index = 0; index < frames.size(); ++index) {
                    const auto& [region, duration] = frames[index];
                    if (!region.fits(dimensions)) {
                        throw std::runtime_error(path + ".animation.frames[" + std::to_string(index)
                                                 + "].region: region exceeds the texture bounds");
                    }
                    entries.push_back({{"region", {region.origin.x, region.origin.y, region.size.x, region.size.y}},
                                       {"duration", duration}});
                }
                result["animation"] = {{"frames", std::move(entries)}, {"loop", sprite.isAnimationLooping()}};
            }
            return result;
        }

        Json writeEntities(const std::vector<std::shared_ptr<Entity>>& entities, const std::string& path) {
            auto result = Json::array();
            for (std::size_t index = 0; index < entities.size(); ++index) {
                const auto& entity = std::as_const(*entities[index]);
                const auto entityPath = path + "[" + std::to_string(index) + "]";
                const auto* sprite = entity.getComponent<SpriteRendererComponent>();
                if (entity.getComponentCount() != (sprite ? 1u : 0u)) {
                    throw std::runtime_error(entityPath + ": scene format version 1 contains only sprite components");
                }

                const auto& transform = entity.getTransform();
                if (!std::isfinite(transform.rotation)) {
                    throw std::runtime_error(entityPath + ".transform.rotationRadians: expected a finite number");
                }
                Json value{
                    {"name", entity.getName()},
                    {"active", entity.isActive()},
                    {"transform", {
                        {"position", writeNumbers({transform.position.x, transform.position.y}, entityPath + ".transform.position")},
                        {"rotationRadians", transform.rotation},
                        {"scale", writeNumbers({transform.scale.x, transform.scale.y}, entityPath + ".transform.scale")}
                    }}
                };
                if (sprite) value["sprite"] = writeSprite(*sprite, entityPath + ".sprite");
                if (!entity.getChildren().empty()) {
                    value["children"] = writeEntities(entity.getChildren(), entityPath + ".children");
                }
                result.push_back(std::move(value));
            }
            return result;
        }
    }

    void SceneSaver::save(const Scene& scene, std::string_view virtualPath) {
        try {
            const auto& camera = scene.getCamera();
            const auto position = camera.getPosition();
            Json document{
                {"version", 1},
                {"camera", {
                    {"position", writeNumbers({position.x, position.y}, "$.camera.position")},
                    {"verticalSize", camera.getVerticalSize()}
                }},
                {"entities", writeEntities(scene.getRoots(), "$.entities")}
            };
            if (const auto resolution = scene.getInternalResolution()) {
                document["internalResolution"] = {resolution->x, resolution->y};
            }
            if (camera.isPixelPerfect()) document["camera"]["pixelPerfect"] = true;
            if (!core::FileSystem::writeTextAtomic(virtualPath, document.dump(2) + '\n')) {
                throw std::runtime_error("could not write scene file");
            }
        } catch (const Json::exception& error) {
            throw std::runtime_error(std::string(virtualPath) + ": " + error.what());
        } catch (const std::runtime_error& error) {
            throw std::runtime_error(std::string(virtualPath) + ": " + error.what());
        }
    }

}
