/* 
 * DeskFinder prototype application.
 * 
 * To configurate this application, run it at least once. By default, the application 
 * creates a configuration file "desk_finder_config.xml" in the directory of the
 * executable. 
 * 
 * Check out the DFConfiguration.h file to get information about available
 * configuration parameter.
 * 
 *
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 * Part of the bachelor thesis:
 * "Plattformevaluation der Microsoft Kinect zur Personenerfassung in geschlossenen Räumen für die Ermittlung von freien Arbeitsplätzen, inklusive einer Prototyp-Server-Applikation, im Zusammenhang mit dem iLibrary-Projekt
der TH Wildau [FH]."
 * 
 */
#ifndef DESKFINDER_H
#define DESKFINDER_H


#include <ntk/ntk.h>
#include <ntk/camera/freenect_grabber.h>
#include <ntk/camera/rgbd_processor.h>
#include <ntk/utils/debug.h>
#include <ntk/utils/opencv_utils.h>
#include <QObject>

#include "DFConfiguration.h"
#include "DFApplicationWindow.h"
#include "DFTrackingThread.h"
#include "DFApiHandler.h"

using namespace ntk;
using namespace cv;
    
    
class DeskFinder : public QObject {
   Q_OBJECT
      
public:
   static void runApplication();    // application starter
   
   explicit DeskFinder();           // constructor
   ~DeskFinder();                   // destructor
   
public slots:
   void slotSaveGUIDataPersitent();
   
protected:
   void initialize();             
     
   DFConfiguration * p_configuration;
   DFApplicationWindow * p_window;
   DFTrackingThread * p_trackingThread;
   DFApiHandler * p_apiHandler;
   
   bool m_runGUI;
   bool m_runAPI;
   
};
    
#endif //DESKFINDER_H