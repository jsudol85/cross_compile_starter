cmake_minimum_required(VERSION 3.20)
project(hello_win_protobuf LANGUAGES CXX)

# Tell CMake to prefer config packages and look in your MinGW prefix
set(CMAKE_FIND_PACKAGE_PREFER_CONFIG ON)
list(PREPEND CMAKE_PREFIX_PATH "$ENV{PROTOBUF_PREFIX}")

# Abseil + utf8_range must be found before Protobuf because
# Protobuf's config checks for these imported targets.
find_package(absl CONFIG REQUIRED)
find_package(utf8_range CONFIG REQUIRED)

# ---- Options ---------------------------------------------------------------
# (Optional) be explicit about static runtime if you want all-static
option(STATIC_BUILD "Link everything statically" ON)
if (STATIC_BUILD)
  set(BUILD_SHARED_LIBS OFF)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GNUInstallDirs)  # <-- NEW (for ${CMAKE_INSTALL_BINDIR})



# ---- Protobuf --------------------------------------------------------------
find_package(Protobuf CONFIG REQUIRED)

# ---- Generate protobuf sources at configure/build time ---------------------

# Directory where .proto files live
set(PROTO_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/proto")
# Directory for generated C++ sources
set(PROTO_GEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/gen")

file(MAKE_DIRECTORY ${PROTO_GEN_DIR})

# Gather all .proto files
file(GLOB PROTO_FILES "${PROTO_SRC_DIR}/*.proto")

# Use host protoc (Linux one)
find_program(HOST_PROTOC NAMES protoc PATHS /usr/bin /usr/local/bin)
if(NOT HOST_PROTOC)
  message(FATAL_ERROR "Could not find a host 'protoc' compiler on this system.")
endif()

set(GENERATED_PROTO_SRCS)
set(GENERATED_PROTO_HDRS)

foreach(proto_file ${PROTO_FILES})
  get_filename_component(proto_name ${proto_file} NAME_WE)
  set(src_file "${PROTO_GEN_DIR}/${proto_name}.pb.cc")
  set(hdr_file "${PROTO_GEN_DIR}/${proto_name}.pb.h")
  add_custom_command(
    OUTPUT ${src_file} ${hdr_file}
    COMMAND ${HOST_PROTOC} -I ${PROTO_SRC_DIR} --cpp_out=${PROTO_GEN_DIR} ${proto_file}
    DEPENDS ${proto_file}
    COMMENT "Generating C++ protobuf files from ${proto_file}"
    VERBATIM
  )
  list(APPEND GENERATED_PROTO_SRCS ${src_file})
  list(APPEND GENERATED_PROTO_HDRS ${hdr_file})
endforeach()

# Add these generated sources to the library
add_library(helloworld_proto ${GENERATED_PROTO_SRCS})
target_include_directories(helloworld_proto PUBLIC ${PROTO_GEN_DIR})
target_link_libraries(helloworld_proto PUBLIC protobuf::libprotobuf)

# ---- App -------------------------------------------------------------------
set(APP_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp   # make sure this file exists
)

add_executable(hello ${APP_SOURCES})
target_link_libraries(hello PRIVATE helloworld_proto protobuf::libprotobuf)

# Static packaging knobs (for fully static MinGW builds)
if(MINGW AND STATIC_BUILD)
  target_link_options(hello PRIVATE -static -static-libstdc++ -static-libgcc)
  target_link_libraries(hello PRIVATE ws2_32 bcrypt)
  find_package(Threads REQUIRED)
  target_link_libraries(hello PRIVATE Threads::Threads)
endif()

# ---- Install (for packaging) -----------------------------------------------  # <-- UPDATED
# Put the exe into bin/ when we 'install' (CPack zips the install tree)
install(TARGETS hello RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# If you keep README / LICENSE, include them at the top of the ZIP (optional)
if(EXISTS "${CMAKE_SOURCE_DIR}/README.md")
  install(FILES "${CMAKE_SOURCE_DIR}/README.md" DESTINATION .)
endif()
if(EXISTS "${CMAKE_SOURCE_DIR}/LICENSE")
  install(FILES "${CMAKE_SOURCE_DIR}/LICENSE" DESTINATION .)
endif()

# If NOT fully static, also place the protobuf DLL next to hello.exe (optional, safe)
if(WIN32 AND NOT STATIC_BUILD)
  get_target_property(_pb_is_imported protobuf::libprotobuf IMPORTED)
  if(_pb_is_imported)
    # Will copy libprotobuf.dll when it's a shared import target; no-op if static.
    install(FILES $<TARGET_FILE:protobuf::libprotobuf> DESTINATION ${CMAKE_INSTALL_BINDIR})
  endif()
endif()

# ---- CPack (ZIP) -----------------------------------------------------------  # <-- NEW
set(CPACK_PACKAGE_NAME "protobuf-starter")
set(CPACK_PACKAGE_VENDOR "YourOrg")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-win64")
set(CPACK_GENERATOR "ZIP")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY ON)  # zip contains a top folder
include(CPack)
