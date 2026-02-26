#include "object2D.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* object2D::CreateSquare(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateSolidBlock(const std::string& name, glm::vec3 corner, float size, glm::vec3 color)
{
    glm::vec3 solidColor = glm::vec3(0.6f, 0.6f, 0.6f);
    Mesh* solidBlock = object2D::CreateSquare(name,corner,size, solidColor, true);
    return solidBlock;
}

Mesh* object2D::CreateSemicircle(const std::string& name, glm::vec3 center, float radius, glm::vec3 color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    vertices.push_back(VertexFormat(center, color));

    int i, segmentCount = 40;
    float startAngle = glm::radians(180.0f), endAngle = glm::radians(360.0f);
    float angularStep = (endAngle - startAngle) / segmentCount;

    for (unsigned int i = 0; i <= segmentCount; ++i) {
        float currentAngle = startAngle + i * angularStep;
        float x = center.x + radius * cos(currentAngle), y = center.y + radius * sin(currentAngle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, center.z), color));
    }

    for (i = 0; i < segmentCount; i++) {
        indices.push_back(0);
        indices.push_back(i + 1);
        indices.push_back(i + 2);
    }

    Mesh* semicircle = new Mesh(name);
    semicircle->InitFromData(vertices, indices);
    return semicircle;
}

Mesh* object2D::CreateGunBlock(const std::string& name, glm::vec3 corner, float size)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    int offset = 0;

    glm::vec3 baseColor = glm::vec3(0.15f, 0.45f, 0.75f);
    glm::vec3 barrelColor = glm::vec3(1.0f, 0.0f, 0.0f);

    vertices.push_back(VertexFormat(corner + glm::vec3(0.0f, 0.0f, 0), baseColor));
    vertices.push_back(VertexFormat(corner + glm::vec3(size, 0.0f, 0), baseColor));
    vertices.push_back(VertexFormat(corner + glm::vec3(size, size * 0.5f, 0), baseColor));
    vertices.push_back(VertexFormat(corner + glm::vec3(0.0f, size * 0.5f, 0), baseColor));

    int idx[] = { 0, 1, 2, 0, 2, 3 };
    for (int id : idx) indices.push_back(offset + id);
    offset += 4;


    glm::vec3 semiCenter = corner + glm::vec3(size * 0.5f, size * 0.5f, 0.0f);
    vertices.push_back(VertexFormat(semiCenter, baseColor));

    int i, segs = 40;
    for ( i = 0; i <= segs; i++) {
        float angle = (float)i * (glm::pi<float>() / (float)segs);
        float x = semiCenter.x + (size * 0.5f) * cos(angle), y = semiCenter.y + (size * 0.5f) * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0.0f), baseColor));

        if (i > 0) {
            indices.push_back(offset);
            indices.push_back(offset + i);
            indices.push_back(offset + i + 1);
        }
    }
    offset += (segs + 2);

    glm::vec3 p1 = corner + glm::vec3(0.0f, size, 0.0f);
    vertices.push_back(VertexFormat(p1 + glm::vec3(0.0f, 0.0f, 0), barrelColor));
    vertices.push_back(VertexFormat(p1 + glm::vec3(size, 0.0f, 0), barrelColor));
    vertices.push_back(VertexFormat(p1 + glm::vec3(size, size, 0), barrelColor));
    vertices.push_back(VertexFormat(p1 + glm::vec3(0.0f, size, 0), barrelColor));

    glm::vec3 p2 = corner + glm::vec3(0.0f, 2.0f * size, 0.0f);
    vertices.push_back(VertexFormat(p2 + glm::vec3(0.0f, 0.0f, 0), barrelColor));
    vertices.push_back(VertexFormat(p2 + glm::vec3(size, 0.0f, 0), barrelColor));
    vertices.push_back(VertexFormat(p2 + glm::vec3(size, size, 0), barrelColor));
    vertices.push_back(VertexFormat(p2 + glm::vec3(0.0f, size, 0), barrelColor));

    int idx1[] = { 0, 1, 2, 0, 2, 3 };
    for (int id : idx1) indices.push_back(offset + id);
    int idx2[] = { 4, 5, 6, 4, 6, 7 };
    for (int id : idx2) indices.push_back(offset + id);

    offset += 8;

    Mesh* gun = new Mesh(name);
    gun->InitFromData(vertices, indices);
    return gun;
}

