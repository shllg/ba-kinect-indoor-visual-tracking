#include <QApplication>

#include "DeskFinder.h"

int main(int argc, char* args[]) {
  
  QApplication app(argc, args);  
  DeskFinder::runApplication();      
  return app.exec();
  
}