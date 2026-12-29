add_library(gwin-platform-windows STATIC observation.cpp workspaces.cpp
    previews/source_resolver.cpp previews/dwm_thumbnail.cpp)
target_link_libraries(gwin-platform-windows PUBLIC gwin-core PRIVATE dwmapi wtsapi32 ole32 uuid)
target_compile_definitions(gwin-platform-windows PUBLIC UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
if(MSVC)
    target_compile_options(gwin-platform-windows PRIVATE /W4 /permissive- /utf-8)
endif()
