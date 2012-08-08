#include "BackgroundSubstraction.h"

#include <iostream>
using namespace std;

#include <cv.h>


// ===========================================
// constructor
// ===========================================
BackgroundSubstraction::BackgroundSubstraction(QObject *parent) {
   cout << "> BackgroundSubstraction started" << endl;
   initialize();
}

// ===========================================
// Initializing method
// ===========================================
void BackgroundSubstraction::initialize() {  
   // create window
   p_mainWindow = new MainWindow();
   p_mainWindow->show();
   
   namedWindow("color");
   
   p_kinectThread = new KinectThread();
   p_kinectThread->setMainWindow(p_mainWindow);
   p_kinectThread->start();
   connect(p_kinectThread, SIGNAL(updatedImageData()), p_mainWindow, SLOT(slotNewImageData()));
}


// ===========================================
// destructor
// ===========================================
BackgroundSubstraction::~BackgroundSubstraction() {
   
}



// //////////////////////////////////////////////////////////////////
// //////////////////////////////////////////////////////////////////
// //////////////////////////////////////////////////////////////////


// ===========================================
// Initializing method
// ===========================================
void KinectThread::initialize() {
   p_freenectGrabber = new FreenectGrabber();
   p_freenectGrabber->connectToDevice();
   p_freenectGrabber->start();
	p_freenectGrabber->setTiltAngle(0);
   
   receiveImages();
}


// ===========================================
// reads the images from the kinect device
// ===========================================
void KinectThread::receiveImages() { 
   // initialize rgb processor
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   // config and first frame
   float start_frame_counter = 0.0f;
   float max_start_frames = 100.0f;
   p_freenectGrabber->waitForNextFrame();
   p_freenectGrabber->copyImageTo(m_currentFrame);
   processor.processImage(m_currentFrame);
   IplImage iplFrame = (IplImage) m_currentFrame.rgbRef();
   
   // initialize substractor with first image frame
   m_rgbSubstractor.initialize(&iplFrame);
   
   // make background accumulation
   //cout << "Accuulate statistics for background image..." << endl;
   //cout << "Stats: starting..." << flush;
   //for(; start_frame_counter < max_start_frames; start_frame_counter++) {
   //   cout << "\rDone: " << (int)(start_frame_counter * 100 / max_start_frames) << "\%                         \r" << flush;
   //             
   //   p_freenectGrabber->waitForNextFrame();
   //   p_freenectGrabber->copyImageTo(m_currentFrame);
   //   processor.processImage(m_currentFrame);
   //   iplFrame = (IplImage) m_currentFrame.rgbRef();
   //   m_rgbSubstractor.accumulateBackground(&iplFrame);
   //}            
   //cout << "\rDone: finished..." << flush;
   //cout << endl;
   
   // create background models
   IplImage * iMask = cvCreateImage(cvGetSize(&iplFrame), IPL_DEPTH_8U, 1);
   IplImage * resultImage = cvCreateImage(cvGetSize(&iplFrame), iplFrame.depth, iplFrame.nChannels);
   int createModel = 0;
   
   // application loop
   while(true) {
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      iplFrame = (IplImage) m_currentFrame.rgbRef();
      
      // background accumulation
      if(p_mainWindow->createBackground()) {
         start_frame_counter = 0.0f;
         p_mainWindow->setCreateBackground(false);
         m_rgbSubstractor.resetImages();
      }
      if(start_frame_counter < max_start_frames) {
         m_rgbSubstractor.accumulateBackground(&iplFrame);
         p_mainWindow->updateBackgroundCreateStatus((int)(start_frame_counter * 100 / max_start_frames) + 1);     
       
         //increment
         start_frame_counter += 1.0;
         createModel = 1;
      } else if(createModel) {
         createModel = 0;
         m_rgbSubstractor.createBackgroundModels();
      }
      
      cvSet(resultImage, CV_RGB(0,0,0));
      m_rgbSubstractor.backgroundDifference(&iplFrame, iMask);
      cvCopy(&iplFrame, resultImage, iMask);
      
      // view
      cv::Mat3b colorImg(&iplFrame);
      cv::Mat3b resImg(resultImage);  
      p_mainWindow->updateImage1Mat3b(colorImg);   
      p_mainWindow->updateImage2Mat3b(resImg); 
      emit updatedImageData();  
      
		//unsigned char c = (cv::waitKey(10) & 0xff);
      cv::waitKey(10);
   }  
}

// ===========================================
// 
// ===========================================
void KinectThread::run() {
   initialize();
   exec();
}

