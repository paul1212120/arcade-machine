#include "lab_m1/tema/tema.h"
#include "lab_m1/tema/transform2D.h"
#include "lab_m1/tema/object2D.h"
#include <iostream>

using namespace std;
using namespace tema;

void Tema::GameScreen(float deltaTime)
{
    CheckIfGameOver(deltaTime);

    if (isGameOver) return;

    UpdateWaves(deltaTime);
    CheckCollisions();
    DrawGridShip();
    UpdateProjectiles(deltaTime);
    UpdateEnemies(deltaTime);
    UpdateChickenProjectiles(deltaTime);
    UpdatePowerUps(deltaTime);
    DrawGameUI();
}

void Tema::CheckIfGameOver(float deltaTime)
{
    if (isGameOver) {
        timeOfReturnal -= deltaTime;

        if (timeOfReturnal <= 0) {
            screen = EDITOR_SCREEN;
            isGameOver = false;
            chickens.clear(); projectiles.clear(); enemyProjectiles.clear(); powerUps.clear(); ResetDifficulty();
            currentWave = 1;
            waitingWave = false;
        }
    }
}

void Tema::UpdateWaves(float deltaTime)
{
    int activeChickens = 0;
    for (const auto& c : chickens)
        if (c.active) activeChickens++;

    if (activeChickens == 0 && !waitingWave) {
        waitingWave = true;
        timeUntilNextWave = 5.0f;
    }

    if (waitingWave) {
        timeUntilNextWave -= deltaTime;
        if (timeUntilNextWave <= 0) {
            currentWave++;
            waitingWave = false;
            SpawnWave();
        }
    }
}

void Tema::CheckCollisions()
{
    int i, j;
    for (i = 0; i < projectiles.size(); i++) {
        if (!projectiles[i].active) continue;
        for (j = 0; j < chickens.size(); j++) {
            if (!chickens[j].active) continue;

            float chickRadius = (meshSize * chickens[j].scale) / 2.0f;
            if (glm::distance(projectiles[i].position, chickens[j].position) < chickRadius) {
                chickens[j].active = false;
                projectiles[i].active = false;
                score++;

                if (rand() % 100 < 20) {
                    PowerUp p;
                    p.position = chickens[j].position;
                    p.speed = 50.0f;
                    p.active = true;
                    p.type = (rand() % 2 == 0) ? 0 : 1;
                    powerUps.push_back(p);
                }
                break;
            }
        }
    }

    float shipBlockSize = (gridH * shipScale);
    float halfBlock = shipBlockSize / 2.0f;
    for (i = 0; i < enemyProjectiles.size(); i++) {
        if (!enemyProjectiles[i].active) continue;
        bool hitShip = false;
        for (const auto& part : parts) {
            glm::vec2 partPos = shipPos + (part.offset * shipScale), projPos = enemyProjectiles[i].position;
            if (projPos.x >= partPos.x - halfBlock 
                && projPos.x <= partPos.x + halfBlock 
                && projPos.y >= partPos.y - halfBlock 
                && projPos.y <= partPos.y + halfBlock) {
                hitShip = true;
                break;
            }
        }
        if (hitShip) {
            enemyProjectiles[i].active = false;
            playerLives--;
            if (playerLives == 0) isGameOver = true;
        }
    }

    for (i = 0; i < chickens.size(); i++) {
        if (!chickens[i].active) continue;

        float chickY = chickens[i].position.y - (meshSize * chickens[i].scale / 2.0f);
        if (chickY <= 0) {
            isGameOver = true;
            break;
        }

        float chickRadius = (meshSize * chickens[i].scale) / 2.0f;
        if (glm::distance(chickens[i].position, shipPos) < chickRadius + (shipBlockSize * 2.0f)) {
            isGameOver = true;
            break;
        }
    }
}

void Tema::DrawGridShip()
{
    for (const auto& part : parts) {
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(shipPos.x, shipPos.y);
        modelMatrix *= transform2D::Scale(shipScale, shipScale);
        modelMatrix *= transform2D::Translate(part.offset.x, part.offset.y);

        float scaleX = gridW / meshSize, scaleY = gridH / meshSize;
        if (part.type == 2) scaleY = (gridH * 3.0f) / (meshSize * 3.5f);
        else if (part.type == 4) {
            scaleX = (gridW * 3.0f) / (meshSize * 3.0f);
            scaleY = (gridH * 2.0f) / (meshSize * 2.0f);
        }

        float meshW = meshSize * ((part.type == 4) ? 3.0f : 1.0f) * scaleX, meshH = meshSize * ((part.type == 2) ? 3.5f : ((part.type == 4) ? 2.0f : 1.0f)) * scaleY;

        modelMatrix *= transform2D::Translate(-meshW / 2.0f, -meshH / 2.0f);
        modelMatrix *= transform2D::Scale(scaleX, scaleY);
        RenderMesh2D(blockMeshes[part.type], shaders["VertexColor"], modelMatrix);
    }
}

