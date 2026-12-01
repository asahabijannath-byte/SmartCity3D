#include "common.h"

namespace {
    SmartCity::SimulationState g_simState;

    void glutDisplayCallback() {
        SmartCity::renderScene(g_simState);
    }

    void glutReshapeCallback(int w, int h) {
        SmartCity::handleReshape(w, h);
    }

    void glutKeyboardCallback(unsigned char key, int x, int y) {
        SmartCity::handleKeyboardDown(key, x, y);
    }

    void glutSpecialCallback(int key, int x, int y) {
        SmartCity::handleSpecialKeyDown(key, x, y);
    }

    void glutMouseCallback(int button, int state, int x, int y) {
        SmartCity::handleMouseButton(button, state, x, y);
    }

    void glutMotionCallback(int x, int y) {
        SmartCity::handleMouseMotion(x, y);
    }

    void glutTimerCallback(int value) {
        SmartCity::handleTimer(value);
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(g_simState.windowWidth, g_simState.windowHeight);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("Smart City 3D - Interactive Urban Environment Simulator (Phase 1)");

    SmartCity::initSimulation(g_simState);

    glutDisplayFunc(glutDisplayCallback);
    glutReshapeFunc(glutReshapeCallback);
    glutKeyboardFunc(glutKeyboardCallback);
    glutSpecialFunc(glutSpecialCallback);
    glutMouseFunc(glutMouseCallback);
    glutMotionFunc(glutMotionCallback);
    glutTimerFunc(g_simState.timerIntervalMs, glutTimerCallback, 0);

    glutMainLoop();
    return 0;
}
