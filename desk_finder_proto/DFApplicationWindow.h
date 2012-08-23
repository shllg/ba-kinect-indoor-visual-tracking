/*
 * This class is the application window. The class is instantiated if the 
 * configuration parameter "run_gui" is "true". 
 * 
 * To show all necessary information, the window is scaled to a size of 
 * 1300x750 pixel.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 */
#ifndef DFAPPLICATIONWINDOW_H
#define DFAPPLICATIONWINDOW_H
  
#include <QtGui/QMainWindow>
#include <QLabel>
#include <QImage>
#include <QWidget>
#include <QGridLayout>
#include <cv.h>  

class DFApplicationWindow : public QMainWindow {
   Q_OBJECT 
      
public:
   explicit DFApplicationWindow(QObject * parent = 0);
   ~DFApplicationWindow(); 
   
public slots:
   void slotNewImageColor(cv::Mat * image);
   void slotNewImageColorMask(cv::Mat * image);
   void slotNewImageDepth(cv::Mat * image);
   void slotNewImageDepthMask(cv::Mat * image);
   
protected:
   void initializeLayout();
   void initializeControls();   
   QImage mat3b2QImage(const cv::Mat3b &src);
   QImage matFloat2QImage(const cv::Mat_<double> &src);
   
   // general attributes
   QObject * p_parent;
   
   // basic layout
   QWidget * p_centralWidget;
   QGridLayout * p_layout;
   
   // images
   QLabel * p_labelImageColor;
   QLabel * p_labelImageColorMask;
   QLabel * p_labelImageDepth;
   QLabel * p_labelImageDepthMask;
   
   //////////////////////////////
   // control section
      
   
};
    
#endif //DFAPPLICATIONWINDOW_H