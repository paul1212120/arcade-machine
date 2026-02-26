#include "lab_m1/tema/tema.h"
#include "lab_m1/tema/transform2D.h"
#include "lab_m1/tema/object2D.h"

#include <iostream>

using namespace std;
using namespace tema;

Tema::Tema()
{
}


Tema::~Tema()
{
}


void Tema::Init()
{
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    screen = EDITOR_SCREEN;
    remainingBlocks = maxBlocks;
    constraintsMet = false;

    drags = false;
    draggedBlockType = 0;
    hoveredBlockType = 0;

    float panelWidth = resolution.x * 0.25f, panelHeight = resolution.y;
    float panelX = panelWidth / 2.0f, panelY = resolution.y / 2.0f;

    panelW = panelWidth;
    panelCorner = glm::vec3(panelX - panelWidth / 2, panelY - panelHeight / 2, 0);

    int numBlocks = 4;
    meshSize = 100.0f;

    float cellHeight = panelHeight / (float)numBlocks;
    panelH = cellHeight;

    float displaySize = cellHeight * 0.7f;
    float tallestHeight = 3.0f;
    displayScale = displaySize / (meshSize * tallestHeight);
    int i;
    for (i = 0; i < numBlocks; i++) {
        float centerY = panelCorner.y + i * cellHeight + cellHeight / 2;
        panelPos[i + 1] = glm::vec2(panelX, centerY);
    }

    blockMeshes[1] = object2D::CreateSolidBlock("Solid", glm::vec3(0), meshSize, glm::vec3(0.5f));
    blockMeshes[2] = object2D::CreateGunBlock("Gun", glm::vec3(0), meshSize);
    blockMeshes[3] = object2D::CreateMotorBlock("Motor", glm::vec3(0), meshSize);
    blockMeshes[4] = object2D::CreateBumperBlock("Bumper", glm::vec3(0), meshSize);
    for (i = 1; i <= 4; i++) AddMeshToList(blockMeshes[i]);

    gridCols = 21;
    gridRows = 11;

    float gridWidth = resolution.x * 0.65f, gridHeight = resolution.y * 0.65f;

    gridW = gridWidth / gridCols;
    gridH = gridHeight / gridRows;

    float margin = 50.0f;
    gridOrigin = glm::vec2(resolution.x - gridWidth - margin, margin);

    gridCenters.clear();
    gridState.assign(gridRows, std::vector<int>(gridCols, 0));

    glm::vec3 cellColor = glm::vec3(0.2f, 0.5f, 1.0f);
    int r, c;

    for (r = 0; r < gridRows; r++)
        for (c = 0; c < gridCols; c++) {
            AddMeshToList(object2D::CreateSquare("Grid", glm::vec3(0), 1.0f, cellColor, true));

            float x = gridOrigin.x + c * gridW, y = gridOrigin.y + r * gridH;
            gridCenters.push_back(glm::vec2(x + gridW / 2, y + gridH / 2));
        }

    float borderMargin = 20.0f;
    float borderX = gridOrigin.x - borderMargin, borderY = gridOrigin.y - borderMargin;
    float borderW = gridCols * gridW + 2 * borderMargin, borderH = gridRows * gridH + 2 * borderMargin;
    AddMeshToList(object2D::CreateGridBorder("GridBorder", borderX, borderY, borderW, borderH, cellColor));

    buttonW = 100.0f;
    buttonH = 100.0f;
    buttonPos = glm::vec2(resolution.x - buttonW - 80, resolution.y - buttonH - 60);
    barOrigin = glm::vec2(panelX + panelWidth / 2 + 135, resolution.y - 150);
    AddMeshToList(object2D::CreateSquare("GreenBlock", glm::vec3(0), 1.0f, glm::vec3(0.1f, 0.8f, 0.1f), true));
    AddMeshToList(object2D::CreateSquare("RedButton", glm::vec3(0), 1.0f, glm::vec3(0.8f, 0.1f, 0.1f), true));
    AddMeshToList(object2D::CreateSquare("GreenButton", glm::vec3(0), 1.0f, glm::vec3(0.1f, 0.8f, 0.1f), true));

    AddMeshToList(object2D::CreateSquare("HighlightBorder", glm::vec3(0), 1.0f, glm::vec3(1, 1, 0), false));
    AddMeshToList(object2D::CreateSquare("RedBorder", glm::vec3(0), 1.0f, glm::vec3(1, 0, 0), false));

    AddMeshToList(object2D::CreateChicken("Chicken", glm::vec3(0), 1.0f));
    AddMeshToList(object2D::CreateSquare("Laser", glm::vec3(0), 1.0f, glm::vec3(1.0f, 0.2f, 0.2f), true));
    AddMeshToList(object2D::CreateSquare("ChickLaser", glm::vec3(0), 1.0f, glm::vec3(0.2f, 0.8f, 0.2f), true));
    AddMeshToList(object2D::CreateChickenLeg("ChickenLeg", glm::vec3(0), 1.0f));
    AddMeshToList(object2D::CreateMultiShotPowerUp("DiagShot", glm::vec3(0), 1.0f));
}

