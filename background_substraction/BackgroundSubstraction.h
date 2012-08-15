/*
 * Central application part for the application
 *
 * author:      Sascha Hillig
 */
 
#ifndef BACKGROUNDSUBSTRACTION_H
#define BACKGROUNDSUBSTRACTION_H

#include <ntk/ntk.h>
#include <ntk/camera/freenect_grabber.h>
#include <ntk/camera/rgbd_processor.h>
#include <ntk/utils/debug.h>
#include <ntk/utils/opencv_utils.h>
#include <QObject>
#include <QThread>

#include "MainWindow.h"
#include "RGBSubstractor.h"
#include "BWSubstractor.h"
#include "AdvancedRGBSubstractor.h"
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
   
   RGBSubstractor m_rgbSubstractor;
   BWSubstractor m_bwSubstractor;
   AdvancedRGBSubstractor m_advancedYUVSubstractor;
   AdvancedBWSubtractor m_advancedBWSubtractor;
   
   CvMemStorage * p_mem_storage_right;
   CvMemStorage * p_mem_storage_left;
   CvSeq * p_contours_right;
   CvSeq * p_contours_left;
   
};



class BackgroundSubstraction : public QObject {
   Q_OBJECT

public:
   explicit BackgroundSubstraction(QObject *parent = 0);
   ~BackgroundSubstraction();
   
   MainWindow * mainWindow() { return p_mainWindow; }

private slots:

protected:
   void initialize();
   
   KinectThread * p_kinectThread;
   MainWindow * p_mainWindow;
   
};


#endif //BACKGROUNDSUBSTRACTION_H