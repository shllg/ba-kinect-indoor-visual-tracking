#include "DFApiHandler.h"
#include <QGlobal.h>
#include <QTime>
#include <QDebug>
#include "time.h"
    

// ===========================================
// DFApiHandler constructor
// ===========================================
DFApiHandler::DFApiHandler(QObject *parent, DFConfiguration * config) :
p_parent(parent), p_configuration(config) { 
   initialize();
}

// ===========================================
// DFApiHandler destructor
// ===========================================
DFApiHandler::~DFApiHandler() {
   if(p_dummyThread) {
      p_dummyThread->setStopTrue();
      p_dummyThread->exit(0);
   }
   while(p_dummyThread->isRunning());
   
   p_configuration = 0;
   p_parent = 0;
}

// ===========================================
// Initializing method
// ===========================================
void DFApiHandler::initialize() {
   // check for dummy mode
   m_dummyMode = false;
   if(p_configuration->contains("api_dummy_mode") && p_configuration->value("api_dummy_mode") == "true") {
      m_dummyMode = true;
   }
   
   // check if json file api is enabled
   m_enableFileJson = false;
   if(p_configuration->contains("api_mode") && p_configuration->value("api_mode") == "1") {
      m_enableFileJson = true;
   }
   
   // start json file api
   if(m_enableFileJson) {
      p_jsonFileWriter = new DFApiJsonFileWriter(this, p_configuration);
      p_jsonFileWriter->start();
      connect(this, SIGNAL(fireRefreshObjectCount(API_MODEL)), p_jsonFileWriter, SLOT(slotRefreshObjectCount(API_MODEL)));
   }
   
   // generate data if api is on dummy mode
   if(m_dummyMode) {
      p_dummyThread = new DFApiHandlerDummyThread();
      connect(p_dummyThread, SIGNAL(fireDummyData(int)), this, SLOT(slotRefreshObjectCount(int)));
      p_dummyThread->start();
   }
}

// ===========================================
// SLOT: forwards the new object count
// ===========================================
void DFApiHandler::slotRefreshObjectCount(int count) {
   strcpy(m_currentModel.object_count, QString("%1").arg(count).toLocal8Bit().data());   
   m_currentModel.timestamp = (int) time(NULL);
   emit fireRefreshObjectCount(m_currentModel);
}


// ////////////////////////////////////////////////////////////////
// ////////////////////////////////////////////////////////////////
// ////////////////////////////////////////////////////////////////

// ===========================================
// DFApiHandlerDummyThread constructor
// ===========================================
DFApiHandlerDummyThread::DFApiHandlerDummyThread(QObject *parent) { }

// ===========================================
// DFApiHandlerDummyThread destructor
// ===========================================
DFApiHandlerDummyThread::~DFApiHandlerDummyThread() { }

// ===========================================
// thread start
// ===========================================
void DFApiHandlerDummyThread::run() {
   m_running = true;
   initialize();
   exec();
}

// ===========================================
// Initializing method
// ===========================================
void DFApiHandlerDummyThread::initialize() {
   QTime time = QTime::currentTime();
   qsrand((uint)time.msec());
   
   while(m_running) {
      sleep(1);
      #define RAND_HIGH 5
      #define RAND_LOW 1
      emit fireDummyData((int)(qrand() % ((RAND_HIGH + 1) - RAND_LOW) + RAND_LOW));
   }
}