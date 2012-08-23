/*
 * Central file of the application tracking.
 * The final application is desk_finder_proto.
 * This is a step to the mentioned program.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

#include "Tracking.h"

#include <iostream>
using namespace std;

#include <QDir>
#include <cv.h>

//Just some convienience macros
#define CV_CVX_WHITE	CV_RGB(0xff,0xff,0xff)
#define CV_CVX_BLACK	CV_RGB(0x00,0x00,0x00)


// ===========================================
// constructor
// ===========================================
Tracking::Tracking(QObject *parent) {
   cout << "> Tracking started" << endl;
   initialize();
}

// ===========================================
// Initializing method
// ===========================================
void Tracking::initialize() {  
   // create window
   p_mainWindow = new MainWindow();
   p_mainWindow->show();
   
   namedWindow("color");
   
   p_kinectThread = new TrackingThread();
   p_kinectThread->setMainWindow(p_mainWindow);
   p_kinectThread->start();
   connect(p_kinectThread, SIGNAL(updatedImageData()), p_mainWindow, SLOT(slotNewImageData()));
}


// ===========================================
// destructor
// ===========================================
Tracking::~Tracking() {
   if(p_kinectThread) {
      p_kinectThread->setShouldExit();
      p_kinectThread->exit(0);
   }
   while(p_kinectThread->isRunning());             // wait for kinect thread to finish

   delete p_kinectThread;
   delete p_mainWindow;
}



// //////////////////////////////////////////////////////////////////
// //////////////////////////////////////////////////////////////////
// //////////////////////////////////////////////////////////////////

// ===========================================
// constructor
// ===========================================
TrackingThread::TrackingThread(QObject *parent) {
   m_shouldExit = false;   
}

// ===========================================
// destructor
// ===========================================
TrackingThread::~TrackingThread() {
   if(p_freenectGrabber) {
      p_freenectGrabber->setShouldExit();
      p_freenectGrabber->exit(0);
   }
   while(p_freenectGrabber->isRunning());             // wait for grabber thread to finish
   
   p_mainWindow = 0;
   p_freenectGrabber = 0;
}


// ===========================================
// Initializing method
// ===========================================
void TrackingThread::initialize() {
   p_freenectGrabber = new FreenectGrabber();
   p_freenectGrabber->connectToDevice();
   
   p_mem_storage_color = NULL;
   p_mem_storage_depth = NULL;
   p_contours_color = NULL;
   p_contours_depth = NULL;
   
   m_tilt_angle = 0;
   
   receiveImages();
}


// ===========================================
// reads the images from the kinect device
// ===========================================
void TrackingThread::receiveImages() {    
   int frameCount = 0;
   float start_frame_counter = 100.0f;
   float max_start_frames = 100.0f;
   int u_acc_frames_at = 100;
   int c_s_e_at = 5000;
   int createModel = 0;
   float perimScale = 4.0;
   
   // load calibration data
   loadCalibrationData();
   
   // initialize rgb processor
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   // config and first frame
   p_freenectGrabber->setTiltAngle(0);
   p_freenectGrabber->start();
   p_freenectGrabber->waitForNextFrame();
   p_freenectGrabber->copyImageTo(m_currentFrame);
   processor.processImage(m_currentFrame);
   m_image_color = (IplImage) m_currentFrame.rgbRef();
   m_image_depth = (IplImage) m_currentFrame.depthRef();
   
   //VideoTracking
   //cv::Mat3b tmpLeft(&m_image_color);
   //VideoWriter * vidWriter = new VideoWriter("capture.avi", CV_FOURCC('D','I','V','X'), 15, tmpLeft.size(), true); 
   
   // set mask images
   IplImage * iMaskColor = cvCreateImage(cvGetSize(&m_image_color), IPL_DEPTH_8U, 1);
   IplImage * iMaskDepth = cvCreateImage(cvGetSize(&m_image_depth), IPL_DEPTH_8U, 1);
   
   // create background models
   m_advancedYUVSubtractor.initialize(&m_image_color);
   m_advancedBWSubtractor.initialize(&m_image_depth);
   
   
   // application loop
   while(!m_shouldExit) {
      // set tilt angle
      if(m_tilt_angle != p_mainWindow->tiltAngle()) {
         m_tilt_angle = p_mainWindow->tiltAngle();
         p_freenectGrabber->setTiltAngle(m_tilt_angle);
      } 
      
      // get next frame
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      
      // get images
      m_image_color = (IplImage) m_currentFrame.rgbRef();
      m_image_depth = (IplImage) m_currentFrame.depthRef();      
      
      // background accumulation
      if(p_mainWindow->createBackground()) {             // if GUI told to recreate images
         start_frame_counter = 0.0f;
         frameCount = 0;
         p_mainWindow->setCreateBackground(false);
      }
      if(start_frame_counter < max_start_frames) {
         m_advancedYUVSubtractor.accumulateBackground(&m_image_color);  
         m_advancedBWSubtractor.accumulateBackground(&m_image_depth);
       
         //increment
         p_mainWindow->updateBackgroundCreateStatus((int)(start_frame_counter * 100 / max_start_frames) + 1);  // set GUI 
         start_frame_counter += 1.0;
         createModel = 1;
      } else if(createModel) {
         createModel = 0;
         m_advancedYUVSubtractor.clearStaleEntries();
         m_advancedBWSubtractor.clearStaleEntries();
      }
      
      
      // set advanced adjustments
      if(p_mainWindow) {
         m_advancedYUVSubtractor.setMaxMod(0, p_mainWindow->advMaxMod1());
         m_advancedYUVSubtractor.setMaxMod(1, p_mainWindow->advMaxMod2());
         m_advancedYUVSubtractor.setMaxMod(2, p_mainWindow->advMaxMod3());  
         m_advancedYUVSubtractor.setMinMod(0, p_mainWindow->advMinMod1());
         m_advancedYUVSubtractor.setMinMod(1, p_mainWindow->advMinMod2());
         m_advancedYUVSubtractor.setMinMod(2, p_mainWindow->advMinMod3());   
         
         m_advancedBWSubtractor.setMaxMod(p_mainWindow->advDepthMaxMod());
         m_advancedBWSubtractor.setMinMod(p_mainWindow->advDepthMinMod());
         
         u_acc_frames_at = p_mainWindow->advRepeatUpdate();    
         c_s_e_at = p_mainWindow->advRepeatClear(); 
         perimScale = (float)(p_mainWindow->connectedCompPerimScale()/10.0);
         
         // set fps
         p_mainWindow->setFPS((int) p_freenectGrabber->frameRate());
      }
      

      // YUV color - reaccumulate & clear
      if(u_acc_frames_at > 0 && frameCount % u_acc_frames_at == 0) {
         m_advancedYUVSubtractor.accumulateBackground(&m_image_color);
         m_advancedBWSubtractor.accumulateBackground(&m_image_depth);
      }
      if(c_s_e_at > 0 && frameCount % c_s_e_at == 0) {
         m_advancedYUVSubtractor.clearStaleEntries();
         m_advancedBWSubtractor.clearStaleEntries();      
      }
      // reset frame count
      if(frameCount >= 4000) {
         frameCount = 0;
      }
      
      // background difference
      m_advancedYUVSubtractor.backgroundDifference(&m_image_color, iMaskColor);
      m_advancedBWSubtractor.backgroundDifference(&m_image_depth, iMaskDepth);   
      
      
      // clear mask images
      //connectedComponentsLeft(iMaskColor, 1, perimScale);
      //connectedComponentsRight(iMaskDepth, 1, perimScale);
      int num_left = 10, num_right = 10;
      CvRect * rects_left = new CvRect[num_left];
      CvRect * rects_right = new CvRect[num_right];
      CvPoint * centers_left = new CvPoint[num_left];
      CvPoint * centers_right = new CvPoint[num_right];
      
      connectedComponentsLeft(iMaskColor, 1, perimScale, &num_left, rects_left, centers_left);
      connectedComponentsRight(iMaskDepth, 1, perimScale, &num_right, rects_right, centers_right);
      
      // draw rects
	   CvScalar green = CV_RGB(0,250,0); 
      int n;
      for(n = 0; n < num_left; n++) {
         CvPoint p = cvPoint(rects_left[n].x, rects_left[n].y);
         
         //cout << centers_left[n].x << "/" << centers_left[n].y << endl;
         cvRectangle(&m_image_color, p, cvPoint(rects_left[n].x+rects_left[n].width, rects_left[n].y+rects_left[n].height), green);
      }
      for(n = 0; n < num_left; n++) {
         CvPoint p = cvPoint(rects_right[n].x, rects_right[n].y);
         
         //cout << centers_left[n].x << "/" << centers_left[n].y << endl;
         cvRectangle(&m_image_depth, p, cvPoint(rects_right[n].x+rects_right[n].width, rects_right[n].y+rects_right[n].height), cvScalar(1));
      }
      
      // view
      cv::Mat3b topLeft(&m_image_color);
      p_mainWindow->updateImage1(topLeft); 
      cv::Mat_<double> topRight(&m_image_depth);  
      p_mainWindow->updateImage3(topRight);
      
      cv::Mat_<double> bottomLeft(iMaskColor);
      p_mainWindow->updateImage2(bottomLeft); 
      
      cv::Mat_<double> bottomRight(iMaskDepth);
      p_mainWindow->updateImage4(bottomRight);  
      
      emit updatedImageData();  
      
      // finish loop
      frameCount++;
      cv::waitKey(10);
   }  
}

// ===========================================
// 
// ===========================================
void TrackingThread::run() {
   initialize();
   exec();
}

// ===========================================
// 
// ===========================================
void TrackingThread::connectedComponentsLeft(IplImage *mask, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {
	if( p_mem_storage_color==NULL ) p_mem_storage_color = cvCreateMemStorage(0);
   else cvClearMemStorage(p_mem_storage_color);
   connectedComponents(p_mem_storage_color, p_contours_color, mask, &m_image_color, poly1_hull0, perimScale, num, bbs, centers);   
}
void TrackingThread::connectedComponentsRight(IplImage *mask, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {
   if( p_mem_storage_depth==NULL ) p_mem_storage_depth = cvCreateMemStorage(0);
   else cvClearMemStorage(p_mem_storage_depth);
   connectedComponents(p_mem_storage_depth, p_contours_depth, mask, &m_image_depth, poly1_hull0, perimScale, num, bbs, centers);   
}

void TrackingThread::connectedComponents(CvMemStorage * mem_storage, CvSeq * contours, IplImage *mask, IplImage * img, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {   
   int close_itr = 1; // TODO: this value is important for noise reduction
   int contour_approximation_level = 2;
   
   // clean up raw mask
	cvMorphologyEx( mask, mask, NULL, NULL, MORPH_OPEN, close_itr );
	cvMorphologyEx( mask, mask, NULL, NULL, MORPH_OPEN, close_itr ); 
	CvScalar green = CV_RGB(0,250,0); 
   
   
   // find contours around bigger 
   //return;
	CvContourScanner scanner = cvStartFindContours(mask,mem_storage,sizeof(CvContour),CV_RETR_EXTERNAL,CV_CHAIN_APPROX_SIMPLE);
	CvSeq* c;
	int numCont = 0;
	while( (c = cvFindNextContour( scanner )) != NULL ) {
		double len = cvContourPerimeter( c );      
		double q = (mask->height + mask->width) /perimScale;           //calculate perimeter len threshold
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
// 
// ===========================================
void TrackingThread::loadCalibrationData() {
   ntk::RGBDCalibration* calib_data = 0;
   calib_data = p_freenectGrabber->calibrationData();
   
   if (QDir::current().exists("../../kinect_calibration.yml")) {
      cout << "[INFO] Using kinect_calibration.yml from local folder..." << endl;
      calib_data = new RGBDCalibration();
      calib_data->loadFromFile("../../kinect_calibration.yml");
      p_freenectGrabber->setCalibrationData(*calib_data);
      cout << "[INFO] ... calibration finished." << endl;
   } else {
      cout << "[WARNING] calibration file kinect_calibration.yml is missing!" << endl;
   }
   
   
}


