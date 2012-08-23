#include "DFApiJsonFileWriter.h"
    

// ===========================================
// DFApiJsonFileWriter constructor
// ===========================================
DFApiJsonFileWriter::DFApiJsonFileWriter(QObject *parent, DFConfiguration * config) :
p_parent(parent), p_configuration(config) { }

// ===========================================
// DFApiJsonFileWriter destructor
// ===========================================
DFApiJsonFileWriter::~DFApiJsonFileWriter() {
   p_configuration = 0;
   p_parent = 0;
}

// ===========================================
// Thread start method
// ===========================================
void DFApiJsonFileWriter::run() {
     initialize();
     exec();
}


// ===========================================
// Initializing method
// ===========================================
void DFApiJsonFileWriter::initialize() {
   
}

// ===========================================
// SLOT: receives the new api value
// ===========================================
void DFApiJsonFileWriter::slotRefreshObjectCount(API_MODEL new_model) {
   m_api_model = new_model;
   strcpy(m_api_model.api_type, API_NAME);
   strcpy(m_api_model.api_version, API_VERSION);
}
