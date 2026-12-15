#include "engine/renderer/renderer2d.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>

#include "engine/renderer/camera2d.hpp"
#include "engine/renderer/render_command.hpp"
#include "engine/renderer/shader.hpp"
#include "engine/renderer/texture2d.hpp"
#include "engine/renderer/texture_region.hpp"
#include "engine/renderer/vertex_array.hpp"

namespace hellix::renderer {
    namespace {
        constexpr uint32_t maxQuads = 10'000;
        constexpr uint32_t verticesPerQuad = 4;
        constexpr uint32_t indicesPerQuad = 6;
        constexpr uint32_t maxVertices = maxQuads * verticesPerQuad;
        constexpr std::array<math::Vec2, verticesPerQuad> quadUVs{{
            {0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}
        }};

        math::Vec2 snapPosition(math::Vec2 position, math::Vec2 pixels_per_unit) {
            const auto snap = [](float coordinate, float scale) {
                return static_cast<float>(std::floor(static_cast<double>(coordinate) * scale + 0.5) / scale);
            };
            return {snap(position.x, pixels_per_unit.x), snap(position.y, pixels_per_unit.y)};
        }

        math::Mat4 quadTransform(math::Vec3 position, math::Vec2 size, float radians) {
            const float cosine = std::cos(radians);
            const float sine = std::sin(radians);
            math::Mat4 transform;
            transform(0, 0) = size.x * cosine;
            transform(0, 1) = size.x * sine;
            transform(1, 0) = -size.y * sine;
            transform(1, 1) = size.y * cosine;
            transform(3, 0) = position.x;
            transform(3, 1) = position.y;
            transform(3, 2) = position.z;
            return transform;
        }

        constexpr auto vertexSource = R"(#version 330 core
layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec4 a_Color;
layout(location = 2) in vec2 a_UV;
layout(location = 3) in float a_TextureSlot;
layout(location = 4) in float a_Tiling;
layout(location = 5) in vec4 a_UVRegion;

uniform mat4 u_ViewProjection;
out vec4 v_Color;
out vec2 v_UV;
flat out int v_TextureSlot;
flat out float v_Tiling;
flat out vec4 v_UVRegion;

void main() {
    v_Color = a_Color;
    v_UV = a_UV;
    v_TextureSlot = int(a_TextureSlot);
    v_Tiling = a_Tiling;
    v_UVRegion = a_UVRegion;
    gl_Position = u_ViewProjection * vec4(a_Position, 1.0);
}
)";

        std::string fragmentSource(uint32_t slots) {
            std::string source = "#version 330 core\nuniform sampler2D u_Textures[" + std::to_string(slots) + "];\n";
            source += R"(
in vec4 v_Color;
in vec2 v_UV;
flat in int v_TextureSlot;
flat in float v_Tiling;
flat in vec4 v_UVRegion;
out vec4 fragColor;

vec2 atlasUV(vec2 uv, ivec2 textureDimensions) {
    vec2 halfTexel = 0.5 / vec2(textureDimensions);
    // Os centros dos texels extremos evitam amostrar uma região vizinha.
    vec2 lower = v_UVRegion.xy + halfTexel;
    return clamp(mix(v_UVRegion.xy, v_UVRegion.zw, uv), lower, max(lower, v_UVRegion.zw - halfTexel));
}

void main() {
    vec2 uv = v_Tiling == 1.0 ? v_UV : fract(v_UV * v_Tiling);
    switch (v_TextureSlot) {
)";
            // GLSL 330 requires constant sampler-array indices.
            for (uint32_t slot = 0; slot < slots; ++slot) {
                const auto index = std::to_string(slot);
                source += "        case " + index + ": fragColor = textureLod(u_Textures[" + index
                    + "], atlasUV(uv, textureSize(u_Textures[" + index + "], 0)), 0.0) * v_Color; break;\n";
            }
            source += "        default: fragColor = v_Color; break;\n    }\n}\n";
            return source;
        }
    }

