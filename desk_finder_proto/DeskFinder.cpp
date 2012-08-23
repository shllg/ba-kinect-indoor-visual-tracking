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
   }
   
   
   // create main window
   if(m_runGUI) {
      p_window = new DFApplicationWindow(this);
      p_window->show();
   }
   
   // create tracking thread
   p_trackingThread = new DFTrackingThread(this, p_configuration);
   p_trackingThread->start();
   
   // connect GUI with imaging thread
   if(m_runGUI) {
      qRegisterMetaType<cv::Mat*>("cv::Mat*");
      connect(p_trackingThread, SIGNAL(updatedImageDataColor(cv::Mat*)), 
              p_window, SLOT(slotNewImageColor(cv::Mat*)));
      connect(p_trackingThread, SIGNAL(updatedImageDataColorMask(cv::Mat*)), 
              p_window, SLOT(slotNewImageColorMask(cv::Mat*)));
      connect(p_trackingThread, SIGNAL(updatedImageDataDepth(cv::Mat*)), 
              p_window, SLOT(slotNewImageDepth(cv::Mat*)));
      connect(p_trackingThread, SIGNAL(updatedImageDataDepthMask(cv::Mat*)), 
              p_window, SLOT(slotNewImageDepthMask(cv::Mat*)));
   }
}