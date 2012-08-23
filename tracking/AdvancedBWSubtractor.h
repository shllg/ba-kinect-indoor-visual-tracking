/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 


#ifndef ADVANCEDBWSUBTRACTOR_H
#define ADVANCEDBWSUBTRACTOR_H

#include <ntk/ntk.h>
#include <ntk/utils/debug.h>
#include <ntk/utils/opencv_utils.h>
#include <math.h>
#include <QObject>

using namespace ntk;
using namespace cv;

typedef struct ce_depth {
   int learnHigh;    // high side threshold for learning
   int learnLow;     // low side threshold for learning
   int max;          // high side box boundary
   int min;          // low side box boundary
   int t_last_update;            // to recognize stale entries > does not depend on time, but on access count of the code book
   int stale;                    // max negative run (longest period of inactivity) 
} code_element_depth;

typedef struct code_book_depth {
   code_element_depth **cb;
   int numEntries;
   int t;               // access count
} codeBook_depth;


class AdvancedBWSubtractor : public QObject {
   Q_OBJECT

public:
   explicit AdvancedBWSubtractor(QObject *parent = 0);
   ~AdvancedBWSubtractor();
   
   void initialize(IplImage * i);
   void accumulateBackground(IplImage * i);
   int clearStaleEntries();
   void backgroundDifference(IplImage * i, IplImage * iMask);   
   
   void setMaxMod(int val) { m_maxMod = (int)pow((float)val, 4); };
   void setMinMod(int val) { m_minMod = (int)pow((float)val, 4); };
   
private slots:

protected:
   int updateCodebook(int * p, codeBook_depth &c, unsigned cbBounds);
   int clearStaleEntries(codeBook_depth &c);
   uchar backgroundDifference(int * p, codeBook_depth &c, int minMod, int maxMod);
      
   IplImage * p_yuvImage;     // YUV converted image
   int * p_Color;           // YUV pointer
   int m_imageLength;         // image width * height
   codeBook_depth * p_cb;           // the codebook
   
   // for codebook method
   unsigned m_cbBounds;   // code book boundaries for learning
   
   int m_maxMod;          // adds number onto max level for determining foreground
   int m_minMod;          // subtracts number from min level for determining foreground 
};
  
#endif //ADVANCEDBWSUBTRACTOR_H
