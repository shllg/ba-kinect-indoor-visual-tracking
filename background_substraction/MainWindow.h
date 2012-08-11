#ifndef MAINWINDOW_H
#define MAINWINDOW_H
  
#include <QtGui/QMainWindow>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QImage>
#include <QPushButton>
#include <cv.h>

class MainWindow : public QMainWindow {
   Q_OBJECT
      
public:
   explicit MainWindow(QObject *parent = 0);
   ~MainWindow();
   
   void updateImage1(cv::Mat3b image);
   void updateImage1(cv::Mat_<double> image);
   void updateImage2(cv::Mat3b image);
   void updateImage2(cv::Mat_<double> image);
   void updateImage3(cv::Mat3b image);
   void updateImage3(cv::Mat_<double> image);
   void updateImage4(cv::Mat3b image);
   void updateImage4(cv::Mat_<double> image);
   void updateBackgroundCreateStatus(int percentage);
   
   void setCreateBackground(bool val) { m_createBackground = val; };
   bool createBackground() { return m_createBackground; }
   
private slots:
   void slotCreateBackground();
   void slotNewImageData();
   
protected:
   void initializeControls();
   
   QImage mat3b2QImage(const cv::Mat3b &src);
   QImage matFloat2QImage(const cv::Mat_<double> &src);
   
   QWidget * p_centralWidget;
   QGridLayout * p_layout;
   
   QLabel * p_image1;
   QLabel * p_image2;
   QLabel * p_image3;
   QLabel * p_image4;
   QImage m_imageData1;
   QImage m_imageData2;
   QImage m_imageData3;
   QImage m_imageData4;
   
   // control section
   QWidget * p_controlsWidget;
   QVBoxLayout * p_controlsWidgetLayout;
   
   QLabel * p_labelStatusCreateBackground;
   QPushButton * p_btnCreateBackground;
   
   // algorithm configuration
   bool m_createBackground;
   
};
  
#endif //MAINWINDOW_H
