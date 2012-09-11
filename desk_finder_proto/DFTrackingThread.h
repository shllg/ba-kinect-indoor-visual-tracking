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

// define black and white three channel color
#define CV_CVX_WHITE	CV_RGB(0xff,0xff,0xff)
#define CV_CVX_BLACK	CV_RGB(0x00,0x00,0x00)


class DFTrackingThread : public QThread {
   Q_OBJECT
      
public:
   explicit DFTrackingThread(QObject *parent, DFConfiguration * config);
   ~DFTrackingThread();
   void run();
   
public slots:
   void slotRecreateBackground();
   void slotChangeCameraTiltAngle(int angle);
   void slotChangeColorMod(bool max, int index, int value);
   void slotChangeDepthMod(bool max, int value);
   void slotChangeUpdateRate(int updateRate);
   void slotChangeClearRate(int clearRate);
   void slotUpdatePerimScaleColor(int value);
   void slotUpdatePerimScaleDepth(int value);
   void slotUpdateAkkumulationStartFrames(int value);

signals:
   void updatedImageDataColor(cv::Mat * image);
   void updatedImageDataColorMask(cv::Mat * image);
   void updatedImageDataDepth(cv::Mat * image);
   void updatedImageDataDepthMask(cv::Mat * image);
   void updateAccumulationState(float percentage);

protected:
   void initialize();
   void receiveImages();
   void loadCalibrationData();
   
   void connectedComponentsColor(IplImage *mask, int poly1_hull0=1, float perimScale=4.0, int *num=NULL, CvRect *bbs=NULL, CvPoint *centers=NULL);
   void connectedComponentsDepth(IplImage *mask, int poly1_hull0=1, float perimScale=4.0, int *num=NULL, CvRect *bbs=NULL, CvPoint *centers=NULL);
   void connectedComponents(CvMemStorage * mem_storage, CvSeq * contours, IplImage *mask, IplImage * img, int poly1_hull0=1, float perimScale=4.0, int *num=NULL, CvRect *bbs=NULL, CvPoint *centers=NULL); 
   
   bool m_shouldExit;
   int m_tilt_angle;
   bool m_shouldRecreate;
   int m_updateRate;
   int m_clearRate;
   float m_periScaleColor;
   float m_periScaleDepth;
   int m_akkumulationStartFrames;
   
   int m_yuv_max_mods[3];
   int m_yuv_min_mods[3];
   int m_bw_max_mod;
   int m_bw_min_mod;
   
   QObject * p_parent;
   DFConfiguration * p_configuration;

   // Kinect and image data
   FreenectGrabber * p_freenectGrabber;
   RGBDImage m_currentFrame;
   
   AdvancedYUVSubtractor m_advancedYUVSubtractor;
   AdvancedBWSubtractor m_advancedBWSubtractor;
   
   IplImage m_image_color;
   IplImage m_image_depth;
   
   // Contours segmentation
   CvMemStorage * p_mem_storage_color;
   CvMemStorage * p_mem_storage_depth;
   CvSeq * p_contours_color;
   CvSeq * p_contours_depth;

};


#endif //DFTRACKINGTHREAD_H