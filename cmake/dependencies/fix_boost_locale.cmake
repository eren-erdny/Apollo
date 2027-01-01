# Boost.Locale 1.89 groups both boost/locale.hpp and boost/locale/*.hpp.
# Newer CMake versions reject a TREE root that excludes the top-level header.
set(locale_file "libs/locale/CMakeLists.txt")
file(READ "${locale_file}" original)
string(REPLACE "/include/boost/locale\" PREFIX \"headers\"" "/include/boost\" PREFIX \"headers\""
        patched "${original}")
if(NOT patched STREQUAL original)
    file(WRITE "${locale_file}" "${patched}")
endif()
