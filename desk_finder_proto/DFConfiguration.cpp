#include "DFConfiguration.h"

#include <QList>
#include <QDir>
#include <QFile>
#include <QXmlStreamWriter>
#include <QXmlStreamReader>
#include <QDomDocument>
#include <QDomElement>
#include <QDomNodeList>


// ===========================================
// config constructor
// ===========================================
DFConfiguration::DFConfiguration() {
   p_configMap = new QMap<QString, QString>();
   
   // check if file for read exists
   m_fileName = QString("./%1.xml").arg(CONFIGURATION_FILE_NAME);
   if(QDir::current().exists(m_fileName)) {
      loadConfiguration();                // load configuration
   } else {
      loadDefaultConfiguration();         // load hard coded configuration
      writeConfiguration();               // write that to the config file
   }
   
}

// ===========================================
// config destructor
// ===========================================
DFConfiguration::~DFConfiguration() {
   delete p_configMap;
}

// ===========================================
// loads the default configuration
// ===========================================
void DFConfiguration::loadDefaultConfiguration() {
   // application
   p_configMap->insert("available_places", "1");
   p_configMap->insert("camera_id", "1");
   p_configMap->insert("available_places", "1");
   p_configMap->insert("api_json_file_path", "cam_output.json");
   p_configMap->insert("api_mode", "0");
   p_configMap->insert("api_dummy_mode", "false");
   
   // gui
   p_configMap->insert("run_gui", "false");
   
   // algorithm
   p_configMap->insert("calibration_file_path", "calibration-unknown.yml");
   p_configMap->insert("akkumulation_start_frames", "1000");
   p_configMap->insert("accumlate_frame_at", "500");
   p_configMap->insert("clear_stale_entries_at", "1000");
   p_configMap->insert("camera_tilt_angle", "0");
   p_configMap->insert("algorithm_hit_time", "1.0");
   p_configMap->insert("yuv_max_mods_0", "3");
   p_configMap->insert("yuv_max_mods_1", "1");
   p_configMap->insert("yuv_max_mods_2", "1");
   p_configMap->insert("yuv_min_mods_0", "10");
   p_configMap->insert("yuv_min_mods_1", "1");
   p_configMap->insert("yuv_min_mods_2", "1");
   p_configMap->insert("bw_max_mod", "3");
   p_configMap->insert("bw_min_mod", "1");
   p_configMap->insert("perimeter_scale_color", "4.0");
   p_configMap->insert("perimeter_scale_depth", "4.0");
}

// ===========================================
// writes the configuration to the config file
// ===========================================
bool DFConfiguration::writeConfiguration() {
   QFile file(m_fileName); 
 
	// open the file
	if (!file.open(QIODevice::WriteOnly)) {
      qWarning("Could not write configuration file. Check file or directory permissions.");
	   return false;
   } else {
		QXmlStreamWriter * xmlWriter = new QXmlStreamWriter();
      xmlWriter->setAutoFormatting(true);
		xmlWriter->setDevice(&file);
		xmlWriter->writeStartDocument();
		xmlWriter->writeStartElement("items");
      
      QList<QString> keys = p_configMap->keys();
      
      for(int i = 0; i < keys.size(); i++) {
         xmlWriter->writeStartElement("item");
         xmlWriter->writeAttribute("name", keys.at(i));
			xmlWriter->writeCharacters(p_configMap->value(keys.at(i)));
		   xmlWriter->writeEndElement();
      }
      
		xmlWriter->writeEndElement();
		xmlWriter->writeEndDocument();
      delete xmlWriter;      
	}
   file.close();
   return true; 
}



// ===========================================
// reads the configuration to the config file
// ===========================================
bool DFConfiguration::loadConfiguration() {
   QFile file(m_fileName); 
   
   // open the file
	if (!file.open(QIODevice::ReadOnly)) {
      qWarning("Could not read configuration file. Check file or directory permissions.");
	   return false;
   } else {
       QDomDocument doc("configurationDocument");
       if(doc.setContent(&file)) { 
          QDomElement docElem = doc.documentElement();
          QDomNodeList nodeList =  docElem.elementsByTagName("item"); 
          if (nodeList.count() > 0) {
             for(int i = 0; i < nodeList.count(); i++) { 
                p_configMap->insert(nodeList.at(i).attributes().namedItem("name").nodeValue(), 
                                    nodeList.at(i).toElement().text());
             }
          }
       } else {
          qWarning("Could not read configuration file. Check if the content is valid.");
          file.close(); 
          return false;
       }
   }
   file.close(); 
   return true;

}