    Renderer2D::Renderer2D() : m_maxTextureSlots(RenderCommand::getFragmentTextureUnitCount()) {
        if (m_maxTextureSlots < 2) throw std::runtime_error("Renderer2D requires at least two fragment texture units");

        static_assert(sizeof(QuadVertex) == 60 && offsetof(QuadVertex, color) == 12
                      && offsetof(QuadVertex, uv) == 28 && offsetof(QuadVertex, textureSlot) == 36
                      && offsetof(QuadVertex, tiling) == 40 && offsetof(QuadVertex, uvRegion) == 44);
        m_vertices.reserve(maxVertices);
        m_textures.reserve(m_maxTextureSlots);
        constexpr std::array<uint8_t, 4> white{255, 255, 255, 255};
        m_textures.push_back(Texture2D::create(1, 1, white));

        m_vertexBuffer = VertexBuffer::create(maxVertices * sizeof(QuadVertex));
        m_vertexBuffer->setLayout({
            {ShaderDataType::Float3, "a_Position"},
            {ShaderDataType::Float4, "a_Color"},
            {ShaderDataType::Float2, "a_UV"},
            {ShaderDataType::Float, "a_TextureSlot"},
            {ShaderDataType::Float, "a_Tiling"},
            {ShaderDataType::Float4, "a_UVRegion"}
        });

        std::vector<uint32_t> indices;
        indices.reserve(maxQuads * indicesPerQuad);
        for (uint32_t vertex = 0; vertex < maxVertices; vertex += verticesPerQuad) {
            indices.insert(indices.end(), {vertex, vertex + 1, vertex + 2, vertex + 2, vertex + 3, vertex});
        }
        m_vertexArray = VertexArray::create();
        m_vertexArray->addVertexBuffer(m_vertexBuffer);
        m_vertexArray->setIndexBuffer(IndexBuffer::create(indices.data(), static_cast<uint32_t>(indices.size())));

        m_shader = Shader::create(vertexSource, fragmentSource(m_maxTextureSlots));
        m_shader->bind();
        for (uint32_t slot = 0; slot < m_maxTextureSlots; ++slot) {
            m_shader->setInt("u_Textures[" + std::to_string(slot) + "]", static_cast<int>(slot));
        }
    }

    Renderer2D::~Renderer2D() = default;

    void Renderer2D::beginScene(const Camera2D& camera) {
        if (m_sceneActive) throw std::logic_error("Renderer2D scene is already active");
        m_viewProjection = camera.getViewProjection();
        m_pixelGridScale = camera.getPixelGridScale();
        m_sceneActive = true;
    }

    void Renderer2D::endScene() {
        if (!m_sceneActive) throw std::logic_error("Renderer2D has no active scene");
        flush();
        m_sceneActive = false;
    }

    void Renderer2D::cancelScene() noexcept {
        m_vertices.clear();
        m_textures.resize(1);
        m_sceneActive = false;
    }

    void Renderer2D::drawQuad(math::Vec3 position, math::Vec2 size, math::Vec4 color) {
        drawRotatedQuad(position, size, 0.0f, color);
    }

    void Renderer2D::drawQuad(math::Vec3 position, math::Vec2 size, const std::shared_ptr<Texture2D>& texture,
                              float tiling, math::Vec4 tint) {
        drawQuad(quadTransform(position, size, 0.0f), texture, tiling, tint);
    }

    void Renderer2D::drawQuad(const math::Mat4& transform, const std::shared_ptr<Texture2D>& texture,
                              float tiling, math::Vec4 tint) {
        if (!texture) throw std::invalid_argument("A textured quad requires a texture");
        if (!std::isfinite(tiling) || tiling <= 0.0f) throw std::invalid_argument("Quad tiling must be positive and finite");
        submitQuad(transform, tint, texture, tiling);
    }

