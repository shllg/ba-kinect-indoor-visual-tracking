# Kinect-Based Workspace Detection System

**⚠️ Archive Notice**: This project has not been maintained for over 12 years and is provided as a showcase of historical computer vision work from circa 2014.

## Project Overview

This project was developed as part of a bachelor thesis at TH Wildau [FH] in Germany, focusing on Microsoft Kinect-based person detection for determining free workspaces in closed rooms. The system was designed as a prototype for the iLibrary project.

**Original Title** (German):  
"Plattformevaluation der Microsoft Kinect zur Personenerfassung in geschlossenen Räumen für die Ermittlung von freien Arbeitsplätzen, inklusive einer Prototyp-Server-Applikation, im Zusammenhang mit dem iLibrary-Projekt der TH Wildau [FH]."

**Author**: Sascha Hillig  
**Year**: ~2014

## What This Project Does

The system uses Microsoft Kinect sensors to:
- Detect people in indoor environments
- Track occupancy of workspaces/desks
- Provide an API for querying workspace availability
- Export data in JSON format

It implements multiple background subtraction algorithms for person detection and includes a complete prototype application with GUI and server capabilities.

## Applications Included

1. **algorithm_tester** - Tests individual background subtraction algorithms
2. **background_subtraction** - Development tool for four different algorithms
3. **tracking** - Basic object contour detection and tracking
4. **desk_finder_proto** - Main prototype application with API and JSON export

## Prerequisites

This project requires legacy dependencies that may be difficult to install on modern systems:

- CMake (2.6+)
- Qt4 (legacy version)
- OpenCV (legacy version compatible with Qt4)
- Microsoft Kinect SDK or libfreenect
- OpenNI (optional)

## Building

**Note**: This project uses very old dependencies and may not build on modern systems without significant effort.

```bash
# Clone/download the project
# Navigate to the project directory

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build all applications
make

# Or build individual applications
make algorithm_tester
make background_subtraction
make tracking
make desk_finder_proto
```

## Running

After building, executables are located in `build/bin/`:

```bash
# Run the main prototype application
./build/bin/desk_finder_proto

# Run individual test applications
./build/bin/algorithm_tester
./build/bin/background_subtraction
./build/bin/tracking
```

## Calibration

The system uses `kinect_calibration.yml` for camera calibration parameters. This file contains intrinsic and extrinsic parameters for both RGB and depth cameras.

## Technical Notes

- All applications are in **alpha/test state** - not production ready
- Uses the Nestk library for Kinect integration
- Implements multiple background subtraction algorithms (RGB, BW, Advanced YUV, Advanced BW)
- GUI built with Qt4
- Computer vision processing with OpenCV

## Historical Context

This project represents early work in computer vision and Kinect-based tracking from the mid-2010s, when the Microsoft Kinect was a popular choice for depth sensing and human tracking applications. The techniques and libraries used reflect the state of the art from that era.

## License & Usage

This project is provided for educational and historical reference purposes. Given its age and the evolution of computer vision technologies, modern implementations would likely use different approaches and libraries.