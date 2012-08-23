/*
 * Central file of the application tracking.
 * The final application is desk_finder_proto.
 * This is a step to the mentioned program.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

 
#ifndef TRACKING_H
#define TRACKING_H

#include <ntk/ntk.h>
#include <ntk/camera/freenect_grabber.h>
#include <ntk/camera/rgbd_processor.h>
#include <ntk/utils/debug.h>
#include <ntk/utils/opencv_utils.h>
#include <QObject>
#include <QThread>

#include "MainWindow.h"
#include "AdvancedYUVSubtractor.h"
#include "AdvancedBWSubtractor.h"

using namespace ntk;
using namespace cv;



class TrackingThread : public QThread {
   Q_OBJECT
      
public:
   explicit TrackingThread(QObject *parent = 0);
   ~TrackingThread();
   void run();
   void setMainWindow(MainWindow * window) { p_mainWindow = window; }
   void setShouldExit() { m_shouldExit = true; }

signals:
   void updatedImageData();
   
protected:
   void initialize();
   void receiveImages();
   void connectedComponentsLeft(IplImage *mask, int poly1_hull0=1, float perimScale=4.0, int *num=NULL, CvRect *bbs=NULL, CvPoint *centers=NULL);
   void connectedComponentsRight(IplImage *mask, int poly1_hull0=1, float perimScale=4.0, int *num=NULL, CvRect *bbs=NULL, CvPoint *centers=NULL);
   void connectedComponents(CvMemStorage * mem_storage, CvSeq * contours, IplImage *mask, IplImage * img, int poly1_hull0=1, float perimScale=4.0, int *num=NULL, CvRect *bbs=NULL, CvPoint *centers=NULL);   
   void loadCalibrationData();
   
   
   bool m_shouldExit;
   int m_tilt_angle;
   
   MainWindow * p_mainWindow; 

   AdvancedYUVSubtractor * p_freenectGrabber;
   RGBDImage m_currentFrame;
   
   AdvancedYUVSubtractor m_advancedYUVSubtractor;
   AdvancedBWSubtractor m_advancedBWSubtractor;
   
   CvMemStorage * p_mem_storage_color;
   CvMemStorage * p_mem_storage_depth;
   CvSeq * p_contours_color;
   CvSeq * p_contours_depth;
   
   IplImage m_image_color;
   IplImage m_image_depth;
};



class Tracking : public QObject {
   Q_OBJECT

public:
   explicit Tracking(QObject *parent = 0);
   ~Tracking();
   
   MainWindow * mainWindow() { return p_mainWindow; }

private slots:

protected:
   void initialize();
   
   TrackingThread * p_kinectThread;
   MainWindow * p_mainWindow;
   
};


#endif //TRACKING_H