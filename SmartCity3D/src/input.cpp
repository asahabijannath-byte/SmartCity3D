#include "common.h"
#include "camera.h"
#include <cstdlib>

namespace SmartCity {

void setPlanarMoveInput(float forward, float right);
Camera& getActiveCamera();

void handleKeyboardDown(unsigned char key, int x, int y) {
    (void)x;
    (void)y;

    const float stepAmount = 0.35f;

    switch (key) {
        case 'w':
        case 'W':
            setPlanarMoveInput(stepAmount, 0.0f);
            break;
        case 's':
        case 'S':
            setPlanarMoveInput(-stepAmount, 0.0f);
            break;
        case 'a':
        case 'A':
            setPlanarMoveInput(0.0f, -stepAmount);
            break;
        case 'd':
        case 'D':
            setPlanarMoveInput(0.0f, stepAmount);
            break;
        case 'r':
        case 'R':
            getActiveCamera().reset();
            break;
        case 27:
            std::exit(0);
            break;
        default:
            break;
    }
}

void handleSpecialKeyDown(int key, int x, int y) {
    (void)x;
    (void)y;

    Camera& cam = getActiveCamera();

    switch (key) {
        case GLUT_KEY_LEFT:
            cam.rotate(-4.0f, 0.0f);
            break;
        case GLUT_KEY_RIGHT:
            cam.rotate(4.0f, 0.0f);
            break;
        case GLUT_KEY_UP:
            cam.rotate(0.0f, 3.0f);
            break;
        case GLUT_KEY_DOWN:
            cam.rotate(0.0f, -3.0f);
            break;
        case GLUT_KEY_PAGE_UP:
            cam.zoom(-4.0f);
            break;
        case GLUT_KEY_PAGE_DOWN:
            cam.zoom(4.0f);
            break;
        default:
            break;
    }
}

void handleMouseButton(int button, int state, int x, int y) {
    Camera& cam = getActiveCamera();

    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            cam.beginMouseDrag(x, y);
        } else if (state == GLUT_UP) {
            cam.endMouseDrag();
        }
    } else if (state == GLUT_DOWN) {
        if (button == 3) {
            cam.zoom(-3.5f);
        } else if (button == 4) {
            cam.zoom(3.5f);
        }
    }
}

void handleMouseMotion(int x, int y) {
    Camera& cam = getActiveCamera();
    if (cam.isDragging()) {
        cam.updateMouseDrag(x, y);
    }
}

} // namespace SmartCity
