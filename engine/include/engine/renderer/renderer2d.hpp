#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "engine/math/mat4.hpp"
#include "engine/math/vec2.hpp"

namespace hellix::renderer {

    class Camera2D;
    class Shader;
    class Texture2D;
    struct TextureRegion;
    class VertexArray;
    class VertexBuffer;

    // Create and destroy the renderer with its graphics context active.
    class Renderer2D {
    public:
        Renderer2D();
        ~Renderer2D();

        Renderer2D(const Renderer2D&) = delete;
        Renderer2D& operator=(const Renderer2D&) = delete;

        void beginScene(const Camera2D& camera);
        void endScene();
        // Discards pending vertices after a failed submission. Already flushed draws are unaffected.
        void cancelScene() noexcept;

        // Position is the center of the quad. Submissions are drawn in order.
        void drawQuad(math::Vec3 position, math::Vec2 size, math::Vec4 color);
        void drawQuad(math::Vec3 position, math::Vec2 size, const std::shared_ptr<Texture2D>& texture,
                      float tiling = 1.0f, math::Vec4 tint = {1.0f, 1.0f, 1.0f, 1.0f});
        void drawRotatedQuad(math::Vec3 position, math::Vec2 size, float radians, math::Vec4 color);
        // Transforms a centered unit quad by an affine world matrix.
        void drawQuad(const math::Mat4& transform, math::Vec4 color);
        void drawQuad(const math::Mat4& transform, const std::shared_ptr<Texture2D>& texture,
                      float tiling = 1.0f, math::Vec4 tint = {1.0f, 1.0f, 1.0f, 1.0f});

        /**
         * @brief Desenha um recorte do atlas usando o slot da textura compartilhada.
         * @param transform Matriz mundial de um quad unitário centrado.
         * @param texture Textura que contém o recorte.
         * @param region Retângulo em texels medido a partir do topo esquerdo.
         * @param tiling Repetição dentro do recorte.
         * @param tint Multiplicador RGBA.
         * @throws std::invalid_argument Se a textura, o recorte ou o fator de repetição for inválido.
         */
        void drawRegion(const math::Mat4& transform, const std::shared_ptr<Texture2D>& texture,
                        const TextureRegion& region, float tiling = 1.0f,
                        math::Vec4 tint = {1.0f, 1.0f, 1.0f, 1.0f});

    private:
        struct QuadVertex {
            math::Vec3 position;
            math::Vec4 color;
            math::Vec2 uv;
            float textureSlot;
            float tiling;
            math::Vec4 uvRegion;
        };

        void submitQuad(const math::Mat4& transform, math::Vec4 color,
                        const std::shared_ptr<Texture2D>& texture, float tiling,
                        math::Vec4 uv_region = {0.0f, 0.0f, 1.0f, 1.0f});
        void flush();

        std::unique_ptr<Shader> m_shader;
        std::unique_ptr<VertexArray> m_vertexArray;
        std::shared_ptr<VertexBuffer> m_vertexBuffer;
        std::vector<QuadVertex> m_vertices;
        std::vector<std::shared_ptr<Texture2D>> m_textures;
        math::Mat4 m_viewProjection;
        std::optional<math::Vec2> m_pixelGridScale;
        uint32_t m_maxTextureSlots = 0;
        bool m_sceneActive = false;
    };

}
