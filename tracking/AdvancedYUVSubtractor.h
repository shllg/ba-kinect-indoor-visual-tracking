/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 


#ifndef ADVANCEDYUVSUBSTRACTOR_H
#define ADVANCEDYUVSUBSTRACTOR_H

#include <ntk/ntk.h>
#include <ntk/utils/debug.h>
#include <ntk/utils/opencv_utils.h>
#include <QObject>

using namespace ntk;
using namespace cv;


#define CHANNELS 3

typedef struct ce {
   uchar learnHigh[CHANNELS];    // high side threshold for learning
   uchar learnLow[CHANNELS];     // low side threshold for learning
   uchar max[CHANNELS];          // high side box boundary
   uchar min[CHANNELS];          // low side box boundary
   int t_last_update;            // to recognize stale entries > does not depend on time, but on access count of the code book
   int stale;                    // max negative run (longest period of inactivity) 
} code_element;

typedef struct code_book {
   code_element **cb;
   int numEntries;
   int t;               // access count
} codeBook;


class AdvancedYUVSubtractor : public QObject {
   Q_OBJECT

public:
   explicit AdvancedYUVSubtractor(QObject *parent = 0);
   ~AdvancedYUVSubtractor();
   
   void initialize(IplImage * i);
   void accumulateBackground(IplImage * i);
   int clearStaleEntries();
   void backgroundDifference(IplImage * i, IplImage * iMask);   
   
   void setMaxMod(int channel, int val) { m_maxMod[channel] = val; };
   void setMinMod(int channel, int val) { m_minMod[channel] = val; };
   
private slots:

protected:
   int updateCodebook(uchar * p, codeBook &c, unsigned * cbBounds, int numChannels);
   int clearStaleEntries(codeBook &c);
   uchar backgroundDifference(uchar * p, codeBook &c, int numChannels, int * minMod, int * maxMod);
      
   IplImage * p_yuvImage;     // YUV converted image
   uchar * p_Color;           // YUV pointer
   int m_imageLength;         // image width * height
   codeBook * p_cb;           // the codebook
   
   // for codebook method
   unsigned m_cbBounds[CHANNELS];   // code book boundaries for learning
   bool m_channelsActive[CHANNELS]; // sets what channels should be adjusted for background boundaries
   int m_numberChannels;            // number of channels as member
   
   int m_maxMod[CHANNELS];          // adds number onto max level for determining foreground
   int m_minMod[CHANNELS];          // subtracts number from min level for determining foreground 
};
  
#endif //ADVANCEDYUVSUBSTRACTOR_H