void Tema::FrameStart()
{
    if (isGameOver && screen == GAME_SCREEN) glClearColor(0.5f, 0.0f, 0.0f, 1.0f);
    else if (screen == GAME_SCREEN && waitingWave) {
        float red = (sin(totalTime * 10.0f) * 0.5f + 0.5f) * 0.3f;
        glClearColor(red, 0.0f, 0.0f, 1.0f);
    } else glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema::Update(float deltaTimeSeconds)
{
    totalTime += deltaTimeSeconds;

    if (diagShotActive) {
        diagShotTimer -= deltaTimeSeconds;
        if (diagShotTimer <= 0) diagShotActive = false;
    }

    if (screen == EDITOR_SCREEN) EditorScreen(deltaTimeSeconds);
    else GameScreen(deltaTimeSeconds);
}


void Tema::FrameEnd()
{
}

void Tema::OnInputUpdate(float deltaTime, int mods)
{
    if (screen == GAME_SCREEN) {
        glm::ivec2 resolution = window->GetResolution();

        if (window->KeyHold(GLFW_KEY_A)) shipPos.x -= shipSpeed * deltaTime;
        if (window->KeyHold(GLFW_KEY_D)) shipPos.x += shipSpeed * deltaTime;
        if (window->KeyHold(GLFW_KEY_W)) shipPos.y += shipSpeed * deltaTime;
        if (window->KeyHold(GLFW_KEY_S)) shipPos.y -= shipSpeed * deltaTime;

        float margin = 50.0f;
        if (shipPos.x < margin) shipPos.x = margin;
        if (shipPos.x > resolution.x - margin) shipPos.x = resolution.x - margin;
        if (shipPos.y < margin) shipPos.y = margin;
        if (shipPos.y > resolution.y - margin) shipPos.y = resolution.y - margin;
    }
}


void Tema::OnKeyPress(int key, int mods)
{
    if (screen == GAME_SCREEN)
        if (key == GLFW_KEY_SPACE)
            for (const auto& part : parts) {
                if (part.type == 2) {
                    glm::vec2 gunPos = shipPos + (part.offset * shipScale);
                    Projectile proj;
                    proj.position = gunPos;
                    proj.speed = projectileSpeed;
                    proj.active = true;

                    if (diagShotActive) {
                        proj.direction = glm::vec2(0, 1);
                        projectiles.push_back(proj);

                        proj.direction = glm::normalize(glm::vec2(-0.5f, 1.0f));
                        projectiles.push_back(proj);

                        proj.direction = glm::normalize(glm::vec2(0.5f, 1.0f));
                        projectiles.push_back(proj);
                    } else {
                        proj.direction = glm::vec2(0, 1);
                        projectiles.push_back(proj);
                    }
                }
            }
}


void Tema::OnKeyRelease(int key, int mods)
{
}


void Tema::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    float moveY = window->GetResolution().y - mouseY;
    float moveX = (float)mouseX;
    glm::vec2 mousePos = glm::vec2(moveX, moveY);

    if (drags) {
        draggedBlockPos = mousePos;
        return;
    }
    int i;
    hoveredBlockType = 0;
    for (i = 1; i <= 4; i++) {
        float centerX = panelPos[i].x,  centerY = panelPos[i].y;
        float neededW = panelW / 2.0f, neededH = panelH / 2.0f;

        if (moveX >= centerX - neededW
            && moveX <= centerX + neededW
            && moveY >= centerY - neededH
            && moveY <= centerY + neededH) {
            hoveredBlockType = i;
            break;
        }
    }
}

