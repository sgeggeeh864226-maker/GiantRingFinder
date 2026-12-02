cmake_minimum_required(VERSION 3.7)
project(GiantRingFinder)

set(MOD_NAME GiantRingFinder CACHE STRING "The mod directory")
set(OUTPUT_NAME GiantRingFinder CACHE STRING "Output library name")

# These defaults are provisional. They MUST match the target Android engine.
set(RETRO_REVISION 3 CACHE STRING "RSDK revision (3=REV0U, 2=REV02)")
set(RETRO_MOD_LOADER_VER 2 CACHE STRING "RSDK mod loader version")
set(GAME_VERSION 6 CACHE STRING "Sonic Mania game version")

option(MOD_INCLUDE_EDITOR "Include editor functions" ON)

find_path(GAMEAPI
  NAMES C CPP
  PATHS . ..
  PATH_SUFFIXES GameAPI RSDKv5-GameAPI
  NO_DEFAULT_PATH
  NO_CMAKE_FIND_ROOT_PATH
)

if(NOT GAMEAPI)
  message(FATAL_ERROR "GameAPI not found. Place/clone RSDKv5-GameAPI beside this project.")
endif()

add_library(GiantRingFinder SHARED
  ${GAMEAPI}/C/GameAPI/Game.c
  ${MOD_NAME}/dllmain.c
)

target_include_directories(GiantRingFinder PRIVATE
  ${MOD_NAME}/
  ${GAMEAPI}/C/
)

set_target_properties(GiantRingFinder PROPERTIES OUTPUT_NAME ${OUTPUT_NAME})

target_compile_definitions(GiantRingFinder PRIVATE
  RETRO_REVISION=${RETRO_REVISION}
  RETRO_USE_MOD_LOADER=1
  RETRO_MOD_LOADER_VER=${RETRO_MOD_LOADER_VER}
  RETRO_INCLUDE_EDITOR=$<BOOL:${MOD_INCLUDE_EDITOR}>
  MANIA_PREPLUS=OFF
  MANIA_FIRST_RELEASE=OFF
  GAME_VERSION=${GAME_VERSION}
  GAME_TYPE=1
)

unset(MOD_NAME CACHE)
unset(OUTPUT_NAME CACHE)
