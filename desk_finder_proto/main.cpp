/* 
 * main.cpp - Check out DeskFinder.h
 * 
 *
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 * Part of the bachelor thesis:
 * "Plattformevaluation der Microsoft Kinect zur Personenerfassung in geschlossenen Ra ̈umen fu ̈r die Ermittlung von freien Arbeitspla ̈tzen, inklusive einer Prototyp-Server-Applikation, im Zusammenhang mit dem iLibrary-Projekt
der TH Wildau [FH]."
 * 
 */

#include <QApplication>

#include "DeskFinder.h"

int main(int argc, char* args[]) {
  
  QApplication app(argc, args);  
  DeskFinder::runApplication();      
  return app.exec();
  
}