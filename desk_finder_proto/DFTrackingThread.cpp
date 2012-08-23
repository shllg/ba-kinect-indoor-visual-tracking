#include "DFTrackingThread.h"

#include <QTime>

// ===========================================
// DFTrackingThread constructor
// ===========================================
DFTrackingThread::DFTrackingThread(QObject *parent, DFConfiguration * config) :
p_parent(parent), p_configuration(config) { }

// ===========================================
// DFTrackingThread destructor
// ===========================================
DFTrackingThread::~DFTrackingThread() {
   if(p_freenectGrabber) {
      p_freenectGrabber->setShouldExit();
      p_freenectGrabber->exit(0);
   }
   while(p_freenectGrabber->isRunning());             // wait for grabber thread to finish
   
   p_freenectGrabber = 0;
   p_configuration = 0;
   p_parent = 0;
}

// ===========================================
// 
// ===========================================
void DFTrackingThread::run() {
   initialize();
   exec();
}

// ===========================================
// Initializing method
// ===========================================
void DFTrackingThread::initialize() {
   // configuration
   m_shouldExit = false;   
   m_tilt_angle = 0;
   
   // load freenect grabber
   p_freenectGrabber = new FreenectGrabber();
   p_freenectGrabber->connectToDevice();
   loadCalibrationData();   
   
   receiveImages();
}


