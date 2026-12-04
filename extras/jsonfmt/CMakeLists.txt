##****************************************************************************
## Copyright © 2026 Jan Erik Breimo. All rights reserved.
## Created by Jan Erik Breimo on 2026-12-04.
##
## This file is distributed under the Zero-Clause BSD License.
## License text is included with the source distribution.
##****************************************************************************
cmake_minimum_required(VERSION 3.16)
project(jsonfmt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_executable(jsonfmt
    jsonfmt.cpp
    )

target_link_libraries(jsonfmt
    Yson::Yson
    )
