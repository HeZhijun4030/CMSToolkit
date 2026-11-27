cmake_minimum_required(VERSION 3.20)
project(HeToolkit)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(${PROJECT_NAME} SHARED
        he_toolkit_dll.hpp
        he_toolkit_dll.cpp
)
set(CMAKE_INSTALL_PREFIX ${CMAKE_SOURCE_DIR}/HeToolkit)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_definitions(${PROJECT_NAME} PRIVATE He_EXPORTS)


set_target_properties(${PROJECT_NAME} PROPERTIES DEBUG_POSTFIX "d")


install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
)


install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
)

install(FILES
        he_toolkit_dll.hpp
        he_utils.hpp
        DESTINATION include
)