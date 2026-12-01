# Smart City 3D – Interactive Urban Environment Simulator

A 3D Smart City Simulator built in **C++11** using fixed-function **OpenGL (`<GL/glut.h>`)** and **GLU** for the university Computer Graphics course, configured for **Code::Blocks + MinGW on Windows 11**.

## Student Information
- **Name:** MD.Asahabi jannath safollo
- **Student ID:** 242311139
- **Section:** D

## Implemented Features (Phase 1)
- 3D urban layout with ground plane, North-South and East-West road grid, dashed lane markings, sidewalks, and green park zones.
- Orbit and planar focus camera system using `gluPerspective()` and `gluLookAt()` with yaw/pitch rotation, zoom in/out, and reset support.
- Depth buffering (`GL_DEPTH_TEST`), smooth shading (`GL_SMOOTH`), and double-buffered GLUT rendering (`GLUT_DOUBLE`).

## Computer Graphics Concepts Covered
- **Coordinate & Model-View Transformations:** `glPushMatrix()`, `glPopMatrix()`, `glTranslatef()`, and `gluLookAt()` in `src/city.cpp` and `src/camera.cpp`.
- **Perspective Projection & Viewport Mapping:** `gluPerspective()` and `glViewport()` in `src/camera.cpp` and `src/simulation.cpp`.
- **Primitive Modeling:** Quad-based terrain, roads, sidewalks, buildings, and line-based lane markings/axes in `src/city.cpp`.
- **Depth Buffering & Animation Loop:** `GL_DEPTH_TEST` and `glutTimerFunc()` delta-time updates in `src/simulation.cpp`.

## Keyboard & Mouse Controls
- `W / A / S / D`: Move camera focus across the city plane
- `Arrow Keys` or `Left Mouse Drag`: Rotate camera (yaw and pitch)
- `Page Up / Page Down` or `Mouse Wheel`: Zoom in / Zoom out
- `R`: Reset camera to default view
- `ESC`: Exit application

## Build & Run in Code::Blocks (Windows 11 + MinGW + FreeGLUT)
1. Extract FreeGLUT for MinGW (matching your compiler architecture: 32-bit or 64-bit).
2. Open `SmartCity3D.cbp` in Code::Blocks.
3. Go to **Project -> Build options...** (select the root `SmartCity3D` project node):
   - Add FreeGLUT `include` directory under **Search directories -> Compiler**.
   - Add FreeGLUT MinGW `lib` directory under **Search directories -> Linker**.
   - Verify `-std=c++11` is enabled under **Compiler settings -> Compiler flags**.
   - Verify `freeglut`, `opengl32`, `glu32`, `winmm`, and `gdi32` are listed under **Linker settings -> Link libraries**.
4. Copy `freeglut.dll` into the same directory as the built `.exe` (`bin/Debug/` or `bin/Release/`).
5. Press **F9** to build and run.

## Screenshots
Place output screenshots inside `screenshots/` and reference them here once captured:
- `Figure 1`: Main Smart City 3D view (`screenshots/phase1_main.png`)
- `Figure 2`: Angled street and block view (`screenshots/phase1_angle.png`)
- `Figure 3`: Elevated overview (`screenshots/phase1_overview.png`)
