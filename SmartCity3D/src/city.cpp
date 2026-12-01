#include "city.h"

namespace SmartCity {

CityEnvironment::CityEnvironment()
    : m_worldHalfSize(140.0f),
      m_roadWidth(14.0f) {
    buildLayout();
}

void CityEnvironment::buildLayout() {
    m_blocks.clear();

    const float coords[4] = {-72.0f, -24.0f, 24.0f, 72.0f};
    const float blockSize = 34.0f;

    const float heights[4][4] = {
        {14.0f, 26.0f, 18.0f, 12.0f},
        {22.0f,  1.0f, 34.0f, 20.0f},
        {16.0f, 28.0f,  1.0f, 24.0f},
        {12.0f, 19.0f, 25.0f, 15.0f}
    };

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            CityBlock block;
            block.x = coords[col];
            block.z = coords[row];
            block.width = blockSize;
            block.depth = blockSize;
            block.height = heights[row][col];

            block.isPark = ((row == 1 && col == 1) || (row == 2 && col == 2));

            if (block.isPark) {
                block.r = 0.20f;
                block.g = 0.58f;
                block.b = 0.24f;
            } else {
                float shade = 0.45f + 0.06f * ((row + col) % 4);
                block.r = shade;
                block.g = shade + 0.04f;
                block.b = shade + 0.10f;
            }

            m_blocks.push_back(block);
        }
    }
}

void CityEnvironment::drawGroundPlane() const {
    glBegin(GL_QUADS);
        glColor3f(0.24f, 0.27f, 0.25f);
        glVertex3f(-m_worldHalfSize, 0.0f, -m_worldHalfSize);
        glVertex3f(-m_worldHalfSize, 0.0f,  m_worldHalfSize);
        glVertex3f( m_worldHalfSize, 0.0f,  m_worldHalfSize);
        glVertex3f( m_worldHalfSize, 0.0f, -m_worldHalfSize);
    glEnd();
}

void CityEnvironment::drawRoadGrid() const {
    const float roadLines[3] = {-48.0f, 0.0f, 48.0f};
    const float halfRoad = m_roadWidth * 0.5f;
    const float roadY = 0.03f;

    glColor3f(0.15f, 0.16f, 0.18f);

    for (int i = 0; i < 3; ++i) {
        float x = roadLines[i];
        glBegin(GL_QUADS);
            glVertex3f(x - halfRoad, roadY, -m_worldHalfSize);
            glVertex3f(x - halfRoad, roadY,  m_worldHalfSize);
            glVertex3f(x + halfRoad, roadY,  m_worldHalfSize);
            glVertex3f(x + halfRoad, roadY, -m_worldHalfSize);
        glEnd();
    }

    for (int i = 0; i < 3; ++i) {
        float z = roadLines[i];
        glBegin(GL_QUADS);
            glVertex3f(-m_worldHalfSize, roadY + 0.005f, z - halfRoad);
            glVertex3f(-m_worldHalfSize, roadY + 0.005f, z + halfRoad);
            glVertex3f( m_worldHalfSize, roadY + 0.005f, z + halfRoad);
            glVertex3f( m_worldHalfSize, roadY + 0.005f, z - halfRoad);
        glEnd();
    }

    glColor3f(0.92f, 0.80f, 0.25f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < 3; ++i) {
        float linePos = roadLines[i];
        for (float pos = -m_worldHalfSize + 4.0f; pos < m_worldHalfSize - 4.0f; pos += 8.0f) {
            glVertex3f(linePos, roadY + 0.02f, pos);
            glVertex3f(linePos, roadY + 0.02f, pos + 4.0f);

            glVertex3f(pos, roadY + 0.02f, linePos);
            glVertex3f(pos + 4.0f, roadY + 0.02f, linePos);
        }
    }
    glEnd();
    glLineWidth(1.0f);
}

