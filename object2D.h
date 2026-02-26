#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace object2D
{
    Mesh* CreateSquare(const std::string &name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateSolidBlock(const std::string& name, glm::vec3 corner, float size, glm::vec3 color);
    Mesh* CreateSemicircle(const std::string& name, glm::vec3 center, float radius, glm::vec3 color);
    Mesh* CreateGunBlock(const std::string& name, glm::vec3 corner, float size);
    Mesh* CreateMotorBlock(const std::string& name, glm::vec3 corner, float size);
    Mesh* CreateBumperBlock(const std::string& name, glm::vec3 corner, float size);
    Mesh* CreateTriangle(const std::string& name, glm::vec3 leftBottomCorner, float base, float height, glm::vec3 color, bool fill = false);
    Mesh* CreateChicken(const std::string& name, glm::vec3 leftBottomCorner, float size);
    Mesh* CreateChickenLeg(const std::string& name, glm::vec3 leftBottomCorner, float size);
    Mesh* CreateMultiShotPowerUp(const std::string& name, glm::vec3 center, float size);
    Mesh* CreateGridBorder(const std::string& name, float x, float y, float width, float height, glm::vec3 color);
}
