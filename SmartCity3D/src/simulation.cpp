#include "common.h"
#include "camera.h"
#include "city.h"

namespace SmartCity {

namespace {
    Camera g_camera;
    CityEnvironment g_city;
    SimulationState* g_statePtr = nullptr;

    float g_forwardInput = 0.0f;
    float g_rightInput = 0.0f;
}

void initSimulation(SimulationState& state) {
    g_statePtr = &state;
    state.lastTimeMs = glutGet(GLUT_ELAPSED_TIME);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glShadeModel(GL_SMOOTH);

    glClearColor(0.45f, 0.72f, 0.95f, 1.0f);

    g_camera.reset();
    g_city.buildLayout();
}

void updateSimulation(SimulationState& state, float dt) {
    if (dt <= 0.0f) return;
    if (dt > 0.05f) dt = 0.05f;

    if (g_forwardInput != 0.0f || g_rightInput != 0.0f) {
        g_camera.moveTargetPlanar(g_forwardInput, g_rightInput, state.moveSpeed, dt);
        state.focusPos = g_camera.getTarget();
    }

    g_forwardInput = 0.0f;
    g_rightInput = 0.0f;
}

void renderScene(const SimulationState& state) {
    if (state.isNight) {
        glClearColor(0.04f, 0.06f, 0.14f, 1.0f);
    } else {
        glClearColor(0.45f, 0.72f, 0.95f, 1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    g_camera.applyProjection(state.windowWidth, state.windowHeight);
    g_camera.applyView();

    g_city.render();

    glutSwapBuffers();
}

void handleReshape(int width, int height) {
    if (g_statePtr != nullptr) {
        g_statePtr->windowWidth = (width > 1) ? width : 1;
        g_statePtr->windowHeight = (height > 1) ? height : 1;
        glViewport(0, 0, g_statePtr->windowWidth, g_statePtr->windowHeight);
        g_camera.applyProjection(g_statePtr->windowWidth, g_statePtr->windowHeight);
    }
}

void handleTimer(int value) {
    (void)value;
    if (g_statePtr == nullptr) return;

    int currentTimeMs = glutGet(GLUT_ELAPSED_TIME);
    float dt = static_cast<float>(currentTimeMs - g_statePtr->lastTimeMs) / 1000.0f;
    g_statePtr->lastTimeMs = currentTimeMs;
    g_statePtr->deltaTime = dt;

    updateSimulation(*g_statePtr, dt);
    glutPostRedisplay();

    glutTimerFunc(g_statePtr->timerIntervalMs, handleTimer, 0);
}

void setPlanarMoveInput(float forward, float right) {
    g_forwardInput = forward;
    g_rightInput = right;
}

Camera& getActiveCamera() {
    return g_camera;
}

} // namespace SmartCity
