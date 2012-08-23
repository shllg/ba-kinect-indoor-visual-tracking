/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

#ifndef MAINWINDOW_H
#define MAINWINDOW_H
  
#include <QtGui/QMainWindow>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QImage>
#include <QPushButton>
#include <QGroupBox>
#include <QSlider>
#include <QRadioButton>
#include <cv.h>

typedef enum WindowShowMode {
   COLOR = 0,
   BLACK_WHITE = 1,
   JUST_SIMPLE = 2,
   JUST_ADVANCED = 3
} WindowShowMode;
   
   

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
   
   int advMaxMod1() { return p_adv_max_mod_1->value(); }
   int advMaxMod2() { return p_adv_max_mod_2->value(); }
   int advMaxMod3() { return p_adv_max_mod_3->value(); }
   int advMinMod1() { return p_adv_min_mod_1->value(); }
   int advMinMod2() { return p_adv_min_mod_2->value(); }
   int advMinMod3() { return p_adv_min_mod_3->value(); }
   int advDepthMaxMod() { return p_adv_depth_max_mod->value(); }
   int advDepthMinMod() { return p_adv_depth_min_mod->value(); }
   int advRepeatUpdate() { return p_adv_repeat_update->value(); };
   int advRepeatClear() { return p_adv_repeat_clear->value(); };
   int connectedCompPerimScale() { return p_con_perim->value(); };
   
   WindowShowMode windowMode() {
     if(p_radio_color_both->isChecked()) return COLOR;
     else if(p_radio_sw_both->isChecked()) return BLACK_WHITE;
     else if(p_radio_simple->isChecked()) return JUST_SIMPLE;
     else if(p_radio_advanced->isChecked()) return JUST_ADVANCED;
     else return COLOR;
   };
   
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
   
   // control section - misc
   QWidget * p_controlsWidget;
   QVBoxLayout * p_controlsWidgetLayout;
   
   QLabel * p_labelStatusCreateBackground;
   QPushButton * p_btnCreateBackground;
   
   QRadioButton * p_radio_color_both;
   QRadioButton * p_radio_sw_both;
   QRadioButton * p_radio_simple;
   QRadioButton * p_radio_advanced;
   
   // control section - advanced algorithm
   QGroupBox * p_adv_group_box;
   QSlider * p_adv_max_mod_1;
   QSlider * p_adv_max_mod_2;
   QSlider * p_adv_max_mod_3;
   QSlider * p_adv_min_mod_1;
   QSlider * p_adv_min_mod_2;
   QSlider * p_adv_min_mod_3;
   QLabel * p_adv_max_mod_1_label;
   QLabel * p_adv_max_mod_2_label;
   QLabel * p_adv_max_mod_3_label;
   QLabel * p_adv_min_mod_1_label;
   QLabel * p_adv_min_mod_2_label;
   QLabel * p_adv_min_mod_3_label;
   
   QSlider * p_adv_depth_max_mod;
   QSlider * p_adv_depth_min_mod;
   QLabel * p_adv_depth_max_mod_label;
   QLabel * p_adv_depth_min_mod_label;

   QSlider * p_adv_repeat_update;
   QSlider * p_adv_repeat_clear;
   QLabel * p_adv_repeat_update_label;
   QLabel * p_adv_repeat_clear_label;
   
   // control section connected components
   QGroupBox * p_con_group_box;   
   QSlider * p_con_perim;
   QLabel * p_con_perim_label;
   
   
   // algorithm configuration
   bool m_createBackground;
   
};
  
#endif //MAINWINDOW_H
