###
#
#  @copyright 2017-2018 Bordeaux INP, CNRS (LaBRI UMR 5800), Inria,
#                       Univ. Bordeaux. All rights reserved.
#
#  @version 0.1.0
#  @author Mathieu Faverge
#  @date 2017-04-26
#
###
cmake_minimum_required (VERSION 3.0)
project (HQR C)

# Check if compiled independently or within another project
if ( ${CMAKE_SOURCE_DIR} STREQUAL ${CMAKE_CURRENT_SOURCE_DIR})
  set( BUILD_SUBPROJECT OFF )
else()
  set( BUILD_SUBPROJECT ON )
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake_modules")
include(GenHQRPkgConfig)
include (CheckCCompilerFlag)

# The current version number
# --------------------------
set (HQR_VERSION_MAJOR 0)
set (HQR_VERSION_MINOR 1)
set (HQR_VERSION_MICRO 0)

set( HQR_VERSION "${HQR_VERSION_MAJOR}.${HQR_VERSION_MINOR}.${HQR_VERSION_MICRO}" )

# Set warnings for debug builds
# -----------------------------
check_c_compiler_flag( "-Wall" HAVE_WALL )
if( HAVE_WALL )
    set( C_WFLAGS "${C_WFLAGS} -Wall" )
endif( HAVE_WALL )
check_c_compiler_flag( "-Wextra" HAVE_WEXTRA )
if( HAVE_WEXTRA )
    set( C_WFLAGS "${C_WFLAGS} -Wextra" )
endif( HAVE_WEXTRA )

# Check for attribute fallthrough
# -------------------------------
check_c_source_compiles("
#include <stdarg.h>
int main(void) {
  int a = 2;
  switch( a ){
  case 0:
     __attribute__((fallthrough));
  default:
      ;
  }
  return 0;
}
"
  HAVE_FALLTHROUGH
  FAIL_REGEX ".*fallthrough.*" )

if ( HAVE_FALLTHROUGH )
  add_definitions( -DLIBHQR_HAVE_FALLTHROUGH )
endif()

### Misc options
if ( NOT BUILD_SUBPROJECT )
  option(BUILD_SHARED_LIBS
    "Build shared libraries" OFF)
  if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Choose the type of build, options are None, Debug, Release, RelWithDebInfo and MinSizeRel." FORCE)
  endif(NOT CMAKE_BUILD_TYPE)
endif()

set(hdrs
  include/libhqr.h
  include/libhqr_internal.h
  include/libhqr_queue.h
)
set(srcs
  # Low level tree functions
  src/low_flat.c
  src/low_binary.c
  src/low_fibonacci.c
  src/low_greedy.c
  src/low_greedy1p.c
  src/low_adaptiv.c
  # High level tree functions
  src/high_flat.c
  src/high_binary.c
  src/high_fibonacci.c
  src/high_greedy.c
  # Direct access tree functions
  src/systolic.c
  src/svd.c
  src/hqr.c
  src/tphqr.c
  src/tshqr.c
  src/mtxtree.c
  # Others
  src/check.c
  src/gendot.c
  src/gensvg.c
  src/print.c
  src/queue.c
)

include_directories(include)
add_library(hqr ${srcs})
set_property(TARGET hqr PROPERTY INSTALL_NAME_DIR "${CMAKE_INSTALL_PREFIX}/lib")

target_link_libraries( hqr m )

###############################################################################
# Executables and Tests #
#########################
enable_testing()
include(CTest)

add_subdirectory(testings)

###############################################################################
# Installation
#
install(FILES
  include/libhqr.h
  DESTINATION include )

install(TARGETS hqr
  RUNTIME DESTINATION bin
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib)

###############################################################################
# Config files (pkg_config, hqr_env.sh)
#
generate_hqr_pkgconfig_file()
generate_env_file()

#-- Add a custom target to generate tags
add_custom_target (tags
  COMMAND "git ls-files | xargs etags" )
