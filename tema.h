#pragma once

#include "components/simple_scene.h"


namespace tema
{
    class Tema : public gfxc::SimpleScene
    {
    public:
        Tema();
        ~Tema();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

    protected:
        glm::mat3 modelMatrix;
        //editor functions
        void EditorScreen(float deltaTime);
        void DrawEditorPanel();
        void DrawEditorGrid();
        void DrawEditorOutline();
        void DrawPlacedBlocks();
        void DrawEditorUI();
        void DrawDraggedBlock();

        //game functions
        void GameScreen(float deltaTime);
        void CheckIfGameOver(float deltaTime);
        void UpdateWaves(float deltaTime);
        void CheckCollisions();
        void DrawGridShip();
        void UpdateProjectiles(float deltaTime);
        void UpdateEnemies(float deltaTime);
        void UpdateChickenProjectiles(float deltaTime);
        void UpdatePowerUps(float deltaTime);
        void DrawGameUI();
        void SpawnWave();
        void ResetDifficulty();
        void StartGame();

        //constraints
        bool CheckConstraints();
        bool MinOneBlock(int& totalBlocks);
        bool UnderTenBlocks(int totalPieces);
        bool ConexCheck(int totalBlocks);
        void CountBlocks(std::vector<std::pair<int, int>>& motors, std::vector<std::pair<int, int>>& guns, std::vector<std::pair<int, int>>& bumpers, int& totalPieces);
        bool UnderMotor(const std::vector<std::pair<int, int>>& motors);
        bool AboveGun(const std::vector<std::pair<int, int>>& guns);
        bool AboveBumper(const std::vector<std::pair<int, int>>& bumpers);
        bool BumperNextToBumper(const std::vector<std::pair<int, int>>& bumpers);
        bool GunBumperOverlap(const std::vector<std::pair<int, int>>& guns, const std::vector<std::pair<int, int>>& bumpers);

        //structs and screens
        enum Screen {
            EDITOR_SCREEN,
            GAME_SCREEN
        };
        Screen screen;

        struct ShipPart {
            int type;
            glm::vec2 offset;
        };

        struct Projectile {
            glm::vec2 position;
            glm::vec2 direction;
            float speed;
            bool active;
        };

        struct EnemyProjectile {
            glm::vec2 position;
            float speed;
            bool active;
        };

        struct Chicken {
            glm::vec2 position;
            float initialX;
            float scale;
            float delayShots;
            float fireRate;
            bool active;
            float elapsedTime;
        };

        struct PowerUp {
            glm::vec2 position;
            float speed;
            bool active;
            int type;
        };

        Mesh* blockMeshes[5];
        glm::vec2 panelPos[5]; 

        std::vector<std::vector<int>> gridState;
        std::vector<glm::vec2> gridCenters;
        float gridW, gridH;
        glm::vec2 gridOrigin, barOrigin;
        int gridRows, gridCols, maxBlocks = 10, remainingBlocks;

        glm::vec2 buttonPos;
        float buttonW, buttonH;
        float meshSize, displayScale, panelH, panelW;

        glm::vec3 panelCorner;
        bool constraintsMet, drags;
        int draggedBlockType, hoveredBlockType;
        glm::vec2 draggedBlockPos, hoveredBlockPos;

        std::vector<ShipPart> parts;
        glm::vec2 shipPos;
        std::vector<Projectile> projectiles;
        std::vector<EnemyProjectile> enemyProjectiles;

        float shipScale = 0.5f, shipSpeed;
        float projectileSpeed = 600.0f, fireRate = 2.5f, delayShots = 0.0f;

        std::vector<Chicken> chickens;
        int numEnemyRows = 3, numEnemyCols = 8;
        float spacingX = 120.0f, spacingY = 100.0f;
        float enemySpawnOffsetY = 650.0f;
        float chickSpeedDown = 3.0f, chickProjectileSpeed = 50.0f, baseChickFireRate = 2.0f;

        int score, playerLives, currentWave;
        bool isGameOver, waitingWave;
        float totalTime, timeUntilNextWave, timeOfReturnal;

        std::vector<PowerUp> powerUps;
        bool diagShotActive;
        float diagShotTimer;
    };
}