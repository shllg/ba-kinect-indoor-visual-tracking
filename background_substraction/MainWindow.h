#ifndef MAINWINDOW_H
#define MAINWINDOW_H
  
#include <QtGui/QMainWindow>
#include <QBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QImage>
#include <cv.h>

class MainWindow : public QMainWindow {
   Q_OBJECT
      
public:
   explicit MainWindow(QObject *parent = 0);
   ~MainWindow();
   
   void updateImage1Mat3b(cv::Mat3b image);
   void updateImage2Mat3b(cv::Mat3b image);
   
private slots:
   
protected:
   QImage mat3b2QImage(const cv::Mat3b &src);
   QImage matFloat2QImage(const cv::Mat_<double> &src);
   
   QBoxLayout * p_layout;
   
   QWidget * p_imagesWidget;
   QBoxLayout * p_imagesWidgetLayout;
   
   QLabel * p_image1;
   QLabel * p_image2;
   
};
  
#endif //MAINWINDOW_H
