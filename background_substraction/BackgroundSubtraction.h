/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 


 
#ifndef BACKGROUNDSUBTRACTION_H
#define BACKGROUNDSUBTRACTION_H

#include <ntk/ntk.h>
#include <ntk/camera/freenect_grabber.h>
#include <ntk/camera/rgbd_processor.h>
#include <ntk/utils/debug.h>
#include <ntk/utils/opencv_utils.h>
#include <QObject>
#include <QThread>

#include "MainWindow.h"
#include "RGBSubtractor.h"
#include "BWSubtractor.h"
#include "AdvancedYUVSubtractor.h"
#include "AdvancedBWSubtractor.h"

using namespace ntk;
using namespace cv;



class KinectThread : public QThread {
   Q_OBJECT
      
public:
   explicit KinectThread(QObject *parent = 0);
   ~KinectThread();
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
   void connectedComponents(CvMemStorage * mem_storage, CvSeq * contours, IplImage *mask, int poly1_hull0=1, float perimScale=4.0, int *num=NULL, CvRect *bbs=NULL, CvPoint *centers=NULL);   
   
   
   bool m_shouldExit;
   
   MainWindow * p_mainWindow; 

   FreenectGrabber * p_freenectGrabber;
   RGBDImage m_currentFrame;
   RGBDImage m_firstFrame;
   
   RGBSubtractor m_rgbSubtractor;
   BWSubtractor m_bwSubtractor;
   AdvancedYUVSubtractor m_advancedYUVSubtractor;
   AdvancedBWSubtractor m_advancedBWSubtractor;
   
   CvMemStorage * p_mem_storage_right;
   CvMemStorage * p_mem_storage_left;
   CvSeq * p_contours_right;
   CvSeq * p_contours_left;
   
};



class BackgroundSubtraction : public QObject {
   Q_OBJECT

public:
   explicit BackgroundSubtraction(QObject *parent = 0);
   ~BackgroundSubtraction();
   
   MainWindow * mainWindow() { return p_mainWindow; }

private slots:

protected:
   void initialize();
   
   KinectThread * p_kinectThread;
   MainWindow * p_mainWindow;
   
};


#endif //BACKGROUNDSUBTRACTION_H