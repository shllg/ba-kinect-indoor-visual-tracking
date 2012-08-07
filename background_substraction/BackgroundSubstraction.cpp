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
   
#ifdef RUN_WITH_GUI
   namedWindow("color");
   //namedWindow("depth");
   //namedWindow("depth_as_color");
   namedWindow("experiments");
#endif  
  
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
   // get images
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   int start_frame_counter = 0;
   p_freenectGrabber->waitForNextFrame();
   p_freenectGrabber->copyImageTo(m_currentFrame);
   processor.processImage(m_currentFrame);
   IplImage iplFrame = (IplImage) m_currentFrame.rgbRef();
   
   // allocate images
   allocateImages(&iplFrame);
   
   for(; start_frame_counter < 1000; start_frame_counter++) {
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      iplFrame = (IplImage) m_currentFrame.rgbRef();
      accumulateBackground(&iplFrame);
   }
   
   // create background model
   createModelsFromStats();
   IplImage * iMask = cvCreateImage(cvGetSize(&iplFrame), IPL_DEPTH_8U, 1);
   IplImage * experimental = cvCreateImage(cvGetSize(&iplFrame), iplFrame.depth, iplFrame.nChannels);
   
   // track data
   while(true) {
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      iplFrame = (IplImage) m_currentFrame.rgbRef();
      
      cvSet(experimental, CV_RGB(0,0,0));
      backgroundDifference(&iplFrame, iMask);
      cvCopy(&iplFrame, experimental, iMask);
      
      // view
#ifdef RUN_WITH_GUI
      cv::Mat3b color(&iplFrame);
      cv::Mat3b experiments(experimental);
		imshow("color", color);
		imshow("experimental", experiments);
#endif  
      
      
		//unsigned char c = (cv::waitKey(10) & 0xff);
      cv::waitKey(10);
   }
   
   // release background images
   deallocateImages();
   
   
	/*FreenectRGBDProcessor processor;
	processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   int start_frame_counter = 0;
   cv::Mat3b depth_as_color;
  
   while(true) {
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      if(start_frame_counter < 31) {
         m_currentFrame.copyTo(m_firstFrame);
         start_frame_counter++;

         IplImage f = (IplImage) m_firstFrame.rgbRef(); 
         cvSmooth(&f, &f, CV_MEDIAN, 13, 3 );
      }
      
      /////
      IplImage iplFrame = (IplImage) m_currentFrame.rgbRef();
      IplImage * out = cvCreateImage(
         cvGetSize(&iplFrame),
         iplFrame.depth,0
         iplFrame.nChannels
      );
      cvCopy(&iplFrame, out);
      
      // smooth image
      //cvSmooth(&iplFrame, out, CV_GAUSSIAN, 13, 3);
      cvSmooth(&iplFrame, out, CV_MEDIAN, 13, 3 );
      
      // change ROI
      /*int x = 200;
      int y = 200;
      int width = 300;
      int height = 300;
      int add = 150;
      cvSetImageROI(out, cvRect(x,y,width,height));
      cvAddS(out, cvScalar(add,add,add), out);
      cvResetImageROI(out);
      */
         
      
      // subtract images
      /*IplImage firstFrame = (IplImage) m_firstFrame.rgbRef();
      cvSub(out, &firstFrame, out);   
      
      
      // draw out to window      
      cv::Mat3b changed(out);
      imshow("experiments", changed);
      
      /////
      
#ifdef RUN_WITH_GUI
		imshow("color", m_currentFrame.rgb());
      //imshow_normalized("depth", m_currentFrame.depth());
		//compute_color_encoded_depth(m_currentFrame.depth(), depth_as_color);
		//imshow("depth_as_color", depth_as_color);
#endif  
      
		unsigned char c = (cv::waitKey(10) & 0xff);
      
   }*/
   
}


