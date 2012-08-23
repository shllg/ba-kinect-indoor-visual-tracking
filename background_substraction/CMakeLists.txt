QT4_WRAP_CPP(moc_sources
   BackgroundSubtraction.h
   RGBSubtractor.h
   BWSubtractor.h
   AdvancedYUVSubtractor.h
   AdvancedBWSubtractor.h
   MainWindow.h
)

#QT4_WRAP_UI(uic_sources
#  RawImagesWindow.ui
#)

INCLUDE_DIRECTORIES(${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

SET(background_subtraction_sources ${moc_sources} #${uic_sources}
   main.cpp
   BackgroundSubtraction.cpp BackgroundSubtraction.h
   RGBSubtractor.cpp RGBSubtractor.h
   BWSubtractor.cpp BWSubtractor.h
   AdvancedYUVSubtractor.cpp AdvancedYUVSubtractor.h
   AdvancedBWSubtractor.cpp AdvancedBWSubtractor.h
   MainWindow.cpp MainWindow.h
)


NESTK_ADD_EXECUTABLE(background_subtraction ${background_subtraction_sources})
  
# last thing we have to do is to tell CMake what libraries our executable needs,
# luckily FIND_PACKAGE prepared QT_LIBRARIES variable for us:
TARGET_LINK_LIBRARIES( background_subtraction ${QT_LIBRARIES} nestk )
