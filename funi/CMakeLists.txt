add_library(funi STATIC)

file(GLOB_RECURSE FUNI_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

target_sources(funi PRIVATE
    ${FUNI_SOURCES}
)

target_include_directories(funi
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(funi
    PUBLIC
        glfw
        glad
        glm::glm
        assimp
)

target_compile_features(funi PUBLIC cxx_std_11)
