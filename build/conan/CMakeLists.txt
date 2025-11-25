cmake_minimum_required(VERSION 3.26)
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR})
project(Conan)

set(PACKAGES_DIR "/vobs/build/packages" CACHE STRING "Output dir for packages")

if("${CONAN_PROFILE}" STREQUAL "default")
set(INSTALL_SHARED_LIBS TRUE)
endif()

include(generate)


include(packages/boost)
include(packages/stgcore_licensing)
include(packages/stgcore_uipc)
include(packages/stgcore_uxi)
include(packages/stgcore_ssh)
include(packages/stgcore_build_utils)
include(packages/stgcore_common_utils)
include(packages/stgcore_faproc)
include(packages/stgcore_program_data)
include(packages/stgcore_developer)

