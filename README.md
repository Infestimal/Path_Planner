# Path Planner
## Goal
Interactive Bezier Curve Editor to make editing robot paths and waypoints easy. Includes direct file saving so the files don't need to be copied over.

## Problem
Editing computerized paths like bezier curves makes visulization hard due to their nature. Their data based manner means that programming robot paths often comes down to guessing and checking due to an inherient inability to not visulize the path. 

To combat this, I made a Path Planner that Visulizes a Bezier on the field, allows for it to be edited and have waypoints put on it, and then directly save to a program file. This not only makes editing the files easier, but saves time due to mitigating the guess and check process.

## Methodoligy
The aplication draws a VEX robotics field and overlays a cubic beizer that can be controlled through its handles.

The mathamatical formulas are handled by the Bezier class, and PathEditor.h can save and load the current path. Waypoint.h allows for the placement of waypoints on the path, and main.cpp makes initilizes and draws everything.

## Structure

- assets/ — Field image 

- include/ — Bezier class, Waypoint Handler, and File IO

- src/ — GUI

- build/paths/ — Saved bezier paths

- docs/ — Project Work

= CMakeLists.txt — Build configuration

## MVP Scope
Visual and Numerical Based Bezier Curve Editor that saves and reads from interactable files

![SS1](docs/Waypoint_Example.png)
![SS2](docs/Bezier_Example.png)

## Future Plans
1. Add Waypoint Functionaliy - Done
3. Multi Route Support - WIP
2. Add Waypoint Autocomplete from preexisting code functions
4. Custom Visual Themes
5. Explicit Velocity Generation
6. Different Supported Enviroments

![System Diagram](docs/Path_Planer.svg)

## Tech Stack
IDE: Visual Studio Code
Language: C++
Libraries: Cmake, RayLib

# Installation

## Needs

- Git

- CMake version >= 3.24
- C++17 compiler
- Internet Access for Install


## Steps
1. git clone https://github.com/Infestimal/Path_Planner.git
2. cd Path_Planner
3. cmake -S . -B build
4. cmake --build build --config Debug
5. .\build\Debug\Path_Planner.exe

## Video Link : https://drive.google.com/file/d/1AEQvVMgzp1CIVffePG5nfUi4G1jYRI34/view?usp=drive_link
