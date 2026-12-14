cmake_minimum_required(VERSION 3.14)
set(PATCH_VERSION 1 CACHE STRING "Patch version")
project(Lab3 VERSION 0.0.${PATCH_VERSION} LANGUAGES CXX)

add_executable(Lab3 src/main.cpp)
target_compile_features(Lab3 PRIVATE cxx_std_17)
set_target_properties(Lab3 PROPERTIES CXX_EXTENSIONS OFF)

enable_testing()
add_test(NAME Lab3Demo COMMAND Lab3)

install(TARGETS Lab3 RUNTIME DESTINATION bin)
set(CPACK_PACKAGE_CONTACT "N. Potapenko")
include(CPack)
