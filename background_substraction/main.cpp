#include <QApplication>

#include "BackgroundSubstraction.h"

int main(int argc, char* args[]) {
  
  QApplication app(argc, args);  
  BackgroundSubstraction differencer;      
  return app.exec();
  
}