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

#include "MainWindow.h"
#include "RGBSubstractor.h"

using namespace ntk;
using namespace cv;

class BackgroundSubstraction : public QObject {
   Q_OBJECT

public:
   explicit BackgroundSubstraction(QObject *parent = 0);
   ~BackgroundSubstraction();

   private slots:

protected:
   void initialize();
   void receiveImages();

   MainWindow * p_mainWindow;

   FreenectGrabber * p_freenectGrabber;
   RGBDImage m_currentFrame;
   RGBDImage m_firstFrame;
   
   RGBSubstractor m_rgbSubstractor;
};


#endif //BACKGROUNDSUBSTRACTION_H