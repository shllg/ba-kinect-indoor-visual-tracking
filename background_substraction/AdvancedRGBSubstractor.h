#ifndef ADVANCEDRGBSUBSTRACTOR_H
#define ADVANCEDRGBSUBSTRACTOR_H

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


class AdvancedRGBSubstractor : public QObject {
   Q_OBJECT

public:
   explicit AdvancedRGBSubstractor(QObject *parent = 0);
   ~AdvancedRGBSubstractor();
   
   void initialize(IplImage * i);
   void accumulateBackground(IplImage * i);
   void clearStaleEntries();
   
private slots:

protected:
   int updateCodebook(uchar * p, codeBook &c, unsigned * cbBounds, int numChannels);
   int clearStaleEntries(codeBook &c);
      
};
  
#endif //ADVANCEDRGBSUBSTRACTOR_H
