/*
 * This file creates, loads and manages the applications 
 * configuration. If there is no configuration file, the class will create
 * the file "desk_finder_config.xml" on instantiation. The path for the 
 * config file is the file of the applications executable.
 * 
 * You can add configuration elements by calling setValue(key, value) and 
 * read with value(key). To write all config elements to the configuration
 * file call writeConfiguration(). This method will return true if the
 * save action to the file was successful.
 * 
 * Possible default values:
 * 
 * -----------------------------------------------------------------
 * -- Application
 * # Defines the available places for the viewport of the camera.
 * # default: 1
 * available_places     > unsigned integer
 * 
 * # The id of the camera to identify it in multiple network setups.
 * # default: 1
 * camera_id            > unsigned integer
 * 
 * -----------------------------------------------------------------
 * -- API
 * # This defines the mode the api is running with. Currently there 
 * # is a support only for json-file output ( see api_json_file_path )
 * # 0 - API off
 * # 1 - json file output - see api_json_file_path
 * # default: 0
 * api_mode             > unsigned integer
 * 
 * # Defines the path including the filename and fileending for the
 * # json file api
 * # default: cam_output.json
 * api_json_file_path   > string with fileending
 * 
 * # If set to true, the API will generate dummy data instead of reacting
 * # to the signal input data.
 * # default: false
 * api_dummy_mode       > true / false
 *
 * 
 * -----------------------------------------------------------------
 * -- GUI
 * # whether to start the GUI or not
 * # default: false
 * run_gui        >        true / false
 * 
 * 
 * -----------------------------------------------------------------
 * -- Algorithm
 * # relative or absolute path to the calibration file
 * # default: calibration-unknown.yml
 * calibration_file_path   >   Path to the calib_file.yml as String
 * 
 * # defines how many frames will be used at the beginning of the 
 * # algorithm to create the basic background model.
 * # default: 1000
 * akkumulation_start_frames     > unsigned integer
 * 
 * # Defines after how many frames the algorithm will accumulate the
 * # background again with one frame
 * # default: 500
 * accumlate_frame_at      > unsigned integer smaller than 100.000
 * 
 * # Defines after how many frames the algorithm will clear stale
 * # codebook entries.
 * # default: 1000
 * clear_stale_entries_at  > unsigned integer smaller than 100.000
 * 
 * # Defines the cameras default tilt angle. If you define this value
 * # smaller than -25 or larger than 25 you may break the cameras motor.
 * # default: 0
 * camera_tilt_angle       > integer: -25 <= value <= 25
 * 
 * # Defines how often the algorithm are called. This is an option due 
 * # performance issues. Use this without the f in float deklaration 
 * # (1.0 not 1.0f).
 * # default: 1.0
 * algorithm_hit_time      > float
 * 
 * # Defines the upper channel modulations for 0 = Y, 1 = U, 2 = V.
 * # Notice that that this is defined by three different values!
 * # defaults: yuv_max_mods_0(3), yuv_max_mods_1(1), yuv_max_mods_2(1)
 * yuv_max_mods_X          > X = 0-2, value: unsigned integer
 * 
 * # Defines the lower channel modulations for 0 = Y, 1 = U, 2 = V.
 * # Notice that that this is defined by three different values!
 * # defaults: yuv_min_mods_0(10), yuv_min_mods_1(1), yuv_min_mods_2(1)
 * yuv_min_mods_X          > X = 0-2, value: unsigned integer
 * 
 * # Defines the upper channel modulation for the depth image 
 * # algorithm.
 * # default: 3
 * bw_max_mod              > unsigned integer
 * 
 * # Defines the lower channel modulation for the depth image 
 * # algorithm.
 * # default: 1
 * bw_min_mod              > unsigned integer
 * 
 * # Defines the size of recognized elements. The larger the value is
 * # the more elements will be recognized. Value for the color image.
 * # Use this without the f in float deklaration (1.0 not 1.0f).
 * # default: 4.0
 * perimeter_scale_color      > unsigned float
 * 
 * # Defines the size of recognized elements. The larger the value is
 * # the more elements will be recognized. Value for the depth image.
 * # Use this without the f in float deklaration (1.0 not 1.0f).
 * # default: 4.0
 * perimeter_scale_depth      > unsigned float
 * 
 * 
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 */
#ifndef DFCONFIGURATION_H
#define DFCONFIGURATION_H
    
#define CONFIGURATION_FILE_NAME "desk_finder_config"
    
#include <QObject>
#include <QMap>
#include <QString>


class DFConfiguration : public QObject {
   Q_OBJECT 
      
public:
   explicit DFConfiguration();
   ~DFConfiguration(); 
   
   bool writeConfiguration();
   bool loadConfiguration();
   
   QString value(const QString &key) { return p_configMap->value(key); };
   void setValue(const QString &key, const QString &value) { p_configMap->insert(key, value); };
   bool contains(const QString &key) { return p_configMap->contains(key); }
   
   
protected:
   void loadDefaultConfiguration();
   
   QMap<QString, QString> * p_configMap;
   QString m_fileName;
      
};
    
#endif //DFCONFIGURATION_H