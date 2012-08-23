/*
 * This class is the central management for all api 
 * abilities and subclasses. It provides itself no api
 * abilities but it manages the services of the application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 */
    
#ifndef DFAPIHANDLER_H
#define DFAPIHANDLER_H
    
    
#include <QObject>
    
#include "DFConfiguration.h"
    
    
class DFApiHandler : public QObject {
   Q_OBJECT
      
public:
   explicit DFApiHandler(QObject *parent, DFConfiguration * config);
   ~DFApiHandler();
   

protected:
   void initialize();
   
   // basic values
   QObject * p_parent;
   DFConfiguration * p_configuration;
    
};


#endif //DFTRACKINGTHREAD_H