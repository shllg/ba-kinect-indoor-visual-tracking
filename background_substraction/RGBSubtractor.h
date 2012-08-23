/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 
    
#ifndef RGBSUBTRACTOR_H
#define RGBSUBTRACTOR_H

#include <ntk/ntk.h>
#include <ntk/utils/debug.h>
#include <ntk/utils/opencv_utils.h>
#include <QObject>

using namespace ntk;
using namespace cv;

class RGBSubtractor : public QObject {
   Q_OBJECT

public:
   explicit RGBSubtractor(QObject *parent = 0);
   ~RGBSubtractor();
   
   void initialize(IplImage * i);
   void resetImages();
   void accumulateBackground(IplImage * i);
   void createBackgroundModels();
   void backgroundDifference(IplImage * i, IplImage * iMask);
   void deallocateImages();
   
   void setHighThresholdScale(float scale) { m_highThresholdScale = scale; }
   void setLowThresholdScale(float scale) { m_lowThresholdScale = scale; }
   
private slots:

protected:
   void setHighThreshold();
   void setLowThreshold();
   
   // /////////////////////////////////////////
   // configuration
   float m_highThresholdScale;
   float m_lowThresholdScale;
   
      
   // /////////////////////////////////////////
   // RGB data
      
   // 3 channel images
   IplImage *p_iAvgF, *p_iDiffF, *p_iPrevF, *p_iHiF, *p_iLowF;
   IplImage *p_iScratch, *p_iScratch2;   
   // 1 channel images
   IplImage *p_iGray1, *p_iGray2, *p_iGray3;
   IplImage *p_iLow1, *p_iLow2, *p_iLow3;
   IplImage *p_iHi1, *p_iHi2, *p_iHi3;      
   // byte 1 channel image
   IplImage *p_iMaskT;   
   // numer of images learned for average later
   float m_iCount;
      
};
  
#endif //RGBSUBTRACTOR_H
