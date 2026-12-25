cmake_minimum_required(VERSION 3.20)
project(LuaScript LANGUAGES C CXX)

set(MCF_DIR "C:/Users/User/Documents/MCF/ucrt64")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_COMPILER   "${MCF_DIR}/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "${MCF_DIR}/bin/g++.exe")

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")

include_directories("${MCF_DIR}/include")

link_directories("${MCF_DIR}/lib")

# =============================================================================
# 1. Lua 5.3.5 core (src/lua/src/*.c)
# =============================================================================
file(GLOB LUA_CORE_SOURCES CONFIGURE_DEPENDS "${SRC_DIR}/lua/src/*.c")
list(FILTER LUA_CORE_SOURCES EXCLUDE REGEX "/(lua|luac)\\.c$")

add_library(lua_dll SHARED ${LUA_CORE_SOURCES})
target_include_directories(lua_dll PUBLIC "${SRC_DIR}/lua/src")
target_compile_definitions(lua_dll PRIVATE
    _CRT_SECURE_NO_WARNINGS
    LUA_BUILD_AS_DLL       
    LUA_CORE                
    LUA_LIB                 
)
set_target_properties(lua_dll PROPERTIES
    PREFIX ""
    SUFFIX ".dll"
    OUTPUT_NAME "Lua"
)

# =============================================================================
# 2. winfile module (src/luawinfile/*.c)
# =============================================================================
file(GLOB WINFILE_SOURCES CONFIGURE_DEPENDS "${SRC_DIR}/luawinfile/*.c")

add_library(lua_winfile STATIC ${WINFILE_SOURCES})
target_include_directories(lua_winfile PUBLIC "${SRC_DIR}/luawinfile")
target_compile_definitions(lua_winfile PRIVATE _CRT_SECURE_NO_WARNINGS)
target_link_libraries(lua_winfile PUBLIC lua_dll)

# =============================================================================
# 3. Плагин: все .cpp под src/, рекурсивно
# =============================================================================
file(GLOB_RECURSE PLUGIN_SOURCES CONFIGURE_DEPENDS "${SRC_DIR}/*.cpp")

add_library(LuaScript SHARED ${PLUGIN_SOURCES})

target_include_directories(LuaScript PRIVATE
    "${SRC_DIR}"
    "${SRC_DIR}/Npp"
    "${SRC_DIR}/SciTE"
    "${SRC_DIR}/Dialogs"
    "${SRC_DIR}/lua/src"
    "${SRC_DIR}/luawinfile"
)

target_compile_definitions(LuaScript PRIVATE
    UNICODE
    _UNICODE
    WIN32
    _WINDOWS
    _CRT_SECURE_NO_WARNINGS
)


target_compile_options(LuaScript PRIVATE
    -include "${SRC_DIR}/compat_msvc.h"
)


target_link_libraries(LuaScript PRIVATE
    user32 
    gdi32 
    comctl32 
    shell32
    lua_dll
    lua_winfile
)

set_target_properties(LuaScript PROPERTIES
    PREFIX ""
    SUFFIX ".dll"
    OUTPUT_NAME "LuaScript"
)