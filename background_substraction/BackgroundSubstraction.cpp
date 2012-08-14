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
   float start_frame_counter = 100.0f;
   float max_start_frames = 100.0f;
   int u_acc_frames_at = 100;
   int c_s_e_at = 5000;
   int createModel = 0;
   WindowShowMode mode = COLOR;
   
   // initialize rgb processor
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   // config and first frame
   p_freenectGrabber->waitForNextFrame();
   p_freenectGrabber->copyImageTo(m_currentFrame);
   processor.processImage(m_currentFrame);
   IplImage iplFrame_color = (IplImage) m_currentFrame.rgbRef();
   IplImage iplFrame_depth = (IplImage) m_currentFrame.depthRef();
   
   // set mask images
   IplImage * iMaskLeft = cvCreateImage(cvGetSize(&iplFrame_color), IPL_DEPTH_8U, 1);
   IplImage * iMaskRight = cvCreateImage(cvGetSize(&iplFrame_color), IPL_DEPTH_8U, 1);
   
   // create background models
   m_rgbSubstractor.initialize(&iplFrame_color);
   m_bwSubstractor.initialize(&iplFrame_depth);
   m_advancedYUVSubstractor.initialize(&iplFrame_color);
   m_advancedBWSubtractor.initialize(&iplFrame_depth);
   
   
   // application loop
   while(!m_shouldExit) {
      // get next frame
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      if(p_mainWindow)
         mode = p_mainWindow->windowMode();
      
      // get images
      iplFrame_color = (IplImage) m_currentFrame.rgbRef();
      iplFrame_depth = (IplImage) m_currentFrame.depthRef();
      
      
      // background accumulation
      if(p_mainWindow->createBackground()) {             // if GUI told to recreate images
         start_frame_counter = 0.0f;
         frameCount = 0;
         p_mainWindow->setCreateBackground(false);
         
         // reset models
         m_rgbSubstractor.resetImages();
         m_bwSubstractor.resetImages();
         // TODO: reset advanced rgb 
         // TODO: reset advanced bw 
      }
      if(start_frame_counter < max_start_frames) {
         m_rgbSubstractor.accumulateBackground(&iplFrame_color);
         m_bwSubstractor.accumulateBackground(&iplFrame_depth);
         m_advancedYUVSubstractor.accumulateBackground(&iplFrame_color);  
         m_advancedBWSubtractor.accumulateBackground(&iplFrame_depth);
       
         //increment
         p_mainWindow->updateBackgroundCreateStatus((int)(start_frame_counter * 100 / max_start_frames) + 1);  // set GUI 
         start_frame_counter += 1.0;
         createModel = 1;
      } else if(createModel) {
         createModel = 0;
         m_rgbSubstractor.createBackgroundModels();
         m_bwSubstractor.createBackgroundModels();
         m_advancedYUVSubstractor.clearStaleEntries();
         m_advancedBWSubtractor.clearStaleEntries();
      }
      
      
      // set advanced adjustments
      if(p_mainWindow) {
         m_advancedYUVSubstractor.setMaxMod(0, p_mainWindow->advMaxMod1());
         m_advancedYUVSubstractor.setMaxMod(1, p_mainWindow->advMaxMod2());
         m_advancedYUVSubstractor.setMaxMod(2, p_mainWindow->advMaxMod3());  
         m_advancedYUVSubstractor.setMinMod(0, p_mainWindow->advMinMod1());
         m_advancedYUVSubstractor.setMinMod(1, p_mainWindow->advMinMod2());
         m_advancedYUVSubstractor.setMinMod(2, p_mainWindow->advMinMod3());   
         
         m_advancedBWSubtractor.setMaxMod(p_mainWindow->advDepthMaxMod());
         m_advancedBWSubtractor.setMinMod(p_mainWindow->advDepthMinMod());
         
         u_acc_frames_at = p_mainWindow->advRepeatUpdate();    
         c_s_e_at = p_mainWindow->advRepeatClear(); 
      }
      

      // YUV color - reaccumulate & clear
      if((mode == COLOR || mode == JUST_ADVANCED) && 
         u_acc_frames_at > 0 && frameCount % u_acc_frames_at == 0)
         m_advancedYUVSubstractor.accumulateBackground(&iplFrame_color);
      if((mode == COLOR || mode == JUST_ADVANCED) &&
         c_s_e_at > 0 && frameCount % c_s_e_at == 0)
         m_advancedYUVSubstractor.clearStaleEntries();
      // YUV bw - reaccumulate & clear
      // TODO: reaccumulate and clear bw
      if((mode == BLACK_WHITE || mode == JUST_ADVANCED) && 
         u_acc_frames_at > 0 && frameCount % u_acc_frames_at == 0)
         m_advancedBWSubtractor.accumulateBackground(&iplFrame_depth);
      if((mode == BLACK_WHITE || mode == JUST_ADVANCED) &&
         c_s_e_at > 0 && frameCount % c_s_e_at == 0)
         m_advancedBWSubtractor.clearStaleEntries();
      
      
      // reset frame count
      if(frameCount >= 4000) {
         frameCount = 0;
      }
      
      
      // background difference
      switch(mode) {
         case COLOR:
            m_rgbSubstractor.backgroundDifference(&iplFrame_color, iMaskLeft);
            m_advancedYUVSubstractor.backgroundDifference(&iplFrame_color, iMaskRight);         
            break;
         case BLACK_WHITE:
            m_bwSubstractor.backgroundDifference(&iplFrame_depth, iMaskLeft);
            m_advancedBWSubtractor.backgroundDifference(&iplFrame_depth, iMaskRight); 
            break;
         case JUST_SIMPLE:
            m_rgbSubstractor.backgroundDifference(&iplFrame_color, iMaskLeft);
            m_bwSubstractor.backgroundDifference(&iplFrame_depth, iMaskRight);
            break;
         case JUST_ADVANCED:
            m_advancedYUVSubstractor.backgroundDifference(&iplFrame_color, iMaskLeft);
            m_advancedBWSubtractor.backgroundDifference(&iplFrame_depth, iMaskRight);
            break;
         default:
            m_rgbSubstractor.backgroundDifference(&iplFrame_color, iMaskLeft);
            m_advancedYUVSubstractor.backgroundDifference(&iplFrame_color, iMaskRight);
            break;
      }      
      
      
      // clear mask images
      connectedComponents(iMaskLeft);
      connectedComponents(iMaskRight);
      
      // view
      if(mode == BLACK_WHITE) {
         cv::Mat_<double> topLeft(&iplFrame_depth);
         p_mainWindow->updateImage1(topLeft); 
      } else {
         cv::Mat3b topLeft(&iplFrame_color);
         p_mainWindow->updateImage1(topLeft); 
      }
       
      if(mode == COLOR) {
         cv::Mat3b topRight(&iplFrame_color);  
         p_mainWindow->updateImage3(topRight);
      } else {
         cv::Mat_<double> topRight(&iplFrame_depth);  
         p_mainWindow->updateImage3(topRight);
      }  
      
      cv::Mat_<double> bottomLeft(iMaskLeft);
      p_mainWindow->updateImage2(bottomLeft); 
      
      cv::Mat_<double> bottomRight(iMaskRight);
      p_mainWindow->updateImage4(bottomRight);  
      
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

// ===========================================
// 
// ===========================================
void KinectThread::connectedComponents(IplImage *mask, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {
   //static CvMemStorage * mem_storage = NULL;
   //static CvSeq * contours = NULL;
   
   int close_itr = 1; // TODO: this value is important for noise reduction
   
   // clean up raw mask
	cvMorphologyEx( mask, mask, NULL, NULL, MORPH_OPEN, close_itr );
	cvMorphologyEx( mask, mask, NULL, NULL, MORPH_OPEN, close_itr );   
}


