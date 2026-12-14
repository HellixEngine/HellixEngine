file(GLOB_RECURSE ENGINE_HEADERS
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

set(ENGINE_SOURCES
        src/core/application.cpp
        src/core/file_system.cpp
        src/core/image.cpp
        src/core/input_manager.cpp
        src/core/layer.cpp
        src/core/layer_stack.cpp
        src/core/log.cpp
        src/core/miniaudio_IMPLEMENTATION.cpp
        src/core/platform.cpp
        src/core/stb_implementation.cpp
        src/platform/glfw/glfw_window.cpp
        src/platform/opengl/opengl_buffer.cpp
        src/platform/opengl/opengl_pixel_surface.cpp
        src/platform/opengl/opengl_render_command.cpp
        src/platform/opengl/opengl_shader.cpp
        src/platform/opengl/opengl_texture.cpp
        src/platform/opengl/opengl_vertex_array.cpp
        src/renderer/buffer.cpp
        src/renderer/camera2d.cpp
        src/renderer/pixel_viewport.cpp
        src/renderer/renderer2d.cpp
        src/renderer/texture2d.cpp
        src/scene/components.cpp
        src/scene/entity.cpp
        src/scene/scene.cpp
        src/scene/scene_loader.cpp
        src/scene/scene_saver.cpp
)

add_library(HellixCore STATIC ${ENGINE_HEADERS} ${ENGINE_SOURCES})

# Headers públicos acessíveis por sandbox e editor
target_include_directories(HellixCore PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# Headers internos e dependências puras (header-only) privadas da engine
#target_include_directories(HellixCore PRIVATE
#        ${CMAKE_CURRENT_SOURCE_DIR}/src
#        ${CMAKE_SOURCE_DIR}/vendor/STB
#        ${CMAKE_SOURCE_DIR}/vendor/MINIAUDIO
#        ${CMAKE_SOURCE_DIR}/vendor/NLOHMANN/include
#        ${CMAKE_SOURCE_DIR}/vendor/NLOHMANN/single_include
#)

target_link_libraries(HellixCore PRIVATE
        STB
        MINIAUDIO
        NLOHMANN
)

find_package(OpenGL REQUIRED)

target_link_libraries(HellixCore PUBLIC
        OpenGL::GL
)

if(TARGET glad)
    target_link_libraries(HellixCore PUBLIC glad)
endif()

if(TARGET glfw)
    target_link_libraries(HellixCore PUBLIC glfw)
endif()

if(TARGET imgui)
    target_link_libraries(HellixCore PUBLIC imgui)
endif()

if(TARGET spdlog)
    target_link_libraries(HellixCore PUBLIC spdlog)
endif()
