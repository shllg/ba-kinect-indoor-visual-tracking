QT4_WRAP_CPP(moc_sources
   Tracking.h
   AdvancedYUVSubtractor.h
   AdvancedBWSubtractor.h
   MainWindow.h
)

INCLUDE_DIRECTORIES(${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

SET(tracking_sources ${moc_sources} #${uic_sources}
   main.cpp
   Tracking.cpp Tracking.h
   AdvancedYUVSubtractor.cpp AdvancedYUVSubtractor.h
   AdvancedBWSubtractor.cpp AdvancedBWSubtractor.h
   MainWindow.cpp MainWindow.h
)


NESTK_ADD_EXECUTABLE(tracking ${tracking_sources})
  
# last thing we have to do is to tell CMake what libraries our executable needs,
# luckily FIND_PACKAGE prepared QT_LIBRARIES variable for us:
TARGET_LINK_LIBRARIES( tracking ${QT_LIBRARIES} nestk ${OpenCV_LIBS})