// ===========================================
// allocates the necessary images for 
// background frame difference
// ===========================================
void BackgroundSubstraction::allocateImages(IplImage * i) {
   CvSize size = cvGetSize(i);
   
   p_iAvgF = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iDiffF = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iPrevF = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iHiF = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iLowF = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iLow1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iLow2 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iLow3 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iHi1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iHi2 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iHi3 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   cvZero(p_iAvgF);
   cvZero(p_iDiffF);
   cvZero(p_iPrevF);
   cvZero(p_iHiF);
   cvZero(p_iLowF);
   m_iCount = 0.00001; // using float instead of integer prevents a possible
                       // devision by zero

   p_iScratch = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iScratch2 = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iGray1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iGray2 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iGray3 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iMaskT = cvCreateImage(size, IPL_DEPTH_8U, 1);
   cvZero(p_iScratch);
   cvZero(p_iScratch2);
   
}

// ===========================================
// Creates the background statistics with
// background information accumulation
// ===========================================
void BackgroundSubstraction::accumulateBackground(IplImage * i) {
   static int first = 1;
   cvCvtScale(i, p_iScratch, 1, 0);
   if(!first) {
      cvAcc(p_iScratch, p_iAvgF);
      cvAbsDiff(p_iScratch, p_iPrevF, p_iScratch2);
      cvAcc(p_iScratch2, p_iDiffF);
      m_iCount += 1.0;
   }
   first = 0;
   cvCopy(p_iScratch, p_iPrevF);
}

// ===========================================
// 
// ===========================================
void BackgroundSubstraction::createModelsFromStats() {
   cvConvertScale(p_iAvgF, p_iAvgF, (double)(1.0/m_iCount));
   cvConvertScale(p_iDiffF, p_iDiffF, (double)(1.0/m_iCount));
   
   cvAddS(p_iDiffF, cvScalar(1.0, 1.0, 1.0), p_iDiffF);
   setHighThreshold(7.0);
   setLowThreshold(6.0);
}

// ===========================================
// 
// ===========================================
void BackgroundSubstraction::setHighThreshold(float scale) {
   cvConvertScale(p_iDiffF, p_iScratch, scale);
   cvAdd(p_iScratch, p_iAvgF, p_iHiF);
   cvSplit(p_iHiF, p_iHi1, p_iHi2, p_iHi3, 0);
}

// ===========================================
// 
// ===========================================
void BackgroundSubstraction::setLowThreshold(float scale) {
   cvConvertScale(p_iDiffF, p_iScratch, scale);
   cvSub(p_iAvgF, p_iScratch, p_iLowF);
   cvSplit(p_iLowF, p_iLow1, p_iLow2, p_iLow3, 0);
}

// ===========================================
// 
// ===========================================
void BackgroundSubstraction::backgroundDifference(IplImage * i, IplImage * iMask) {
   cvCvtScale(i, p_iScratch, 1, 0);
   cvSplit(p_iScratch, p_iGray1, p_iGray2, p_iGray3, 0);
   
   // channel 1
   cvInRange(p_iGray1, p_iLow1, p_iHi1, iMask);
   
   // channel 2
   cvInRange(p_iGray2, p_iLow2, p_iHi2, p_iMaskT);
   cvOr(iMask, p_iMaskT, iMask);
   
   // channel 3
   cvInRange(p_iGray3, p_iLow3, p_iHi3, p_iMaskT);
   cvOr(iMask, p_iMaskT, iMask);
   
   // invert the result
   cvSubRS(iMask, cvScalar(255), iMask);
}

// ===========================================
// 
// ===========================================
void BackgroundSubstraction::deallocateImages() {
   cvReleaseImage(&p_iAvgF);
   cvReleaseImage(&p_iDiffF);
   cvReleaseImage(&p_iPrevF);
   cvReleaseImage(&p_iHiF);
   cvReleaseImage(&p_iLowF);
   cvReleaseImage(&p_iScratch);
   cvReleaseImage(&p_iScratch2);
   cvReleaseImage(&p_iGray1);
   cvReleaseImage(&p_iGray2);
   cvReleaseImage(&p_iGray3);
   cvReleaseImage(&p_iLow1);
   cvReleaseImage(&p_iLow2);
   cvReleaseImage(&p_iLow3);
   cvReleaseImage(&p_iHi1);
   cvReleaseImage(&p_iHi2);
   cvReleaseImage(&p_iHi3);
   cvReleaseImage(&p_iMaskT);
}



