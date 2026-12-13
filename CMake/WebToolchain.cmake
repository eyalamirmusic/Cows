# The web preset's toolchain: Emscripten's own, from $EMSDK (an emsdk
# install), else $EMSCRIPTEN_ROOT, else the emcc on PATH (Homebrew's is a
# wrapper in bin, the real one in the libexec beside it).

set(cows_emscripten "")

if (DEFINED ENV{EMSDK} AND EXISTS "$ENV{EMSDK}/upstream/emscripten")
    set(cows_emscripten "$ENV{EMSDK}/upstream/emscripten")
elseif (DEFINED ENV{EMSCRIPTEN_ROOT})
    set(cows_emscripten "$ENV{EMSCRIPTEN_ROOT}")
else ()
    find_program(cows_emcc emcc)

    if (cows_emcc)
        file(REAL_PATH "${cows_emcc}" cows_emcc)
        get_filename_component(cows_emscripten "${cows_emcc}" DIRECTORY)

        if (EXISTS "${cows_emscripten}/../libexec/cmake")
            get_filename_component(cows_emscripten "${cows_emscripten}/../libexec"
                    ABSOLUTE)
        endif ()
    endif ()
endif ()

file(TO_CMAKE_PATH "${cows_emscripten}" cows_emscripten)
set(cows_emscripten_toolchain
        "${cows_emscripten}/cmake/Modules/Platform/Emscripten.cmake")

if (NOT EXISTS "${cows_emscripten_toolchain}")
    message(FATAL_ERROR "No Emscripten found: install it (brew install emscripten, "
            "or emsdk and source emsdk_env.sh), or set EMSCRIPTEN_ROOT to the "
            "directory holding emcc.")
endif ()

include("${cows_emscripten_toolchain}")
