#include "DeskFinder.h"

#include <cv.h>  

// ===========================================
// STATIC > Application starter
// ===========================================
void DeskFinder::runApplication() {
   qDebug() << "[INFO] DeskFinderProto application started...";
   static DeskFinder * s_p_application = new DeskFinder();
   s_p_application->initialize();
}


// ===========================================
// Application constructor
// ===========================================
DeskFinder::DeskFinder() {
   
}

// ===========================================
// Application destructor
// ===========================================
DeskFinder::~DeskFinder() {
   delete p_configuration;
   delete p_window;
}

// ===========================================
// Application initializer
// ===========================================
void DeskFinder::initialize() {
   qDebug() << "[INFO] initializing application";
   
   // create configuration
   p_configuration = new DFConfiguration();
   
   // run GUI?
   m_runGUI = false;
   if(p_configuration->contains("run_gui") && p_configuration->value("run_gui") == "true") {
      m_runGUI = true;
      qDebug("[INFO] Running with GUI.");
   } else {
      qDebug("[INFO] Running without GUI.");
   }
   
   // run API?
   m_runAPI = false;
   if(p_configuration->contains("api_mode") && p_configuration->value("api_mode") != "0") {
      m_runAPI = true;
      qDebug("[INFO] Running with API.");
   } else {
      qDebug("[INFO] Running without API.");
   }
   
   
   // create main window
   if(m_runGUI) {
      p_window = new DFApplicationWindow(this);
      p_window->show();

      if(p_configuration->contains("camera_tilt_angle")) {
         p_window->setTiltAngle(p_configuration->value("camera_tilt_angle").toInt());
      }
      if(p_configuration->contains("yuv_max_mods_0")) {
         p_window->setAdvMaxMod1(p_configuration->value("yuv_max_mods_0").toInt());
      }
      if(p_configuration->contains("yuv_max_mods_1")) {
         p_window->setAdvMaxMod2(p_configuration->value("yuv_max_mods_1").toInt());
      }
      if(p_configuration->contains("yuv_max_mods_2")) {
         p_window->setAdvMaxMod3(p_configuration->value("yuv_max_mods_2").toInt());
      }
      if(p_configuration->contains("yuv_min_mods_0")) {
         p_window->setAdvMinMod1(p_configuration->value("yuv_min_mods_0").toInt());
      }
      if(p_configuration->contains("yuv_min_mods_1")) {
         p_window->setAdvMinMod2(p_configuration->value("yuv_min_mods_1").toInt());
      }
      if(p_configuration->contains("yuv_min_mods_2")) {
         p_window->setAdvMinMod3(p_configuration->value("yuv_min_mods_2").toInt());
      }
      if(p_configuration->contains("bw_max_mod")) {
         p_window->setAdvDepthMaxMod(p_configuration->value("bw_max_mod").toInt());
      }
      if(p_configuration->contains("bw_min_mod")) {
         p_window->setAdvDepthMinMod(p_configuration->value("bw_min_mod").toInt());
      }
      if(p_configuration->contains("accumlate_frame_at")) {
         p_window->setUpdateRate(p_configuration->value("accumlate_frame_at").toInt());
      }
      if(p_configuration->contains("clear_stale_entries_at")) {
         p_window->setClearRate(p_configuration->value("clear_stale_entries_at").toInt());
      }
      if(p_configuration->contains("perimeter_scale_color")) {
         p_window->setPeriScaleColor((int)(p_configuration->value("perimeter_scale_color").toFloat()*10));
      }
      if(p_configuration->contains("perimeter_scale_depth")) {
         p_window->setPeriScaleDepth((int)(p_configuration->value("perimeter_scale_depth").toFloat()*10));
      }
      if(p_configuration->contains("akkumulation_start_frames")) {
         p_window->setCreateStartFrames(p_configuration->value("akkumulation_start_frames").toInt());
      }
   }
   
   // create tracking thread
   p_trackingThread = new DFTrackingThread(this, p_configuration);
   p_trackingThread->start();
   
//         akkumulation_start_frames
   
   
   
   
   // connect GUI with imaging thread
   if(m_runGUI) {
      // images
      qRegisterMetaType<cv::Mat*>("cv::Mat*");
      connect(p_trackingThread, SIGNAL(updatedImageDataColor(cv::Mat*)), 
              p_window, SLOT(slotNewImageColor(cv::Mat*)));
      connect(p_trackingThread, SIGNAL(updatedImageDataColorMask(cv::Mat*)), 
              p_window, SLOT(slotNewImageColorMask(cv::Mat*)));
      connect(p_trackingThread, SIGNAL(updatedImageDataDepth(cv::Mat*)), 
              p_window, SLOT(slotNewImageDepth(cv::Mat*)));
      connect(p_trackingThread, SIGNAL(updatedImageDataDepthMask(cv::Mat*)), 
              p_window, SLOT(slotNewImageDepthMask(cv::Mat*)));
      
      // background loading state
      connect(p_trackingThread, SIGNAL(updateAccumulationState(float)), 
              p_window, SLOT(slotNewCreateBackgroundPercentage(float)));
      
      // background reset and update
      connect(p_window, SIGNAL(fireNewBackgroundCreation()), 
              p_trackingThread, SLOT(slotRecreateBackground()));
      
      // tilt angle
      connect(p_window, SIGNAL(fireNewTiltAngle(int)), 
              p_trackingThread, SLOT(slotChangeCameraTiltAngle(int)));
      
      // save settings
      connect(p_window, SIGNAL(fireSaveSettings()), 
              this, SLOT(slotSaveGUIDataPersitent()));
      
      // connect modulation values
      connect(p_window, SIGNAL(fireColorModChanged(bool,int,int)), 
              p_trackingThread, SLOT(slotChangeColorMod(bool,int,int)));
      connect(p_window, SIGNAL(fireDepthModChanged(bool,int)), 
              p_trackingThread, SLOT(slotChangeDepthMod(bool,int)));
      
      // update and stale rate
      connect(p_window, SIGNAL(fireUpdateRateChanged(int)), 
              p_trackingThread, SLOT(slotChangeUpdateRate(int)));
      connect(p_window, SIGNAL(fireClearRateChanged(int)), 
              p_trackingThread, SLOT(slotChangeClearRate(int)));
      
      // connect perimeter settings
      connect(p_window, SIGNAL(fireUpdatePeriScaleColor(int)), 
              p_trackingThread, SLOT(slotUpdatePerimScaleColor(int)));
      connect(p_window, SIGNAL(fireUpdatePeriScaleDepth(int)), 
              p_trackingThread, SLOT(slotUpdatePerimScaleDepth(int)));
      
      // connect start frames
      connect(p_window, SIGNAL(fireUpdateStartFrames(int)), 
              p_trackingThread, SLOT(slotUpdateAkkumulationStartFrames(int)));
   }
   
   // create api
   if(m_runAPI) {
      p_apiHandler = new DFApiHandler(this, p_configuration);
   }
}

