#pragma once
#include "engine/renderer/buffer_layout.hpp"
#include "engine/renderer/buffer.hpp"
#include "engine/renderer/camera2d.hpp"
#include "engine/renderer/pixel_surface.hpp"
#include "engine/renderer/pixel_viewport.hpp"
#include "engine/renderer/render_command.hpp"
#include "engine/renderer/renderer2d.hpp"
#include "engine/renderer/shader.hpp"
#include "engine/renderer/texture2d.hpp"
#include "engine/renderer/texture_region.hpp"
#include "engine/renderer/vertex_array.hpp"

namespace hlx {
    using ShaderDataType = hellix::renderer::ShaderDataType;
    using BufferLayout = hellix::renderer::BufferLayout;
    using BufferElement = hellix::renderer::BufferElement;
    using VertexBuffer = hellix::renderer::VertexBuffer;
    using IndexBuffer = hellix::renderer::IndexBuffer;
    using Camera2D = hellix::renderer::Camera2D;
    using PixelSurface = hellix::renderer::PixelSurface;
    using PixelViewport = hellix::renderer::PixelViewport;
    using RenderCommand = hellix::renderer::RenderCommand;
    using Renderer2D = hellix::renderer::Renderer2D;
    using Shader = hellix::renderer::Shader;
    using Texture2D = hellix::renderer::Texture2D;
    using TextureRegion = hellix::renderer::TextureRegion;
    using VertexArray = hellix::renderer::VertexArray;
}
