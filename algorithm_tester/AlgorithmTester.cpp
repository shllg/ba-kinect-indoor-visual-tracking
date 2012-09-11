/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

#include "AlgorithmTester.h"

#include <iostream>
using namespace std;

#include <QTime>
#include <cv.h>


// ===========================================
// constructor
// ===========================================
AlgorithmTester::AlgorithmTester(QObject *parent) {
   cout << "> AlgorithmTester started" << endl;
   initialize();
}

// ===========================================
// Initializing method
// ===========================================
void AlgorithmTester::initialize() {  
   // create window
   namedWindow("source");
   namedWindow("result");
   namedWindow("result_contours");
   
   // initialize grabber
   p_freenectGrabber = new FreenectGrabber();
   p_freenectGrabber->connectToDevice();
   p_freenectGrabber->start();
	p_freenectGrabber->setTiltAngle(0);
   
   // start receiving images
   receiveImages();
}


// ===========================================
// destructor
// ===========================================
AlgorithmTester::~AlgorithmTester() {
   if(p_freenectGrabber) {
      p_freenectGrabber->setShouldExit();
      p_freenectGrabber->exit(0);
   }
   while(p_freenectGrabber->isRunning());
   p_freenectGrabber = 0; 
}


// ===========================================
// reads the images from the kinect device
// ===========================================
void AlgorithmTester::receiveImages() {    
   int frameCount = 0;
   float start_frame_counter = 0.0f;
   float max_start_frames = 500.0f;
   int u_acc_frames_at = 1000;
   int c_s_e_at = 5000;
   int createModel = 0;
   int time_difference = 0;
   
   double avg_count = 0.0;
   double fps = 0.0;
   QTime time;
      
   // initialize rgb processor
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   // config and first frame
   p_freenectGrabber->waitForNextFrame();
   p_freenectGrabber->copyImageTo(m_currentFrame);
   processor.processImage(m_currentFrame);
#if USE_ALGORITHM == 0
   IplImage iplFrame = (IplImage) m_currentFrame.rgbRef();
#endif
#if USE_ALGORITHM == 1
   IplImage iplFrame = (IplImage) m_currentFrame.depthRef();
#endif
#if USE_ALGORITHM == 2
   IplImage iplFrame = (IplImage) m_currentFrame.rgbRef();
#endif
#if USE_ALGORITHM == 3
   IplImage iplFrame = (IplImage) m_currentFrame.depthRef();
#endif
   
   
   // set mask images
   IplImage * iMask = cvCreateImage(cvGetSize(&iplFrame), IPL_DEPTH_8U, 1);
   
   // create background models
#if USE_ALGORITHM == 0
   m_rgbSubtractor.initialize(&iplFrame);
#endif
#if USE_ALGORITHM == 1
   m_bwSubtractor.initialize(&iplFrame);
#endif
#if USE_ALGORITHM == 2
   m_advancedYUVSubtractor.initialize(&iplFrame);
#endif
#if USE_ALGORITHM == 3
   m_advancedBWSubtractor.initialize(&iplFrame);
#endif
   
   
   // application loop
   time.start();
   while(true) {
      // get next frame
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      
      // get images
#if USE_ALGORITHM == 0
      iplFrame = (IplImage) m_currentFrame.rgbRef();
#endif
#if USE_ALGORITHM == 1
      iplFrame = (IplImage) m_currentFrame.depthRef();
#endif
#if USE_ALGORITHM == 2
      iplFrame = (IplImage) m_currentFrame.rgbRef();
#endif
#if USE_ALGORITHM == 3
      iplFrame = (IplImage) m_currentFrame.depthRef();
#endif      
      
      // background accumulation
      if(start_frame_counter == 0.0f) {
         frameCount = 0;
         
         // reset models
#if USE_ALGORITHM == 0
         m_rgbSubtractor.resetImages();
#endif
#if USE_ALGORITHM == 1
         m_bwSubtractor.resetImages();
#endif
      }
      if(start_frame_counter < max_start_frames) {
#if USE_ALGORITHM == 0
         m_rgbSubtractor.accumulateBackground(&iplFrame);
#endif
#if USE_ALGORITHM == 1
         m_bwSubtractor.accumulateBackground(&iplFrame);
#endif
#if USE_ALGORITHM == 2
         m_advancedYUVSubtractor.accumulateBackground(&iplFrame);
#endif
#if USE_ALGORITHM == 3
         m_advancedBWSubtractor.accumulateBackground(&iplFrame);
#endif
         
         //increment
         start_frame_counter += 1.0;
         createModel = 1;
      } else if(createModel) {
         createModel = 0;
#if USE_ALGORITHM == 0
         m_rgbSubtractor.createBackgroundModels();
#endif
#if USE_ALGORITHM == 1
         m_bwSubtractor.createBackgroundModels();
#endif
#if USE_ALGORITHM == 2
         m_advancedYUVSubtractor.clearStaleEntries();
         m_advancedYUVSubtractor.setMaxMod(0, 10);
         m_advancedYUVSubtractor.setMaxMod(1, 1);
         m_advancedYUVSubtractor.setMaxMod(2, 1);  
         m_advancedYUVSubtractor.setMinMod(0, 3);
         m_advancedYUVSubtractor.setMinMod(1, 1);
         m_advancedYUVSubtractor.setMinMod(2, 1);   
#endif
#if USE_ALGORITHM == 3
         m_advancedBWSubtractor.clearStaleEntries();
         m_advancedBWSubtractor.setMaxMod(10);
         m_advancedBWSubtractor.setMinMod(3);
#endif
      }
      

      // YUV color - reaccumulate & clear
#if USE_ALGORITHM == 2
      if(u_acc_frames_at > 0 && frameCount % u_acc_frames_at == 0)
         m_advancedYUVSubtractor.accumulateBackground(&iplFrame);
      if(c_s_e_at > 0 && frameCount % c_s_e_at == 0)
         m_advancedYUVSubtractor.clearStaleEntries();
#endif
      // YUV bw - reaccumulate & clear
#if USE_ALGORITHM == 3
      if(u_acc_frames_at > 0 && frameCount % u_acc_frames_at == 0)
         m_advancedBWSubtractor.accumulateBackground(&iplFrame);
      if(c_s_e_at > 0 && frameCount % c_s_e_at == 0)
         m_advancedBWSubtractor.clearStaleEntries();
#endif
      
      
      // reset frame count
      if(frameCount >= 4000) {
         frameCount = 0;
      }
      
#if USE_ALGORITHM == 0
      m_rgbSubtractor.backgroundDifference(&iplFrame, iMask);
      cv::Mat3b source(&iplFrame);
      cv::Mat_<double> target(iMask);
#endif
#if USE_ALGORITHM == 1
      m_bwSubtractor.backgroundDifference(&iplFrame, iMask);
      cv::Mat_<double> source(&iplFrame);
      cv::Mat_<double> target(iMask);
#endif
#if USE_ALGORITHM == 2
      m_advancedYUVSubtractor.backgroundDifference(&iplFrame, iMask);
      cv::Mat3b source(&iplFrame);
      cv::Mat_<double> target(iMask);
      
      // make contours result
	   cvMorphologyEx( iMask, iMask, NULL, NULL, MORPH_OPEN, 1 );
	   cvMorphologyEx( iMask, iMask, NULL, NULL, MORPH_OPEN, 1 );
      cv::Mat_<double> target_contours(iMask);   
      imshow("result_contours", target_contours);   
#endif
#if USE_ALGORITHM == 3
      m_advancedBWSubtractor.backgroundDifference(&iplFrame, iMask);
      cv::Mat_<double> source(&iplFrame);
      cv::Mat_<double> target(iMask);
#endif
      
      imshow("source", source);
      imshow("result", target);

      // set fps
      time_difference = time.elapsed();
      avg_count = avg_count*0.8 + time_difference*0.2;
      fps = 1000 / avg_count;
      cout << "FPS: " << fps << endl;
      time.restart();
      
      // finish loop
      frameCount++;
      cv::waitKey(10);
   }  
}

