#include <iostream>
#include <vector>

#define OLC_PGE_APPLICATION
#include "olcPixelGameEngine.h"

class Program : public olc::PixelGameEngine
{
private:

public:
    std::vector<int> map;
    int mapWidth = 50;
    int mapHeight = 50;
    float cellSize = 10.0f;

    float playerSpeed = 100.0f;
    olc::vf2d playerPos = { 0, 0 };

    bool OnUserCreate() override
    {
        map.resize(mapWidth * mapHeight);
        return true;
    }

    bool OnUserUpdate(float dt) override
    {
        for (int x = 0; x < ScreenWidth(); x++)
            for (int y = 0; y < ScreenHeight(); y++)
                Draw(x, y, olc::BLACK);

        if (GetKey(olc::Key::D).bHeld) { playerPos.x += playerSpeed * dt; }
        if (GetKey(olc::Key::A).bHeld) { playerPos.x -= playerSpeed * dt; }

        if (GetKey(olc::Key::W).bHeld) { playerPos.y -= playerSpeed * dt; }
        if (GetKey(olc::Key::S).bHeld) { playerPos.y += playerSpeed * dt; }


        for (int x = 0; x < mapWidth; x++)
        {
            for (int y = 0; y < mapHeight; y++)
            {
                if (map[x + mapWidth * y] == 0)
                {
                    DrawRect(x * cellSize, y * cellSize, cellSize, cellSize, olc::GREY);

                }
                else if (map[x + mapWidth * y] == 1)
                {
                    FillRect(x * cellSize, y * cellSize, cellSize, cellSize, olc::GREEN);
                }
            }
        }

        olc::vf2d vMouse = { float(GetMouseX()), float(GetMouseY()) };
        olc::vf2d vMouseCell = vMouse / cellSize;
        if (GetMouse(olc::Mouse::RIGHT).bHeld)
        {
            olc::vi2d vCell = vMouseCell;
            map[vCell.x + mapWidth * vCell.y] = 1;
        }

        //DDA Algorythm

        olc::vf2d rayStart = playerPos;
        olc::vf2d rayDir = (vMouseCell - playerPos).norm();

        olc::vf2d rayUnitStepSize = { sqrt(1 + (rayDir.y / rayDir.x) * (rayDir.y / rayDir.x)), sqrt(1 + (rayDir.x / rayDir.y) * (rayDir.x / rayDir.y)) };
        olc::vi2d mapCheck = rayStart;

        olc::vf2d vRayLength1D;
        olc::vi2d step;

        //Start conditions
        if (rayDir.x < 0)
        {
            step.x = -1;
            vRayLength1D.x = (rayStart.x - float(mapCheck.x)) * rayUnitStepSize.x;
        }
        else if (rayDir.x > 0)
        {
            step.x = 1;
            vRayLength1D.x = (float(mapCheck.x + 1) - rayStart.x) * rayUnitStepSize.x;
        }

        if (rayDir.y < 0)
        {
            step.y = -1;
            vRayLength1D.y = (rayStart.y - float(mapCheck.y)) * rayUnitStepSize.y;
        }
        else if (rayDir.y > 0)
        {
            step.y = 1;
            vRayLength1D.y = (float(mapCheck.y + 1) - rayStart.y) * rayUnitStepSize.y;
        }

        //algo
        bool tileFound = false;
        float maxDistance = 100.0f;
        float distance = 0.0f;

        while (!tileFound && distance < maxDistance)
        {
            if (vRayLength1D.x < vRayLength1D.y)
            {
                mapCheck.x += step.x;
                distance = vRayLength1D.x;
                vRayLength1D.x += rayUnitStepSize.x;

            }
            else
            {
                mapCheck.y += step.y;
                distance = vRayLength1D.y;
                vRayLength1D.y += rayUnitStepSize.y;
            }

            //Wall hit
            if (mapCheck.x >= 0 && mapCheck.x < mapWidth && mapCheck.y >= 0 && mapCheck.y < mapHeight)
            {
                if (map[mapCheck.x + mapWidth * mapCheck.y] == 1)
                {
                    tileFound = true;
                }
            }
        }


        olc::vd2d vIntersection;
        if (tileFound)
        {
            vIntersection = rayStart + rayDir * distance;
            DrawCircle(vIntersection * cellSize, 2.0f, olc::BLUE);
            DrawLine(playerPos * cellSize, vIntersection*cellSize, olc::DARK_YELLOW);
        }
        else
        {
            DrawLine(playerPos * cellSize, vMouse, olc::DARK_YELLOW);
        }

        FillCircle(playerPos * cellSize, 3.0f, olc::RED);
        FillCircle(vMouse, 3.0f, olc::DARK_GREEN);
        

        return true;
    }
};

int main()
{
    Program program;
    if (program.Construct(256, 240, 4, 4))
    {
        program.Start();
    }
}

