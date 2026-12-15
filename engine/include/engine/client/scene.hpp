#pragma once

#include "engine/scene/components.hpp"
#include "engine/scene/scene.hpp"
#include "engine/scene/scene_loader.hpp"
#include "engine/scene/scene_saver.hpp"

namespace hlx {
    using Component = hellix::scene::Component;
    using Entity = hellix::scene::Entity;
    using Scene = hellix::scene::Scene;
    using SceneLoader = hellix::scene::SceneLoader;
    using SceneSaver = hellix::scene::SceneSaver;
    using SpriteRendererComponent = hellix::scene::SpriteRendererComponent;
    using SpriteAnimationFrame = hellix::scene::SpriteAnimationFrame;
    using Transform = hellix::scene::Transform;
}