// ===========================================
// SLOT: gets data from gui and saves it 
// persitent to configuration
// ===========================================
void DeskFinder::slotSaveGUIDataPersitent() {
   if(m_runGUI) {
      qDebug() << "[INFO] Save GUI configuration persitent...";
      
      p_configuration->setValue("camera_tilt_angle", QString("%1").arg(p_window->tiltAngle()));
      p_configuration->setValue("yuv_max_mods_0", QString("%1").arg(p_window->advMaxMod1()));
      p_configuration->setValue("yuv_max_mods_1", QString("%1").arg(p_window->advMaxMod2()));
      p_configuration->setValue("yuv_max_mods_2", QString("%1").arg(p_window->advMaxMod3()));
      p_configuration->setValue("yuv_min_mods_0", QString("%1").arg(p_window->advMinMod1()));
      p_configuration->setValue("yuv_min_mods_1", QString("%1").arg(p_window->advMinMod2()));
      p_configuration->setValue("yuv_min_mods_2", QString("%1").arg(p_window->advMinMod3()));
      p_configuration->setValue("bw_max_mod", QString("%1").arg(p_window->advDepthMaxMod()));
      p_configuration->setValue("bw_min_mod", QString("%1").arg(p_window->advDepthMinMod())); 
      p_configuration->setValue("accumlate_frame_at", QString("%1").arg(p_window->updateRate()));
      p_configuration->setValue("clear_stale_entries_at", QString("%1").arg(p_window->clearRate()));    
      p_configuration->setValue("perimeter_scale_color", QString("%1").arg((float)(p_window->periScaleColor()/10.0)));
      p_configuration->setValue("perimeter_scale_depth", QString("%1").arg((float)(p_window->periScaleDepth()/10.0)));  
      p_configuration->setValue("akkumulation_start_frames", QString("%1").arg(p_window->createStartFrames()));   
      
      // write
      p_configuration->writeConfiguration();
      qDebug() << "[INFO] ... saving configuration done.";
   }
}




