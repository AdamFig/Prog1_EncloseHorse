#include "game.h"
#include <iostream>
using namespace utils;
using namespace BlockCodes;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitSpritesheet();
	g_TextureBlockWidth = g_DefaultThemeTexture.width / g_TextureCols;
	g_TextureBlockHeight = g_DefaultThemeTexture.height / g_TextureRows;

	const float horseWidth{ g_TextureBlockWidth * 2.f };
	const float horseHeight{ g_TextureBlockHeight * 2.f };
	g_HorseSourceRect = Rectf{
		g_TextureBlockWidth * g_HorseInitialCol,
		horseHeight,
		horseWidth,
		horseHeight
	};
	g_HappyHorseSourceRect = Rectf{
		g_TextureBlockWidth * g_HappyHorseInitialCol,
		horseHeight,
		horseWidth,
		horseHeight
	};

	LoadLevel(1);
	// AddBlock(Blocks::bottomLeftWave, 0, GetIndex(10,5,g_Cols), false);
}

// Draw your game objects here.
void Draw()
{
	
	ClearBackground(0.13f, 0.42f, 0.24f); // Clear the background with a default color
	DrawGrid();
	if (!g_IsPathFound) {
		DrawHay();
	}
	DrawRect(g_GridBorder);
	
	DrawHorse();
	DrawWalls();

	
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	g_CurrentTime += elapsedSec;
	UpdateFrame(elapsedSec);
}

// Delete textures and free other resources here.
void End()
{
	Deletions();
}

#pragma endregion gameFunctions

#pragma region inputHandling

// Called once when a key is pressed.
void OnKeyDownEvent(SDL_Keycode key)
{
}

// Called once when a key is released.
void OnKeyUpEvent(SDL_Keycode key)
{
}

// Called whenever the mouse moves.
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e)
{
}

// Called once when a mouse button is pressed.
void OnMouseDownEvent(const SDL_MouseButtonEvent& e)
{
}

