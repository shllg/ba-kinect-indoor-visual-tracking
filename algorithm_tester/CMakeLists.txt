QT4_WRAP_CPP(moc_sources
   AlgorithmTester.h
   RGBSubtractor.h
   BWSubtractor.h
   AdvancedYUVSubtractor.h
   AdvancedBWSubtractor.h
)

#QT4_WRAP_UI(uic_sources
#  RawImagesWindow.ui
#)

INCLUDE_DIRECTORIES(${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

SET(algorithm_tester_sources ${moc_sources} #${uic_sources}
   main.cpp
   AlgorithmTester.cpp AlgorithmTester.h
   RGBSubtractor.cpp RGBSubtractor.h
   BWSubtractor.cpp BWSubtractor.h
   AdvancedYUVSubtractor.cpp AdvancedYUVSubtractor.h
   AdvancedBWSubtractor.cpp AdvancedBWSubtractor.h
)


NESTK_ADD_EXECUTABLE(algorithm_tester ${algorithm_tester_sources})
  
# last thing we have to do is to tell CMake what libraries our executable needs,
# luckily FIND_PACKAGE prepared QT_LIBRARIES variable for us:
TARGET_LINK_LIBRARIES( algorithm_tester ${QT_LIBRARIES} nestk )
