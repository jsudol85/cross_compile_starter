cmake_minimum_required(VERSION 3.20)
project(hello_win LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hello src/main.cpp)

# Install: put exe in bin/
install(TARGETS hello RUNTIME DESTINATION bin)

# Bundle MinGW runtime DLLs next to the exe (Windows GNU toolchain)
if (MINGW)
  set(MINGW_RUNTIME_DIR "/usr/lib/gcc/x86_64-w64-mingw32/10-win32")
  set(LIBWINPTHREAD "/usr/x86_64-w64-mingw32/lib/libwinpthread-1.dll")

  # These are the common runtime DLLs your exe will need
  install(FILES
    "${MINGW_RUNTIME_DIR}/libstdc++-6.dll"
    "${MINGW_RUNTIME_DIR}/libgcc_s_seh-1.dll"
    "${LIBWINPTHREAD}"
    DESTINATION bin
  )
endif()

# Pull in CPack config
include(${CMAKE_SOURCE_DIR}/CPackConfig.cmake)

