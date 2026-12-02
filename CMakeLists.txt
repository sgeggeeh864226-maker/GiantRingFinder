# CMake layout follows the official RSDKv5 Example Mods.
cmake_minimum_required(VERSION 3.7)
project(GiantRingFinder)

set(MOD_NAME GiantRingFinder CACHE STRING "The mod directory to look into")
set(OUTPUT_NAME "GiantRingFinder" CACHE STRING "The name of the built library")

set(RETRO_REVISION 3 CACHE STRING "RSDK revision; must match the target engine")
set(RETRO_MOD_LOADER_VER 2 CACHE STRING "RSDK mod loader version")
set(GAME_VERSION 6 CACHE STRING "Sonic Mania game version")

option(MANIA_FIRST_RELEASE "Build the first release of Mania" OFF)
if(MANIA_FIRST_RELEASE)
    set(MANIA_PREPLUS ON)
    set(RETRO_REVISION 1)
    set(GAME_VERSION 0)
else()
    option(MANIA_PREPLUS "Build pre-Plus Mania" OFF)
    if(MANIA_PREPLUS)
        set(RETRO_REVISION 1)
        set(GAME_VERSION 3)
    endif()
endif()

option(MOD_INCLUDE_EDITOR "Include editor functions" ON)

find_path(GAMEAPI
    NAMES C CPP
    PATHS . ..
    PATH_SUFFIXES GameAPI RSDKv5-GameAPI
    NO_DEFAULT_PATH
    NO_CMAKE_FIND_ROOT_PATH
)

if(GAMEAPI)
    message(STATUS "Found GameAPI for ${MOD_NAME}: ${GAMEAPI}")
else()
    message(FATAL_ERROR "GameAPI not found for ${MOD_NAME}. Clone it beside this project.")
endif()

add_library(GiantRingFinder SHARED
    ${GAMEAPI}/C/GameAPI/Game.c
    ${MOD_NAME}/dllmain.c
    ${MOD_NAME}/Objects/SpecialRing.c
)

target_include_directories(GiantRingFinder PRIVATE
    ${MOD_NAME}/
    ${MOD_NAME}/Objects/
    ${GAMEAPI}/C/
)

set_target_properties(GiantRingFinder PROPERTIES OUTPUT_NAME ${OUTPUT_NAME})

target_compile_definitions(GiantRingFinder PRIVATE
    RETRO_REVISION=${RETRO_REVISION}
    RETRO_USE_MOD_LOADER=1
    RETRO_MOD_LOADER_VER=${RETRO_MOD_LOADER_VER}
    RETRO_INCLUDE_EDITOR=$<BOOL:${MOD_INCLUDE_EDITOR}>
    MANIA_PREPLUS=$<BOOL:${MANIA_PREPLUS}>
    MANIA_FIRST_RELEASE=$<BOOL:${MANIA_FIRST_RELEASE}>
    GAME_VERSION=${GAME_VERSION}
    GAME_TYPE=1
)

unset(MOD_NAME CACHE)
unset(OUTPUT_NAME CACHE)
