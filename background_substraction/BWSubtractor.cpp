/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

#include "BWSubtractor.h"
#include <cv.h>

// ===========================================
// constructor
// ===========================================
BWSubtractor::BWSubtractor(QObject *parent) {
   m_highThresholdScale = 15.0;
   m_lowThresholdScale = 10.0;
}

// ===========================================
// destructor
// ===========================================
BWSubtractor::~BWSubtractor() {
   deallocateImages();
}

// ===========================================
// initialize method, needs the first frame
// ===========================================
void BWSubtractor::initialize(IplImage * i) {
   CvSize size = cvGetSize(i);
   
   p_iAvgF = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iDiffF = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iPrevF = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iHiF = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iLowF = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iLow1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iHi1 = cvCreateImage(size, IPL_DEPTH_32F, 1);

   p_iScratch = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iScratch2 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iGray1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
   p_iMaskT = cvCreateImage(size, IPL_DEPTH_8U, 1);
   
   resetImages();
}


// ===========================================
// 
// ===========================================
void BWSubtractor::resetImages() {
   m_iCount = 0.00001; // using float instead of integer prevents a possible
                       // devision by zero
   
   cvZero(p_iAvgF);
   cvZero(p_iDiffF);
   cvZero(p_iPrevF);
   cvZero(p_iHiF);
   cvZero(p_iLowF);
   cvZero(p_iScratch);
   cvZero(p_iScratch2);     
}

// ===========================================
// 
// ===========================================
void BWSubtractor::accumulateBackground(IplImage * i) {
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
void BWSubtractor::createBackgroundModels() {
   cvConvertScale(p_iAvgF, p_iAvgF, (double)(1.0/m_iCount));
   cvConvertScale(p_iDiffF, p_iDiffF, (double)(1.0/m_iCount));
   
   //cvAddS(p_iDiffF, cvScalar(1.0), p_iDiffF);
   setHighThreshold();
   setLowThreshold();
}

// ===========================================
// 
// ===========================================
void BWSubtractor::backgroundDifference(IplImage * i, IplImage * iMask) {
   cvCvtScale(i, p_iScratch, 1, 0);
   cvCopy(p_iScratch, p_iGray1);
   
   //// channel 1
   cvInRange(p_iGray1, p_iLow1, p_iHi1, iMask);
   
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
void  BWSubtractor::deallocateImages() {
   cvReleaseImage(&p_iAvgF);
   cvReleaseImage(&p_iDiffF);
   cvReleaseImage(&p_iPrevF);
   cvReleaseImage(&p_iHiF);
   cvReleaseImage(&p_iLowF);
   cvReleaseImage(&p_iScratch);
   cvReleaseImage(&p_iScratch2);
   cvReleaseImage(&p_iGray1);
   cvReleaseImage(&p_iLow1);
   cvReleaseImage(&p_iHi1);
   cvReleaseImage(&p_iMaskT);
}




// ===========================================
// 
// ===========================================   
void BWSubtractor::setHighThreshold() {
   cvConvertScale(p_iDiffF, p_iScratch, m_highThresholdScale);
   cvAdd(p_iScratch, p_iAvgF, p_iHiF);
   cvCopy(p_iHiF, p_iHi1);
}

// ===========================================
// 
// ===========================================
void BWSubtractor::setLowThreshold() {
   cvConvertScale(p_iDiffF, p_iScratch, m_lowThresholdScale);
   cvSub(p_iAvgF, p_iScratch, p_iLowF);
   cvCopy(p_iLowF, p_iLow1);
}
