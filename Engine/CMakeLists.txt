add_library (${CORE_LIBRARY} SHARED)

set(SDK_DIR "$<TARGET_FILE_DIR:${APPLICATION}>/resources/SDK")
set_target_properties(${CORE_LIBRARY} PROPERTIES
	CXX_STANDARD 20
    ARCHIVE_OUTPUT_DIRECTORY "${SDK_DIR}/lib/$<0:>"
)

target_compile_definitions(${CORE_LIBRARY} PRIVATE BUILDING_CORE_LIBRARY)

target_sources(${CORE_LIBRARY}
    PRIVATE
        "src/Core/Application.cpp" 
        "src/Rendering/Window.cpp"
        "src/Core/EventSystem.cpp"
        "src/Core/ModuleLoader.cpp"
        "src/Core/Logger.cpp"
        "src/Scenes/Scene.cpp"
        "src/Maths/Vector3.cpp" 
        "src/Maths/Vector4.cpp"
        "src/Maths/Quaternion.cpp"
        "src/Maths/Matrix4.cpp"
        
        
    PRIVATE
    FILE_SET HEADERS
    BASE_DIRS
        include
    FILES
        "include/Core/EntryPoint.h"
        "include/Core/Application.h"
        "include/Core/Subsystem.h"
        "include/Solitude.h" 
        "include/Rendering/Window.h"
        "include/Core/Event.h" 
        "include/Core/EventSystem.h" 
        "include/Core/ModuleLoader.h" 
        "include/Core/Logger.h" 
        "include/Reflection/Property.h" 
        "include/Reflection/PropertyType.h" 
        "include/Rendering/Colour.h" 
        "include/Reflection/PropertyAttributes.h" 
        "include/Reflection/ComponentReflection.h" 
        "include/Reflection/ReflectionRegistry.h" 
        "include/Reflection/ReflectionModule.h" 
        "include/Reflection/Reflection.h"
        "include/Transform/Transform.h" 
        "include/ECS/ComponentStorage.h" 
        "include/ECS/Entity.h" 
        "include/ECS/Registry.h" 
        "include/Maths/Vector3.h" 
        "include/Maths/Vector4.h"
        "include/Maths/Quaternion.h" 
        "include/Maths/Matrix4.h")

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