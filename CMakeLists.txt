cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME "tiketing")
set(PROJECT_DESCRIPTION "Terminal User Interface Ticket Bioskop")
set(PROJECT_HOMEPAGE_URL "https://github.com/afazta/")

project(
  "${PROJECT_NAME}"
  DESCRIPTION "${PROJECT_DESCRIPTION}"
  HOMEPAGE_URL "${PROJECT_HOMEPAGE_URL}"
  LANGUAGES C CXX
  VERSION 1.0
)

add_subdirectory(libs/ftxui)
add_subdirectory(libs/jsonnlohman)

file(GLOB COMPFC comps/*.hxx comps/*.cxx)
add_library(COMPSC STATIC ${COMPFC})
target_link_libraries(COMPSC PRIVATE
  ftxui::ftxui
  nlohmann_json::nlohmann_json
)
target_include_directories(COMPSC PRIVATE
  ${CMAKE_SOURCE_DIR}/comps
  ${CMAKE_SOURCE_DIR}/utils
)

file(GLOB UTILFC utils/*.hxx utils/*.cxx)
add_library(UTILSC STATIC ${UTILFC})
target_link_libraries(UTILSC PRIVATE
  ftxui::ftxui
  nlohmann_json::nlohmann_json
)
target_include_directories(UTILSC PRIVATE
  ${CMAKE_SOURCE_DIR}/comps
)

set(CMAKE_INSTALL_RPATH "\${ORIGIN}/..")
set(SOURCE_PROJECT ${CMAKE_SOURCE_DIR}/out) 
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${SOURCE_PROJECT}/bin)

add_executable("${PROJECT_NAME}" main.cxx)
target_link_libraries("${PROJECT_NAME}" PRIVATE 
  ftxui::ftxui 
  nlohmann_json::nlohmann_json
  COMPSC
  UTILSC
)

target_include_directories("${PROJECT_NAME}" PRIVATE
  ${CMAKE_SOURCE_DIR}/comps
  ${CMAKE_SOURCE_DIR}/utils
)