#include "DFApiHandler.h"
    

// ===========================================
// DFApiHandler constructor
// ===========================================
DFApiHandler::DFApiHandler(QObject *parent, DFConfiguration * config) :
p_parent(parent), p_configuration(config) { 
   
   API_MODEL model;
   // /Users/mosquitofez/src/bachelorarbeit/calibration/calibration-unknown.yml 
   initialize();
}

// ===========================================
// DFApiHandler destructor
// ===========================================
DFApiHandler::~DFApiHandler() {
   p_configuration = 0;
   p_parent = 0;
}

// ===========================================
// Initializing method
// ===========================================
void DFApiHandler::initialize() {
   p_jsonFileWriter = new DFApiJsonFileWriter(this, p_configuration);
   p_jsonFileWriter->start();
   connect(this, SIGNAL(), p_jsonFileWriter, SLOT());
}

/*
* char application[20];
    char api_type[20];
    char api_version[20];
    char camera[10];
    char available_places[10];
    * object_count
    int timestamp;
    * */

// ===========================================
// SLOT: forwards the new object count
// ===========================================
void DFApiHandler::slotRefreshObjectCount(int count) {
   strcpy(m_currentModel.object_count, QString("%1").arg(count).toLocal8Bit().data());
   
   emit fireRefreshObjectCount(m_currentModel);
}