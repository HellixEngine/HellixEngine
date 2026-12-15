#include "engine/scene/scene_loader.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <exception>
#include <initializer_list>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

#include "engine/core/file_system.hpp"
#include "engine/renderer/texture2d.hpp"
#include "engine/scene/components.hpp"

namespace hellix::scene {
    namespace {
        using Json = nlohmann::json;

        struct TextureRequest {
            SpriteRendererComponent* sprite;
            std::string assetPath;
            std::string spritePath;
            std::vector<SpriteAnimationFrame> frames;
            bool loop = true;
        };

        [[noreturn]] void invalid(const std::string& path, std::string_view message) {
            throw std::runtime_error(path + ": " + std::string(message));
        }

        void checkObject(const Json& value, const std::string& path,
                         std::initializer_list<std::string_view> fields) {
            if (!value.is_object()) invalid(path, "expected an object");
            for (auto it = value.begin(); it != value.end(); ++it) {
                if (std::ranges::find(fields, it.key()) == fields.end()) {
                    invalid(path + "." + it.key(), "unknown field");
                }
            }
        }

        float readFloat(const Json& value, const std::string& path) {
            if (!value.is_number()) invalid(path, "expected a number");
            const auto number = value.get<double>();
            if (!std::isfinite(number) || std::abs(number) > std::numeric_limits<float>::max()) {
                invalid(path, "number is outside the float range");
            }
            return static_cast<float>(number);
        }

        template<std::size_t Count>
        std::array<float, Count> readVector(const Json& value, const std::string& path) {
            if (!value.is_array() || value.size() != Count) {
                invalid(path, "expected an array of " + std::to_string(Count) + " numbers");
            }
            std::array<float, Count> result{};
            for (std::size_t index = 0; index < Count; ++index) {
                result[index] = readFloat(value[index], path + "[" + std::to_string(index) + "]");
            }
            return result;
        }

        void readCamera(const Json& value, renderer::Camera2D& camera) {
            const std::string path = "$.camera";
            checkObject(value, path, {"position", "verticalSize", "pixelPerfect"});
            if (const auto enabled = value.find("pixelPerfect"); enabled != value.end()) {
                if (!enabled->is_boolean()) invalid(path + ".pixelPerfect", "expected a boolean");
                camera.setPixelPerfect(enabled->get<bool>());
            }
            if (const auto position = value.find("position"); position != value.end()) {
                const auto [x, y] = readVector<2>(*position, path + ".position");
                camera.setPosition({x, y});
            }
            if (const auto size = value.find("verticalSize"); size != value.end()) {
                const auto verticalSize = readFloat(*size, path + ".verticalSize");
                try {
                    camera.setVerticalSize(verticalSize);
                } catch (const std::invalid_argument& error) {
                    invalid(path + ".verticalSize", error.what());
                }
            }
        }

        math::Vec2u readInternalResolution(const Json& value) {
            const std::string path = "$.internalResolution";
            if (!value.is_array() || value.size() != 2) invalid(path, "expected [width, height]");

            const auto readDimension = [&](std::size_t index) {
                const auto fieldPath = path + "[" + std::to_string(index) + "]";
                if (!value[index].is_number_integer()) invalid(fieldPath, "expected a positive integer");
                const auto number = value[index].get<double>();
                if (number < 1 || number > std::numeric_limits<unsigned>::max()) {
                    invalid(fieldPath, "resolution dimension is outside the supported range");
                }
                return static_cast<unsigned>(number);
            };
            return {readDimension(0), readDimension(1)};
        }

        void readTransform(const Json& value, Transform& transform, const std::string& path) {
            checkObject(value, path, {"position", "rotationRadians", "scale"});
            if (const auto position = value.find("position"); position != value.end()) {
                const auto [x, y] = readVector<2>(*position, path + ".position");
                transform.position = {x, y};
            }
            if (const auto rotation = value.find("rotationRadians"); rotation != value.end()) {
                transform.rotation = readFloat(*rotation, path + ".rotationRadians");
            }
            if (const auto scale = value.find("scale"); scale != value.end()) {
                const auto [x, y] = readVector<2>(*scale, path + ".scale");
                transform.scale = {x, y};
            }
        }

