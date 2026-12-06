 cmake_minimum_required(VERSION 4.4)
 project(hk_game2)

 set(CMAKE_CXX_STANDARD 20)

 find_package(SDL3_image CONFIG REQUIRED)
 find_package(SDL3 CONFIG REQUIRED)
 find_package(SDL3_mixer CONFIG REQUIRED)
 find_package(SDL3_ttf CONFIG REQUIRED)
 find_package(glm CONFIG REQUIRED)
 find_package(nlohmann_json CONFIG REQUIRED)
 find_package(spdlog CONFIG REQUIRED)

 file(
         GLOB_RECURSE GAME_SOURCES
         CONFIGURE_DEPENDS
         "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
 )

 add_executable(hk_game2 main.cpp
                         ${GAME_SOURCES})

 target_link_libraries(hk_game2 PRIVATE
         SDL3::SDL3
         $<IF:$<TARGET_EXISTS:SDL3_image::SDL3_image-shared>,SDL3_image::SDL3_image-shared,SDL3_image::SDL3_image-static>
         $<IF:$<TARGET_EXISTS:SDL3_mixer::SDL3_mixer>,SDL3_mixer::SDL3_mixer,SDL3_mixer::SDL3_mixer-static>
         SDL3_ttf::SDL3_ttf
         glm::glm
         nlohmann_json::nlohmann_json
         spdlog::spdlog)
