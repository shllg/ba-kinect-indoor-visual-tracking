/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 


#include "AdvancedBWSubtractor.h"
#include <cv.h>

#include <iostream>
using namespace std;

// ===========================================
// constructor
// ===========================================
AdvancedBWSubtractor::AdvancedBWSubtractor(QObject *parent) {
   
}

// ===========================================
// destructor
// ===========================================
AdvancedBWSubtractor::~AdvancedBWSubtractor() {
   if(p_yuvImage) cvReleaseImage(&p_yuvImage);
   delete [] p_cb;   
}

// ===========================================
// initialize method, needs the first frame
// ===========================================
void AdvancedBWSubtractor::initialize(IplImage * i) {
   p_yuvImage = cvCloneImage(i);
   
   m_imageLength = i->width * i->height;
   p_cb = new codeBook_depth[m_imageLength];
   
   for(int f = 0; f < m_imageLength; f++) {
      p_cb[f].numEntries = 0;
   }
   m_cbBounds = 10;
   
	m_maxMod = 255;  //Set thresholds to default values
	m_minMod = 255;
}



// ===========================================
// 
// ===========================================   
void AdvancedBWSubtractor::accumulateBackground(IplImage * i) {
   // convert to YUV image
   cvConvertScale(i, p_yuvImage, 1, 0);
   
   p_Color = (int *)((p_yuvImage)->imageData);
   for(int c = 0; c < m_imageLength; c++) {
      updateCodebook(p_Color, p_cb[c], m_cbBounds);
      p_Color += 1;
   }
}

// ===========================================
// 
// ===========================================
int AdvancedBWSubtractor::clearStaleEntries() {
   return clearStaleEntries(*p_cb);
}

// ===========================================
// 
// ===========================================
void AdvancedBWSubtractor::backgroundDifference(IplImage * i, IplImage * iMask) {
   cvConvertScale(i, p_yuvImage, 1, 0);
   cvSet(iMask, cvScalar(1));
   
   uchar maskPixelCodeBook;
	p_Color = (int *)((p_yuvImage)->imageData);    // 1 channel image 32F
   uchar *pMask = (uchar *)((iMask)->imageData);    // 1 channel image 8U
   
   for(int c = 0; c < m_imageLength; c++) {
      maskPixelCodeBook = backgroundDifference(p_Color, p_cb[c], m_minMod, m_maxMod);
      *pMask++ = maskPixelCodeBook;
      p_Color += 1;
   }
}


// protected

// ===========================================
// 
// ===========================================
int AdvancedBWSubtractor::updateCodebook(int * p, codeBook_depth &c, unsigned cbBounds) {
   // record increment event
   if(c.numEntries == 0) c.t = 0;
   c.t += 1;
   
   int int_size_bound = pow(2.0, 32) - 1;
   
   // set high and low boundaries
   unsigned int high, low;
   high = *p + cbBounds;
   if(high > int_size_bound) high = int_size_bound;
   if(*p - cbBounds <= 0)
      low = 0;
   else
      low = *p - cbBounds;
   
   // check if data is inside of max and min boundaries
   int i = 0;
   for(; i < c.numEntries; i++) {
      // check if there is an entry
      if((c.cb[i]->learnLow <= *p) && (*p <= c.cb[i]->learnHigh)) {     
         c.cb[i]->t_last_update = c.t;  // last update is handled via access count, not via time
         
         // adjust the codeword for the channels
         if(c.cb[i]->max < *p) {
            c.cb[i]->max = *p;
         } else if(c.cb[i]->min > *p) {
            c.cb[i]->min = *p;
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
      code_element_depth **elements = new code_element_depth * [c.numEntries+1];
      for(int j = 0; j < c.numEntries; j++) {      // copy old entries
         Q_CHECK_PTR(c.cb[j]); 
         Q_ASSERT(c.cb[j]->stale >= 0);
         elements[j] = c.cb[j];
      }
      delete [] c.cb;             // delete old entries
      
      elements[c.numEntries] = new code_element_depth;   // add the new code element
      Q_CHECK_PTR(elements[0]);                   
      Q_CHECK_PTR(elements[c.numEntries]);      
      
      // set channel values for new entry
      elements[c.numEntries]->learnHigh = high;
      elements[c.numEntries]->learnLow = low;
      elements[c.numEntries]->max = *p;
      elements[c.numEntries]->min = *p;
      
   
      elements[c.numEntries]->t_last_update = c.t;
      elements[c.numEntries]->stale = 0;
      c.cb = elements;                             // assign new elements array
      c.numEntries += 1;
   }
   
   // slowly append learning boundaries range
   if(c.cb[i]->learnHigh < high)
      c.cb[i]->learnHigh += 1;
   if(c.cb[i]->learnLow > low)
      c.cb[i]->learnLow -= 1;
   
   
   // returns the index of the modified codebook
   return i;   
}

// ===========================================
// 
// ===========================================
int AdvancedBWSubtractor::clearStaleEntries(codeBook_depth &c) {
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
   code_element_depth **elements = new code_element_depth * [keepCount];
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
uchar AdvancedBWSubtractor::backgroundDifference(int * p, codeBook_depth &c, int minMod, int maxMod) {
   // see if this pixel matches an existing codeword
   int i = 0;
   for(; i < c.numEntries; i++) {
      if((c.cb[i]->min - minMod <= *p) && (*p <= c.cb[i]->max + maxMod))
         break;
   }
   
   // return 255 if matches completely or zero if not
   if(i >= c.numEntries) return 255;
   return 0;
}


