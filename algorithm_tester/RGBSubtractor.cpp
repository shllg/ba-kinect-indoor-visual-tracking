/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

#include "RGBSubtractor.h"
#include <cv.h>

// ===========================================
// constructor
// ===========================================
RGBSubtractor::RGBSubtractor(QObject *parent) {
   m_highThresholdScale = 7.0;
   m_lowThresholdScale = 6.0;
}

// ===========================================
// destructor
// ===========================================
RGBSubtractor::~RGBSubtractor() {
   deallocateImages();
}

// ===========================================
// initialize method, needs the first frame
// ===========================================
void RGBSubtractor::initialize(IplImage * i) {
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

   p_iScratch = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iScratch2 = cvCreateImage(size, IPL_DEPTH_32F, 3);
   p_iGray1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iGray2 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iGray3 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iMaskT = cvCreateImage(size, IPL_DEPTH_8U, 1);
   
   resetImages();
}


// ===========================================
// 
// ===========================================
void RGBSubtractor::resetImages() {
   //cvSet(p_iAvgF, cvScalar(0,0,0));
   //cvSet(p_iDiffF, cvScalar(0,0,0));
   //cvSet(p_iPrevF, cvScalar(0,0,0));
   //cvSet(p_iHiF, cvScalar(0,0,0));
   //cvSet(p_iLowF, cvScalar(0,0,0));
   //cvSet(p_iScratch, cvScalar(0,0,0));
   //cvSet(p_iScratch2, cvScalar(0,0,0));
   m_iCount = 0.00001; // using float instead of integer prevents a possible
                       // devision by zero
   
   cvZero(p_iAvgF);
   cvZero(p_iDiffF);
   cvZero(p_iPrevF);
   cvZero(p_iHiF);
   cvZero(p_iLowF);
   cvZero(p_iScratch);
   cvZero(p_iScratch2);   
   
   //cvZero(p_iLow1);
   //cvZero(p_iLow2);   
   //cvZero(p_iLow3);   
   //cvZero(p_iHi1);   
   //cvZero(p_iHi2);   
   //cvZero(p_iHi3);   
   //cvZero(p_iGray1);   
   //cvZero(p_iGray2);   
   //cvZero(p_iGray3);  
   //
   //cvZero(p_iMaskT);      
}

// ===========================================
// 
// ===========================================
void RGBSubtractor::accumulateBackground(IplImage * i) {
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
void RGBSubtractor::createBackgroundModels() {
   cvConvertScale(p_iAvgF, p_iAvgF, (double)(1.0/m_iCount));
   cvConvertScale(p_iDiffF, p_iDiffF, (double)(1.0/m_iCount));
   
   cvAddS(p_iDiffF, cvScalar(1.0, 1.0, 1.0), p_iDiffF);
   setHighThreshold();
   setLowThreshold();
}

// ===========================================
// 
// ===========================================
void RGBSubtractor::backgroundDifference(IplImage * i, IplImage * iMask) {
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
	uchar *pMask = (uchar *)((iMask)->imageData);    // 1 channel image
   int imgLength = i->width * i->height;
   
   for(int c = 0; c < imgLength; c++) {
      if(*pMask <= 1) 
         *pMask = 255;
      else
         *pMask = 0;
      pMask++;
   }
}
   
// ===========================================
// 
// ===========================================
void  RGBSubtractor::deallocateImages() {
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




// ===========================================
// 
// ===========================================   
void RGBSubtractor::setHighThreshold() {
   cvConvertScale(p_iDiffF, p_iScratch, m_highThresholdScale);
   cvAdd(p_iScratch, p_iAvgF, p_iHiF);
   cvSplit(p_iHiF, p_iHi1, p_iHi2, p_iHi3, 0);
}

// ===========================================
// 
// ===========================================
void RGBSubtractor::setLowThreshold() {
   cvConvertScale(p_iDiffF, p_iScratch, m_lowThresholdScale);
   cvSub(p_iAvgF, p_iScratch, p_iLowF);
   cvSplit(p_iLowF, p_iLow1, p_iLow2, p_iLow3, 0);
}
