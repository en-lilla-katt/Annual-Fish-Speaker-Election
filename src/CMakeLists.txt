include_directories(
        libcommon
)
add_compile_definitions(
        ASSET_PATH="${ASSET_PATH}"
)

add_subdirectory(libcommon/common)
add_subdirectory(application)
