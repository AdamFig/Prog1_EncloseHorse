#pragma once

#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAExx LastName FirstName - Enclose Horse" };
float g_WindowWidth{ 1000.f };
float g_WindowHeight{ 800.f };

#pragma endregion gameInformation

#pragma region myStructs
struct Sprite {
	utils::Texture texture;
	Rectf destRect;
	Rectf sourceRect;
	bool hasBlock{ false };
	bool hasWall{ false };
};

struct Wall {
	int gridArrIndex{-1};
	int frames{15};
	const int maxFrames{20};
	float time{};
	float frameTime{0.05f};
};

struct Button {
	utils::Texture texture;
	Point2f position;
	Rectf rect;
	Color4f RectColor{ 1.f, 1.f, 1.f, 1.f };
};

enum class Blocks {
	emptyGrass,
	grass,
	emptyWater,
	waveWater,
	leftWave,
	secondLeftWave,
	topMidWave,
	secondTopMidWave,
	bottomWave,
	topLeftWave,
	bottomLeftWave,
	topWave,
	bottomMidWave,
	leftMidWave,
	centerWave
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
const float g_GridHeight{ g_WindowHeight / 1.5f };
float g_TextureBlockWidth{};
float g_TextureBlockHeight{};
const Rectf g_MainGridRect
{ 
	g_CenterPos.x - g_GridWidth / 2, 
	g_CenterPos.y - g_GridHeight / 2,
	g_GridWidth, 
	g_GridHeight
};
const Color4f g_BorderColor{ 1.f, 1.f, 1.f, 0.1f };
int g_HorseInitialCol{27};
Rectf g_HorseSourceRect{};
bool g_IsHorseClosed{false};
bool g_Path[g_GridArrSize]{};
bool g_IsPathFound{ false };
const int g_WallArrSize{20};
Wall g_WallsArr[g_WallArrSize]{};
int g_Score{ 0 };


utils::Texture g_ScoreTextTexture{};
utils::Texture g_WallsTextTexture{};
Button g_SubmitButton{};
Button g_ResetButton{};
Button  g_PrevButton{};
Button g_NextButton{};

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
void UpdateFrame(float elapsedSec);
void DrawHorse();
void AddBlock(Blocks colSrc, int rowSrc, int index);
void AddWall(float mouseX, float mouseY);
void AnimateHorse();
bool IsMouseInRect(Rectf rect, Point2f mousePos);
void Dfs(int index);
void DrawHay();
void AnimateWalls(float elapsedSec);
void DrawWalls();


void DrawButton(Button& button);
void DrawScore();
void DrawTextAndBtns();
void DrawPrevAndNext();
void ButtonHover(Button& button, Point2f mousePos);
void DrawWallsText();
int CountWalls();
void DeleteText();
void ClickPrev(Point2f mousePos);


void UpdateScore();
void UploadTexts();
void UploadText(std::string text,int fontSize, utils::Texture& texture, Color4f textColor);
void ResetWalls(Point2f mousePos);
void UpdateLogic(Point2f mousePos);
#pragma endregion
