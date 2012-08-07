/*
 * Central application part for the application
 *
 * author:      Sascha Hillig
 */
 
#ifndef BACKGROUNDSUBSTRACTION_H
#define BACKGROUNDSUBSTRACTION_H
    
    
   #define RUN_WITH_GUI


   #include <ntk/ntk.h>
   #include <ntk/camera/freenect_grabber.h>
   #include <ntk/camera/rgbd_processor.h>
   #include <ntk/utils/debug.h>
   #include <ntk/utils/opencv_utils.h>
   #include <QObject>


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
      void allocateImages(IplImage * i);
      void accumulateBackground(IplImage * i);
      void createModelsFromStats();
      void setHighThreshold(float scale);
      void setLowThreshold(float scale);
      void backgroundDifference(IplImage * i, IplImage * iMask);
      void deallocateImages();
   
      FreenectGrabber * p_freenectGrabber;
      RGBDImage m_currentFrame;
      RGBDImage m_firstFrame;
      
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


#endif //BACKGROUNDSUBSTRACTION_H