/*
 * This file is a step to the final prototype 
 * application. Check out the folde "desk_finder_proto"
 * and it's same named application.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 */ 

#include <QApplication>

#include "BackgroundSubtraction.h"

int main(int argc, char* args[]) {
  
  QApplication app(argc, args);  
  BackgroundSubtraction differencer;      
  return app.exec();
  
}