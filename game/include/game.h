#pragma once

#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAExx LastName FirstName - Enclose Horse" };
float g_WindowWidth{ 1800.f };
float g_WindowHeight{ 1600.f };

#pragma endregion gameInformation

#pragma region myStructs
struct Sprite {
	utils::Texture texture;
	int frames;
	int cols;
	Rectf sourceRect;
	Rectf destRect;
};
#pragma endregion

#pragma region myVariables
const float g_FrameTime{0.5f};
float g_CurrentTime{};
const int g_TextureCols{ 32 };
const int g_TextureRows{ 4 };
const int g_GridArrSize{20*20};
const int g_Cols{20};
utils::Texture g_DefaultThemeTexture{};
Sprite g_GridArr[g_GridArrSize]{};
const Point2f g_CenterPos{g_WindowWidth/2,g_WindowHeight/2};
const float g_GridWidth{ g_WindowWidth / 1.5f };
float g_TextureBlockWidth{};
float g_TextureBlockHeight{};
const Rectf g_MainGridRect
{ 
	g_CenterPos.x - g_GridWidth / 2, 
	g_CenterPos.y - g_GridWidth / 2,
	g_GridWidth, 
	g_GridWidth 
};
#pragma endregion

#pragma region gameFunctions
void Start();
void Draw();
void Update(float elapsedSec);
void End();
#pragma endregion gameFunctions

#pragma region inputHandling
void OnKeyDownEvent(SDL_Keycode key);
void OnKeyUpEvent(SDL_Keycode key);
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e);
void OnMouseDownEvent(const SDL_MouseButtonEvent& e);
void OnMouseUpEvent(const SDL_MouseButtonEvent& e);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations
int RandomNumber (int min, int max);
void InitSprites();
void DeleteSprites();
void UploadTexture(std::string& path, utils::Texture& texture);
void DrawEmptyBlockTexture(utils::Texture texture, Point2f position);
int GetIndex(int rowIdx, int colIdx, int nrCols);
int GetRow(int index, int numCols);
int GetCol(int index, int numCols);
void InitGridArr();
void DrawGrid();
void UpdateFrame();
void DrawHorse();
#pragma endregion
