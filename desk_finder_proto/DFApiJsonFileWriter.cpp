#include "DFApiJsonFileWriter.h"

#include <QFile>
#include <QTextStream>
#include <QIODevice>


// ===========================================
// DFApiJsonFileWriter constructor
// ===========================================
DFApiJsonFileWriter::DFApiJsonFileWriter(QObject *parent, DFConfiguration * config) :
p_parent(parent), p_configuration(config) { }

// ===========================================
// DFApiJsonFileWriter destructor
// ===========================================
DFApiJsonFileWriter::~DFApiJsonFileWriter() {
   p_configuration = 0;
   p_parent = 0;
}

// ===========================================
// Thread start method
// ===========================================
void DFApiJsonFileWriter::run() {
     initialize();
     exec();
}


// ===========================================
// Initializing method
// ===========================================
void DFApiJsonFileWriter::initialize() {
   // set file name
   m_fileName = "cam_output.json";
   if(p_configuration->contains("api_json_file_path")) {
      m_fileName = p_configuration->value("api_json_file_path");
   }
}

// ===========================================
// writes the current model to the json file
// ===========================================
void DFApiJsonFileWriter::writeJSONFile() {
   QFile file(m_fileName); 
   
	// open the file
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
      qCritical("Could not write json api file. Check file or directory permissions.");
	   return;
   } else {
      QTextStream out(&file);
      out << createJSONString(m_api_model);
   }
   
   file.close();
}


// ===========================================
// creates the json string as qstring out
// of the api model.
// ===========================================
QString DFApiJsonFileWriter::createJSONString(API_MODEL model) {
   QString result = QString("{\n");
   result.append("\"application\":\"").append(model.application).append("\",\n");
   result.append("\"api_type\":\"").append(model.api_type).append("\",\n");
   result.append("\"api_version\":\"").append(model.api_version).append("\",\n");
   result.append("\"camera\":\"").append(model.camera).append("\",\n");
   result.append("\"available_places\":\"").append(model.available_places).append("\",\n");
   result.append("\"object_count\":\"").append(model.object_count).append("\",\n");
   result.append("\"timestamp\":").append(QString("%1").arg(model.timestamp)).append("\n");
   result.append("}");
   return result;
}

// ===========================================
// SLOT: receives the new api value
// ===========================================
void DFApiJsonFileWriter::slotRefreshObjectCount(API_MODEL new_model) {
   m_api_model = new_model;
   strcpy(m_api_model.api_type, API_NAME);
   strcpy(m_api_model.api_version, API_VERSION);
   writeJSONFile();
}


