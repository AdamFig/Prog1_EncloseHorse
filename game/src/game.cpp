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
	
	// DrawHorse();
	// DrawWalls();

	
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
		for (int row{ 0 };row < g_Rows;++row) {
			for (int col{0};col<g_Cols;++col)
			{
				g_pGrid[row][col].wasVisited = false;
			}
		}

		AddWall(static_cast<float>(e.x), static_cast<float>(e.y));
		g_IsPathFound = false;
		Dfs(10, 10);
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
	std::string defaultThemePath{"./Updated_EncloseHorse_Spritesheet.png"};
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
	const int cols{rows};


	Blocks level1Arr[rows][cols]
	{	//  0   1   2   3   4   5   6   7   8   9   10  11  12  13  14  15  16  17  18  19
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 0
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 1
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, gr}, // Row 2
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


	const float scaleWidth{ g_GridWidth / g_Cols};
	const float scaleHeight{ g_GridHeight / g_Cols };




	g_pGrid = new Tile*[g_Rows];

	for (int row{ 0 };row < rows;++row) {
		g_pGrid[row] = new Tile[cols]{};
		for (int col{ 0 };col < cols; ++col)
		{
			bool isWalkable;
			if ((level1Arr[row][col] == gr) || level1Arr[row][col] == fl || level1Arr[row][col] == gs)
			{
				isWalkable = true;
			}
			else
			{
				isWalkable = false;
			}

			Tile generatedTiles{
				g_DefaultThemeTexture,
				Rectf{g_GridBorder.left + col * scaleWidth, g_GridBorder.top + row * scaleHeight, scaleWidth, scaleHeight },
				GetBlockSourceRect(level1Arr[row][col]),
				isWalkable,
			};
			g_pGrid[row][col] = generatedTiles;
		}
	}

	if (g_pWallsArr != nullptr)
	{
		delete[] g_pWallsArr;
	}
	g_pWallsArr = new Wall[20];
}

void GenerateLevel2()
{
const int rows{10};
	const int cols{rows};


	Blocks level2Arr[rows][cols]
	{	//  0   1   2   3   4   5   6   7   8   9   10  11  12  13  14  15  16  17  18  19
		{fl, gr, gs, ha, wt, wv, lw, rw, tw, bw, }, // Row 0
		{bl, br, te, be, le, re, sw, tl, tr, gr, }, // Row 1
		{gr, te, le, bl, gr, gr, gr, gr, gr, gr, }, // Row 2
		{gr, bl, bw, bw, bw, tr, gr, gr, gr, gr, }, // Row 3
		{gr, gr, gr, gr, gr, rw, gr, gr, gr, gr, }, // Row 4
		{gr, gr, gr, gr, gr, be, gr, gr, gr, gr, }, // Row 5
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, }, // Row 6
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, }, // Row 7
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, }, // Row 8
		{gr, gr, gr, gr, gr, gr, gr, gr, gr, gr, }, // Row 9

	};

	g_Rows = rows;
	g_Cols = cols;


	const float scaleWidth{ g_GridWidth / g_Cols};
	const float scaleHeight{ g_GridHeight / g_Cols };

	bool hasBlock;

	if ((level2Arr[rows][cols] == gr) || level2Arr[rows][cols] == fl || level2Arr[rows][cols] == fl)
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
				GetBlockSourceRect(level2Arr[row][col]),
				hasBlock,
			};
			g_pGrid[row][col] = generatedTiles;
		}
	}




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

#pragma endregion