Mesh* object2D::CreateMotorBlock(const std::string& name, glm::vec3 corner, float size)
{
    glm::vec3 color_main = glm::vec3(1.0f, 0.5f, 0.0f);
    glm::vec3 color_gray = glm::vec3(0.4f, 0.4f, 0.4f);
    glm::vec3 color_flame = glm::vec3(1.0f, 0.7f, 0.0f);

    float rectHeight = size * 0.2f;
    float flameY = -rectHeight - size * 0.15f, flameW = size * 0.15f;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner + glm::vec3(0, 0, 0), color_main),
        VertexFormat(corner + glm::vec3(size, 0, 0), color_main),
        VertexFormat(corner + glm::vec3(size, size, 0), color_main),
        VertexFormat(corner + glm::vec3(0, size, 0), color_main),

        VertexFormat(corner + glm::vec3(size * 0.25f, -rectHeight, 0), color_gray),
        VertexFormat(corner + glm::vec3(size * 0.75f, -rectHeight, 0), color_gray),
        VertexFormat(corner + glm::vec3(size * 0.75f, 0, 0), color_gray),
        VertexFormat(corner + glm::vec3(size * 0.25f, 0, 0), color_gray),

        VertexFormat(glm::vec3(corner.x + size * 0.3f, -rectHeight, 0), color_flame),
        VertexFormat(glm::vec3(corner.x + size * 0.3f + flameW, -rectHeight, 0), color_flame),
        VertexFormat(glm::vec3(corner.x + size * 0.3f + flameW / 2, flameY, 0), color_flame),

        VertexFormat(glm::vec3(corner.x + size * 0.3f + 1 * size * 0.15f, -rectHeight, 0), color_flame),
        VertexFormat(glm::vec3(corner.x + size * 0.3f + 1 * size * 0.15f + flameW, -rectHeight, 0), color_flame),
        VertexFormat(glm::vec3(corner.x + size * 0.3f + 1 * size * 0.15f + flameW / 2, flameY, 0), color_flame),

        VertexFormat(glm::vec3(corner.x + size * 0.3f + 2 * size * 0.15f, -rectHeight, 0), color_flame),
        VertexFormat(glm::vec3(corner.x + size * 0.3f + 2 * size * 0.15f + flameW, -rectHeight, 0), color_flame),
        VertexFormat(glm::vec3(corner.x + size * 0.3f + 2 * size * 0.15f + flameW / 2, flameY, 0), color_flame)
    };

    std::vector<unsigned int> indices =
    {
        0, 1, 2, 0, 2, 3,
        4, 5, 6, 4, 6, 7,
        8, 9, 10,
        11, 12, 13,
        14, 15, 16
    };

    Mesh* motor = new Mesh(name);
    motor->InitFromData(vertices, indices);
    return motor;
}

Mesh* object2D::CreateBumperBlock(const std::string& name, glm::vec3 corner, float size)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    int offset = 0;

    glm::vec3 color_main = glm::vec3(0.2f, 0.6f, 1.0f);
    glm::vec3 color_arc = glm::vec3(0.1f, 0.8f, 1.0f);

    vertices.push_back(VertexFormat(corner + glm::vec3(0, 0, 0), color_main));
    vertices.push_back(VertexFormat(corner + glm::vec3(size, 0, 0), color_main));
    vertices.push_back(VertexFormat(corner + glm::vec3(size, size, 0), color_main));
    vertices.push_back(VertexFormat(corner + glm::vec3(0, size, 0), color_main));

    int idx[] = { 0, 1, 2, 0, 2, 3 };
    for (int id : idx) indices.push_back(offset + id);
    offset += 4;

    glm::vec3 center = corner + glm::vec3(size / 2.0f, size, 0);
    float xOffset = -size;
    glm::vec3 arcCenterPoint = center + glm::vec3(xOffset, 0, 0);
    vertices.push_back(VertexFormat(arcCenterPoint, color_arc));

    int i, numSegments = 40;
    float radiusX = 1.5f * size, radiusY = size;

    for (i = 0; i <= numSegments; i++) {
        float angle = glm::pi<float>() * (float)i / numSegments;
        float x = center.x + radiusX * cos(angle), y = center.y + radiusY * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color_arc));

        if (i > 0) {
            indices.push_back(offset);
            indices.push_back(offset + i);
            indices.push_back(offset + i + 1);
        }
    }

    Mesh* bumper = new Mesh(name);
    bumper->InitFromData(vertices, indices);
    return bumper;
}

