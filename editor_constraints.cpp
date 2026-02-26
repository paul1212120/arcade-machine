#include "lab_m1/tema/tema.h"
#include "lab_m1/tema/transform2D.h"
#include "lab_m1/tema/object2D.h"
#include <iostream>
#include <vector>
#include <queue>

using namespace std;
using namespace tema;

bool Tema::CheckConstraints()
{
    int totalBlocks = 0;
    if (!MinOneBlock(totalBlocks)) return false;

    std::vector<std::pair<int, int>> motors, guns, bumpers;
    int totalPieces = 0;
    CountBlocks(motors, guns, bumpers, totalPieces);

    if (!UnderTenBlocks(totalPieces)) return false;
    if (!ConexCheck(totalBlocks)) return false;
    if (!UnderMotor(motors)) return false;
    if (!AboveGun(guns)) return false;
    if (!AboveBumper(bumpers)) return false;
    if (!BumperNextToBumper(bumpers)) return false;
    if (!GunBumperOverlap(guns, bumpers)) return false;
    return true;
}

bool Tema::MinOneBlock(int& totalBlocks)
{
    totalBlocks = 0;
    int r, c;
    for (r = 0; r < gridRows; r++)
        for (c = 0; c < gridCols; c++)
            if (gridState[r][c] > 0) totalBlocks++;

    if (totalBlocks == 0) return false;
    return true;
}

void Tema::CountBlocks(std::vector<std::pair<int, int>>& motors, std::vector<std::pair<int, int>>& guns, std::vector<std::pair<int, int>>& bumpers, int& totalPieces)
{
    totalPieces = 0;
    int r, c;
    for (r = 0; r < gridRows; r++)
        for (c = 0; c < gridCols; c++) {
            int type = gridState[r][c];
            if (type == 0) continue;

            if (type == 1) totalPieces++;
            else if (type == 2) {
                if (r == 0 || gridState[r - 1][c] != 2) {
                    guns.push_back({ r, c });
                    totalPieces++;
                }
            }
            else if (type == 3) {
                motors.push_back({ r, c });
                totalPieces++;
            }
            else if (type == 4) {
                if ((r + 1 < gridRows)
                    && (c > 0 && gridState[r + 1][c - 1] == 4) 
                    && (gridState[r + 1][c] == 4) 
                    && (c < gridCols - 1 && gridState[r + 1][c + 1] == 4)) {
                    bumpers.push_back({ r, c });
                    totalPieces++;
                }
            }
        }
}

bool Tema::UnderTenBlocks(int totalPieces)
{
    if (totalPieces > 10) return false;
    return true;
}

bool Tema::ConexCheck(int totalBlocks)
{
    std::vector<std::vector<bool>> visited(gridRows, std::vector<bool>(gridCols, false));
    std::queue<std::pair<int, int>> q;

    int r, c;
    bool found = false;
    for (r = 0; r < gridRows && !found; r++)
        for (c = 0; c < gridCols && !found; c++)
            if (gridState[r][c] > 0) {
                q.push({ r, c });
                visited[r][c] = true;
                found = true;
            }

    int connectedBlocks = 0, dr[] = { -1, 1, 0, 0 }, dc[] = { 0, 0, -1, 1 };

    while (!q.empty()) {
        auto current = q.front(); q.pop();
        connectedBlocks++;
        r = current.first, c = current.second;
        int d;
        for (d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < gridRows && nc >= 0 && nc < gridCols)
                if (!visited[nr][nc] && gridState[nr][nc] > 0) {
                    visited[nr][nc] = true;
                    q.push({nr, nc});
                }
        }
    }

    if (connectedBlocks != totalBlocks) return false;
    return true;
}

bool Tema::UnderMotor(const std::vector<std::pair<int, int>>& motors)
{
    for (auto& m : motors) {
        int r, c, mr = m.first;
        for (r = 0; r < mr; r++)
            for (c = 0; c < gridCols; c++)
                if (gridState[r][c] > 0)
                    return false;
    }
    return true;
}

bool Tema::AboveGun(const std::vector<std::pair<int, int>>& guns)
{
    for (auto& g : guns) {
        int r, gr = g.first, gc = g.second;
        for (r = gr + 3; r < gridRows; r++)
            if (gridState[r][gc] > 0) return false;
    }
    return true;
}

bool Tema::AboveBumper(const std::vector<std::pair<int, int>>& bumpers)
{
    for (auto& b : bumpers) {
        int r, c, br = b.first, bc = b.second;
        for (c = bc - 1; c <= bc + 1; c++) {
            if (c < 0 || c >= gridCols) continue;
            for (r = br + 2; r < gridRows; r++)
                if (gridState[r][c] > 0) return false;
        }
    }
    return true;
}

bool Tema::BumperNextToBumper(const std::vector<std::pair<int, int>>& bumpers)
{
    int i, j;
    for (i = 0; i < bumpers.size(); i++) {
        for (j = i + 1; j < bumpers.size(); j++) {
            int r1 = bumpers[i].first, c1 = bumpers[i].second;
            int r2 = bumpers[j].first, c2 = bumpers[j].second;

            if (abs(r1 - r2) + abs(c1 - c2) == 1) return false;
            if (r1 == r2 && abs(c1 - c2) <= 3) return false;
        }
    }
    return true;
}

bool Tema::GunBumperOverlap(const std::vector<std::pair<int, int>>& guns, const std::vector<std::pair<int, int>>& bumpers)
{
    for (auto& g : guns)
        for (auto& b : bumpers) {
            int gr = g.first, gc = g.second;
            int br = b.first, bc = b.second;

            if (gr == br && abs(gc - bc) <= 2) return false;
        }
    return true;
}
