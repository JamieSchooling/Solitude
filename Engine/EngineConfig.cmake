add_library(Solitude::Engine SHARED IMPORTED)

set_target_properties(Solitude::Engine PROPERTIES
    IMPORTED_IMPLIB "${CMAKE_CURRENT_LIST_DIR}/lib/Engine.lib"

    INTERFACE_INCLUDE_DIRECTORIES
        "${CMAKE_CURRENT_LIST_DIR}/include"
)