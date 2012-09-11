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
#include <QString>
#include <QLabel>
#include <QLineEdit>
#include <QImage>
#include <QWidget>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QGroupBox>
#include <QSlider>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <cv.h>  

class DFApplicationWindow : public QMainWindow {
   Q_OBJECT 
      
public:
   explicit DFApplicationWindow(QObject * parent = 0);
   ~DFApplicationWindow(); 

   int createStartFrames() { return p_createStartFrames->text().toInt(); }
   void setCreateStartFrames(int value) { p_createStartFrames->setText(QString("%1").arg(value)); }
   int tiltAngle() { return p_tilt_angle->value(); } 
   void setTiltAngle(int value) { p_tilt_angle->setValue(value); } 
   
   int advMaxMod1() { return p_adv_max_mod_1->value(); }
   void setAdvMaxMod1(int value) { p_adv_max_mod_1->setValue(value); p_adv_max_mod_1_label->setNum(value); }
   int advMaxMod2() { return p_adv_max_mod_2->value(); }
   void setAdvMaxMod2(int value) { p_adv_max_mod_2->setValue(value); p_adv_max_mod_2_label->setNum(value); }
   int advMaxMod3() { return p_adv_max_mod_3->value(); }
   void setAdvMaxMod3(int value) { p_adv_max_mod_3->setValue(value); p_adv_max_mod_3_label->setNum(value); }
   int advMinMod1() { return p_adv_min_mod_1->value(); }
   void setAdvMinMod1(int value) { p_adv_min_mod_1->setValue(value); p_adv_min_mod_1_label->setNum(value); }
   int advMinMod2() { return p_adv_min_mod_2->value(); }
   void setAdvMinMod2(int value) { p_adv_min_mod_2->setValue(value); p_adv_min_mod_2_label->setNum(value); }
   int advMinMod3() { return p_adv_min_mod_3->value(); }
   void setAdvMinMod3(int value) { p_adv_min_mod_2->setValue(value); p_adv_min_mod_3_label->setNum(value); }
   int advDepthMaxMod() { return p_adv_depth_max_mod->value(); }
   void setAdvDepthMaxMod(int value) { p_adv_depth_max_mod->setValue(value); p_adv_depth_max_mod_label->setNum(value); }
   int advDepthMinMod() { return p_adv_depth_min_mod->value(); }
   void setAdvDepthMinMod(int value) { p_adv_depth_min_mod->setValue(value); p_adv_depth_min_mod_label->setNum(value); }
   int updateRate() { return p_adv_repeat_update->text().toInt(); }
   void setUpdateRate(int value) { p_adv_repeat_update->setText(QString("%1").arg(value)); p_adv_repeat_update_label->setNum(value); }
   int clearRate() { return p_adv_repeat_clear->text().toInt(); }
   void setClearRate(int value) { p_adv_repeat_clear->setText(QString("%1").arg(value)); p_adv_repeat_clear_label->setNum(value); }
   int periScaleColor() { return p_adv_peri_scale_color->text().toInt(); }
   void setPeriScaleColor(int value) { p_adv_peri_scale_color->setText(QString("%1").arg(value)); p_adv_peri_scale_color_label->setNum(value); }
   int periScaleDepth() { return p_adv_peri_scale_color_depth->text().toInt(); }
   void setPeriScaleDepth(int value) { p_adv_peri_scale_color_depth->setText(QString("%1").arg(value)); p_adv_peri_scale_color_depth_label->setNum(value); }
   
public slots:
   void slotNewImageColor(cv::Mat * image);
   void slotNewImageColorMask(cv::Mat * image);
   void slotNewImageDepth(cv::Mat * image);
   void slotNewImageDepthMask(cv::Mat * image);
   void slotNewCreateBackgroundPercentage(float percentage);

private slots:
   void slotCreateBackground();
   void slotNewTiltAngle(int value);
   void slotSaveSettings(bool checked);
   void slotUpdateRateChanged(QString updateRate);
   void slotClearRateChanged(QString clearRate);
   void slotPeriScaleColor(QString value);
   void slotPeriScaleDepth(QString value);
   void slotUpdateStartFrames(QString value);
   
signals:
   void fireNewBackgroundCreation();
   void fireNewTiltAngle(int angle);
   void fireSaveSettings();
   void fireColorModChanged(bool max, int index, int value);
   void fireDepthModChanged(bool max, int value);
   void fireUpdateRateChanged(int updateRate);
   void fireClearRateChanged(int clearRate);
   void fireUpdatePeriScaleColor(int value);
   void fireUpdatePeriScaleDepth(int value);
   void fireUpdateStartFrames(int value);
   
   
protected:
   void initializeMenuBar();
   void initializeLayout();
   void initializeControls();   
   QImage mat3b2QImage(const cv::Mat3b &src);
   QImage matFloat2QImage(const cv::Mat_<double> &src);
   
   // menu bar - file menu
   QMenu * p_fileMenu;
   QAction * p_saveCurrentSettings;
   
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
   // control section - basics
   QWidget * p_controlsWidget;
   QVBoxLayout * p_controlsWidgetLayout;
   
   QLabel * p_labelStatusCreateBackground;
   QLineEdit * p_createStartFrames;
   QPushButton * p_btnCreateBackground;
   QSlider * p_tilt_angle;
   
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

   QLineEdit * p_adv_repeat_update;
   QLineEdit * p_adv_repeat_clear;
   QLabel * p_adv_repeat_update_label;
   QLabel * p_adv_repeat_clear_label;

   QLineEdit * p_adv_peri_scale_color;
   QLineEdit * p_adv_peri_scale_color_depth;
   QLabel * p_adv_peri_scale_color_label;
   QLabel * p_adv_peri_scale_color_depth_label;
      
   
};
    
#endif //DFAPPLICATIONWINDOW_H