void CityEnvironment::drawBox(float cx, float cy, float cz,
                              float sx, float sy, float sz,
                              float r, float g, float b) const {
    float hx = sx * 0.5f;
    float hy = sy * 0.5f;
    float hz = sz * 0.5f;

    glPushMatrix();
    glTranslatef(cx, cy, cz);

    glBegin(GL_QUADS);
        glColor3f(r * 0.92f, g * 0.92f, b * 0.92f);
        glVertex3f(-hx, -hy,  hz);
        glVertex3f( hx, -hy,  hz);
        glVertex3f( hx,  hy,  hz);
        glVertex3f(-hx,  hy,  hz);

        glColor3f(r * 0.75f, g * 0.75f, b * 0.75f);
        glVertex3f( hx, -hy, -hz);
        glVertex3f(-hx, -hy, -hz);
        glVertex3f(-hx,  hy, -hz);
        glVertex3f( hx,  hy, -hz);

        glColor3f(r * 0.82f, g * 0.82f, b * 0.82f);
        glVertex3f(-hx, -hy, -hz);
        glVertex3f(-hx, -hy,  hz);
        glVertex3f(-hx,  hy,  hz);
        glVertex3f(-hx,  hy, -hz);

        glColor3f(r * 0.86f, g * 0.86f, b * 0.86f);
        glVertex3f( hx, -hy,  hz);
        glVertex3f( hx, -hy, -hz);
        glVertex3f( hx,  hy, -hz);
        glVertex3f( hx,  hy,  hz);

        glColor3f(r * 1.05f > 1.0f ? 1.0f : r * 1.05f,
                  g * 1.05f > 1.0f ? 1.0f : g * 1.05f,
                  b * 1.05f > 1.0f ? 1.0f : b * 1.05f);
        glVertex3f(-hx,  hy,  hz);
        glVertex3f( hx,  hy,  hz);
        glVertex3f( hx,  hy, -hz);
        glVertex3f(-hx,  hy, -hz);

        glColor3f(r * 0.50f, g * 0.50f, b * 0.50f);
        glVertex3f(-hx, -hy, -hz);
        glVertex3f( hx, -hy, -hz);
        glVertex3f( hx, -hy,  hz);
        glVertex3f(-hx, -hy,  hz);
    glEnd();

    glPopMatrix();
}

void CityEnvironment::drawCityBlocks() const {
    for (size_t i = 0; i < m_blocks.size(); ++i) {
        const CityBlock& blk = m_blocks[i];
        if (blk.isPark) {
            drawBox(blk.x, 0.25f, blk.z, blk.width, 0.5f, blk.depth, blk.r, blk.g, blk.b);
        } else {
            drawBox(blk.x, 0.20f, blk.z, blk.width, 0.4f, blk.depth, 0.55f, 0.56f, 0.58f);
            drawBox(blk.x, 0.4f + blk.height * 0.5f, blk.z,
                    blk.width * 0.72f, blk.height, blk.depth * 0.72f,
                    blk.r, blk.g, blk.b);
        }
    }
}

void CityEnvironment::drawAxisReference() const {
    glLineWidth(2.5f);
    glBegin(GL_LINES);
        glColor3f(1.0f, 0.2f, 0.2f);
        glVertex3f(0.0f, 0.1f, 0.0f);
        glVertex3f(12.0f, 0.1f, 0.0f);

        glColor3f(0.2f, 1.0f, 0.2f);
        glVertex3f(0.0f, 0.1f, 0.0f);
        glVertex3f(0.0f, 12.0f, 0.0f);

        glColor3f(0.2f, 0.4f, 1.0f);
        glVertex3f(0.0f, 0.1f, 0.0f);
        glVertex3f(0.0f, 0.1f, 12.0f);
    glEnd();
    glLineWidth(1.0f);
}

void CityEnvironment::render() const {
    drawGroundPlane();
    drawRoadGrid();
    drawCityBlocks();
    drawAxisReference();
}

float CityEnvironment::getWorldHalfSize() const { return m_worldHalfSize; }
float CityEnvironment::getRoadWidth() const { return m_roadWidth; }

} // namespace SmartCity
