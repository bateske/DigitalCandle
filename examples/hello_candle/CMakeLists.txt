cmake_minimum_required(VERSION 3.16)

# Pick up the candle SDK from this repository. In your own project, use the
# component manager instead (see docs/getting-started.md).
set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/../../components")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(hello_candle)