// ===========================================
// reads the images from the kinect device
// and manages the life cycle
// ===========================================
void DFTrackingThread::receiveImages() {  
   int frameCount = 0;
   int max_frame_count = 100000;
   int start_frame_counter = 0;
   int max_start_frame_counter = 100;
   int accumlate_frame_at = 500;
   int clear_stale_entries_at = 1000;
   int camera_tilt_angle = 0;
   float algorithm_hit_time = 1.0f;
   bool accumulate_now = false;
   bool clear_stale_entries_now = false;
   int yuv_max_mods[3] = {3, 1, 1};
   int yuv_min_mods[3] = {10, 1, 1};
   int bw_max_mod = 3;
   int bw_min_mod = 1;
   bool modulationChanged = true;

   QTime time;
   
   // load config
   if(p_configuration->contains("akkumulation_start_frames")) {
      max_start_frame_counter = p_configuration->value("akkumulation_start_frames").toInt();
   }
   if(p_configuration->contains("accumlate_frame_at")) {
      accumlate_frame_at = p_configuration->value("accumlate_frame_at").toInt();
   }
   if(p_configuration->contains("clear_stale_entries_at")) {
      clear_stale_entries_at = p_configuration->value("clear_stale_entries_at").toInt();
   }
   if(p_configuration->contains("camera_tilt_angle")) {
      camera_tilt_angle = p_configuration->value("camera_tilt_angle").toInt();
   }
   if(p_configuration->contains("algorithm_hit_time")) {
      algorithm_hit_time = p_configuration->value("algorithm_hit_time").toFloat();
   }
   if(p_configuration->contains("yuv_max_mods_0")) {
      yuv_max_mods[0] = p_configuration->value("yuv_max_mods_0").toInt();
   }
   if(p_configuration->contains("yuv_max_mods_1")) {
      yuv_max_mods[1] = p_configuration->value("yuv_max_mods_1").toInt();
   }
   if(p_configuration->contains("yuv_max_mods_2")) {
      yuv_max_mods[2] = p_configuration->value("yuv_max_mods_2").toInt();
   }
   if(p_configuration->contains("yuv_min_mods_0")) {
      yuv_min_mods[0] = p_configuration->value("yuv_min_mods_0").toInt();
   }
   if(p_configuration->contains("yuv_min_mods_1")) {
      yuv_min_mods[1] = p_configuration->value("yuv_min_mods_1").toInt();
   }
   if(p_configuration->contains("yuv_min_mods_2")) {
      yuv_min_mods[2] = p_configuration->value("yuv_min_mods_2").toInt();
   }
   if(p_configuration->contains("bw_max_mod")) {
      bw_max_mod = p_configuration->value("bw_max_mod").toInt();
   }
   if(p_configuration->contains("bw_min_mod")) {
      bw_min_mod = p_configuration->value("bw_min_mod").toInt();
   }
   
   // initialize rgb processor
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   // grab first frame for initializations
   p_freenectGrabber->setTiltAngle(camera_tilt_angle);
   p_freenectGrabber->start();
   p_freenectGrabber->waitForNextFrame();
   p_freenectGrabber->copyImageTo(m_currentFrame);
   processor.processImage(m_currentFrame);
   m_image_color = (IplImage) m_currentFrame.rgbRef();
   m_image_depth = (IplImage) m_currentFrame.depthRef();
   
   // create image masks
   IplImage * iMaskColor = cvCreateImage(cvGetSize(&m_image_color), IPL_DEPTH_8U, 1);
   IplImage * iMaskDepth = cvCreateImage(cvGetSize(&m_image_depth), IPL_DEPTH_8U, 1);
   
   // initialize algorithms
   m_advancedYUVSubtractor.initialize(&m_image_color);
   m_advancedBWSubtractor.initialize(&m_image_depth);
   
   // define result images that will be emitted
   cv::Mat3b resultColor(&m_image_color);
   cv::Mat_<double> resultColorMask(iMaskColor);
   cv::Mat_<double> resultDepth(&m_image_depth);
   cv::Mat_<double> resultDepthMask(iMaskDepth);
   
   // start time counter 
   time.start();
   
   // application loop
   while(!m_shouldExit) {
      
      // get next frame
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
   
      // set channel modulations if the modulation was changed
      if(modulationChanged) {
         modulationChanged = false;
         m_advancedYUVSubtractor.setMaxMod(0, yuv_max_mods[0]);
         m_advancedYUVSubtractor.setMaxMod(1, yuv_max_mods[1]);
         m_advancedYUVSubtractor.setMaxMod(2, yuv_max_mods[2]);
         m_advancedYUVSubtractor.setMinMod(0, yuv_min_mods[0]);
         m_advancedYUVSubtractor.setMinMod(1, yuv_min_mods[1]);
         m_advancedYUVSubtractor.setMinMod(2, yuv_min_mods[2]);
         
         m_advancedBWSubtractor.setMaxMod(bw_max_mod);
         m_advancedBWSubtractor.setMinMod(bw_min_mod);
      }
   
      // call algorith after a specified time
      if(time.elapsed() >= (algorithm_hit_time*1000.0f) ||
         start_frame_counter < max_start_frame_counter) {
      
         // get images
         m_image_color = (IplImage) m_currentFrame.rgbRef();
         m_image_depth = (IplImage) m_currentFrame.depthRef(); 
           
         // check if to accumulate
         if(start_frame_counter < max_start_frame_counter) {
            if(start_frame_counter == 0)
               qDebug() << "[INFO] Start to create basic background model.";
            accumulate_now = true;   
            start_frame_counter++;         
         }
         if(frameCount % accumlate_frame_at == 0) accumulate_now = true;
         
         // check if to clear stale entries
         if(frameCount % clear_stale_entries_at == 0) clear_stale_entries_now = true;
         
         // accumulate background
         if(accumulate_now) {
            m_advancedYUVSubtractor.accumulateBackground(&m_image_color);  
            m_advancedBWSubtractor.accumulateBackground(&m_image_depth);
            clear_stale_entries_now = true;
         } else if(clear_stale_entries_now) {
            qDebug() << "[INFO] Clearing stale entries.";
            clear_stale_entries_now = false;
            m_advancedYUVSubtractor.clearStaleEntries();
            m_advancedBWSubtractor.clearStaleEntries();
         }
      
         // background difference
         m_advancedYUVSubtractor.backgroundDifference(&m_image_color, iMaskColor);
         m_advancedBWSubtractor.backgroundDifference(&m_image_depth, iMaskDepth); 
         
         // prepare images for emitting
         resultColor = cv::Mat3b(&m_image_color);
         resultColorMask = cv::Mat_<double>(iMaskColor);
         resultDepth = cv::Mat_<double>(&m_image_depth);
         resultDepthMask = cv::Mat_<double>(iMaskDepth);
         
         // emit new images
         emit updatedImageDataColor(&resultColor);
         emit updatedImageDataColorMask(&resultColorMask);
         emit updatedImageDataDepth(&resultDepth);
         emit updatedImageDataDepthMask(&resultDepthMask);
           
         // reset frame count
         if(frameCount >= max_frame_count) frameCount = 0;
           
         // finish loop
         frameCount++;
         time.restart();
      }
      
      cv::waitKey(10);
   }
   
   // clear pointers
   delete iMaskColor;
   delete iMaskDepth;
}

// ===========================================
// loads and sets the calibration data
// ===========================================
void DFTrackingThread::loadCalibrationData() {
   ntk::RGBDCalibration* calib_data = 0;
   calib_data = p_freenectGrabber->calibrationData();
   QString path = "../../kinect_calibration.yml";
   if(p_configuration->contains("calibration_file_path")) {
      path = p_configuration->value("calibration_file_path");
   }
   
   if (QDir::current().exists(path)) {
      qDebug() << "[INFO] Using " << path << " for calibration ...";
      calib_data = new RGBDCalibration();
      calib_data->loadFromFile(path.toLocal8Bit().data());
      p_freenectGrabber->setCalibrationData(*calib_data);
      qDebug() << "[INFO] ... calibration finished.";
   } else {
      qWarning() << "[WARNING] calibration file " << path << " is missing!";
   }
}
