# Game Dev 2D

## Overview
This project is a custom-built 2D engine developed from scratch using C++ and OpenGL. Alot of this needs to work to make this complte game engine
so alot of devlopments needs to happend and if you want to add any feature your help is apriciated for upload ask the permisiion in my gmail other anything is fine
---

## Architecture Overview

The engine is structured into modular systems:

* **Scene** → manages entities and components
* **Transform Component** → spatial data
* **Renderer** → mesh + shader pipeline
* **Physics System** → motion and force updates
* **Camera** → view/projection handling
* **UI Layer (ImGui)** → debugging and interaction
* **GridLayout** -> tile based one fun

---

## Build & Run
```bash
sudo apt update && sudo apt install -y build-essential cmake libglfw3-dev libgl1-mesa-dev xorg-dev libglew-dev
git clone https://github.com/Sanchitpahadi/2d
cd engine

mkdir build
cd build

cmake ..
make
```

---


## 👤 Author

Sanchit Pahadi
sanchit.pahadi4u@gmail.com

