if(MSVC)
    add_compile_options(/utf-8)
endif()

set(leetcode_targets leetcode_template)
add_executable(leetcode_template template.cpp "hot100/selfhash.cpp")

file(GLOB problem_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/[0-9]*.cpp")
foreach(source IN LISTS problem_sources)
    get_filename_component(problem "${source}" NAME_WE)
    set(target "leetcode_${problem}")
    add_executable("${target}" "${source}")
    list(APPEND leetcode_targets "${target}")
endforeach()

# Keep in-progress exercises selectable in VS without building them with graphics.
set_target_properties(${leetcode_targets} PROPERTIES
    EXCLUDE_FROM_ALL TRUE
    EXCLUDE_FROM_DEFAULT_BUILD TRUE
)
