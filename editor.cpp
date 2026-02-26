#include "lab_m1/tema/tema.h"
#include "lab_m1/tema/transform2D.h"
#include "lab_m1/tema/object2D.h"
#include <iostream>

using namespace std;
using namespace tema;


void Tema::EditorScreen(float deltaTime)
{
    DrawEditorPanel();
    DrawEditorGrid();
    DrawEditorOutline();
    DrawPlacedBlocks();
    DrawEditorUI();
    DrawDraggedBlock();
}

void Tema::DrawEditorPanel()
{
    for (int i = 1; i <= 4; ++i) {
        glm::vec2 center = panelPos[i];

        modelMatrix = glm::mat3(1);
        float borderX = center.x - panelW / 2.0f, borderY = center.y - panelH / 2.0f;
        modelMatrix *= transform2D::Translate(borderX, borderY);
        modelMatrix *= transform2D::Scale(panelW, panelH);
        RenderMesh2D(meshes["RedBorder"], shaders["VertexColor"], modelMatrix);
        
        if (blockMeshes[i] && draggedBlockType != i) {
            modelMatrix = glm::mat3(1);
            float scaling = meshSize * displayScale;
            float visualWidth = scaling, visualHeight = scaling;

            if (i == 2) visualHeight = scaling * 3.0f;
            else if (i == 4) {
                visualWidth = scaling * 1.0f;
                visualHeight = scaling * 2.0f; 
            }

            float translateX = center.x - visualWidth / 2.0f, translateY = center.y - visualHeight / 2.0f;
            modelMatrix *= transform2D::Translate(translateX, translateY);
            modelMatrix *= transform2D::Scale(displayScale, displayScale);
            RenderMesh2D(blockMeshes[i], shaders["VertexColor"], modelMatrix);

            if (!drags && hoveredBlockType == i) {
                glm::mat3 borderMatrix = glm::mat3(1);
                float borderScale = 1.1f;
                float hWidth = visualWidth * borderScale, hHeight = visualHeight * borderScale;

                borderMatrix *= transform2D::Translate(center.x - hWidth / 2.0f, center.y - hHeight / 2.0f);
                borderMatrix *= transform2D::Scale(hWidth, hHeight);
                RenderMesh2D(meshes["HighlightBorder"], shaders["VertexColor"], borderMatrix);
            }
        }
    }
}

void Tema::DrawEditorGrid()
{
    int r, c;
    float scaled = 0.75f;
    for (r = 0; r < gridRows; r++) {
        for (c = 0; c < gridCols; c++) {
            if (gridState[r][c] == 0) {
                modelMatrix = glm::mat3(1);
                float x = gridOrigin.x + c * gridW, y = gridOrigin.y + r * gridH;
                modelMatrix *= transform2D::Translate(x, y);
                modelMatrix *= transform2D::Scale(gridW * scaled, gridH * scaled);
                RenderMesh2D(meshes["Grid"], shaders["VertexColor"], modelMatrix);
            }
        }
    }
}

void Tema::DrawEditorOutline()
{
    RenderMesh2D(meshes["GridBorder"], shaders["VertexColor"], glm::mat3(1));
}

void Tema::DrawPlacedBlocks()
{
    int r, c;
    for (r = 0; r < gridRows; r++) {
        for (c = 0; c < gridCols; c++) {
            int blockType = gridState[r][c];
            if (blockType <= 0) continue;

            if (blockType == 2)
                if (r > 0 && gridState[r - 1][c] == 2) continue;

            if (blockType == 4)
                if ((r > 0) && ((gridState[r - 1][c] == 4) ||
                    (c > 0 && gridState[r - 1][c - 1] == 4) ||
                    (c < gridCols - 1 && gridState[r - 1][c + 1] == 4))) continue;

            modelMatrix = glm::mat3(1);
            float cellCenterX = gridOrigin.x + c * gridW + (gridW / 2.5f), cellCenterY = gridOrigin.y + r * gridH + (gridH / 2.5f);
            float scaleX = gridW / meshSize, scaleY = gridH / meshSize;
            float translateX = cellCenterX, translateY = cellCenterY;

            if (blockType == 2) {
                translateY = gridOrigin.y + (r + 1.4f) * gridH;
                scaleY = (gridH * 3.0f) / (meshSize * 3.5f);
            }
            else if (blockType == 4) {
                translateX = gridOrigin.x + c * gridW + (gridW / 0.71f);
                translateY = gridOrigin.y + (r + 0.9f) * gridH;
                scaleX = (gridW * 3.0f) / (meshSize * 3.0f);
                scaleY = (gridH * 2.0f) / (meshSize * 2.0f);
            }

            float scaledW = meshSize * scaleX, scaledH = meshSize * scaleY;
            if (blockType == 2) scaledH = meshSize * 3.5f * scaleY;
            else if (blockType == 4) {
                scaledW = meshSize * 3.0f * scaleX;
                scaledH = meshSize * 2.0f * scaleY;
            }

            modelMatrix *= transform2D::Translate(translateX - scaledW / 2.0f, translateY - scaledH / 2.0f);
            modelMatrix *= transform2D::Scale(scaleX, scaleY);
            RenderMesh2D(blockMeshes[blockType], shaders["VertexColor"], modelMatrix);
        }
    }
}

void Tema::DrawEditorUI()
{

    float blockSize = 80.0f, spacing = 30.0f;
    int i;
    for (i = 0; i < remainingBlocks; i++) {
        modelMatrix = glm::mat3(1);
        float x = barOrigin.x + i * (blockSize + spacing);
        modelMatrix *= transform2D::Translate(x, barOrigin.y);
        modelMatrix *= transform2D::Scale(blockSize, blockSize);
        RenderMesh2D(meshes["GreenBlock"], shaders["VertexColor"], modelMatrix);
    }

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(buttonPos.x, buttonPos.y);
    modelMatrix *= transform2D::Scale(buttonW, buttonH);
    if (constraintsMet) RenderMesh2D(meshes["GreenButton"], shaders["VertexColor"], modelMatrix);
    else RenderMesh2D(meshes["RedButton"], shaders["VertexColor"], modelMatrix);
}

void Tema::DrawDraggedBlock()
{
    if (drags && draggedBlockType > 0) {
        modelMatrix = glm::mat3(1);
        float scaledSize = meshSize * displayScale;
        modelMatrix *= transform2D::Translate(draggedBlockPos.x - scaledSize / 2.0f, draggedBlockPos.y - scaledSize / 2.0f);
        modelMatrix *= transform2D::Scale(displayScale, displayScale);
        RenderMesh2D(blockMeshes[draggedBlockType], shaders["VertexColor"], modelMatrix);
    }
}