void Tema::UpdateProjectiles(float deltaTime)
{
    auto prj = projectiles.begin();
    while (prj != projectiles.end()) {
        if (!prj->active) {
            prj = projectiles.erase(prj);
            continue;
        }

        prj->position += prj->direction * prj->speed * deltaTime;
        if (prj->position.y > window->GetResolution().y + 50
            || prj->position.x < -50
            || prj->position.x > window->GetResolution().x + 50) prj->active = false;

        if (prj->active) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(prj->position.x, prj->position.y);
            modelMatrix *= transform2D::Scale(10.0f, 40.0f);
            modelMatrix *= transform2D::Translate(-0.5f, 0.0f);
            RenderMesh2D(meshes["Laser"], shaders["VertexColor"], modelMatrix);
        }
        prj++;
    }
}

void Tema::UpdateEnemies(float deltaTime)
{
    int i;
    for (i = 0; i < chickens.size(); i++) {
        if (!chickens[i].active) continue;

        chickens[i].elapsedTime += deltaTime;
        chickens[i].position.y -= chickSpeedDown * deltaTime;

        float amplitude = 50.0f, frequency = 1.0f;
        float offsetX = amplitude * sin(frequency * chickens[i].elapsedTime);
        chickens[i].position.x = chickens[i].initialX + offsetX;

        chickens[i].delayShots -= deltaTime;
        if (chickens[i].delayShots <= 0) {
            EnemyProjectile ep;
            ep.position = chickens[i].position;
            ep.speed = chickProjectileSpeed;
            ep.active = true;
            enemyProjectiles.push_back(ep);
            chickens[i].delayShots = chickens[i].fireRate;
        }

        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(chickens[i].position.x, chickens[i].position.y);
        modelMatrix *= transform2D::Scale(meshSize * chickens[i].scale, meshSize * chickens[i].scale);
        modelMatrix *= transform2D::Translate(-0.5f, -0.5f);
        RenderMesh2D(meshes["Chicken"], shaders["VertexColor"], modelMatrix);
    }
}

void Tema::UpdateChickenProjectiles(float deltaTime)
{
    auto chickPrj = enemyProjectiles.begin();
    while (chickPrj != enemyProjectiles.end()) {
        if (!chickPrj->active) {
            chickPrj = enemyProjectiles.erase(chickPrj);
            continue;
        }

        chickPrj->position.y -= chickPrj->speed * deltaTime;
        if (chickPrj->position.y < -50) chickPrj->active = false;

        if (chickPrj->active) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(chickPrj->position.x, chickPrj->position.y);
            modelMatrix *= transform2D::Scale(10.0f, 40.0f);
            modelMatrix *= transform2D::Translate(-0.5f, -0.5f);
            RenderMesh2D(meshes["ChickLaser"], shaders["VertexColor"], modelMatrix);
        }
        chickPrj++;
    }
}

void Tema::UpdatePowerUps(float deltaTime)
{
    float collectRadius = (gridH * shipScale) * 0.8f;
    int i;
    for (i = 0; i < powerUps.size(); i++) {
        if (!powerUps[i].active) continue;

        powerUps[i].position.y -= powerUps[i].speed * deltaTime;

        if (powerUps[i].position.y < -50) {
            powerUps[i].active = false;
            continue;
        }

        bool isPickedUp = false;

        for (const auto& part : parts) {
            glm::vec2 partPos = shipPos + (part.offset * shipScale);

            if (glm::distance(powerUps[i].position, partPos) < collectRadius) {
                isPickedUp = true;
                break;
            }
        }

        if (isPickedUp) {
            powerUps[i].active = false;

            if (powerUps[i].type == 0) {
                if (playerLives < 3) playerLives++;
                else score ++;
            }
            else {
                diagShotActive = true;
                diagShotTimer = 5.0f;
            }
            continue;
        }

        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(powerUps[i].position.x, powerUps[i].position.y);
        modelMatrix *= transform2D::Scale(40.0f, 40.0f);
        RenderMesh2D(meshes[(powerUps[i].type == 0) ? "ChickenLeg" : "DiagShot"], shaders["VertexColor"], modelMatrix);
    }
}

