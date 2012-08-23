/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

 
#ifndef ALGORITHMTESTER_H
#define ALGORITHMTESTER_H
    
// define which algorithm to use:
// 0 - RGB Avg, 1 - BW Avg, 2 - YUV Adv, 3 - BW Adv
#define USE_ALGORITHM 2

#include <ntk/ntk.h>
#include <ntk/camera/freenect_grabber.h>
#include <ntk/camera/rgbd_processor.h>
#include <ntk/utils/debug.h>
#include <ntk/utils/opencv_utils.h>
#include <QObject>

#include "RGBSubtractor.h"
#include "BWSubtractor.h"
#include "AdvancedYUVSubtractor.h"
#include "AdvancedBWSubtractor.h"

using namespace ntk;
using namespace cv;

class AlgorithmTester : public QObject {
   Q_OBJECT

public:
   explicit AlgorithmTester(QObject *parent = 0);
   ~AlgorithmTester();

private slots:

protected:
   void initialize();
   void receiveImages();
   
   FreenectGrabber * p_freenectGrabber;
   RGBDImage m_currentFrame;
   
   RGBSubtractor m_rgbSubtractor;
   BWSubtractor m_bwSubtractor;
   AdvancedYUVSubtractor m_advancedYUVSubtractor;
   AdvancedBWSubtractor m_advancedBWSubtractor;
   
};


#endif //ALGORITHMTESTER_H