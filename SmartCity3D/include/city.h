#ifndef SMARTCITY3D_CITY_H
#define SMARTCITY3D_CITY_H

#include "common.h"

namespace SmartCity {

class CityEnvironment {
public:
    CityEnvironment();

    void buildLayout();
    void render() const;

    float getWorldHalfSize() const;
    float getRoadWidth() const;

private:
    float m_worldHalfSize;
    float m_roadWidth;
    std::vector<CityBlock> m_blocks;

    void drawGroundPlane() const;
    void drawRoadGrid() const;
    void drawCityBlocks() const;
    void drawAxisReference() const;
    void drawBox(float cx, float cy, float cz, float sx, float sy, float sz, float r, float g, float b) const;
};

} // namespace SmartCity

#endif // SMARTCITY3D_CITY_H
