#pragma once

#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAE11 Volodymyr Kucherenko, Adam Figlewicz - Enclose Horse" };
float g_WindowWidth{ 1000.f };
float g_WindowHeight{ 1000.f };

#pragma endregion gameInformation

#pragma region myStructs
struct Tile {
	Rectf destRect;
	Rectf sourceRect;
	bool isWalkable{ false };
	bool hasWall{ false };
	bool wasVisited{false};
	bool hasApple{false};
	bool hasCherry{false};
	int rowAnim{0};
};

struct Wall {
	int gridRow{-1};
	int gridCol{-1};
	int frames{0};
	int maxFrames{5};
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
	topWater1,
	topWater2,
	bottomWater,
	leftRightWater,
	topBottomWater,
	blCornerWater1,
	blCornerWater2,
	brCornerWater1,
	brCornerWater2,
	tlCornerWater1,
	tlCornerWater2,
	trCornerWater1,
	trCornerWater2,
	topEndWater,
	bottomEndWater,
	leftEndWater,
	rightEndWater,
	singleWater,
	intersectWater1,
	intersectWater2,
	intersectWater3,
	intersectWater4,
	intersectWater5,
	intersectWater6,
	hayBorder,
	apple,
	cherry
};
#pragma endregion

namespace BlockCodes // TODO: check if this naming is ok or if it still has to use the g_, and how to make it so we don't need to use g_ prefix.
{
	const Blocks grd = Blocks::ground;
	const Blocks grs = Blocks::grass;
	const Blocks flo = Blocks::flowers;
	const Blocks hay = Blocks::hay;
	const Blocks wat = Blocks::water;
	const Blocks wav = Blocks::waves;
	const Blocks lwt = Blocks::leftWater;
	const Blocks rwt = Blocks::rightWater;
	const Blocks tw1 = Blocks::topWater1;
	const Blocks tw2 = Blocks::topWater2;
	const Blocks bwt = Blocks::bottomWater;
	const Blocks lrw = Blocks::leftRightWater;
	const Blocks tbw = Blocks::topBottomWater;
	const Blocks bl1 = Blocks::blCornerWater1;
	const Blocks bl2 = Blocks::blCornerWater2;
	const Blocks br1 = Blocks::brCornerWater1;
	const Blocks br2 = Blocks::brCornerWater2;
	const Blocks tl1 = Blocks::tlCornerWater1;
	const Blocks tl2 = Blocks::tlCornerWater2;
	const Blocks tr1 = Blocks::trCornerWater1;
	const Blocks tr2 = Blocks::trCornerWater2;
	const Blocks tew = Blocks::topEndWater;
	const Blocks bew = Blocks::bottomEndWater;
	const Blocks lew = Blocks::leftEndWater;
	const Blocks rew = Blocks::rightEndWater;
	const Blocks siw = Blocks::singleWater;
	const Blocks iw1 = Blocks::intersectWater1;
	const Blocks iw2 = Blocks::intersectWater2;
	const Blocks iw3 = Blocks::intersectWater3;
	const Blocks iw4 = Blocks::intersectWater4;
	const Blocks iw5 = Blocks::intersectWater5;
	const Blocks iw6 = Blocks::intersectWater6;
	const Blocks hyb = Blocks::hayBorder;
	const Blocks apl = Blocks::apple;
	const Blocks chr = Blocks::cherry;
}

#pragma region myVariables

#pragma region Grid
const Point2f g_CenterPos{g_WindowWidth/2,g_WindowHeight/2};
const Color4f g_BorderColor{ 1.f, 1.f, 1.f, 0.1f };
float g_GridWidth{ g_WindowWidth / 1.5f };
float g_GridHeight{ g_WindowHeight / 1.5f };
Rectf g_GridBorder
{
	g_CenterPos.x - g_GridWidth / 2,
	g_CenterPos.y - g_GridHeight / 2,
	g_GridWidth,
	g_GridHeight
};
int g_Rows{};
int g_Cols{};
Tile** g_pGrid{nullptr};
#pragma endregion

#pragma region Level
const int g_LevelCount{ 3 };
int g_Level{1};
int g_Score{0};
int g_OptimalScore{0};
bool g_IsSubmitted{false};
bool g_IsPathFound{ true };
#pragma endregion

#pragma region Spritesheet
const int g_TextureCols{30};
const int g_TextureRows{6};
float g_TextureBlockWidth{};
float g_TextureBlockHeight{};
utils::Texture g_DefaultThemeTexture{};
const float g_FrameTime{0.5f};
float g_CurrentTime{};
#pragma endregion

#pragma region Walls
int g_AmtWalls{};
Wall* g_pWallsArr{nullptr};
#pragma endregion

#pragma region Hay
int g_HaySize{};
float g_HayTime{};
Rectf g_HaySourceRect{};
Rectf* g_pHayArr{ nullptr };
#pragma endregion

#pragma region Horse
int g_HorseInitialCol{10};
int g_HappyHorseInitialCol{6};
int g_HorseInitialRow{4};
int g_HappyHorseInitialRow{4};
Rectf g_HorseSourceRect{};
Rectf g_HappyHorseSourceRect{};
int g_HorseCol{};
int g_HorseRow{};
#pragma endregion

#pragma region GUI
utils::Texture g_ScoreTextTexture{};
utils::Texture g_WallsTextTexture{};
Button g_SubmitButton{};
Button g_ResetButton{};
Button  g_PrevButton{};
Button g_NextButton{};
#pragma endregion

#pragma region ResultWindow
Point2f g_ResultWindowClosePosition{};
utils::Texture g_ResultWindowYourScoreText{};
utils::Texture g_ResultWindowScoreText{};
utils::Texture g_ResultWindowCloseText{};
utils::Texture g_ResultWindowOptimalScoreText{};
utils::Texture g_ResultWindowOptimalScore{};
#pragma endregion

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
void GenerateLevel3();
void LevelToGrid(int levelArr[]);
void LoadLevel(int level);
void UploadTexture(std::string& path, utils::Texture& texture);
Rectf GetBlockSourceRect(Blocks blockType);
void DrawEmptyBlockTexture(utils::Texture texture, Point2f position); // Not being used
void InitGridArr();
void DrawGrid();
void DrawHorse();
void DrawHay();
void DrawWalls();
void AnimateFrame(float elapsedSec);
void AddWall(float mouseX, float mouseY);
void AnimateHorse(Rectf& horseRect, int horseInitialCol);
bool IsMouseInRect(Rectf rect, Point2f mousePos);
void AnimateWalls(float elapsedSec);
void AnimateHay(float elapsedSec);
void Dfs(int row, int col);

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
