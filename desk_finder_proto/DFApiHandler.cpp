#include "DFApiHandler.h"
    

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
   p_configuration = 0;
   p_parent = 0;
}

// ===========================================
// Initializing method
// ===========================================
void DFApiHandler::initialize() {
   
}