    void Renderer2D::drawRotatedQuad(math::Vec3 position, math::Vec2 size, float radians, math::Vec4 color) {
        drawQuad(quadTransform(position, size, radians), color);
    }

    void Renderer2D::drawRegion(const math::Mat4& transform, const std::shared_ptr<Texture2D>& texture,
                                const TextureRegion& region, float tiling, math::Vec4 tint) {
        if (!texture || !region.fits({texture->getWidth(), texture->getHeight()})) {
            throw std::invalid_argument("Quad texture region is outside the texture bounds");
        }
        if (!std::isfinite(tiling) || tiling <= 0.0f) throw std::invalid_argument("Quad tiling must be positive and finite");

        const auto end = region.origin + region.size;
        const auto width = static_cast<float>(texture->getWidth());
        const auto height = static_cast<float>(texture->getHeight());
        // O carregador de imagens inverte as linhas para que V cresça para cima.
        const math::Vec4 uv_region{region.origin.x / width, (texture->getHeight() - end.y) / height,
                                   end.x / width, (texture->getHeight() - region.origin.y) / height};
        submitQuad(transform, tint, texture, tiling, uv_region);
    }

    void Renderer2D::drawQuad(const math::Mat4& transform, math::Vec4 color) {
        submitQuad(transform, color, m_textures.front(), 1.0f);
    }

    void Renderer2D::submitQuad(const math::Mat4& transform, math::Vec4 color,
                                const std::shared_ptr<Texture2D>& texture, float tiling, math::Vec4 uv_region) {
        if (!m_sceneActive) throw std::logic_error("Begin a Renderer2D scene before drawing");
        if (m_vertices.size() == maxVertices) flush();

        auto textureSlot = std::find(m_textures.begin(), m_textures.end(), texture);
        if (textureSlot == m_textures.end()) {
            if (m_textures.size() == m_maxTextureSlots) flush();
            m_textures.push_back(texture);
            textureSlot = m_textures.end() - 1;
        }
        const auto slot = static_cast<float>(textureSlot - m_textures.begin());

        const bool axis_aligned = (transform(0, 1) == 0.0f && transform(1, 0) == 0.0f)
            || (transform(0, 0) == 0.0f && transform(1, 1) == 0.0f);
        math::Vec2 anchor_offset{};
        if (m_pixelGridScale && !axis_aligned) {
            const math::Vec2 center{transform(3, 0), transform(3, 1)};
            // Um único deslocamento preserva a geometria de quads inclinados ou cisalhados.
            anchor_offset = snapPosition(center, *m_pixelGridScale) - center;
        }

        for (const auto uv : quadUVs) {
            const auto world = transform * math::Vec4{uv.x - 0.5f, uv.y - 0.5f, 0.0f, 1.0f};
            const math::Vec2 position{world.x, world.y};
            // A mesma borda mundial produz o mesmo pixel, inclusive com zoom fracionário.
            const auto snapped = m_pixelGridScale && axis_aligned
                ? snapPosition(position, *m_pixelGridScale) : position + anchor_offset;
            m_vertices.push_back({{snapped.x, snapped.y, world.z}, color, uv, slot, tiling, uv_region});
        }
    }

    void Renderer2D::flush() {
        if (m_vertices.empty()) return;

        m_shader->bind();
        m_shader->setMat4("u_ViewProjection", m_viewProjection);
        for (uint32_t slot = 0; slot < m_textures.size(); ++slot) m_textures[slot]->bind(slot);
        m_vertexBuffer->setData(m_vertices.data(), static_cast<uint32_t>(m_vertices.size() * sizeof(QuadVertex)));

        const auto indexCount = static_cast<uint32_t>(m_vertices.size() / verticesPerQuad * indicesPerQuad);
        RenderCommand::setAlphaBlending(true);
        RenderCommand::drawIndexed(*m_vertexArray, indexCount);
        RenderCommand::setAlphaBlending(false);

        m_vertices.clear();
        m_textures.resize(1); // The white texture stays in slot zero.
    }

}
