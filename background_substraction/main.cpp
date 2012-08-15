#include <QApplication>

#include "BackgroundSubtraction.h"

int main(int argc, char* args[]) {
  
  QApplication app(argc, args);  
  BackgroundSubtraction differencer;      
  return app.exec();
  
}