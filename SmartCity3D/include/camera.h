#ifndef SMARTCITY3D_CAMERA_H
#define SMARTCITY3D_CAMERA_H

#include "common.h"

namespace SmartCity {

class Camera {
public:
    Camera();

    void reset();
    void setTarget(const Vec3& target);
    Vec3 getTarget() const;

    void rotate(float deltaYaw, float deltaPitch);
    void zoom(float deltaDistance);
    void moveTargetPlanar(float forwardInput, float rightInput, float speed, float dt);

    void beginMouseDrag(int x, int y);
    void updateMouseDrag(int x, int y);
    void endMouseDrag();
    bool isDragging() const;

    void applyProjection(int width, int height, float fovY = 60.0f, float nearPlane = 0.5f, float farPlane = 500.0f) const;
    void applyView() const;

    Vec3 getEyePosition() const;
    float getYaw() const;
    float getPitch() const;
    float getDistance() const;

private:
    Vec3 m_target;
    float m_yaw;
    float m_pitch;
    float m_distance;
    float m_minPitch;
    float m_maxPitch;
    float m_minDistance;
    float m_maxDistance;

    bool m_dragging;
    int m_lastMouseX;
    int m_lastMouseY;

    void clampValues();
};

} // namespace SmartCity

#endif // SMARTCITY3D_CAMERA_H