// Called once when a mouse button is released.
void OnMouseUpEvent(const SDL_MouseButtonEvent& e)
{
	if (e.button == SDL_BUTTON_LEFT) {
		for (int i{ 0 };i < g_GridArrSize;++i) {
			g_Path[i] = false;
		}

		AddWall(e.x, e.y);
		g_IsPathFound = false;
		Dfs(GetIndex(10, 10, g_Cols));
	}
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions
int RandomNumber (const int min, const int max)
{
	return std::rand() % (max - min + 1) + min;
}

#pragma region TextureFunctions
void InitSpritesheet()
{
	std::string defaultThemePath{"./enclose_horse_default.png"};
	UploadTexture(defaultThemePath, g_DefaultThemeTexture);
}

void Deletions()
{
	DeleteTexture(g_DefaultThemeTexture);
}

void ClearGridArray()
{
	for (int row{ 0 };row < g_Rows;++row)
	{
			delete[] g_pGrid[row];
	}
	delete[] g_pGrid;
	g_pGrid = nullptr;
}

void GenerateLevel1()
{
	const int rows{20};
	const int cols{20};


	Blocks level1Arr[rows][cols]
	{	//  0   1   2   3   4   5   6   7   8   9   10  11  12  13  14  15  16  17  18  19
		{gr, gr, gr, gr, gr, gr, gr, tl, re, gr, gr, gr, sw, gr, gr, gr, te, gr, gr, gr}, // Row 0
		{gr, gr, gr, te, gr, gr, gr, be, gr, gr, gr, gr, gr, gr, sw, gr, te, gr, gr, gr}, // Row 1
		{gr, gr, le, bl, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, be, gr, gr, gr}, // Row 2
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 3
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 4
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 5
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 6
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 7
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 8
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 9
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 10
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 11
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 12
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 13
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 14
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 15
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 16
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 17
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 18
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 19

	};

	g_Rows = rows;
	g_Cols = cols;

	const float scaleWidth{ g_GridWidth / g_Rows};
	const float scaleHeight{ g_GridHeight / g_Cols };

	bool hasBlock;

	if ((level1Arr[rows][cols] == gr) || level1Arr[rows][cols] == fl)
	{
		hasBlock = false;
	}
	else
	{
		hasBlock = true;
	}

	g_pGrid = new Tile*[g_Rows];

	for (int row{ 0 };row < rows;++row) {
		g_pGrid[row] = new Tile[cols]{};
		for (int col{ 0 };col < cols; ++col)
		{
			Tile generatedTiles{
				g_DefaultThemeTexture,
				Rectf{g_GridBorder.left + col * scaleWidth, g_GridBorder.top + row * scaleHeight, scaleWidth, scaleHeight },
				GetBlockSourceRect(level1Arr[row][col]),
				hasBlock,
			};
			g_pGrid[row][col] = generatedTiles;
		}
	}
}

void GenerateLevel2()
{

}

void LoadLevel(int level)
{
	if (g_pGrid != nullptr)
	{
		ClearGridArray();
	}
	switch (level)
	{
		case 1:
			GenerateLevel1();
			break;
		case 2:
			GenerateLevel2();
			break;
	}
}

void UploadTexture(std::string& path, utils::Texture& texture)
{
	const bool isLoaded{TextureFromFile(path,texture)};
	if (!isLoaded) {
		std::cout << "Error loading texture: " << path << "\n";
	}
	else
	{
		std::cout << "Texture " << path << " loaded successfully" << "\n";
	}
}
#pragma endregion

Rectf GetBlockSourceRect(Blocks blockType)
{
	int col{};
	int row{};

	switch (blockType)
	{
		case Blocks::ground:
			col = 0;
			row = 0;
			break;
		case Blocks::grass:
			col = 1;
			row = 0;
			break;
		case Blocks::flowers:
			col = 27;
			row = 0;
			break;
		case Blocks::hay:
			col = 19;
			row = 0;
			break;
		case Blocks::water:
			col = 2;
			row = 0;
			break;
		case Blocks::waves:
			col = 3;
			row = 0;
			break;
		case Blocks::leftWater:
			col = 4;
			row = 0;
			break;
		case Blocks::rightWater:
			col = 5;
			row = 0;
			break;
		case Blocks::topWater:
			col = 6;
			row = 0;
			break;
		case Blocks::bottomWater:
			col = 7;
			row = 0;
			break;
		case Blocks::blCornerWater:
			col = 8;
			row = 0;
			break;
		case Blocks::brCornerWater:
			col = 9;
			row = 0;
			break;
			case Blocks::tlCornerWater:
			col = 1;
			row = 2;
			break;
		case Blocks::trCornerWater:
			col = 2;
			row = 2;
			break;
		case Blocks::topEndWater:
			col = 10;
			row = 0;
			break;
		case Blocks::bottomEndWater:
			col = 11;
			row = 0;
			break;
		case Blocks::leftEndWater:
			col = 12;
			row = 0;
			break;
		case Blocks::rightEndWater:
			col = 13;
			row = 0;
			break;
		case Blocks::singleWater:
			col = 14;
			row = 0;
			break;
		default:
			col = 0;
			row = 0;
			break;
	}

	const Rectf sourceRect
	{
		g_TextureBlockWidth * col,
		g_TextureBlockHeight * row,
		g_TextureBlockWidth,
		g_TextureBlockHeight
	};

	return sourceRect;
}

#pragma region GridCalculations // TODO: Can probably delete these 3 functions after chanigng to 2d array

int GetIndex(int rowIdx, int colIdx, int nrCols)
{
	return rowIdx * nrCols + colIdx;
}

int GetRow(int index, int numCols)
{
	return index / numCols;
}

int GetCol(int index, int numCols)
{
	return index % numCols;
}

#pragma endregion

void InitGridArr()
{
	const Rectf groundSourceRect = GetBlockSourceRect(Blocks::ground);
	const Rectf grassSourceRect = GetBlockSourceRect(Blocks::grass);
	const Rectf flowersSourceRect = GetBlockSourceRect(Blocks::flowers);


	const float scaleWidth{ g_GridWidth / g_Cols};
	const float scaleHeight{ g_GridHeight / g_Cols };

	for (int row{ 0 };row < g_Rows;++row) {
		for (int col{ 0 };col < g_Cols; ++col) {

			Rectf sourceRect{groundSourceRect};

			if (RandomNumber(1, 10) == 10)
			{
				sourceRect = grassSourceRect;
			}
			if (RandomNumber(1, 10) == 5)
			{
				sourceRect = flowersSourceRect;
			}

			g_pGrid[row][col].texture = g_DefaultThemeTexture;
			g_pGrid[row][col].sourceRect = sourceRect;
			g_pGrid[row][col].destRect = Rectf{g_GridBorder.left + col * scaleWidth, g_GridBorder.top + row * scaleHeight, scaleWidth, scaleHeight };

			// g_GridArr[GetIndex(row, col, g_Cols)].texture = g_DefaultThemeTexture; TODO: delete this old array code once new array is fully implemented
			// g_GridArr[GetIndex(row, col, g_Cols)].sourceRect = sourceRect;
			// g_GridArr[GetIndex(row, col, g_Cols)].destRect = Rectf{g_GridBorder.left + col * scaleWidth, g_GridBorder.top + row * scaleHeight, scaleWidth, scaleHeight };
		}
	}
}

void DrawGrid()
{
	// for (int i{ 0 };i < g_GridArrSize;++i) {
	// 	DrawTexture(g_GridArr[i].texture, g_GridArr[i].destRect, g_GridArr[i].sourceRect);
	// 	SetColor(g_BorderColor);
	// 	DrawRect(g_GridArr[i].destRect);
	// } TODO: Delete this unused code, I dont think its needed

	for (int row{ 0 };row < g_Rows;++row)
	{
		for (int col{ 0 };col < g_Cols; ++col)
		{
			DrawTexture(g_pGrid[row][col].texture, g_pGrid[row][col].destRect, g_pGrid[row][col].sourceRect);
			SetColor(g_BorderColor);
			DrawRect(g_pGrid[row][col].destRect);
		}
	}
}

void UpdateFrame(float elapsedSec)
{
	if (g_CurrentTime > g_FrameTime)
	{
		for (int i{ 0 };i < g_GridArrSize;++i)
		{

			if (g_GridArr[i].hasWall) {
				continue;
			}

			if (g_GridArr[i].sourceRect.top == 0.f)
			{
				g_GridArr[i].sourceRect.top = g_TextureBlockHeight;
			}
			else
			{
				g_GridArr[i].sourceRect.top = 0.f;
			}

		}
		AnimateHorse();
		g_CurrentTime = 0.f;
	}
	AnimateWalls(elapsedSec);
	AnimateHay(elapsedSec);
}

void AddBlock(Blocks colSrc, int rowSrc, int index, bool isWalkable)
{
	const int col = static_cast<int>(colSrc);
	 Rectf sourceRect
	{
		g_TextureBlockWidth * col,
		g_TextureBlockHeight* rowSrc,
		g_TextureBlockWidth,
		g_TextureBlockHeight
	};

	Rectf destRect{ g_GridArr[index].destRect };

	Tile block{
	g_DefaultThemeTexture,
	destRect,
	sourceRect,
	isWalkable
	};

	g_GridArr[index] = block;
}

void AddWall(float mouseX, float mouseY)
{
	const Rectf defaultGrassSourceRect{
		0,
		0,
		g_TextureBlockWidth,
		g_TextureBlockHeight
	};

	int index{-1};
	for (int i{ 0 };i < g_GridArrSize;++i) {
		if (IsMouseInRect(g_GridArr[i].destRect, Point2f{ mouseX, mouseY })) {
			if (g_GridArr[i].hasBlock) {
				return;
			}
			bool hasWall{ !g_GridArr[i].hasWall };
			g_GridArr[i].hasWall = hasWall;
			index = i;

			break;
		}
	}
	if (index > -1) {
		for (int i{ 0 };i < g_WallArrSize;++i) {
			if (g_WallsArr[i].gridArrIndex==-1) {
				g_WallsArr[i].gridArrIndex = index;
				g_WallsArr[i].frames = 15;
				g_WallsArr[i].time = 0;
				break;
			}
			else if(g_WallsArr[i].gridArrIndex == index) {
				g_WallsArr[i].gridArrIndex = -1;
				g_WallsArr[i].frames = 15;
				g_WallsArr[i].time = 0;
				break;
			}
		}
	}
}

bool IsMouseInRect(Rectf rect, Point2f mousePos)
{
	const bool isInX{ mousePos.x > rect.left && mousePos.x < rect.left + rect.width };
	const bool isInY{ mousePos.y > rect.top && mousePos.y < rect.top + rect.height };
	if (isInX && isInY) {
		return true;
	}
	return false;
}

void Dfs(int index)
{
	const Tile block{ g_GridArr[index] };
	const int col{GetCol(index,g_Cols)};
	const int row{ GetRow(index,g_Cols) };

	if (g_Path[index]) {
		return;
	}
	
	if (block.hasWall || block.hasBlock) {
		return;
	}
	if (col >= g_Cols || row >= g_Cols || col<=0 || row<=0) {
		g_IsPathFound = true;
		return;
	};
	g_Path[index] = true;

	Dfs(GetIndex(row,col-1,g_Cols));
	Dfs(GetIndex(row + 1, col, g_Cols));
	Dfs(GetIndex(row - 1, col, g_Cols));
	Dfs(GetIndex(row, col + 1, g_Cols));
}

#pragma region DrawFunctions
void DrawHorse()
{
	int horseRow{10};
	int horseCol{10};
	int horseIndex{GetIndex(horseRow, horseCol, g_Cols)};

	const float horseScale{5.f};
	Rectf destRect = g_GridArr[horseIndex].destRect;
	destRect.width += horseScale;
	destRect.height += horseScale;

	if (g_IsPathFound)
	{
		DrawTexture(g_GridArr[horseIndex].texture, destRect, g_HorseSourceRect);
	}
	else
	{
		DrawTexture(g_GridArr[horseIndex].texture, destRect, g_HappyHorseSourceRect);
	}
}

void DrawWalls()
{
	for (int i{ 0 };i < g_WallArrSize;++i) {
		const Rectf wallSourceRect{
			g_TextureBlockWidth * g_WallsArr[i].frames,
			g_DefaultThemeTexture.height / 2,
			g_TextureBlockWidth,
			g_TextureBlockHeight * 1.5f
		};

		const int index{ g_WallsArr[i].gridArrIndex };
		Rectf destRect{ g_GridArr[index].destRect };
		destRect.top -= g_TextureBlockHeight;
		destRect.height += g_TextureBlockHeight;

		if (g_GridArr[index].hasWall) {
			DrawTexture(g_DefaultThemeTexture, destRect, wallSourceRect);
		}
	}
}

void DrawHay()
{
	const Rectf haySourceRect{
		g_TextureBlockWidth * 26,
		0,
		g_TextureBlockWidth,
		g_TextureBlockHeight
	};

	for (int i{ 0 };i < g_GridArrSize;++i) {
		if (g_Path[i]) {
			DrawTexture(g_DefaultThemeTexture, g_GridArr[i].destRect, haySourceRect);
		}
	}
}
#pragma endregion

#pragma region AnimationFunctions
void AnimateHorse()
{
	const float maxX{ g_TextureBlockWidth * (g_HorseInitialCol+1)};
	if (g_HorseSourceRect.left < maxX) {
		g_HorseSourceRect.left += g_HorseSourceRect.width;
	}
	else {
		g_HorseSourceRect.left -= g_HorseSourceRect.width;
	}
}

void AnimateWalls(float elapsedSec)
{
	float animationSpeed{0.1f};

	for (int i{ 0 };i < g_WallArrSize;++i) {
		Wall wall{ g_WallsArr[i] };
		if (wall.gridArrIndex == -1) {
			continue;
		}
		g_WallsArr[i].time += elapsedSec * animationSpeed;

		if(wall.frames >= wall.maxFrames){
			continue;
		}
		if (wall.time >= wall.frameTime) {
			++g_WallsArr[i].frames;
			g_WallsArr[i].time = 0.f;
		}

	}
}
// TODO: Switch out the copied wall stuff for the new hay animations
void AnimateHay(float elapsedSec)
{
	float animationSpeed{0.1f};

	for (int i{ 0 };i < g_WallArrSize;++i) {
		Hay hay{ g_HayArr[i] };
		if (hay.gridArrIndex == -1) {
			continue;
		}
		g_HayArr[i].time += elapsedSec * animationSpeed;

		if(hay.frames >= hay.maxFrames){
			continue;
		}
		if (hay.time >= hay.frameTime) {
			++g_HayArr[i].frames;
			g_HayArr[i].time = 0.f;
		}
	}
}
#pragma endregion

#pragma endregion