#include "AdvancedRGBSubstractor.h"
#include <cv.h>

// ===========================================
// constructor
// ===========================================
AdvancedRGBSubstractor::AdvancedRGBSubstractor(QObject *parent) {
   
}

// ===========================================
// destructor
// ===========================================
AdvancedRGBSubstractor::~AdvancedRGBSubstractor() {
   
}

// ===========================================
// initialize method, needs the first frame
// ===========================================
void AdvancedRGBSubstractor::initialize(IplImage * i) {
   
}



// ===========================================
// 
// ===========================================   
void AdvancedRGBSubstractor::accumulateBackground(IplImage * i) {
   
}

// ===========================================
// 
// ===========================================
void AdvancedRGBSubstractor::clearStaleEntries() {
   
}



// ===========================================
// 
// ===========================================
int AdvancedRGBSubstractor::updateCodebook(uchar * p, codeBook &c, unsigned * cbBounds, int numChannels) {
   
   // record increment event
   if(c.numEntries == 0) c.t = 0;
   c.t += 1;
   
   // set high and low boundaries
   int n = 0;
   unsigned int hight[3], low[3];
   for(; n < numChannels; n++) {
      high[n] = *(p+n) + *(cbBounds+n);
      if(high[n] > 255) high[n] = 255;
      low[n] = *(p+n) - *(cbBounds+n);
      if(low[n] < 0) low[n] = 0;
   }
   
   // check if data is inside of mac and min boundaries
   int matchChannel;
   int i = 0;
   for(; i < c.numEntries; i++) {
      matchChannel = 0;
      for(n = 0; n < numChannels; n++) {
         // check if there is an entry for the current channel
         if((c.cb[i]->learnLow[n] <= *(p+n)) && *(p+n) <= c.cb[i]->learnHigh[n])
            matchChannel += 1;
      }
      
      // if there was a match in each channel
      if(matchChannel == numChannels) {
         c.cb[i]->t_last_update = c.t;  // last update is handled via access count, not via time
         
         // adjust the codeword for the channels
         for(n = 0; n < numChannels; n++) {
            if(c.cb[i]->max[n] < *(p+n)) {
               c.cb[i]->max[n] = *(p+n);
            } else if(c.cb[i]->min[n] > *(p+n)) {
               c.cb[i]->min[i] = *(p+n)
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
      if(c.cb[s]->stale < negativeRunCount)
         c.cb[s]->stale = negativeRunCount;
   }
   
   // create a new code word if i-for-loop did not break
   if(i == c.numEntries) {
      code_element **element = new code_element* [c.numEntries+1];
      for(int j = 0; j < c.numEntries; j++) {
         element[j] = c.cb[j];
      }
      
      element[c.numEntries] = new code_element;
      if(c.numEntries) delete [] c.cb;
      c.cb = element;
      
      for(n = 0; n < numChannels; n++) {
         c.cb[c.numEntries]->learnHigh[n] = high[n];
         c.cb[c.numEntries]->learnLow[n] = low[n];
         c.cb[c.numEntries]->max[n] = *(p+n);
         c.cb[c.numEntries]->min[n] = *(p+n);
      }
      
      c.cb[c.numEntries]->t_last_update = c.t;
      c.cb[c.numEntries]->stale = 0;
      c.numEntries += 1;
   }
   
   // slowly append learning boundaries range
   for(n = 0; n < numChannels; n++) {
      if(c.cb[i]->learnHigh[n] < high[n])
         c.cb[i]->learnHigh[n] += 1;
      if(c.cb[i]->learnLow[n] < low[n])
         c.cb[i]->learnLow[n] -= 1;
   }
   
   // returns the index of the modified codebook
   return i;   
}

// ===========================================
// 
// ===========================================
int AdvancedRGBSubstractor::clearStaleEntries(codeBook &c) {
   return 0;
}
