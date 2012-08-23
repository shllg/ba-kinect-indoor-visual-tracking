/*
 * API communication protocol.
 * 
 * author: Sascha Hillig
 * email: email@wonderweblabs.io 
 * 
 */
    
#ifndef DFAPIPROTOCOL_H
#define DFAPIPROTOCOL_H   

// API MODEL 
typedef struct API_MODEL {
   
    API_MODEL() : application("deskfinderproto"),
                  api_type("default"),
                  api_version("0.0.0"),
                  camera("0"),
                  available_places("0"),
                  object_count("0") {}
   
    char application[20];           // application name
    char api_type[20];              // api type (json file, json udp etc.)
    char api_version[20];           // api version for that type
    char camera[10];                // camera id
    char available_places[10];      // available places for the camera id
    char object_count[10];          // object count for the camera id
    int timestamp;                  // timestamp of measurement
    
} API_MODEL; 



#endif //DFAPIPROTOCOL_H