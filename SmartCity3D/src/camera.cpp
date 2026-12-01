#include "camera.h"
#include <algorithm>

namespace SmartCity {

Camera::Camera()
    : m_target(0.0f, 0.0f, 0.0f),
      m_yaw(45.0f),
      m_pitch(32.0f),
      m_distance(65.0f),
      m_minPitch(8.0f),
      m_maxPitch(82.0f),
      m_minDistance(12.0f),
      m_maxDistance(180.0f),
      m_dragging(false),
      m_lastMouseX(0),
      m_lastMouseY(0) {}

void Camera::reset() {
    m_target = Vec3(0.0f, 0.0f, 0.0f);
    m_yaw = 45.0f;
    m_pitch = 32.0f;
    m_distance = 65.0f;
    m_dragging = false;
}

void Camera::setTarget(const Vec3& target) {
    m_target = target;
}

Vec3 Camera::getTarget() const {
    return m_target;
}

void Camera::clampValues() {
    if (m_pitch < m_minPitch) m_pitch = m_minPitch;
    if (m_pitch > m_maxPitch) m_pitch = m_maxPitch;
    if (m_distance < m_minDistance) m_distance = m_minDistance;
    if (m_distance > m_maxDistance) m_distance = m_maxDistance;

    while (m_yaw >= 360.0f) m_yaw -= 360.0f;
    while (m_yaw < 0.0f) m_yaw += 360.0f;
}

void Camera::rotate(float deltaYaw, float deltaPitch) {
    m_yaw += deltaYaw;
    m_pitch += deltaPitch;
    clampValues();
}

void Camera::zoom(float deltaDistance) {
    m_distance += deltaDistance;
    clampValues();
}

void Camera::moveTargetPlanar(float forwardInput, float rightInput, float speed, float dt) {
    float yawRad = m_yaw * DEG_TO_RAD;

    float forwardX = -std::sin(yawRad);
    float forwardZ = -std::cos(yawRad);

    float rightX = std::cos(yawRad);
    float rightZ = -std::sin(yawRad);

    float moveX = (forwardX * forwardInput + rightX * rightInput) * speed * dt;
    float moveZ = (forwardZ * forwardInput + rightZ * rightInput) * speed * dt;

    m_target.x += moveX;
    m_target.z += moveZ;

    const float bound = 110.0f;
    if (m_target.x < -bound) m_target.x = -bound;
    if (m_target.x > bound)  m_target.x = bound;
    if (m_target.z < -bound) m_target.z = -bound;
    if (m_target.z > bound)  m_target.z = bound;
}

void Camera::beginMouseDrag(int x, int y) {
    m_dragging = true;
    m_lastMouseX = x;
    m_lastMouseY = y;
}

void Camera::updateMouseDrag(int x, int y) {
    if (!m_dragging) return;
    int dx = x - m_lastMouseX;
    int dy = y - m_lastMouseY;
    m_lastMouseX = x;
    m_lastMouseY = y;

    rotate(static_cast<float>(dx) * 0.35f, static_cast<float>(dy) * 0.35f);
}

void Camera::endMouseDrag() {
    m_dragging = false;
}

bool Camera::isDragging() const {
    return m_dragging;
}

Vec3 Camera::getEyePosition() const {
    float yawRad = m_yaw * DEG_TO_RAD;
    float pitchRad = m_pitch * DEG_TO_RAD;

    float horizDist = m_distance * std::cos(pitchRad);
    float eyeX = m_target.x + horizDist * std::sin(yawRad);
    float eyeY = m_target.y + m_distance * std::sin(pitchRad);
    float eyeZ = m_target.z + horizDist * std::cos(yawRad);

    return Vec3(eyeX, eyeY, eyeZ);
}

void Camera::applyProjection(int width, int height, float fovY, float nearPlane, float farPlane) const {
    if (height <= 0) height = 1;
    double aspect = static_cast<double>(width) / static_cast<double>(height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(static_cast<GLdouble>(fovY), aspect,
                   static_cast<GLdouble>(nearPlane), static_cast<GLdouble>(farPlane));

    glMatrixMode(GL_MODELVIEW);
}

void Camera::applyView() const {
    Vec3 eye = getEyePosition();
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(static_cast<GLdouble>(eye.x), static_cast<GLdouble>(eye.y), static_cast<GLdouble>(eye.z),
              static_cast<GLdouble>(m_target.x), static_cast<GLdouble>(m_target.y + 1.5f), static_cast<GLdouble>(m_target.z),
              0.0, 1.0, 0.0);
}

float Camera::getYaw() const { return m_yaw; }
float Camera::getPitch() const { return m_pitch; }
float Camera::getDistance() const { return m_distance; }

} // namespace SmartCity
