/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 


#include "AdvancedYUVSubtractor.h"
#include <cv.h>

#include <iostream>
using namespace std;

// ===========================================
// constructor
// ===========================================
AdvancedYUVSubtractor::AdvancedYUVSubtractor(QObject *parent) {
   
}

// ===========================================
// destructor
// ===========================================
AdvancedYUVSubtractor::~AdvancedYUVSubtractor() {
   if(p_yuvImage) cvReleaseImage(&p_yuvImage);
   delete [] p_cb;   
}

// ===========================================
// initialize method, needs the first frame
// ===========================================
void AdvancedYUVSubtractor::initialize(IplImage * i) {
   p_yuvImage = cvCloneImage(i);
	//p_iMask = cvCreateImage( cvGetSize(i), IPL_DEPTH_8U, 1 );
	//cvSet(p_iMask,cvScalar(255));
   
   m_imageLength = i->width * i->height;
   p_cb = new codeBook[m_imageLength];
   m_numberChannels = CHANNELS;
   
   for(int f = 0; f < m_imageLength; f++) {
      p_cb[f].numEntries = 0;
   }
   for(int n = 0; n < m_numberChannels; n++) {
      m_cbBounds[n] = 10;    // learning boundaries factor
   }
   
   // allow threshold settings for all channels simultaneously
   m_channelsActive[0] = true;
   m_channelsActive[1] = true;
   m_channelsActive[2] = true;
   
	m_maxMod[0] = 3;  //Set color thresholds to default values
	m_minMod[0] = 10;
	m_maxMod[1] = 1;
	m_minMod[1] = 1;
	m_maxMod[2] = 1;
	m_minMod[2] = 1;
}



// ===========================================
// 
// ===========================================   
void AdvancedYUVSubtractor::accumulateBackground(IplImage * i) {
   // convert to YUV image
   cvCvtColor(i, p_yuvImage, CV_BGR2YCrCb);
   p_Color = (uchar *)((p_yuvImage)->imageData);
   for(int c = 0; c < m_imageLength; c++) {
      updateCodebook(p_Color, p_cb[c], m_cbBounds, m_numberChannels);
      p_Color += 3;
   }
}

// ===========================================
// 
// ===========================================
int AdvancedYUVSubtractor::clearStaleEntries() {
   return clearStaleEntries(*p_cb);
}

// ===========================================
// 
// ===========================================
void AdvancedYUVSubtractor::backgroundDifference(IplImage * i, IplImage * iMask) {
   cvCvtColor(i, p_yuvImage, CV_BGR2YCrCb);
   cvSet(iMask, cvScalar(1));
   uchar maskPixelCodeBook;
	p_Color = (uchar *)((p_yuvImage)->imageData);            // 3 channel yuv image
	uchar *pMask = (uchar *)((iMask)->imageData);    // 1 channel image
   
   for(int c = 0; c < m_imageLength; c++) {
      maskPixelCodeBook = backgroundDifference(p_Color, p_cb[c], m_numberChannels, m_minMod, m_maxMod);
      *pMask++ = maskPixelCodeBook;
      p_Color += 3;
   }
}


// protected

