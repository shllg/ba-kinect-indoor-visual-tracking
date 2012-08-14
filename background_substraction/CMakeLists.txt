QT4_WRAP_CPP(moc_sources
   BackgroundSubstraction.h
   RGBSubstractor.h
   BWSubstractor.h
   AdvancedRGBSubstractor.h
   AdvancedBWSubtractor.h
   MainWindow.h
)

#QT4_WRAP_UI(uic_sources
#  RawImagesWindow.ui
#)

INCLUDE_DIRECTORIES(${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

SET(background_substraction_sources ${moc_sources} #${uic_sources}
   main.cpp
   BackgroundSubstraction.cpp BackgroundSubstraction.h
   RGBSubstractor.cpp RGBSubstractor.h
   BWSubstractor.cpp BWSubstractor.h
   AdvancedRGBSubstractor.cpp AdvancedRGBSubstractor.h
   AdvancedBWSubtractor.cpp AdvancedBWSubtractor.h
   MainWindow.cpp MainWindow.h
)


NESTK_ADD_EXECUTABLE(background_substraction ${background_substraction_sources})
  
# last thing we have to do is to tell CMake what libraries our executable needs,
# luckily FIND_PACKAGE prepared QT_LIBRARIES variable for us:
TARGET_LINK_LIBRARIES( background_substraction ${QT_LIBRARIES} nestk )