Mesh* object2D::CreateTriangle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float base,
    float height,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color), 
        VertexFormat(corner + glm::vec3(base, 0, 0), color), 
        VertexFormat(corner + glm::vec3(base / 2, height, 0), color)
    };

    Mesh* triangle = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2 };

    if (!fill) {
        triangle->SetDrawMode(GL_LINE_LOOP);
    }

    triangle->InitFromData(vertices, indices);
    return triangle;
}


inline glm::mat3 LocalRotate(float radians)
{
    float c = cos(radians);
    float s = sin(radians);
    return glm::transpose(
        glm::mat3(c, -s, 0,
            s, c, 0,
            0, 0, 1)
    );
}

Mesh* object2D::CreateChicken(const std::string& name, glm::vec3 leftBottomCorner, float size)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 gray = glm::vec3(0.7f, 0.7f, 0.7f);
    glm::vec3 blue = glm::vec3(0.1f, 0.5f, 1.0f);
    glm::vec3 orange = glm::vec3(1.0f, 0.5f, 0.0f);

    float bodySize = size, headRadius = size * 0.35f;

    float radL = RADIANS(25.0f), cL = cos(radL), sL = sin(radL);
    glm::mat3 rotL = glm::transpose(glm::mat3(cL, -sL, 0, sL, cL, 0, 0, 0, 1));

    float radR = RADIANS(-25.0f), cR = cos(radR), sR = sin(radR);
    glm::mat3 rotR = glm::transpose(glm::mat3(cR, -sR, 0, sR, cR, 0, 0, 0, 1));

    float radLegL = RADIANS(-45.0f), cLL = cos(radLegL), sLL = sin(radLegL);
    glm::mat3 rotLegL = glm::transpose(glm::mat3(cLL, -sLL, 0, sLL, cLL, 0, 0, 0, 1));

    float radLegR = RADIANS(45.0f), cLR = cos(radLegR), sLR = sin(radLegR);
    glm::mat3 rotLegR = glm::transpose(glm::mat3(cLR, -sLR, 0, sLR, cLR, 0, 0, 0, 1));

    float wingWidth = size * 0.6f, wingHeight = size * 0.8f, legWidth = size * 0.25f, legHeight = size * 0.25f;

    glm::vec3 anchorWL = corner + glm::vec3(0, bodySize * 0.6f, -0.1f);
    glm::vec3 anchorWR = corner + glm::vec3(bodySize, bodySize * 0.6f, -0.1f);
    glm::vec3 anchorLL = corner + glm::vec3(bodySize * 0.3f, 0, -0.1f);
    glm::vec3 anchorLR = corner + glm::vec3(bodySize * 0.7f, 0, -0.1f);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner + glm::vec3(0, 0, 0), blue),
        VertexFormat(corner + glm::vec3(bodySize, 0, 0), blue),
        VertexFormat(corner + glm::vec3(bodySize, bodySize, 0), blue),
        VertexFormat(corner + glm::vec3(0, bodySize, 0), blue),

        VertexFormat(anchorWL + (rotL * glm::vec3(0, 0, 0)), gray),
        VertexFormat(anchorWL + (rotL * glm::vec3(-wingWidth, 0, 0)), gray),
        VertexFormat(anchorWL + (rotL * glm::vec3(-wingWidth / 2, wingHeight, 0)), gray),

        VertexFormat(anchorWR + (rotR * glm::vec3(0, 0, 0)), gray),
        VertexFormat(anchorWR + (rotR * glm::vec3(wingWidth, 0, 0)), gray),
        VertexFormat(anchorWR + (rotR * glm::vec3(wingWidth / 2, wingHeight, 0)), gray),

        VertexFormat(anchorLL + (rotLegL * glm::vec3(-legWidth / 2, 0, 0)), orange),
        VertexFormat(anchorLL + (rotLegL * glm::vec3(legWidth / 2, 0, 0)), orange),
        VertexFormat(anchorLL + (rotLegL * glm::vec3(0, -legHeight, 0)), orange),

        VertexFormat(anchorLR + (rotLegR * glm::vec3(-legWidth / 2, 0, 0)), orange),
        VertexFormat(anchorLR + (rotLegR * glm::vec3(legWidth / 2, 0, 0)), orange),
        VertexFormat(anchorLR + (rotLegR * glm::vec3(0, -legHeight, 0)), orange)
    };

    Mesh* chicken = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3,

        4, 5, 6,

        7, 8, 9,

        10, 11, 12,

        13, 14, 15
    };

    int i, headStartIdx = vertices.size();
    float overlap = size * 0.1f;
    glm::vec3 headCenter = corner + glm::vec3(bodySize / 2.0f, bodySize + headRadius - overlap, 0.01f);
    vertices.push_back(VertexFormat(headCenter, gray));

    int numSegments = 30;
    for (i = 0; i <= numSegments; i++) {
        float angle = 2.0f * glm::pi<float>() * (float)i / (float)numSegments;
        float x = headRadius * cos(angle), y = headRadius * sin(angle);
        vertices.push_back(VertexFormat(headCenter + glm::vec3(x, y, 0.01f), gray));
    }

    for (i = 0; i < numSegments; i++) {
        indices.push_back(headStartIdx);
        indices.push_back(headStartIdx + 1 + i);
        indices.push_back(headStartIdx + 1 + i + 1);
    }

    chicken->InitFromData(vertices, indices);
    return chicken;
}