// ===========================================
// 
// ===========================================
int AdvancedYUVSubtractor::updateCodebook(uchar * p, codeBook &c, unsigned * cbBounds, int numChannels) {
   // record increment event
   if(c.numEntries == 0) c.t = 0;
   c.t += 1;
   
   // set high and low boundaries
   int n = 0;
   unsigned int high[3], low[3];
   for(; n < numChannels; n++) {
      // high
      high[n] = *(p+n) + *(cbBounds+n);
      if(high[n] > 255) high[n] = 255;
      
      // low
      if(*(p+n) - *(cbBounds+n) <= 0)
         low[n] = 0;
      else
         low[n] = *(p+n) - *(cbBounds+n);
   }
   
   // check if data is inside of max and min boundaries
   int matchChannel = 0;
   int i = 0;
   for(; i < c.numEntries; i++) {
      matchChannel = 0;
      for(n = 0; n < numChannels; n++) {
         // check if there is an entry for the current channel    
         if((c.cb[i]->learnLow[n] <= *(p+n)) && (*(p+n) <= c.cb[i]->learnHigh[n])) {
            matchChannel += 1;
         }
      }
      
      // if there was a match in each channel
      if(matchChannel == numChannels) {     
         c.cb[i]->t_last_update = c.t;  // last update is handled via access count, not via time
         
         // adjust the codeword for the channels
         for(n = 0; n < numChannels; n++) {
            if(c.cb[i]->max[n] < *(p+n)) {
               c.cb[i]->max[n] = *(p+n);
            } else if(c.cb[i]->min[n] > *(p+n)) {
               c.cb[i]->min[n] = *(p+n);
            }
         }
         break;   // break prevents i from increment > if i == c.numEntries 
                  // a new code word will be created later
      }
   }
   
   // set the longest time of inactivity for codebook entries
   // to determine stale entries
   int s = 0;
   for(; s < c.numEntries; s++) {
      int negativeRunCount = c.t - c.cb[s]->t_last_update;
      if(negativeRunCount >= 0 && c.cb[s]->stale < negativeRunCount)
         c.cb[s]->stale = negativeRunCount;
   }
   
   // create a new code word if i-for-loop did not break
   if(i == c.numEntries) {
      code_element **elements = new code_element * [c.numEntries+1];
      for(int j = 0; j < c.numEntries; j++) {      // copy old entries
         Q_CHECK_PTR(c.cb[j]); 
         Q_ASSERT(c.cb[j]->stale >= 0);
         elements[j] = c.cb[j];
      }
      delete [] c.cb;             // delete old entries
      
      elements[c.numEntries] = new code_element;   // add the new code element
      Q_CHECK_PTR(elements[0]);                   
      Q_CHECK_PTR(elements[c.numEntries]);      
      
      for(n = 0; n < numChannels; n++) {           // set channel values for new entry
         elements[c.numEntries]->learnHigh[n] = high[n];
         elements[c.numEntries]->learnLow[n] = low[n];
         elements[c.numEntries]->max[n] = *(p+n);
         elements[c.numEntries]->min[n] = *(p+n);
      }
   
      elements[c.numEntries]->t_last_update = c.t;
      elements[c.numEntries]->stale = 0;
      c.cb = elements;                             // assign new elements array
      c.numEntries += 1;
   }
   
   // slowly append learning boundaries range
   for(n = 0; n < numChannels; n++) {
      if(c.cb[i]->learnHigh[n] < high[n])
         c.cb[i]->learnHigh[n] += 1;
      if(c.cb[i]->learnLow[n] > low[n])
         c.cb[i]->learnLow[n] -= 1;
   }
   
   // returns the index of the modified codebook
   return i;   
}

// ===========================================
// 
// ===========================================
int AdvancedYUVSubtractor::clearStaleEntries(codeBook &c) {
   int staleThresh = c.t >> 1;            // rule of thumb, half of the total running time (counts)
   int *keep = new int[c.numEntries];     // tracks which entries will be kept
   int keepCount = 0;
   
   // look which entries are too stale
   for(int i = 0; i < c.numEntries; i++) {
      if(c.cb[i]->stale > staleThresh) {
         keep[i] = 0;   // mark for destruction
      } else {
         keep[i] = 1;   // mark for keeping
         keepCount += 1;
      }
   }   
   
   // save only "good" ones in the result
   c.t = 0;
   code_element **elements = new code_element * [keepCount];
   int index = 0;
   for(int j = 0; j < c.numEntries; j++) {
      // if marked to keep
      if(keep[j]) { 
         // kept entries are reseted
         elements[index] = c.cb[j];
         elements[index]->stale = 0;
         elements[index]->t_last_update = 0;
         index += 1;
      }
   }
   
   // clean up
   delete [] keep;
   delete [] c.cb;
   c.cb = elements;
   int numCleared = c.numEntries - keepCount;
   c.numEntries = keepCount;
   
   // return number of cleared entries
   return numCleared;
}

// ===========================================
// 
// ===========================================
uchar AdvancedYUVSubtractor::backgroundDifference(uchar * p, codeBook &c, int numChannels, int * minMod, int * maxMod) {
   int matchChannels;
   
   // see if this pixel matches an existing codeword
   int i = 0;
   for(; i < c.numEntries; i++) {
      matchChannels = 0;
      for(int n = 0; n < numChannels; n++) {
         if((c.cb[i]->min[n] - minMod[n] <= *(p+n)) && (*(p+n) <= c.cb[i]->max[n] + maxMod[n]))
            matchChannels += 1;
         else
            break;
      }
      if(matchChannels == numChannels) {
         break;
      }
   }
   
   // return 255 if matches completely or zero if not
   if(i >= c.numEntries) return 255;
   return 0;
}


