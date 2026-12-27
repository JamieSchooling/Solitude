add_library (${CORE_LIBRARY} SHARED)

set(SDK_DIR "$<TARGET_FILE_DIR:${APPLICATION}>/resources/SDK")
set_target_properties(${CORE_LIBRARY} PROPERTIES
	CXX_STANDARD 26
    ARCHIVE_OUTPUT_DIRECTORY "${SDK_DIR}/lib/$<0:>"
)
target_compile_options(${CORE_LIBRARY} PRIVATE -freflection)


target_compile_definitions(${CORE_LIBRARY} PRIVATE BUILDING_CORE_LIBRARY)

target_sources(${CORE_LIBRARY}
    PRIVATE
        "src/core/application.cpp" 
        "src/rendering/window.cpp"
        "src/core/event_system.cpp"
        "src/core/module_loader.cpp"
        "src/core/logger.cpp"
        "src/maths/vector2.cpp"
        "src/maths/vector3.cpp"
        "src/maths/vector4.cpp"
        "src/maths/quaternion.cpp"
        "src/maths/matrix4.cpp"
        "src/rendering/colour.cpp"
        "src/reflection/reflection_registry.cpp"
        "src/scene/scene_serialiser.cpp"
        "src/ecs/component_registry.cpp"
        
        
    PRIVATE
    FILE_SET HEADERS
    BASE_DIRS
        include
    FILES
        "include/core/entry_point.h"
        "include/core/application.h"
        "include/core/subsystem.h"
        "include/solitude.h" 
        "include/rendering/window.h"
        "include/core/event.h" 
        "include/core/event_system.h" 
        "include/core/module_loader.h" 
        "include/core/logger.h"
        "include/rendering/colour.h" 
        "include/reflection/property_attributes.h"
        "include/reflection/reflection_registry.h" 
        "include/reflection/reflection_module.h" 
        "include/reflection/reflection.h"
        "include/transform/transform.h" 
        "include/ecs/component_storage.h" 
        "include/ecs/entity.h" 
        "include/ecs/registry.h"
        "include/maths/vector2.h" 
        "include/maths/vector3.h" 
        "include/maths/vector4.h"
        "include/maths/quaternion.h" 
        "include/maths/matrix4.h"
        "include/scene/scene.h"
        "include/scene/scene_serialiser.h"
        "include/ecs/ecs.h"
        "include/ecs/component_registry.h")

target_include_directories(${CORE_LIBRARY}
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/vendor/include"
)

include(FetchContent)

FetchContent_Declare(
	glfw 
	GIT_REPOSITORY	https://github.com/glfw/glfw.git 
	GIT_TAG			3.5.1
	GIT_SHALLOW TRUE
	GIT_PROGRESS TRUE
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
	glm
	GIT_REPOSITORY	https://github.com/g-truc/glm.git
	GIT_TAG 	1.0.3
	GIT_SHALLOW TRUE
	GIT_PROGRESS TRUE
)

FetchContent_Declare(spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.17.0
	GIT_SHALLOW TRUE
	GIT_PROGRESS TRUE
)

FetchContent_Declare(imgui
    URL https://github.com/ocornut/imgui/archive/refs/tags/v1.92.7-docking.zip
)

FetchContent_Declare(json 
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
	GIT_SHALLOW TRUE
	GIT_PROGRESS TRUE
)

FetchContent_Declare(magic_enum
    GIT_REPOSITORY https://github.com/Neargye/magic_enum.git
    GIT_TAG v0.10.0
	GIT_SHALLOW TRUE
	GIT_PROGRESS TRUE
)

set(REPROC++ ON)
FetchContent_Declare(reproc++
    GIT_REPOSITORY https://github.com/daandemeyer/reproc.git
    GIT_TAG 14.2.8
	GIT_SHALLOW TRUE
	GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(glfw glm spdlog imgui json magic_enum reproc++)

add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_link_libraries(imgui PRIVATE glfw)
target_include_directories(imgui
    PUBLIC
      ${imgui_SOURCE_DIR}
      ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(${CORE_LIBRARY} PUBLIC glfw)
target_link_libraries(${CORE_LIBRARY} PRIVATE glm)
target_link_libraries(${CORE_LIBRARY} PRIVATE spdlog::spdlog $<$<BOOL:${MINGW}>:ws2_32>)
target_link_libraries(${CORE_LIBRARY} PUBLIC imgui)
target_link_libraries(${CORE_LIBRARY} PUBLIC nlohmann_json::nlohmann_json)
target_link_libraries(${CORE_LIBRARY} PUBLIC magic_enum::magic_enum)
target_link_libraries(${CORE_LIBRARY} PUBLIC reproc++)

add_custom_command(TARGET "${CORE_LIBRARY}" POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/include ${SDK_DIR}/include

    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_SOURCE_DIR}/EngineConfig.cmake"
        "${SDK_DIR}"
)