#
# This is the main CMake configuration file.
#
# This project is part of the bachelor thesis by Sascha Hillig.
#
# Title: 
# "Plattformevaluation der Microsoft Kinect zur Personenerfassung in geschlossenen Räumen für die Ermittlung von freien Arbeitsplätzen, inklusive einer Prototyp-Server-Applikation, im Zusammenhang mit dem iLibrary-Projekt der TH Wildau [FH]."
#
# The project is parted in multiple applications. All applications 
# are steps to the final application desk_finder_proto. If you want
# to check out single parts of this work you may want to have a look
# on those applications. Otherwise if you are just interested in the
# result have look on the prototype application.
#
# Attention: all included programs are in test or alpha state. There
# are no application ment for beta state or production mode.
#
# Author: Sascha Hillig
# Email: email@wonderweblabs.io
# 
cmake_minimum_required(VERSION 2.6)

PROJECT(ba_sascha_hillig)

#set(CMAKE_BUILD_TYPE Debug) # define as debug mode

SET(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)
SET(LIBRARY_OUTPUT_PATH ${CMAKE_BINARY_DIR}/lib)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}" )

ADD_DEFINITIONS( -Wall )                        # swith these two lines to
#ADD_DEFINITIONS( -Wall -DQT_NO_DEBUG_OUTPUT)   # disable debugging messages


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

# Tracking:
# This program runs only a single algorithm a the time.
ADD_SUBDIRECTORY(algorithm_tester)
# BackgroundSubtraction:
# Implements the four algorithms > development application for the algorithms
ADD_SUBDIRECTORY(background_substraction)
# Tracking:
# Implement basic contours and tracking > development application for basic tracking
ADD_SUBDIRECTORY(tracking)
# Prototyp application:
ADD_SUBDIRECTORY(desk_finder_proto)

