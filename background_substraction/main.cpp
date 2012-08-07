#include <QtCore/QCoreApplication>

#include "BackgroundSubstraction.h"

int main(int argc, char* args[]) {
  
  QCoreApplication app(argc, args);  
  BackgroundSubstraction differencer;      
  return app.exec();
  
}