        renderer::TextureRegion readRegion(const Json& value, const std::string& path) {
            if (!value.is_array() || value.size() != 4) invalid(path, "expected [x, y, width, height]");
            std::array<unsigned, 4> coordinates{};
            for (std::size_t index = 0; index < coordinates.size(); ++index) {
                if (!value[index].is_number_integer()) invalid(path, "expected integer texel coordinates");
                const auto number = value[index].get<double>();
                if (number < 0 || number > std::numeric_limits<unsigned>::max()) {
                    invalid(path, "texel coordinate is outside the supported range");
                }
                coordinates[index] = static_cast<unsigned>(number);
            }
            if (!coordinates[2] || !coordinates[3]) invalid(path, "region dimensions must be positive");
            return {{coordinates[0], coordinates[1]}, {coordinates[2], coordinates[3]}};
        }

        void readSprite(const Json& value, Entity& entity, const std::string& path,
                        std::vector<TextureRequest>& textures) {
            checkObject(value, path, {"color", "texture", "tiling", "size", "region", "animation"});
            auto& sprite = entity.addComponent<SpriteRendererComponent>();
            std::vector<SpriteAnimationFrame> frames;
            bool loop = true;
            if (const auto animation = value.find("animation"); animation != value.end()) {
                const auto animation_path = path + ".animation";
                if (!value.contains("texture")) invalid(animation_path, "an animation requires a texture");
                checkObject(*animation, animation_path, {"frames", "loop"});
                if (const auto repeat = animation->find("loop"); repeat != animation->end()) {
                    if (!repeat->is_boolean()) invalid(animation_path + ".loop", "expected a boolean");
                    loop = repeat->get<bool>();
                }
                const auto entries = animation->find("frames");
                if (entries == animation->end() || !entries->is_array() || entries->empty()) {
                    invalid(animation_path + ".frames", "expected a nonempty frame array");
                }
                for (std::size_t index = 0; index < entries->size(); ++index) {
                    const auto& entry = (*entries)[index];
                    const auto frame_path = animation_path + ".frames[" + std::to_string(index) + "]";
                    checkObject(entry, frame_path, {"region", "duration"});
                    if (!entry.contains("region")) invalid(frame_path + ".region", "missing region");
                    if (!entry.contains("duration")) invalid(frame_path + ".duration", "missing duration");
                    frames.push_back({readRegion(entry["region"], frame_path + ".region"),
                                      readFloat(entry["duration"], frame_path + ".duration")});
                    if (frames.back().duration <= 0.0f) invalid(frame_path + ".duration", "expected a positive duration");
                }
            }
            if (const auto region = value.find("region"); region != value.end()) {
                if (!value.contains("texture")) invalid(path + ".region", "a region requires a texture");
                sprite.region = readRegion(*region, path + ".region");
            }
            if (const auto size = value.find("size"); size != value.end()) {
                const auto [width, height] = readVector<2>(*size, path + ".size");
                if (width <= 0.0f || height <= 0.0f) invalid(path + ".size", "expected positive dimensions");
                sprite.size = {width, height};
            }
            if (const auto color = value.find("color"); color != value.end()) {
                const auto [r, g, b, a] = readVector<4>(*color, path + ".color");
                sprite.color = {r, g, b, a};
            }
            if (const auto tiling = value.find("tiling"); tiling != value.end()) {
                sprite.tiling = readFloat(*tiling, path + ".tiling");
                if (sprite.tiling <= 0.0f) invalid(path + ".tiling", "expected a positive number");
            }
            if (const auto texture = value.find("texture"); texture != value.end()) {
                const auto fieldPath = path + ".texture";
                if (!texture->is_string() || texture->get_ref<const std::string&>().empty()) {
                    invalid(fieldPath, "expected a nonempty texture path");
                }
                textures.push_back({&sprite, texture->get<std::string>(), path, std::move(frames), loop});
            }
        }

