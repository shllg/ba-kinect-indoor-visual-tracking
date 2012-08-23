/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

#include "BackgroundSubtraction.h"

#include <iostream>
using namespace std;

#include <cv.h>

//Just some convienience macros
#define CV_CVX_WHITE	CV_RGB(0xff,0xff,0xff)
#define CV_CVX_BLACK	CV_RGB(0x00,0x00,0x00)


// ===========================================
// constructor
// ===========================================
BackgroundSubtraction::BackgroundSubtraction(QObject *parent) {
   cout << "> BackgroundSubtraction started" << endl;
   initialize();
}

// ===========================================
// Initializing method
// ===========================================
void BackgroundSubtraction::initialize() {  
   // create window
   p_mainWindow = new MainWindow();
   p_mainWindow->show();
   
   namedWindow("color");
   
   p_kinectThread = new KinectThread();
   p_kinectThread->setMainWindow(p_mainWindow);
   p_kinectThread->start();
   connect(p_kinectThread, SIGNAL(updatedImageData()), p_mainWindow, SLOT(slotNewImageData()));
}


// ===========================================
// destructor
// ===========================================
BackgroundSubtraction::~BackgroundSubtraction() {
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
KinectThread::KinectThread(QObject *parent) {
   m_shouldExit = false;   
}

// ===========================================
// destructor
// ===========================================
KinectThread::~KinectThread() {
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
void KinectThread::initialize() {
   p_freenectGrabber = new FreenectGrabber();
   p_freenectGrabber->connectToDevice();
   p_freenectGrabber->start();
	p_freenectGrabber->setTiltAngle(0);
   
   p_mem_storage_right = NULL;
   p_mem_storage_left = NULL;
   p_contours_right = NULL;
   p_contours_left = NULL;
   
   receiveImages();
}


// ===========================================
// reads the images from the kinect device
// ===========================================
void KinectThread::receiveImages() {    
   int frameCount = 0;
   float start_frame_counter = 100.0f;
   float max_start_frames = 100.0f;
   int u_acc_frames_at = 100;
   int c_s_e_at = 5000;
   int createModel = 0;
   float perimScale = 4.0;
   WindowShowMode mode = COLOR;
   
   // initialize rgb processor
   FreenectRGBDProcessor processor;
   processor.setFilterFlag(RGBDProcessorFlags::ComputeKinectDepthBaseline, true);
   
   // config and first frame
   p_freenectGrabber->waitForNextFrame();
   p_freenectGrabber->copyImageTo(m_currentFrame);
   processor.processImage(m_currentFrame);
   IplImage iplFrame_color = (IplImage) m_currentFrame.rgbRef();
   IplImage iplFrame_depth = (IplImage) m_currentFrame.depthRef();
   
   // set mask images
   IplImage * iMaskLeft = cvCreateImage(cvGetSize(&iplFrame_color), IPL_DEPTH_8U, 1);
   IplImage * iMaskRight = cvCreateImage(cvGetSize(&iplFrame_color), IPL_DEPTH_8U, 1);
   
   // create background models
   m_rgbSubtractor.initialize(&iplFrame_color);
   m_bwSubtractor.initialize(&iplFrame_depth);
   m_advancedYUVSubtractor.initialize(&iplFrame_color);
   m_advancedBWSubtractor.initialize(&iplFrame_depth);
   
   
   // application loop
   while(!m_shouldExit) {
      // get next frame
      p_freenectGrabber->waitForNextFrame();
      p_freenectGrabber->copyImageTo(m_currentFrame);
      processor.processImage(m_currentFrame);
      if(p_mainWindow)
         mode = p_mainWindow->windowMode();
      
      // get images
      iplFrame_color = (IplImage) m_currentFrame.rgbRef();
      iplFrame_depth = (IplImage) m_currentFrame.depthRef();
      
      
      // background accumulation
      if(p_mainWindow->createBackground()) {             // if GUI told to recreate images
         start_frame_counter = 0.0f;
         frameCount = 0;
         p_mainWindow->setCreateBackground(false);
         
         // reset models
         m_rgbSubtractor.resetImages();
         m_bwSubtractor.resetImages();
         // TODO: reset advanced rgb 
         // TODO: reset advanced bw 
      }
      if(start_frame_counter < max_start_frames) {
         m_rgbSubtractor.accumulateBackground(&iplFrame_color);
         m_bwSubtractor.accumulateBackground(&iplFrame_depth);
         m_advancedYUVSubtractor.accumulateBackground(&iplFrame_color);  
         m_advancedBWSubtractor.accumulateBackground(&iplFrame_depth);
       
         //increment
         p_mainWindow->updateBackgroundCreateStatus((int)(start_frame_counter * 100 / max_start_frames) + 1);  // set GUI 
         start_frame_counter += 1.0;
         createModel = 1;
      } else if(createModel) {
         createModel = 0;
         m_rgbSubtractor.createBackgroundModels();
         m_bwSubtractor.createBackgroundModels();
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
      }
      

      // YUV color - reaccumulate & clear
      if((mode == COLOR || mode == JUST_ADVANCED) && 
         u_acc_frames_at > 0 && frameCount % u_acc_frames_at == 0)
         m_advancedYUVSubtractor.accumulateBackground(&iplFrame_color);
      if((mode == COLOR || mode == JUST_ADVANCED) &&
         c_s_e_at > 0 && frameCount % c_s_e_at == 0)
         m_advancedYUVSubtractor.clearStaleEntries();
      // YUV bw - reaccumulate & clear
      // TODO: reaccumulate and clear bw
      if((mode == BLACK_WHITE || mode == JUST_ADVANCED) && 
         u_acc_frames_at > 0 && frameCount % u_acc_frames_at == 0)
         m_advancedBWSubtractor.accumulateBackground(&iplFrame_depth);
      if((mode == BLACK_WHITE || mode == JUST_ADVANCED) &&
         c_s_e_at > 0 && frameCount % c_s_e_at == 0)
         m_advancedBWSubtractor.clearStaleEntries();
      
      
      // reset frame count
      if(frameCount >= 4000) {
         frameCount = 0;
      }
      
      
      // background difference
      switch(mode) {
         case COLOR:
            m_rgbSubtractor.backgroundDifference(&iplFrame_color, iMaskLeft);
            m_advancedYUVSubtractor.backgroundDifference(&iplFrame_color, iMaskRight);         
            break;
         case BLACK_WHITE:
            m_bwSubtractor.backgroundDifference(&iplFrame_depth, iMaskLeft);
            m_advancedBWSubtractor.backgroundDifference(&iplFrame_depth, iMaskRight); 
            break;
         case JUST_SIMPLE:
            m_rgbSubtractor.backgroundDifference(&iplFrame_color, iMaskLeft);
            m_bwSubtractor.backgroundDifference(&iplFrame_depth, iMaskRight);
            break;
         case JUST_ADVANCED:
            m_advancedYUVSubtractor.backgroundDifference(&iplFrame_color, iMaskLeft);
            m_advancedBWSubtractor.backgroundDifference(&iplFrame_depth, iMaskRight);
            break;
         default:
            m_rgbSubtractor.backgroundDifference(&iplFrame_color, iMaskLeft);
            m_advancedYUVSubtractor.backgroundDifference(&iplFrame_color, iMaskRight);
            break;
      }      
      
      
      // clear mask images
      connectedComponentsLeft(iMaskLeft,1,perimScale);
      connectedComponentsRight(iMaskRight,1,perimScale);
      
      // view
      if(mode == BLACK_WHITE) {
         cv::Mat_<double> topLeft(&iplFrame_depth);
         p_mainWindow->updateImage1(topLeft); 
      } else {
         cv::Mat3b topLeft(&iplFrame_color);
         p_mainWindow->updateImage1(topLeft); 
      }
       
      if(mode == COLOR) {
         cv::Mat3b topRight(&iplFrame_color);  
         p_mainWindow->updateImage3(topRight);
      } else {
         cv::Mat_<double> topRight(&iplFrame_depth);  
         p_mainWindow->updateImage3(topRight);
      }  
      
      cv::Mat_<double> bottomLeft(iMaskLeft);
      p_mainWindow->updateImage2(bottomLeft); 
      
      cv::Mat_<double> bottomRight(iMaskRight);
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
void KinectThread::run() {
   initialize();
   exec();
}

// ===========================================
// 
// ===========================================
void KinectThread::connectedComponentsLeft(IplImage *mask, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {
	if( p_mem_storage_left==NULL ) p_mem_storage_left = cvCreateMemStorage(0);
   else cvClearMemStorage(p_mem_storage_left);
   connectedComponents(p_mem_storage_left, p_contours_left, mask, poly1_hull0, perimScale, num, bbs, centers);   
}
void KinectThread::connectedComponentsRight(IplImage *mask, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {
   if( p_mem_storage_right==NULL ) p_mem_storage_right = cvCreateMemStorage(0);
   else cvClearMemStorage(p_mem_storage_right);
   connectedComponents(p_mem_storage_right, p_contours_right, mask, poly1_hull0, perimScale, num, bbs, centers);   
}

void KinectThread::connectedComponents(CvMemStorage * mem_storage, CvSeq * contours, IplImage *mask, int poly1_hull0, float perimScale, int *num, CvRect *bbs, CvPoint *centers) {   
   int close_itr = 1; // TODO: this value is important for noise reduction
   int contour_approximation_level = 2;
   
   // clean up raw mask
	cvMorphologyEx( mask, mask, NULL, NULL, MORPH_OPEN, close_itr );
	cvMorphologyEx( mask, mask, NULL, NULL, MORPH_OPEN, close_itr );  
   
   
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
			cvDrawContours(mask,c,CV_CVX_WHITE,CV_CVX_WHITE,-1,CV_FILLED,8); //draw to central mask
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
		}
	}
   
}


