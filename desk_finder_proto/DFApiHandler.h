/*
 * This class is the central management for all api 
 * abilities and subclasses. It provides itself no api
 * abilities but it manages the services of the application.
 * 
 * Settings are made via the applications configuration file.
 * 
 * api_dummy_mode > This class will generate dummy data each second
 * api_mode > defines, which apis are running
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 */
    
#ifndef DFAPIHANDLER_H
#define DFAPIHANDLER_H   
    
    
#include <QObject>
#include <QThread>
#include <QString>

#include "DFApiProtocol.h"
#include "DFConfiguration.h"
#include "DFApiJsonFileWriter.h"
   
   

   
class DFApiHandlerDummyThread : public QThread {
   Q_OBJECT
     
public:
   explicit DFApiHandlerDummyThread(QObject *parent = 0);
   ~DFApiHandlerDummyThread();  
   void run();  
   void setStopTrue() { m_running = false; };
  
signals:
   void fireDummyData(int value);
  
protected:
   bool m_running;
   void initialize();
     
};
   
    
class DFApiHandler : public QObject {
   Q_OBJECT
      
public:
   explicit DFApiHandler(QObject *parent, DFConfiguration * config);
   ~DFApiHandler();
   void stopOnDummyMode() { p_dummyThread->setStopTrue(); }
   
public slots:
   void slotRefreshObjectCount(int count);
   
signals:
   void fireRefreshObjectCount(API_MODEL new_model);

protected:
   void initialize();
   
   // basic values
   QObject * p_parent;
   DFConfiguration * p_configuration;
   API_MODEL m_currentModel; 
   DFApiHandlerDummyThread * p_dummyThread;
   
   bool m_dummyMode;
   bool m_enableFileJson;
   
   // apis
   DFApiJsonFileWriter * p_jsonFileWriter;
    
};




#endif //DFTRACKINGTHREAD_H