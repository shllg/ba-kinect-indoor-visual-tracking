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
   receiveImages();
}

// ===========================================
// Initializing method
// ===========================================
void BackgroundSubstraction::initialize() {

   p_freenectGrabber = new FreenectGrabber();
   p_freenectGrabber->connectToDevice();
   p_freenectGrabber->start();
	p_freenectGrabber->setTiltAngle(0);
   
   namedWindow("color");
  
   // create window
   p_mainWindow = new MainWindow();
   p_mainWindow->show();
}


// ===========================================
// destructor
// ===========================================
BackgroundSubstraction::~BackgroundSubstraction() {
   delete p_freenectGrabber;
}


// ===========================================
// reads the images from the kinect device
// ===========================================
void BackgroundSubstraction::receiveImages() { 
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
   cout << "Accumulate statistics for background image..." << endl;
   cout << "Status: starting..." << flush;
   for(; start_frame_counter < max_start_frames; start_frame_counter++) {
      cout << "\rDone: " << (int)(start_frame_counter * 100 / max_start_frames) << "\%                         \r" << flush;
      
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      iplFrame = (IplImage) m_currentFrame.rgbRef();
      m_rgbSubstractor.accumulateBackground(&iplFrame);
   }
   cout << "\rDone: finished..." << flush;
   cout << endl;
   
   // create background models
   m_rgbSubstractor.createBackgroundModels();
   IplImage * iMask = cvCreateImage(cvGetSize(&iplFrame), IPL_DEPTH_8U, 1);
   IplImage * resultImage = cvCreateImage(cvGetSize(&iplFrame), iplFrame.depth, iplFrame.nChannels);
   
   // application loop
   while(true) {
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      iplFrame = (IplImage) m_currentFrame.rgbRef();
      
      cvSet(resultImage, CV_RGB(0,0,0));
      m_rgbSubstractor.backgroundDifference(&iplFrame, iMask);
      cvCopy(&iplFrame, resultImage, iMask);
      
      // view
      cv::Mat3b colorImg(&iplFrame);
      cv::Mat3b resImg(resultImage);  
      p_mainWindow->updateImage1Mat3b(colorImg);   
      p_mainWindow->updateImage2Mat3b(resImg);   
      
		//unsigned char c = (cv::waitKey(10) & 0xff);
      cv::waitKey(10);
   }  
}

