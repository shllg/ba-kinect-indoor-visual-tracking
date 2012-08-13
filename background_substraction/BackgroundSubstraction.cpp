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
   if(p_kinectThread) {
      p_kinectThread->setShouldExit();
      p_kinectThread->exit(0);
   }
   while(p_kinectThread->isRunning());             // wait for kinect thread to finish

   delete p_kinectThread;
   delete p_mainWindow;
}



// //////////////////////////////////////////////////////////////////
// //////////////////////////////////////////////////////////////////
// //////////////////////////////////////////////////////////////////

// ===========================================
// constructor
// ===========================================
KinectThread::KinectThread(QObject *parent) {
   m_shouldExit = false;   
}

// ===========================================
// destructor
// ===========================================
KinectThread::~KinectThread() {
   if(p_freenectGrabber) {
      p_freenectGrabber->setShouldExit();
      p_freenectGrabber->exit(0);
   }
   while(p_freenectGrabber->isRunning());             // wait for grabber thread to finish
   
   p_mainWindow = 0;
   p_freenectGrabber = 0;
}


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
   int frameCount = 0;
   bool firstRun = true;
   float start_frame_counter = 100.0f;
   float max_start_frames = 100.0f;
   int u_acc_frames_at = 500;
   int c_s_e_at = 5000;
   
   // initialize rgb processor
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   // config and first frame
   p_freenectGrabber->waitForNextFrame();
   p_freenectGrabber->copyImageTo(m_currentFrame);
   processor.processImage(m_currentFrame);
   IplImage iplFrame = (IplImage) m_currentFrame.rgbRef();
   
   // create background models
   m_rgbSubstractor.initialize(&iplFrame);
   m_advancedRgbSubstractor.initialize(&iplFrame);
   IplImage * iMask = cvCreateImage(cvGetSize(&iplFrame), IPL_DEPTH_8U, 1);
   IplImage * iMaskAdvanced = cvCreateImage(cvGetSize(&iplFrame), IPL_DEPTH_8U, 1);
   IplImage * resultImage = cvCreateImage(cvGetSize(&iplFrame), IPL_DEPTH_8U, 1);
   IplImage * resultImageAdvanced = cvCreateImage(cvGetSize(&iplFrame), IPL_DEPTH_8U, 1);
   int createModel = 0;
   
   // application loop
   while(!m_shouldExit) {
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      iplFrame = (IplImage) m_currentFrame.rgbRef();
      
      // background accumulation
      if(p_mainWindow->createBackground()) {
         start_frame_counter = 0.0f;
         frameCount = 0;
         firstRun = true;
         p_mainWindow->setCreateBackground(false);
         m_rgbSubstractor.resetImages();
      }
      if(start_frame_counter < max_start_frames) {
         m_rgbSubstractor.accumulateBackground(&iplFrame);
         m_advancedRgbSubstractor.accumulateBackground(&iplFrame);
         p_mainWindow->updateBackgroundCreateStatus((int)(start_frame_counter * 100 / max_start_frames) + 1);     
       
         //increment
         start_frame_counter += 1.0;
         createModel = 1;
      } else if(createModel) {
         createModel = 0;
         m_rgbSubstractor.createBackgroundModels();
         m_advancedRgbSubstractor.clearStaleEntries();
         firstRun = false;
      }
      if(frameCount % u_acc_frames_at == 0) {
         m_advancedRgbSubstractor.accumulateBackground(&iplFrame);
      }
      if(frameCount % c_s_e_at == 0) {
         m_advancedRgbSubstractor.clearStaleEntries();
         frameCount = 0;
      }
      
      // set advanced adjustments
      if(p_mainWindow) {
         m_advancedRgbSubstractor.setMaxMod(0, p_mainWindow->advMaxMod1());
         m_advancedRgbSubstractor.setMaxMod(1, p_mainWindow->advMaxMod2());
         m_advancedRgbSubstractor.setMaxMod(2, p_mainWindow->advMaxMod3());  
         m_advancedRgbSubstractor.setMinMod(0, p_mainWindow->advMinMod1());
         m_advancedRgbSubstractor.setMinMod(1, p_mainWindow->advMinMod2());
         m_advancedRgbSubstractor.setMinMod(2, p_mainWindow->advMinMod3());         
      }
      
      
      // background difference
      m_rgbSubstractor.backgroundDifference(&iplFrame, iMask);
      m_advancedRgbSubstractor.backgroundDifference(&iplFrame, iMaskAdvanced);
      cvSet(resultImage, cvScalar(1));
      cvSet(resultImage, cvScalar(255), iMask);
      //cvSet(resultImageAdvanced, cvScalar(1));
      //cvSet(resultImageAdvanced, cvScalar(255), iMaskAdvanced);
      
      // view
      cv::Mat3b colorImgRGB(&iplFrame);
      cv::Mat3b colorImgAdvancedRGB(&iplFrame);  
      cv::Mat_<double> maskImgRGB(resultImage);
      //cv::Mat_<double> maskImgAdvancedRGB(resultImageAdvanced);
      cv::Mat_<double> maskImgAdvancedRGB(iMaskAdvanced);
      p_mainWindow->updateImage1(colorImgRGB);  
      p_mainWindow->updateImage3(colorImgAdvancedRGB);  
      p_mainWindow->updateImage2(maskImgRGB); 
      p_mainWindow->updateImage4(maskImgAdvancedRGB);   
      emit updatedImageData();  
      
      // finish loop
      frameCount++;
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

