cmake_minimum_required(VERSION 3.27)
project(annual_fish_speaker_election)

set(CMAKE_CXX_STANDARD 23)
set(ASSET_PATH $<$<CONFIG:Debug>:${CMAKE_SOURCE_DIR}/assets>$<$<CONFIG:RelWithDebInfo>:./assets>$<$<CONFIG:Release>:./assets>)

if (EMSCRIPTEN)
    set(ASSET_PATH "/assets")
    # Note: Regarding --preload-file path@/ the '/' is the output directory in the vfs. It gets mapped @ '/'
    set(EMS_CUSTOM_FLAGS "-s USE_GLFW=3 -s ASSERTIONS=1 -s WASM=1 -s ASYNCIFY -s GL_ENABLE_GET_PROC_ADDRESS=1 -sNO_DISABLE_EXCEPTION_CATCHING --preload-file ${CMAKE_SOURCE_DIR}/assets@/assets/ -fexperimental-library -std=c++23 -pthread -sEXPORTED_RUNTIME_METHODS=HEAPF32 -sALLOW_MEMORY_GROWTH --shell-file ${CMAKE_SOURCE_DIR}/external/raylib/src/shell.html") # --shell-file ${CMAKE_SOURCE_DIR}/external/raylib/src/shell.html
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${EMS_CUSTOM_FLAGS}")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${EMS_CUSTOM_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${EMS_CUSTOM_FLAGS}")
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif ()

add_subdirectory(external/raylib)
add_subdirectory(src)
