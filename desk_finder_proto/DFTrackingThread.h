/*
 * This class is the thread that manages the algorithms and methods 
 * for people tracking.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 */
    
#ifndef DFTRACKINGTHREAD_H
#define DFTRACKINGTHREAD_H

#include <ntk/ntk.h>
#include <ntk/camera/freenect_grabber.h>
#include <ntk/camera/rgbd_processor.h>
#include <ntk/utils/opencv_utils.h>
#include <QThread>
#include <cv.h>
    
#include "AdvancedYUVSubtractor.h"
#include "AdvancedBWSubtractor.h"
#include "DFConfiguration.h"
    
using namespace ntk;
using namespace cv;


class DFTrackingThread : public QThread {
   Q_OBJECT
      
public:
   explicit DFTrackingThread(QObject *parent, DFConfiguration * config);
   ~DFTrackingThread();
   void run();

signals:
   void updatedImageDataColor(cv::Mat * image);
   void updatedImageDataColorMask(cv::Mat * image);
   void updatedImageDataDepth(cv::Mat * image);
   void updatedImageDataDepthMask(cv::Mat * image);

protected:
   void initialize();
   void receiveImages();
   void loadCalibrationData();
   
   bool m_shouldExit;
   int m_tilt_angle;
   
   QObject * p_parent;
   DFConfiguration * p_configuration;

   // Kinect and image data
   FreenectGrabber * p_freenectGrabber;
   RGBDImage m_currentFrame;
   
   AdvancedYUVSubtractor m_advancedYUVSubtractor;
   AdvancedBWSubtractor m_advancedBWSubtractor;
   
   IplImage m_image_color;
   IplImage m_image_depth;

};


#endif //DFTRACKINGTHREAD_H