void Tema::DrawGameUI()
{
    float heartSize = 30.0f;
    float startX = window->GetResolution().x - 50.0f, startY = window->GetResolution().y - 50.0f;
    int i;
    for (i = 0; i < playerLives; i++) {
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(startX - (i * 40.0f), startY);
        modelMatrix *= transform2D::Scale(heartSize, heartSize);
        RenderMesh2D(meshes["RedButton"], shaders["VertexColor"], modelMatrix);
    }

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(50.0f, window->GetResolution().y - 50.0f);
    modelMatrix *= transform2D::Scale(score * 10.0f, 20.0f);
    RenderMesh2D(meshes["GreenBlock"], shaders["VertexColor"], modelMatrix);
}

void Tema::StartGame()
{
    float minX = 10000, minY = 10000, maxX = -10000, maxY = -10000;
    bool found = false;
    int r, c;
    for (r = 0; r < gridRows; r++) {
        for (c = 0; c < gridCols; c++) {
            if (gridState[r][c] > 0) {
                float cx = gridOrigin.x + c * gridW + gridW / 2.0f, cy = gridOrigin.y + r * gridH + gridH / 2.0f;
                if (cx < minX) minX = cx;
                if (cx > maxX) maxX = cx;
                if (cy < minY) minY = cy;
                if (cy > maxY) maxY = cy;
                found = true;
            }
        }
    }

    if (!found) return;

    glm::vec2 gridCenterPos = glm::vec2((minX + maxX) / 2.0f, (minY + maxY) / 2.0f);
    parts.clear();

    for (r = 0; r < gridRows; r++) {
        for (c = 0; c < gridCols; c++) {
            int type = gridState[r][c];
            if (type <= 0) continue;

            if (type == 2 && r > 0 && gridState[r - 1][c] == 2) continue;
            if (type == 4) {
                if ((r > 0) && ((gridState[r - 1][c] == 4)
                    || (c > 0 && gridState[r - 1][c - 1] == 4)
                    || (c < gridCols - 1 && gridState[r - 1][c + 1] == 4))) continue;
            }

            float cellCenterX = gridOrigin.x + c * gridW + gridW / 2.0f, cellCenterY = gridOrigin.y + r * gridH + gridH / 2.0f;

            if (type == 2) cellCenterY = gridOrigin.y + (r + 1.4f) * gridH;
            else if (type == 4) {
                cellCenterX = gridOrigin.x + c * gridW + (gridW / 0.71f);
                cellCenterY = gridOrigin.y + (r + 1.0f) * gridH;
            }

            glm::vec2 offset = glm::vec2(cellCenterX, cellCenterY) - gridCenterPos;
            ShipPart part; part.type = type; part.offset = offset;
            parts.push_back(part);
        }
    }

    int motorCount = 0;
    for (const auto& part : parts)
        if (part.type == 3) motorCount++;

    float baseSpeed = 200.0f, speedPerMotor = 100.0f;
    shipSpeed = baseSpeed + (motorCount * speedPerMotor);

    ResetDifficulty();
    currentWave = 1;
    waitingWave = false;
    timeUntilNextWave = 0.0f;
    SpawnWave();

    score = 0;
    playerLives = 3;
    isGameOver = false;
    totalTime = 0.0f;
    timeOfReturnal = 5.0f;
    diagShotActive = false;
    diagShotTimer = 0.0f;
    powerUps.clear();

    screen = GAME_SCREEN;
    glm::ivec2 resolution = window->GetResolution();
    shipPos = glm::vec2(resolution.x / 2.0f, 100.0f);
}

void Tema::ResetDifficulty()
{
    chickSpeedDown = 5.0f;
    chickProjectileSpeed = 50.0f;
    baseChickFireRate = 3.0f;
}

void Tema::SpawnWave()
{
    chickens.clear();
    enemyProjectiles.clear();
    glm::ivec2 resolution = window->GetResolution();

    if (currentWave > 1) {
        chickSpeedDown += 5.0f;
        chickProjectileSpeed += 20.0f;
        baseChickFireRate -= 0.5f;
        if (baseChickFireRate < 0.8f) baseChickFireRate = 0.8f; 
    }

    float spacingX = 190.0f, spacingY = 150.0f;
    float formationWidth = (numEnemyCols - 1) * spacingX;
    float startX = (resolution.x - formationWidth) / 2.0, startY = resolution.y - 100.0f;
    int r, c;

    for (r = 0; r < numEnemyRows; r++) {
        for (c = 0; c < numEnemyCols; c++) {
            Chicken newChicken;

            float posX = startX + c * spacingX, posY = startY - r * spacingY;

            newChicken.position = glm::vec2(posX, posY);
            newChicken.initialX = posX;
            newChicken.scale = 0.6f;
            newChicken.fireRate = 10.0f + (rand() % 1000) / 100.0f;
            newChicken.delayShots = (rand() % (int)(newChicken.fireRate * 100)) / 100.0f;
            newChicken.active = true;
            newChicken.elapsedTime = 0.0f;

            chickens.push_back(newChicken);
        }
    }
}