Mesh* object2D::CreateChickenLeg(const std::string& name, glm::vec3 leftBottomCorner, float size)
{
    glm::vec3 corner = leftBottomCorner;

    glm::vec3 white = glm::vec3(1.0f, 1.0f, 1.0f);
    glm::vec3 brown = glm::vec3(0.55f, 0.27f, 0.07f);

    float boneWidth = size * 0.3f, boneHeight = size * 0.6f, meatRadius = size * 0.4f;

    glm::vec3 boneCorner = corner + glm::vec3(-boneWidth / 2.0f, 0, 0);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(boneCorner, white),
        VertexFormat(boneCorner + glm::vec3(boneWidth, 0, 0), white),
        VertexFormat(boneCorner + glm::vec3(boneWidth, boneHeight, 0), white),
        VertexFormat(boneCorner + glm::vec3(0, boneHeight, 0), white)
    };

    std::vector<unsigned int> indices = { 0, 1, 2, 3 };
    indices.push_back(0);
    indices.push_back(2);

    int circleCenterIndex = vertices.size();
    glm::vec3 meatCenter = corner + glm::vec3(0, boneHeight, 0.01f);

    vertices.push_back(VertexFormat(meatCenter, brown));

    int i, numSegments = 40;
    for (i = 0; i <= numSegments; i++) {
        float angle = 2.0f * glm::pi<float>() * (float)i / (float)numSegments;
        float x = meatRadius * cos(angle),  y = meatRadius * sin(angle);
        vertices.push_back(VertexFormat(meatCenter + glm::vec3(x, y, 0), brown));
    }

    for (i = 0; i < numSegments; i++) {
        indices.push_back(circleCenterIndex);
        indices.push_back(circleCenterIndex + 1 + i);
        indices.push_back(circleCenterIndex + 1 + i + 1);
    }

    Mesh* leg = new Mesh(name);
    leg->InitFromData(vertices, indices);
    return leg;
}

Mesh* object2D::CreateMultiShotPowerUp(const std::string& name, glm::vec3 center, float size)
{
    glm::vec3 yellow = glm::vec3(1.0f, 1.0f, 0.0f);
    glm::vec3 orange = glm::vec3(1.0f, 0.5f, 0.0f);

    float bigSize = size;
    glm::vec3 c1 = center - glm::vec3(bigSize / 2, bigSize / 2, 0);

    float smallSize = size * 0.6f;
    glm::vec3 c2 = center - glm::vec3(smallSize / 2, smallSize / 2, -0.01f);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(c1, yellow),
        VertexFormat(c1 + glm::vec3(bigSize, 0, 0), yellow),
        VertexFormat(c1 + glm::vec3(bigSize, bigSize, 0), yellow),
        VertexFormat(c1 + glm::vec3(0, bigSize, 0), yellow),

        VertexFormat(c2, orange),
        VertexFormat(c2 + glm::vec3(smallSize, 0, 0), orange),
        VertexFormat(c2 + glm::vec3(smallSize, smallSize, 0), orange),
        VertexFormat(c2 + glm::vec3(0, smallSize, 0), orange)
    };

    Mesh* mesh = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3,

        4, 5, 6,
        4, 6, 7
    };

    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* object2D::CreateGridBorder(const std::string& name, float x, float y, float width, float height, glm::vec3 color)
{
    std::vector<VertexFormat> vertices =
    {
        {glm::vec3(x, y, 0), color},
        {glm::vec3(x + width, y, 0), color},
        {glm::vec3(x + width, y + height, 0), color},
        {glm::vec3(x, y + height, 0), color}
    };

    std::vector<unsigned int> indices = {
        0,1, 
        1,2, 
        2,3, 
        3,0
    };

    Mesh* border = new Mesh(name);
    border->InitFromData(vertices, indices);
    border->SetDrawMode(GL_LINES);
    return border;
}
