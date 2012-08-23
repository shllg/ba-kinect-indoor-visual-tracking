/*
 * This class is an JSON File API for the 
 * DeskFinder prototype software.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 */
    
#ifndef BFAPIJSONFILEWRITER_H
#define BFAPIJSONFILEWRITER_H
    
#define API_NAME "json_file"
#define API_VERSION "0.1.0"
    
#include <QThread>

#include "DFApiProtocol.h"
#include "DFConfiguration.h"
    
    
class DFApiJsonFileWriter : public QThread {
   Q_OBJECT
      
public:
   explicit DFApiJsonFileWriter(QObject *parent, DFConfiguration * config);
   ~DFApiJsonFileWriter();
   void run();
   
public slots:
   void slotRefreshObjectCount(API_MODEL new_model);

protected:
   void initialize();
   
   // basic values
   QObject * p_parent;
   DFConfiguration * p_configuration;
   
   // api model
   API_MODEL m_api_model;
    
};


#endif //BFAPIJSONFILEWRITER_H