void Tema::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    float moveY = window->GetResolution().y - mouseY;
    float moveX = (float)mouseX;
    int i, r, c;

    if (button == GLFW_MOUSE_BUTTON_MIDDLE) {
        for (r = 0; r < gridRows; r++) {
            for (c = 0; c < gridCols; c++) {
                float cellX = gridOrigin.x + c * gridW, cellY = gridOrigin.y + r * gridH;

                if (moveX >= cellX
                    && moveX <= cellX + gridW
                    && moveY >= cellY
                    && moveY <= cellY + gridH) {

                    int type = gridState[r][c];
                    if (type == 0) return;

                    if (type == 2) {
                        int baseRow = r;
                        while (baseRow - 1 >= 0 && gridState[baseRow - 1][c] == 2) baseRow--;

                        for (i = 0; i < 3; i++)
                            if (baseRow + i < gridRows && gridState[baseRow + i][c] == 2) gridState[baseRow + i][c] = 0;
                    } else if (type == 4) {
                        int baseRow = r, baseCol = c;

                        if (r - 1 >= 0 && gridState[r - 1][c] == 4) {
                            baseRow = r - 1;
                            while (baseRow - 1 >= 0 && gridState[baseRow - 1][c] == 4) baseRow--;
                        } else if (r + 1 < gridRows && gridState[r + 1][c] == 4) {
                            baseRow = r;
                        } else if (r - 1 >= 0) {
                            if (c - 1 >= 0 && gridState[r - 1][c - 1] == 4) {
                                baseRow = r - 1;
                                baseCol = c - 1;
                            } else if (c + 1 < gridCols && gridState[r - 1][c + 1] == 4) {
                                baseRow = r - 1;
                                baseCol = c + 1;
                            }
                        }

                        gridState[baseRow][baseCol] = 0;
                        if (baseRow + 1 < gridRows) {
                            if (baseCol - 1 >= 0) gridState[baseRow + 1][baseCol - 1] = 0;
                            gridState[baseRow + 1][baseCol] = 0;
                            if (baseCol + 1 < gridCols) gridState[baseRow + 1][baseCol + 1] = 0;
                        }
                    } else gridState[r][c] = 0;

                    remainingBlocks++;
                    constraintsMet = CheckConstraints();
                    return;
                }
            }
        }
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        for (i = 1; i <= 4; i++) {
            float centerX = panelPos[i].x, centerY = panelPos[i].y;
            float neededW = panelW / 2.0f, neededH = panelH / 2.0f;

            if (moveX >= centerX - neededW
                && moveX <= centerX + neededW
                && moveY >= centerY - neededH
                && moveY <= centerY + neededH) {

                drags = true;
                draggedBlockType = i;
                draggedBlockPos = glm::vec2(moveX, moveY);
                break;
            }
        }
    }
}

void Tema::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    float moveY = window->GetResolution().y - mouseY;
    float moveX = (float)mouseX;
    if (drags) {

        bool placed = false;
        int i, r, c;

        for (r = 0; r < gridRows && !placed; r++) {
            for (c = 0; c < gridCols && !placed; c++) {
                float cellX = gridOrigin.x + c * gridW, cellY = gridOrigin.y + r * gridH;

                if (moveX >= cellX
                    && moveX <= cellX + gridW
                    && moveY >= cellY
                    && moveY <= cellY + gridH) {

                    bool canPlace = false;

                    if (draggedBlockType == 1) canPlace = (gridState[r][c] == 0);
                    else if (draggedBlockType == 3) canPlace = (gridState[r][c] == 0);
                    else if (draggedBlockType == 2) {
                        canPlace = (r + 2 < gridRows) && (gridState[r][c] == 0) &&
                            (gridState[r + 1][c] == 0) && (gridState[r + 2][c] == 0);
                    }
                    else if (draggedBlockType == 4) {
                        canPlace = (r + 1 < gridRows) && (c - 1 >= 0) && (c + 1 < gridCols) &&
                            (gridState[r][c] == 0) && (gridState[r + 1][c] == 0) &&
                            (gridState[r + 1][c - 1] == 0) && (gridState[r + 1][c + 1] == 0);
                    }

                    if (canPlace && remainingBlocks > 0) {
                        if (draggedBlockType == 1 || draggedBlockType == 3) {
                            gridState[r][c] = draggedBlockType;
                        }
                        else if (draggedBlockType == 2) {
                            gridState[r][c] = 2;
                            gridState[r + 1][c] = 2;
                            gridState[r + 2][c] = 2;
                        }
                        else if (draggedBlockType == 4) {
                            gridState[r][c] = 4;
                            gridState[r + 1][c] = 4;
                            gridState[r + 1][c - 1] = 4;
                            gridState[r + 1][c + 1] = 4;
                        }

                        remainingBlocks--;
                        placed = true;
                    }
                }
            }
        }

        drags = false;
        draggedBlockType = 0;

        constraintsMet = CheckConstraints();
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT && screen == EDITOR_SCREEN)
        if (moveX >= buttonPos.x
            && moveX <= buttonPos.x + buttonW
            && moveY >= buttonPos.y
            && moveY <= buttonPos.y + buttonH)
            if (constraintsMet) StartGame();
}


void Tema::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema::OnWindowResize(int width, int height)
{
}
