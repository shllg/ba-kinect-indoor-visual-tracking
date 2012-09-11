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
   m_shouldRecreate = false;
   m_updateRate = 500;
   m_clearRate = 1000;
   m_periScaleColor = 4.0;
   m_periScaleDepth = 4.0;
   m_akkumulationStartFrames = 1000;
   
   // clear memory storage
   p_mem_storage_color = NULL;
   p_mem_storage_depth = NULL;
   p_contours_color = NULL;
   p_contours_depth = NULL;
   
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
   float algorithm_hit_time = 1.0f;
   bool accumulate_now = false;
   bool clear_stale_entries_now = false;
   m_yuv_max_mods[0] = 3;
   m_yuv_max_mods[1] = 1;
   m_yuv_max_mods[2] = 1;
   m_yuv_min_mods[0] = 10;
   m_yuv_min_mods[1] = 1;
   m_yuv_min_mods[2] = 1;
   m_bw_max_mod = 3;
   m_bw_min_mod = 1;
   bool modulationChanged = true;
	CvScalar green = CV_RGB(0,250,0); 

   QTime time;
   
   // load config
   if(p_configuration->contains("akkumulation_start_frames")) {
      m_akkumulationStartFrames = p_configuration->value("akkumulation_start_frames").toInt();
   }
   if(p_configuration->contains("accumlate_frame_at")) {
      m_updateRate = p_configuration->value("accumlate_frame_at").toInt();
   }
   if(p_configuration->contains("clear_stale_entries_at")) {
      m_clearRate = p_configuration->value("clear_stale_entries_at").toInt();
   }
   if(p_configuration->contains("camera_tilt_angle")) {
      m_tilt_angle = p_configuration->value("camera_tilt_angle").toInt();
   }
   if(p_configuration->contains("algorithm_hit_time")) {
      algorithm_hit_time = p_configuration->value("algorithm_hit_time").toFloat();
   }
   if(p_configuration->contains("yuv_max_mods_0")) {
      m_yuv_max_mods[0] = p_configuration->value("yuv_max_mods_0").toInt();
   }
   if(p_configuration->contains("yuv_max_mods_1")) {
      m_yuv_max_mods[1] = p_configuration->value("yuv_max_mods_1").toInt();
   }
   if(p_configuration->contains("yuv_max_mods_2")) {
      m_yuv_max_mods[2] = p_configuration->value("yuv_max_mods_2").toInt();
   }
   if(p_configuration->contains("yuv_min_mods_0")) {
      m_yuv_min_mods[0] = p_configuration->value("yuv_min_mods_0").toInt();
   }
   if(p_configuration->contains("yuv_min_mods_1")) {
      m_yuv_min_mods[1] = p_configuration->value("yuv_min_mods_1").toInt();
   }
   if(p_configuration->contains("yuv_min_mods_2")) {
      m_yuv_min_mods[2] = p_configuration->value("yuv_min_mods_2").toInt();
   }
   if(p_configuration->contains("bw_max_mod")) {
      m_bw_max_mod = p_configuration->value("bw_max_mod").toInt();
   }
   if(p_configuration->contains("bw_min_mod")) {
      m_bw_min_mod = p_configuration->value("bw_min_mod").toInt();
   }
   if(p_configuration->contains("perimeter_scale_color")) {
      m_periScaleColor = p_configuration->value("perimeter_scale_color").toFloat();
   }
   if(p_configuration->contains("perimeter_scale_depth")) {
      m_periScaleDepth = p_configuration->value("perimeter_scale_depth").toFloat();
   }
   
   // initialize rgb processor
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   // grab first frame for initializations
   p_freenectGrabber->setTiltAngle(m_tilt_angle);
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
      
      // check configuration
      if(m_shouldRecreate) {
         m_shouldRecreate = false;
         start_frame_counter = 0;
      }
      p_freenectGrabber->setTiltAngle(m_tilt_angle);
      
      // get next frame
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
   
      // set channel modulations if the modulation was changed
      if(modulationChanged) {
         modulationChanged = false;
         m_advancedYUVSubtractor.setMaxMod(0, m_yuv_max_mods[0]);
         m_advancedYUVSubtractor.setMaxMod(1, m_yuv_max_mods[1]);
         m_advancedYUVSubtractor.setMaxMod(2, m_yuv_max_mods[2]);
         m_advancedYUVSubtractor.setMinMod(0, m_yuv_min_mods[0]);
         m_advancedYUVSubtractor.setMinMod(1, m_yuv_min_mods[1]);
         m_advancedYUVSubtractor.setMinMod(2, m_yuv_min_mods[2]);
         
         m_advancedBWSubtractor.setMaxMod(m_bw_max_mod);
         m_advancedBWSubtractor.setMinMod(m_bw_min_mod);
      }
   
      // call algorith after a specified time
      if(time.elapsed() >= (algorithm_hit_time*1000.0f) ||
         start_frame_counter < m_akkumulationStartFrames) {
      
         // get images
         m_image_color = (IplImage) m_currentFrame.rgbRef();
         m_image_depth = (IplImage) m_currentFrame.depthRef(); 
           
         // check if to accumulate
         if(start_frame_counter < m_akkumulationStartFrames) {
            // debug start
            if(start_frame_counter == 0)
               qDebug() << "[INFO] Start to create basic background model. ";
            
            accumulate_now = true;   
            start_frame_counter++;    
            
            // emit percentage state
            emit updateAccumulationState((float)(start_frame_counter * 100.0 / m_akkumulationStartFrames));
            
            // debug finish
            if(start_frame_counter >= m_akkumulationStartFrames - 1)
               qDebug() << "[INFO] Finished to create basic background model.";     
         }
         if(m_updateRate > 0 && frameCount % m_updateRate == 0) 
            accumulate_now = true;
         
         // check if to clear stale entries
         if(m_clearRate > 0 && frameCount % m_clearRate == 0) 
            clear_stale_entries_now = true;
         
         // accumulate background
         if(accumulate_now) {
            m_advancedYUVSubtractor.accumulateBackground(&m_image_color);  
            m_advancedBWSubtractor.accumulateBackground(&m_image_depth);
            accumulate_now = false;
            clear_stale_entries_now = true;
         } else if(clear_stale_entries_now) {
            qDebug() << "[INFO] Clearing stale entries.";
            clear_stale_entries_now = false;
            m_advancedYUVSubtractor.clearStaleEntries();
            m_advancedBWSubtractor.clearStaleEntries();
         }
      
         // just call this part if this is not the start accumulation
         if(start_frame_counter >= m_akkumulationStartFrames) {
            // background difference
            m_advancedYUVSubtractor.backgroundDifference(&m_image_color, iMaskColor);
            m_advancedBWSubtractor.backgroundDifference(&m_image_depth, iMaskDepth);
            
            // load connected components
            int num_left = 10, num_right = 10;
            CvRect * rects_left = new CvRect[num_left];
            CvRect * rects_right = new CvRect[num_right];
            CvPoint * centers_left = new CvPoint[num_left];
            CvPoint * centers_right = new CvPoint[num_right];
            connectedComponentsColor(iMaskColor, 1, m_periScaleColor, &num_left, rects_left, centers_left);
            connectedComponentsDepth(iMaskDepth, 1, m_periScaleDepth, &num_right, rects_right, centers_right); 
            
            // draw rects
            int n;
            for(n = 0; n < num_left; n++) {
            CvPoint p = cvPoint(rects_left[n].x, rects_left[n].y);
            cvRectangle(&m_image_color, p, cvPoint(rects_left[n].x+rects_left[n].width, rects_left[n].y+rects_left[n].height), green);
            }
            for(n = 0; n < num_left; n++) {
            CvPoint p = cvPoint(rects_right[n].x, rects_right[n].y);
            cvRectangle(&m_image_depth, p, cvPoint(rects_right[n].x+rects_right[n].width, rects_right[n].y+rects_right[n].height), cvScalar(1));
            }

         }
         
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
         time.restart();
         frameCount++;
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

// ===========================================
// Contour segmentation
// ===========================================
void DFTrackingThread::connectedComponentsColor(IplImage *mask, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {
	if( p_mem_storage_color==NULL ) p_mem_storage_color = cvCreateMemStorage(0);
   else cvClearMemStorage(p_mem_storage_color);
   connectedComponents(p_mem_storage_color, p_contours_color, mask, &m_image_color, poly1_hull0, perimScale, num, bbs, centers);   
}
void DFTrackingThread::connectedComponentsDepth(IplImage *mask, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {
   if( p_mem_storage_depth==NULL ) p_mem_storage_depth = cvCreateMemStorage(0);
   else cvClearMemStorage(p_mem_storage_depth);
   connectedComponents(p_mem_storage_depth, p_contours_depth, mask, &m_image_depth, poly1_hull0, perimScale, num, bbs, centers);   
}

void DFTrackingThread::connectedComponents(CvMemStorage * mem_storage, CvSeq * contours, IplImage *mask, IplImage * img, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {   
   int close_itr = 1; // TODO: this value is important for noise reduction
   int contour_approximation_level = 2;
   
   // clean up raw mask
	cvMorphologyEx( mask, mask, NULL, NULL, MORPH_OPEN, close_itr );
	cvMorphologyEx( mask, mask, NULL, NULL, MORPH_OPEN, close_itr ); 
	CvScalar green = CV_RGB(0,250,0);
   
   
   // find contours around bigger 
	CvContourScanner scanner = cvStartFindContours(mask,mem_storage,sizeof(CvContour),CV_RETR_EXTERNAL,CV_CHAIN_APPROX_SIMPLE);
	CvSeq* c;
	int numCont = 0;
	while( (c = cvFindNextContour( scanner )) != NULL ) {
		double len = cvContourPerimeter( c );      
		double q = (mask->height + mask->width) / perimScale;           //calculate perimeter len threshold
		if( len < q ) {                                                //Get rid of blob if it's perimeter is too small
			cvSubstituteContour( scanner, NULL );
      } else {                                                       //Smooth it's edges if it's large enough
		   CvSeq* c_new;
			if(poly1_hull0)                                             //Polygonal approximation of the segmentation
	            c_new = cvApproxPoly(c,sizeof(CvContour),mem_storage,CV_POLY_APPROX_DP, contour_approximation_level,0);
			else                                                        //Convex Hull of the segmentation
				c_new = cvConvexHull2(c,mem_storage,CV_CLOCKWISE,1);
         cvSubstituteContour( scanner, c_new );
			numCont++;
        }
	}
	contours = cvEndFindContours( &scanner );
   
   // PAINT THE FOUND REGIONS BACK INTO THE IMAGE
	//cvZero( mask );
   cvSet(mask, cvScalar(1));
	IplImage *maskTemp;
	//CALC CENTER OF MASS AND OR BOUNDING RECTANGLES
	if(num != NULL)
	{
		int N = *num, numFilled = 0, i=0;
		CvMoments moments;
		double M00, M01, M10;
		maskTemp = cvCloneImage(mask);
		for(i=0, c=contours; c != NULL; c = c->h_next,i++ )
		{
			if(i < N) //Only process up to *num of them
			{
				cvDrawContours(maskTemp,c,CV_CVX_WHITE, CV_CVX_WHITE,-1,CV_FILLED,8);
				//Find the center of each contour
				if(centers != NULL)
				{
					cvMoments(maskTemp,&moments,1);
					M00 = cvGetSpatialMoment(&moments,0,0);
					M10 = cvGetSpatialMoment(&moments,1,0);
					M01 = cvGetSpatialMoment(&moments,0,1);
					centers[i].x = (int)(M10/M00);
					centers[i].y = (int)(M01/M00);
				}
				//Bounding rectangles around blobs
				if(bbs != NULL)
				{
					bbs[i] = cvBoundingRect(c);
				}
				cvZero(maskTemp);
				numFilled++;
			}
			//Draw filled contours into mask
			cvDrawContours(mask,c,CV_CVX_WHITE,CV_CVX_WHITE,-1,CV_FILLED,8);  // draw to central mask
         //cvDrawContours(img, c, red, blue, 1, 2, 8);             // draw to rgb
		} //end looping over contours
		*num = numFilled;
		cvReleaseImage( &maskTemp);
	}
	//ELSE JUST DRAW PROCESSED CONTOURS INTO THE MASK
	else
	{
		for( c=contours; c != NULL; c = c->h_next )
		{
			cvDrawContours(mask,c,CV_CVX_WHITE, CV_CVX_BLACK,-1,CV_FILLED,8);
         //cvDrawContours(img, c, red, blue, 1, 2, 8);             // draw to rgb
         CvRect rect = cvBoundingRect(c, 0);
         cvRectangle(img, cvPoint(rect.x, rect.y), cvPoint(rect.x+rect.width, rect.y+rect.height), green);
		}
	}
   
}

// ===========================================
// SLOT: to recreate the background
// ===========================================
void DFTrackingThread::slotRecreateBackground() {
   m_shouldRecreate = true;
}

// ===========================================
// SLOT: to change the camera angle
// ===========================================
void DFTrackingThread::slotChangeCameraTiltAngle(int angle) {
   m_tilt_angle = angle;
}

// ===========================================
// SLOT: color modulations
// ===========================================
void DFTrackingThread::slotChangeColorMod(bool max, int index, int value) {
   if(max) {
      m_yuv_max_mods[index] = value;
   } else {
      m_yuv_min_mods[index] = value;
   }
}

// ===========================================
// SLOT: depth modulations
// ===========================================
void DFTrackingThread::slotChangeDepthMod(bool max, int value) {
   if(max) {
      m_bw_max_mod = value;
   } else {
      m_bw_min_mod = value;
   }
}

// ===========================================
// SLOT: to change the cb update rate
// ===========================================
void DFTrackingThread::slotChangeUpdateRate(int updateRate) {
   m_updateRate = updateRate;
}

// ===========================================
// SLOT: to change the cb clear rate
// ===========================================
void DFTrackingThread::slotChangeClearRate(int clearRate) {
   m_clearRate = clearRate;
}

// ===========================================
// SLOT: to change the perimeter scale 
// value for color image
// ===========================================
void DFTrackingThread::slotUpdatePerimScaleColor(int value) {
   m_periScaleColor = (float)(value/10.0);
}

// ===========================================
// SLOT: to change the perimeter scale 
// value for depth image
// ===========================================
void DFTrackingThread::slotUpdatePerimScaleDepth(int value) {
   m_periScaleDepth = (float)(value/10.0);
}

// ===========================================
// SLOT: to change the number of frames that
// get into bg calculation
// ===========================================
void DFTrackingThread::slotUpdateAkkumulationStartFrames(int value) {
   m_akkumulationStartFrames = value;
}
