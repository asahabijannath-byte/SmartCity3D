#ifndef SMARTCITY3D_COMMON_H
#define SMARTCITY3D_COMMON_H

#include <GL/glut.h>
#include <cmath>
#include <string>
#include <vector>

namespace SmartCity {

static const float PI = 3.14159265358979323846f;
static const float DEG_TO_RAD = PI / 180.0f;
static const float RAD_TO_DEG = 180.0f / PI;

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3(float vx = 0.0f, float vy = 0.0f, float vz = 0.0f)
        : x(vx), y(vy), z(vz) {}
};

struct CityBlock {
    float x;
    float z;
    float width;
    float depth;
    float height;
    bool isPark;
    float r;
    float g;
    float b;
};

struct SimulationState {
    int windowWidth;
    int windowHeight;
    float deltaTime;
    int lastTimeMs;
    int timerIntervalMs;

    Vec3 focusPos;
    float moveSpeed;

    bool isNight;
    bool rainEnabled;
    bool fogEnabled;
    bool streetlightsOn;
    bool showMiniMap;
    int cameraMode;

    SimulationState()
        : windowWidth(1280),
          windowHeight(720),
          deltaTime(0.016f),
          lastTimeMs(0),
          timerIntervalMs(16),
          focusPos(0.0f, 0.0f, 0.0f),
          moveSpeed(22.0f),
          isNight(false),
          rainEnabled(false),
          fogEnabled(false),
          streetlightsOn(false),
          showMiniMap(true),
          cameraMode(0) {}
};

void initSimulation(SimulationState& state);
void updateSimulation(SimulationState& state, float dt);
void renderScene(const SimulationState& state);
void handleReshape(int width, int height);
void handleKeyboardDown(unsigned char key, int x, int y);
void handleSpecialKeyDown(int key, int x, int y);
void handleMouseButton(int button, int state, int x, int y);
void handleMouseMotion(int x, int y);
void handleTimer(int value);

} // namespace SmartCity

#endif // SMARTCITY3D_COMMON_H
