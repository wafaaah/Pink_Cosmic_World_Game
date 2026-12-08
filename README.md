# Pink Cosmic Dream

A 2D space adventure game written in C++ with OpenGL and GLUT. Guide a rocket through a magical mission: collect hearts, explore the cosmos, hunt UFOs, battle aliens, and land on the moon.

## Features

- Multiple scenes connected as a space mission
- Keyboard-controlled rocket movement
- Collectible hearts and UFOs
- Alien battle with laser firing
- Lives, score, mission timer, and final rank
- Animated backgrounds and objects drawn with OpenGL

## Built With

- C++
- OpenGL
- GLUT / FreeGLUT
- Code::Blocks with MinGW

## Requirements

- Code::Blocks with a working MinGW C++ compiler
- FreeGLUT development files
- OpenGL and GLU libraries

The source uses C++11 features. Enable the C++11 compiler option (`-std=c++11`) if your compiler does not use it by default.

## Run in Code::Blocks

1. Install FreeGLUT for your MinGW compiler.
2. Create an **Empty project** in Code::Blocks, or open the existing project.
3. Add the game `.cpp` file to the project.
4. Configure the project’s build options:
   - Add the folder containing `GL/glut.h` to **Compiler search directories**.
   - Add the FreeGLUT library folder to **Linker search directories**.
   - Add these libraries under **Linker settings**:
     - `freeglut`
     - `glu32`
     - `opengl32`
   - Add `-std=c++11` under **Other compiler options** if needed.
5. Build and run with **F9**.

On Windows, if the game reports that `freeglut.dll` is missing, place the matching FreeGLUT DLL in the same folder as the generated executable.

## Controls

| Key | Action |
|---|---|
| `W`, `A`, `S`, `D` | Move the rocket |
| Arrow keys | Move the rocket |
| `Space` | Fire lasers during the alien battle |
| `Enter` | Continue at mission prompts or attempt moon landing |
| `N` | Advance to the next scene |
| `B` | Return to the previous scene |
| `R` | Restart the mission |
| `D` | Open the results dashboard after mission failure |

Collect the hearts and UFOs and destroy the aliens to earn points. During moon landing, align the rocket with the landing pad before pressing `Enter`.

## Project Status

This project is a work in progress. More gameplay improvements and visual polish may be added.

## Author

Aspia Khanam Wafa  
[GitHub](https://github.com/wafaaah)