void DrawGrid()
{
	const Rectf wallSourceRect{
		g_TextureBlockWidth * 15,
		g_DefaultThemeTexture.height / 2,
		g_TextureBlockWidth,
		g_TextureBlockHeight * 1.5f
	};
	for (int row{ 0 };row < g_Rows;++row)
	{
		for (int col{ 0 };col < g_Cols; ++col)
		{
			Rectf sourceRect{g_pGrid[row][col].sourceRect};
			if (g_pGrid[row][col].hasWall)
			{
				sourceRect=wallSourceRect;
			}
			DrawTexture(g_pGrid[row][col].texture, g_pGrid[row][col].destRect, sourceRect);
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

	for (int row{ 0 };row < g_Rows;++row) {
		for (int col{ 0 };col < g_Cols;++col)
		{
			if (IsMouseInRect(g_pGrid[row][col].destRect, Point2f{ mouseX, mouseY })) {
				if (g_pGrid[row][col].isWalkable == false) {
					break;
				}
				g_pGrid[row][col].hasWall = !g_pGrid[row][col].hasWall;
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

void Dfs(int row, int col)
{
	const Tile block{ g_pGrid[row][col] };
	if (block.wasVisited) {
		return;
	}
	
	if (block.hasWall || block.isWalkable) {
		return;
	}
	if (col >= g_Cols || row >= g_Cols || col<=0 || row<=0) {
		g_IsPathFound = true;
		return;
	};
	g_pGrid[row][col].wasVisited = true;

	Dfs(row,col-1);
	Dfs(row + 1, col);
	Dfs(row - 1, col);
	Dfs(row, col + 1);
}

#pragma region DrawFunctions
// void DrawHorse()
// {
// 	int horseRow{10};
// 	int horseCol{10};
// 	int horseIndex{GetIndex(horseRow, horseCol, g_Cols)};
//
// 	const float horseScale{5.f};
// 	Rectf destRect = g_GridArr[horseIndex].destRect;
// 	destRect.width += horseScale;
// 	destRect.height += horseScale;
//
// 	if (g_IsPathFound)
// 	{
// 		DrawTexture(g_GridArr[horseIndex].texture, destRect, g_HorseSourceRect);
// 	}
// 	else
// 	{
// 		DrawTexture(g_GridArr[horseIndex].texture, destRect, g_HappyHorseSourceRect);
// 	}
// }

void DrawWalls()
{
	for (int i{ 0 };i < 20;++i) {
		const Rectf wallSourceRect{
			g_TextureBlockWidth * g_pWallsArr[i].frames,
			g_DefaultThemeTexture.height / 2,
			g_TextureBlockWidth,
			g_TextureBlockHeight * 1.5f
		};

		const int rowIndex{ g_pWallsArr[i].gridRow };
		const int colIndex{ g_pWallsArr[i].gridCol };
		if (rowIndex==-1)
		{
			continue;
		}
		Rectf destRect{ g_pGrid[rowIndex][colIndex].destRect };
		destRect.top -= g_TextureBlockHeight;
		destRect.height += g_TextureBlockHeight;

		if (g_pGrid[rowIndex][colIndex].hasWall) {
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

	// for (int i{ 0 };i < g_GridArrSize;++i) {
	// 	if (g_Path[i]) {
	// 		DrawTexture(g_DefaultThemeTexture, g_GridArr[i].destRect, haySourceRect);
	// 	}
	// }
	for (int row{ 0 };row < g_Rows;++row)
	{
		for (int col{ 0 };col < g_Cols; ++col)
		{
			if (g_pGrid[row][col].wasVisited)
			{
				DrawTexture(g_DefaultThemeTexture, g_pGrid[row][col].destRect, haySourceRect);

			}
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
	float animationSpeed{100.f};

	for (int row{ 0 };row < g_Rows;++row)
	{
		for (int col{ 0 };col < g_Cols; ++col)
		{
			if (g_pGrid[row][col].hasWall)
			{
				while (g_pGrid[row][col].sourceRect.left < g_TextureBlockWidth*20)
				{
					g_pGrid[row][col].sourceRect.left += g_TextureBlockWidth * elapsedSec * animationSpeed;
				}
			}
		}
	//
	// for (int i{ 0 };i < 20;++i) {
	// 	Wall wall{ g_pWallsArr[i] };
	// 	if (wall.gridRow == -1) {
	// 		continue;
	// 	}
	// 	g_pWallsArr[i].time += elapsedSec * animationSpeed;
	//
	// 	if(wall.frames >= wall.maxFrames){
	// 		continue;
	// 	}
	// 	if (wall.time >= wall.frameTime) {
	// 		++g_pWallsArr[i].frames;
	// 		g_pWallsArr[i].time = 0.f;
	// 	}

	}
}
// TODO: Switch out the copied wall stuff for the new hay animations
void AnimateHay(float elapsedSec)
{
	float animationSpeed{0.1f};

	for (int i{ 0 };i < 20;++i) {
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