# Game Dev 2D

## 📌 Overview

This project is a custom-built 2D engine developed from scratch using C++ and OpenGL. Alot of this needs to work to make this complte game engine
so alot of devlopments needs to happend and if you want to add any feature your help is apriciated for upload ask the permisiion in my gmail other anything is fine
---

## 🎯 Current Features

* Custom rendering pipeline using OpenGL
* Entity-component style architecture
* Transform system (position, rotation, scale)
* Camera system (view + projection)
* ImGui-based debugging UI

---

## 🧠 Motivation

Most beginner projects focus only on rendering. This project is built to explore:
  game devlopment and ai use in training it


## ⚙️ Architecture Overview

The engine is structured into modular systems:

* **Scene** → manages entities and components
* **Transform Component** → spatial data
* **Renderer** → mesh + shader pipeline
* **Physics System** → motion and force updates
* **Camera** → view/projection handling
* **UI Layer (ImGui)** → debugging and interaction
* **GridLayout** -> tile based one fun

---



## 🖥️ Build & Run

```bash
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

