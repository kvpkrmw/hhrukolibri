cmake_minimum_required(VERSION 3.16)

project(xorfile LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(xorfile main.cpp
    config.h config.cpp
    xorfile.h xorfile.cpp)

include(GNUInstallDirs)
install(TARGETS xorfile
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
