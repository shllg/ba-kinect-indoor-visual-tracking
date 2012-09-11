# All header files need to be listed here
QT4_WRAP_CPP(moc_sources
   AdvancedBWSubtractor.h
   AdvancedYUVSubtractor.h
   DeskFinder.h
   DFApiHandler.h
   DFApiJsonFileWriter.h
   DFApiProtocol.h
   DFApplicationWindow.h
   DFConfiguration.h
   DFTrackingThread.h
)

INCLUDE_DIRECTORIES(${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

# All files need to be listed here
SET(desk_finder_proto_sources ${moc_sources} #${uic_sources}
   main.cpp
   DFApiProtocol.h
   AdvancedBWSubtractor.cpp AdvancedBWSubtractor.h
   AdvancedYUVSubtractor.cpp AdvancedYUVSubtractor.h
   DeskFinder.cpp DeskFinder.h
   DFApiHandler.cpp DFApiHandler.h
   DFApiJsonFileWriter.cpp DFApiJsonFileWriter.h
   DFApplicationWindow.cpp DFApplicationWindow.h
   DFConfiguration.cpp DFConfiguration.h
   DFTrackingThread.cpp DFTrackingThread.h
)


NESTK_ADD_EXECUTABLE(desk_finder_proto ${desk_finder_proto_sources})
  
# last thing we have to do is to tell CMake what libraries our executable needs,
# luckily FIND_PACKAGE prepared QT_LIBRARIES variable for us:
TARGET_LINK_LIBRARIES( desk_finder_proto ${QT_LIBRARIES} nestk ${OpenCV_LIBS})
