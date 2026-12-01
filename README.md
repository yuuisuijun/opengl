# idk what im doing

i wanna end everyone who thought of not allowing model imports  
#### this is so stupid fml
### btw this all only works on linux atp

![mococo](resources/textures/moc.png)

also yeah most of the code is adapted or directly from [LearnOpenGL](https://learnopengl.com/), they're goated  
the high-res textures are from [AmbientCG](https://ambientcg.com)

## How to run this (at least how I did it):  
* install (GLFW)[https://www.glfw.org/download.html] in your system (pacman or apt-get probably);  
* `git clone https://github.com/yuuisuijun/opengl.git`;  
* `cd opengl` (this project);  
* you should probably change the `opengl/include/glm` or `opengl/include/glad` to fit your system if the ones here dont work (im using this git just for my own setup tbh);  
* `make`;  
* `./engine`;  

## Keybinds
* **ESC** to close;
* **WASD** to move around;
* **Scroll** to zoom in/out;
* **F1~F7** for post-processing effects

---
#### TODO:
* Fix the light passing through the planes (maybe make them thicker? or backcull?); << THIS!!
  * peter panning probably