        void readEntities(const Json& values, Scene& scene, const std::shared_ptr<Entity>& parent,
                          const std::string& path, std::vector<TextureRequest>& textures) {
            if (!values.is_array()) invalid(path, "expected an array of entities");
            for (std::size_t index = 0; index < values.size(); ++index) {
                const auto& value = values[index];
                const auto entityPath = path + "[" + std::to_string(index) + "]";
                checkObject(value, entityPath, {"name", "active", "transform", "sprite", "children"});

                std::string name = "Entity";
                if (const auto field = value.find("name"); field != value.end()) {
                    if (!field->is_string()) invalid(entityPath + ".name", "expected a string");
                    name = field->get<std::string>();
                }
                const auto entity = scene.createEntity(std::move(name), parent);
                if (const auto active = value.find("active"); active != value.end()) {
                    if (!active->is_boolean()) invalid(entityPath + ".active", "expected a boolean");
                    entity->setActive(active->get<bool>());
                }
                if (const auto transform = value.find("transform"); transform != value.end()) {
                    readTransform(*transform, entity->getTransform(), entityPath + ".transform");
                }
                if (const auto sprite = value.find("sprite"); sprite != value.end()) {
                    readSprite(*sprite, *entity, entityPath + ".sprite", textures);
                }
                if (const auto children = value.find("children"); children != value.end()) {
                    readEntities(*children, scene, entity, entityPath + ".children", textures);
                }
            }
        }

        void loadTextures(std::vector<TextureRequest>& requests) {
            std::unordered_map<std::string, std::shared_ptr<renderer::Texture2D>> textures;
            for (auto& request : requests) {
                auto [texture, added] = textures.try_emplace(request.assetPath);
                if (added) {
                    try {
                        texture->second = renderer::Texture2D::load(request.assetPath);
                    } catch (const std::exception& error) {
                        invalid(request.spritePath + ".texture", error.what());
                    }
                }
                const auto& loaded = texture->second;
                if (request.sprite->region && !request.sprite->region->fits({loaded->getWidth(), loaded->getHeight()})) {
                    invalid(request.spritePath + ".region", "region exceeds the texture bounds");
                }
                request.sprite->texture = loaded;
                if (!request.frames.empty()) {
                    try {
                        request.sprite->setAnimation(std::move(request.frames), request.loop);
                    } catch (const std::invalid_argument& error) {
                        throw std::runtime_error(request.spritePath + ".animation." + error.what());
                    }
                }
            }
        }
    }

    std::unique_ptr<Scene> SceneLoader::load(std::string_view virtualPath) {
        try {
            const auto text = core::FileSystem::readText(virtualPath);
            if (text.empty()) invalid("$", "scene file is empty or unreadable");
            const auto document = Json::parse(text);
            checkObject(document, "$", {"version", "camera", "entities", "internalResolution"});

            const auto version = document.find("version");
            if (version == document.end() || !version->is_number_integer() || *version != 1) {
                invalid("$.version", "expected scene format version 1");
            }
            const auto entities = document.find("entities");
            if (entities == document.end()) invalid("$.entities", "missing entity array");

            auto scene = std::make_unique<Scene>();
            if (const auto resolution = document.find("internalResolution"); resolution != document.end()) {
                scene->setInternalResolution(readInternalResolution(*resolution));
            }
            if (const auto camera = document.find("camera"); camera != document.end()) {
                readCamera(*camera, scene->getCamera());
            }
            std::vector<TextureRequest> textures;
            readEntities(*entities, *scene, {}, "$.entities", textures);
            // A hierarquia precisa passar pela validação antes de alocar texturas na GPU.
            loadTextures(textures);
            return scene;
        } catch (const std::runtime_error& error) {
            throw std::runtime_error(std::string(virtualPath) + ": " + error.what());
        } catch (const Json::exception& error) {
            throw std::runtime_error(std::string(virtualPath) + ": " + error.what());
        }
    }

}
