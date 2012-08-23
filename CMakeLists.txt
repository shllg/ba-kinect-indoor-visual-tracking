#
# TODO: description
#
cmake_minimum_required(VERSION 2.6)

PROJECT(ba_sascha_hillig)

set(CMAKE_BUILD_TYPE Debug) # define as debug mode

SET(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)
SET(LIBRARY_OUTPUT_PATH ${CMAKE_BINARY_DIR}/lib)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}" )

ADD_DEFINITIONS( -Wall )

SET(NESTK_USE_FREENECT 1)
SET(NESTK_USE_OPENNI 1)


# #################################
# add nestk
ADD_SUBDIRECTORY(nestk)
## nestk/UseNestk.cmake.in defines variable to use nestk.
## It itself includes nestk/deps/cmake/UseEmbeddedNestkDeps.cmake that
## contains most of the cmake find packages commands.
INCLUDE("${nestk_BINARY_DIR}/UseEmbeddedNestk.cmake")


# #################################
# add qt
FIND_PACKAGE(Qt4 REQUIRED)
INCLUDE( ${QT_USE_FILE} )
#SET( QT_USE_QT3SUPPORT TRUE )   
#SET( QT_USE_QTXML TRUE )
  

# #################################
# include binaries and sources

# we need this to be able to include headers produced by uic in our code
# (CMAKE_BINARY_DIR holds a path to the build directory, while INCLUDE_DIRECTORIES() works just like INCLUDEPATH from qmake)
INCLUDE_DIRECTORIES( ${CMAKE_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR} )
  

# #################################
# include sub projects

# add tracking
ADD_SUBDIRECTORY(algorithm_tester)
# add background substraction
ADD_SUBDIRECTORY(background_substraction)
# add tracking
ADD_SUBDIRECTORY(tracking)
# add tracking
ADD_SUBDIRECTORY(desk_finder_proto)

