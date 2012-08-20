#include <QApplication>

#include "Tracking.h"

int main(int argc, char* args[]) {
  
  QApplication app(argc, args);  
  Tracking trackingApp;      
  return app.exec();
  
}