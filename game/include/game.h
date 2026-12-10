#pragma once

#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAE11 Volodymyr Kucherenko, Adam Figlewicz - Enclose Horse" };
float g_WindowWidth{ 1000.f };
float g_WindowHeight{ 800.f };

#pragma endregion gameInformation

#pragma region myStructs
struct Tile {
	Rectf destRect;
	Rectf sourceRect;
	bool isWalkable{ false };
	bool hasWall{ false };
	bool wasVisited{false};
	int rowAnim{0};
};

struct Wall {
	int gridRow{-1};
	int gridCol{-1};
	int frames{15};
	 int maxFrames{20};
	float time{};
	float frameTime{0.05f};
};

struct Hay {  // TODO: Refine this struct and check if everything is needed for hay
	int frames{18};
	const int maxFrames{26};
	float time{};
	float frameTime{0.05f};
};


struct Button {
	utils::Texture texture;
	Point2f position;
	Rectf rect;
	Color4f RectColor{ 1.f, 1.f, 1.f, 1.f };
	bool isActive{ true };
};

enum class Blocks {
	ground,
	grass,
	flowers,
	hay,
	water,
	waves,
	leftWater,
	rightWater,
	topWater,
	bottomWater,
	blCornerWater,
	brCornerWater,
	tlCornerWater,
	trCornerWater,
	topEndWater,
	bottomEndWater,
	leftEndWater,
	rightEndWater,
	singleWater
};
#pragma endregion

namespace BlockCodes // TODO: check if this naming is ok or if it still has to use the g_, and how to make it so we don't need to use g_ prefix.
{
	const Blocks gr = Blocks::ground;
	const Blocks gs = Blocks::grass;
	const Blocks fl = Blocks::flowers;
	const Blocks ha = Blocks::hay;
	const Blocks wt = Blocks::water;
	const Blocks wv = Blocks::waves;
	const Blocks lw = Blocks::leftWater;
	const Blocks rw = Blocks::rightWater;
	const Blocks tw = Blocks::topWater;
	const Blocks bw = Blocks::bottomWater;
	const Blocks bl = Blocks::blCornerWater;
	const Blocks br = Blocks::brCornerWater;
	const Blocks tl = Blocks::tlCornerWater;
	const Blocks tr = Blocks::trCornerWater;
	const Blocks te = Blocks::topEndWater;
	const Blocks be = Blocks::bottomEndWater;
	const Blocks le = Blocks::leftEndWater;
	const Blocks re = Blocks::rightEndWater;
	const Blocks sw = Blocks::singleWater;
}

#pragma region myVariables
int g_Rows{};
int g_Cols{};
Tile** g_pGrid{nullptr};
bool g_IsPathFound{ true };
int g_AmtWalls{20}; // Amount of walls
Wall* g_pWallsArr{nullptr};


Rectf* g_pHayArr{ nullptr };
int g_HaySize{0};
Rectf g_HaySourceRect{};
float g_HayTime{};
int g_Level{1};
const int g_LevelCount{ 2 };

const float g_FrameTime{0.5f};
float g_CurrentTime{};
const int g_TextureCols{ 32 };
const int g_TextureRows{ 4 };
utils::Texture g_DefaultThemeTexture{};
const Point2f g_CenterPos{g_WindowWidth/2,g_WindowHeight/2};
Point2f g_ResultWindowClosePosition{};
float g_GridWidth{ g_WindowWidth / 1.5f };
float g_GridHeight{ g_WindowHeight / 1.5f };
float g_TextureBlockWidth{};
float g_TextureBlockHeight{};
Rectf g_GridBorder
{ 
	g_CenterPos.x - g_GridWidth / 2, 
	g_CenterPos.y - g_GridHeight / 2,
	g_GridWidth, 
	g_GridHeight
};
const Color4f g_BorderColor{ 1.f, 1.f, 1.f, 0.1f };
int g_HorseInitialCol{27};
//int g_HappyHorseInitialCol{23};
Rectf g_HorseSourceRect{};
//Rectf g_HappyHorseSourceRect{};
int g_HorseCol{};
int g_HorseRow{};
utils::Texture g_ScoreTextTexture{};
utils::Texture g_WallsTextTexture{};
Button g_SubmitButton{};
Button g_ResetButton{};
Button  g_PrevButton{};
Button g_NextButton{};
int g_Score{ 0 };
bool g_IsSubmitted{false};
int g_OptimalScore{0};

utils::Texture g_ResultWindowYourScoreText{};
utils::Texture g_ResultWindowScoreText{};
utils::Texture g_ResultWindowCloseText{};
utils::Texture g_ResultWindowOptimalScoreText{};
utils::Texture g_ResultWindowOptimalScore{};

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
void InitSpritesheet();
void Deletions();
void ClearGridArray();
void GenerateLevel1();
void GenerateLevel2();
void LoadLevel(int level);
void UploadTexture(std::string& path, utils::Texture& texture);
Rectf GetBlockSourceRect(Blocks blockType);
void DrawEmptyBlockTexture(utils::Texture texture, Point2f position);
void InitGridArr();
void DrawGrid();
void AnimateFrame(float elapsedSec);
void DrawHorse();
void AddWall(float mouseX, float mouseY);
void AnimateHorse();
bool IsMouseInRect(Rectf rect, Point2f mousePos);
void Dfs(int row, int col);
void DrawHay();
void AnimateWalls(float elapsedSec);
void AnimateHay(float elapsedSec);
void DrawWalls();


void DrawButton(Button& button);
void DrawScore();
void DrawTextAndBtns();
void DrawPrevAndNext();
void ButtonHover(Button& button, Point2f mousePos);
void DrawWallsText();
int CountWalls();
void DeleteText();
void ClickPrevOrNext(Point2f mousePos);

void UpdateScore();
void UploadTexts();
void UploadText(std::string text,int fontSize, utils::Texture& texture, Color4f textColor);
void ClickReset(Point2f mousePos);
void ClickSubmit(Point2f mousePos);
void UpdatePath();
void ChangeWallsAndHorsePos(int horseRow, int horseCol, int amtWalls, int optimalScore);
void UpdateWall(Wall& wall, int row, int col);
void AnimateBlocks();
void SelectionSortWalls();
void DrawResultWindow();
#pragma endregion
