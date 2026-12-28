add_executable(${APPLICATION})

set_property(TARGET ${APPLICATION} PROPERTY CXX_STANDARD 26)
target_compile_options(${APPLICATION} PRIVATE -freflection)


target_sources(${APPLICATION}
    PRIVATE
        "src/core/editor.cpp"
        "src/core/project_manager.cpp"
        "src/build_system/build_system.cpp"
        "src/core/splash_screen.cpp"
        src/core/progress_tracker.cpp
    PRIVATE
    FILE_SET HEADERS
    BASE_DIRS
        include
    FILES
        "include/core/editor.h"
        "include/core/project_manager.h" 
        "include/build_system/build_system.h" 
        "include/core/splash_screen.h" 
        "include/core/progress_tracker.h"
)

target_include_directories(${APPLICATION}
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

include(FetchContent)

FetchContent_Declare(nfd
    URL https://github.com/btzy/nativefiledialog-extended/archive/refs/tags/v1.3.0.zip
)

FetchContent_Declare(zlib
    GIT_REPOSITORY https://github.com/madler/zlib.git
    GIT_TAG v1.3.1
    GIT_SHALLOW TRUE
    OVERRIDE_FIND_PACKAGE
)
# FetchContent_MakeAvailable(zlib)

set(ZLIB_INCLUDE_DIR "${zlib_SOURCE_DIR}")
set(ZLIB_LIBRARY zlibstatic)

set(LIBZIP_DO_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(libzip
    GIT_REPOSITORY https://github.com/nih-at/libzip
    GIT_TAG v1.12.1
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(nfd zlib libzip)

if(NOT TARGET ZLIB::ZLIB)
    add_library(ZLIB::ZLIB ALIAS zlibstatic)
endif()

target_link_libraries(${APPLICATION} PUBLIC ${CORE_LIBRARY})
target_link_libraries(${APPLICATION} PRIVATE nfd)
target_link_libraries(${APPLICATION} PRIVATE libzip::zip)

add_custom_command(TARGET "${APPLICATION}" POST_BUILD 
    COMMAND ${CMAKE_COMMAND} -E copy 
    $<TARGET_FILE:${CORE_LIBRARY}> $<TARGET_FILE_DIR:${APPLICATION}>/)

add_custom_command(TARGET "${APPLICATION}" POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/resources $<TARGET_FILE_DIR:${APPLICATION}>/resources)