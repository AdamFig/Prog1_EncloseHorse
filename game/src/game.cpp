#include "game.h"
#include <iostream>
using namespace utils;
using namespace BlockCodes;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitSpritesheet();
	std::cout << "Press 'i' for game info\n\n";

	UploadTexts();
	g_TextureBlockWidth = g_DefaultThemeTexture.width / g_TextureCols;
	g_TextureBlockHeight = g_DefaultThemeTexture.height / g_TextureRows;

	const float horseWidth{ g_TextureBlockWidth * 2.f };
	const float horseHeight{ g_TextureBlockHeight * 2.f };
	g_HorseSourceRect = Rectf{
		g_TextureBlockWidth * g_HorseInitialCol,
		g_TextureBlockHeight * g_HorseInitialRow,
		horseWidth,
		horseHeight
	};
	g_HappyHorseSourceRect = Rectf{
		g_TextureBlockWidth * g_HappyHorseInitialCol,
		g_TextureBlockHeight * g_HappyHorseInitialRow,
		horseWidth,
		horseHeight
	};;

	LoadLevel(g_Level);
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
	DrawTextAndBtns();
	DrawResultWindow();
	
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	g_CurrentTime += elapsedSec;
	AnimateFrame(elapsedSec);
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
	if (key == SDLK_i) {
		std::cout << "\x1b[30;46m -----CORE GAMEPLAY-----\x1b[0m\n";
		std::cout << "Objective -> Place a limited number of walls on grass tiles so the horse cannot reach any outer edge of the board.";
		std::cout << "\nMovement -> The horse moves orthogonally (up, down, left, right) and cannot cross walls or water.";
		std::cout << "\n\n\x1b[30;44m-----SCORING & TILES-----\x1b[0m\n";
		std::cout << "Grass Tiles -> Each enclosed grass tile the horse can reach awards \x1b[33;1m+1 bonus points\x1b[0m.\n";
		std::cout << "Cherries -> Enclosing a cherry tile awards \x1b[33;1m+3 bonus points\x1b[0m.\n";
		std::cout << "Golden Apples -> Enclosing a golden apple awards \x1b[33;1m+10 bonus points\x1b[0m.\n";
		std::cout << "Bees -> Enclosing a bee tile\x1b[31;1m subtracts 3 points.\n";
	}
}

// Called whenever the mouse moves.
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e)
{
	const Point2f mousePos{static_cast<float>(e.x),static_cast<float>(e.y)};
	ButtonHover(g_SubmitButton, mousePos);
	ButtonHover(g_ResetButton, mousePos);
}

// Called once when a mouse button is pressed.
void OnMouseDownEvent(const SDL_MouseButtonEvent& e)
{
}

// Called once when a mouse button is released.
void OnMouseUpEvent(const SDL_MouseButtonEvent& e)
{
	const Point2f mousePos{ static_cast<float>(e.x),static_cast<float>(e.y) };
	if (e.button == SDL_BUTTON_LEFT) {
		if (g_IsSubmitted) {
			const Rectf closeWindowRect
			{	g_ResultWindowClosePosition.x, 
				g_ResultWindowClosePosition.y, 
				g_ResultWindowCloseText.width, 
				g_ResultWindowCloseText.height 
			};

			if (IsMouseInRect(closeWindowRect, mousePos)) {
				g_IsSubmitted = false;
			}


			return;
		}

		const bool prevPath{ g_IsPathFound };
		AddWall(static_cast<float>(e.x), static_cast<float>(e.y));

		ClickReset(mousePos);
		ClickSubmit(mousePos);

		ClickPrevOrNext(mousePos);
		ClickTitle(mousePos);
		UpdatePath();

		if (prevPath != g_IsPathFound) {
			g_HaySourceRect = GetBlockSourceRect(hay);

		}
	}
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions

#pragma region TextureFunctions
void InitSpritesheet()
{
	std::string defaultThemePath{"./EncloseHorse_Spritesheet.png"};
	UploadTexture(defaultThemePath, g_DefaultThemeTexture);
}

void Deletions()
{
	DeleteTexture(g_DefaultThemeTexture);
	ClearGridArray();
	DeleteText();
	delete[] g_pHayArr;
	g_pHayArr = nullptr;
	delete[] g_pWallsArr;
	g_pWallsArr = nullptr;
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
void GenerateChallengeLevel()
{
	const int rows{22};
	const int cols{25};
	g_AmtWalls = 15;


	Blocks challengeArr[rows][cols]
	{	//   0   1   2   3   4   5   6   7   8   9   10  11   12   13   14   15   16   17   18   19,   20,  21,  22,  23,  24,  25
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 0
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 1
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 2
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 3
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 4
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 5
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 6
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 7
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 8
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 9
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 10
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 11
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 12
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 13
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 14
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 15
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 16
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 17
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 18
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 19
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 20
		{grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd, grd }, // Row 21


	};

	g_Rows = rows;
	g_Cols = cols;

	const float tileWidth{ g_GridBorder.width / g_Cols };
	const float tileHeight{ g_GridBorder.height / g_Cols };

	g_pGrid = new Tile*[g_Rows];

	for (int row{ 0 };row < rows;++row) {
		g_pGrid[row] = new Tile[cols]{};
		for (int col{ 0 };col < cols; ++col)
		{
			bool isWalkable;
			if ((challengeArr[row][col] == grd) || challengeArr[row][col] == flo || challengeArr[row][col] == grs)
			{
				isWalkable = true;
			}
			else
			{
				isWalkable = false;
			}

			Tile generatedTiles{
				Rectf{g_GridBorder.left + col * tileWidth, g_GridBorder.top + row * tileHeight, tileHeight, tileHeight },
				GetBlockSourceRect(challengeArr[row][col]),
				isWalkable,
			};
			g_pGrid[row][col] = generatedTiles;
		}
	}

	ChangeWallsAndHorsePos(12, 11, g_AmtWalls, 100);

}

void GenerateLevel1()
{
	const int rows{13};
	const int cols{rows};
	g_AmtWalls = 10;


	Blocks level1Arr[rows][cols]
	{	//  0   1   2   3   4   5   6   7   8   9   10  11  12  
		{grd, grd, grs, tl2, rew, grd, grs, lew, tr2, grs, lew, tr2, grs}, // Row 0
		{tl2, rew, grd, bew, grd, flo, chr, grd, bew, grd, grd, bew, grd}, // Row 1
		{bew, apl, grs, grd, grd, grd, grd, grd, grd, grd, grd, grs, grd}, // Row 2
		{ grd, grd, grd, grd, tl2, rew, grd, grd, grd, lew, tr2, grd, grd }, // Row 3
		{grd, tl2, rew, grs, bew, grd, grd, grd, grd, grd, bew, grd, grs}, // Row 4
		{grd, bew, grd, grd, grd, grd, grd, lew, tr2, grs, grd, grd, grd}, // Row 5
		{grd, chr, grd, grd, tew, grd, grd, grd, bew, grs, grs, chr, tew}, // Row 6
		{tew, grd, grd, grd, bl2, rew, grd, grs, grd, grd, grd, lew, br2}, // Row 7
		{ bl2, rew, grd, grd, grd, grd, grd, tew, grd, grd, grd, grs, grs }, // Row 8
		{grd, grd, grd, tew, grd, grd, lew, br2, grs, grd, grd, tew, grd}, // Row 9
		{grd, grd, grd, bl2, rew, grd, grd, grd, grd, grd, lew, br2, grd}, // Row 10
		{grd, tew, apl, grd, grd, grd, chr, grd, tew, grd, grd, apl, tew}, // Row 11
		{grs, bl2, rew, grs, grd, grd, grd, lew, br2, grd, grd, lew, br2}, // Row 12
	};

	g_Rows = rows;
	g_Cols = cols;

	const float scaleWidth{ g_GridBorder.width / g_Cols };
	const float scaleHeight{ g_GridBorder.height / g_Cols };

	g_pGrid = new Tile*[g_Rows];

	for (int row{ 0 };row < rows;++row) {
		g_pGrid[row] = new Tile[cols]{};
		for (int col{ 0 };col < cols; ++col)
		{

			bool isWalkable;
			if ((level1Arr[row][col] == grd) || level1Arr[row][col] == flo || level1Arr[row][col] == grs || level1Arr[row][col] == apl)
			{
				isWalkable = true;
			}
			else
			{
				isWalkable = false;
			}

			Tile generatedTiles{
				Rectf{ g_GridBorder.left + col * scaleWidth, g_GridBorder.top + row * scaleHeight, scaleWidth, scaleHeight },
				GetBlockSourceRect(level1Arr[row][col]),
				isWalkable,
			};

			if (level1Arr[row][col] == apl)
			{
				generatedTiles.hasApple = true;
			}

			if (level1Arr[row][col] == chr) {
				generatedTiles.hasCherry = true;
			}


			if (GetBlockSourceRect(level1Arr[row][col]).top != 0) {
				generatedTiles.rowAnim = 2;
			}
			if ((level1Arr[row][col] == apl) || (level1Arr[row][col] == chr))
			{
				generatedTiles.rowAnim = 4;
			}


			g_pGrid[row][col] = generatedTiles;
		}
	}

	ChangeWallsAndHorsePos(6, 6, g_AmtWalls, 77);

}

void GenerateLevel2()
{
	const int rows{11};
	const int cols{rows};


	Blocks level2Arr[rows][cols]
	{	//   0     1    2    3    4    5    6    7    8   9   10
		{grd, grd, grs, lew, tbw, tr2, grs, lew, rew, grs, grd}, // Row 0
		{grd, grs, grd, grd, grd, bew, grd, flo, grs, grd, grd}, // Row 1
		{tew, grd, grd, grd, grd, grd, grs, grd, grd, tew, grd}, // Row 2
		{lrw, grd, tew, grd, grs, grd, tl2, rew, grd, bl2, tr2}, // Row 3
		{lrw, grd, iw5, rew, grd, lew, br2, grd, grd, grd, bew}, // Row 4
		{bew, grd, bew, grd, grd, grd, grd, grd, grd, grs, grd}, // Row 5
		{grd, grd, grd, grd, tl1, tr1, grd, lew, tbw, tbw, rew}, // Row 6
		{grd, grd, grd, grd, bl1, br1, grd, grd, grd, grd, grs}, // Row 7
		{tl2, rew, grd, grd, grd, grd, grd, grs, lew, iw3, rew}, // Row 8
		{lrw, grd, grd, lew, tbw, tbw, rew, grd, grd, bew, grd}, // Row 9
		{bew, grd, grd, grd, grd, grs, grs, grd, grd, grd, grd}, // Row 10
	};

	g_Rows = rows;
	g_Cols = cols;

	const float scaleWidth{ g_GridBorder.width / g_Cols };
	const float scaleHeight{ g_GridBorder.height / g_Cols };


	g_pGrid = new Tile*[g_Rows];
	for (int row{ 0 };row < rows;++row) {
		g_pGrid[row] = new Tile[cols]{};
		for (int col{ 0 };col < cols; ++col)
		{

			bool isWalkable;
			if ((level2Arr[row][col] == grd) || level2Arr[row][col] == flo || level2Arr[row][col] == grs)
			{
				isWalkable = true;
			}
			else
			{
				isWalkable = false;
			}

			Tile generatedTiles{
				Rectf{g_GridBorder.left + col * scaleWidth, g_GridBorder.top + row * scaleHeight, scaleWidth, scaleHeight },
				GetBlockSourceRect(level2Arr[row][col]),
				isWalkable,
			};

			if (GetBlockSourceRect(level2Arr[row][col]).top != 0) {
				generatedTiles.rowAnim = 2;
			}

			g_pGrid[row][col] = generatedTiles;
		}
	}
	ChangeWallsAndHorsePos(5, 6, 9, 36);
}

void GenerateLevel3() {
	const int rows{ 12 };
	const int cols{ rows };

	Blocks level3Arr[rows][cols]
	{	//  0   1   2   3   4   5   6   7   8   9   10  11  12  13  14  15  16  17  18  19
		{ grd, grd, siw, grd, grd, siw, grs, grd, grd, grs, grd, grd}, // Row 0
		{ siw, grd, grd, tl2, rew, grd, tl2, tbw, iw3, rew, grd, tew}, // Row 1
		{ grd, siw, apl, lrw, grd, grd, bew, grd, lrw, grd, apl, bew}, // Row 2
		{ grd, grs, grd, bew, grd, siw, grd, grd, bew, grd, grd, grd}, // Row 3
		{ siw, grd, grd, grd, grd, grd, grd, grs, grd, grd, tew, grd}, // Row 4
		{ grd, grd, tl1, tw2, rew, grd, grd, tew, grd, lew, iw6, grd}, // Row 5
		{ lew, tbw, iw1, br1, grd, grd, grd, bew, grd, grd, lrw, grd}, // Row 6
		{ grd, grd, lrw, grs, grs, siw, grd, grd, grd, grd, bl2, rew}, // Row 7
		{ lew, tbw, br2, grd, siw, grd, grd, tew, grd, siw, apl, grd}, // Row 8
		{ grd, grd, apl, grd, grd, siw, grd, lrw, grs, grd, grd, grd}, // Row 9
		{ lew, tr2, grd, lew, tr2, grs, grd, bew, grd, tew, grd, siw}, // Row 10
		{ grd, bew, grd, grd, bew, grd, grd, grd, grd, bew, grd, grd}, // Row 11
	};

	g_Rows = rows;
	g_Cols = cols;

	const float scaleWidth{ g_GridBorder.width / g_Cols };
	const float scaleHeight{ g_GridBorder.height / g_Cols };

	g_pGrid = new Tile * [g_Rows];
	for (int row{ 0 };row < rows;++row) {
		g_pGrid[row] = new Tile[cols]{};
		for (int col{ 0 };col < cols; ++col)
		{

			bool isWalkable;
			if ((level3Arr[row][col] == grd) || level3Arr[row][col] == flo || level3Arr[row][col] == grs || level3Arr[row][col] == apl || level3Arr[row][col] == bee)
			{
				isWalkable = true;
			}
			else
			{
				isWalkable = false;
			}

			Tile generatedTiles{
				Rectf{ g_GridBorder.left + col * scaleWidth, g_GridBorder.top + row * scaleHeight, scaleWidth, scaleHeight },
				GetBlockSourceRect(level3Arr[row][col]),
				isWalkable,
			};

			if (level3Arr[row][col] == apl)
			{
				generatedTiles.hasApple = true;
			}

			if (level3Arr[row][col] == chr) {
				generatedTiles.hasCherry = true;
			}
			if (level3Arr[row][col] == bee) {
				generatedTiles.hasBees = true;
			}


			if (GetBlockSourceRect(level3Arr[row][col]).top != 0) {
				generatedTiles.rowAnim = 2;
			}
			if ((level3Arr[row][col] == apl) || (level3Arr[row][col] == chr || level3Arr[row][col] == bee))
			{
				generatedTiles.rowAnim = 4;
			}


			g_pGrid[row][col] = generatedTiles;
		}
	}
	ChangeWallsAndHorsePos(6, 6, 7, 63);
}
// void LevelToGrid(const Blocks* levelArr, int rows, int cols)
// {
// 	g_Rows = rows;
// 	g_Cols = cols;
//
// 	const float scaleWidth{ g_GridBorder.width / g_Cols};
// 	const float scaleHeight{ g_GridBorder.height / g_Cols };
//
// 	g_pGrid = new Tile*[g_Rows];
//
// 	for (int row{ 0 };row < g_Rows;++row) {
// 		g_pGrid[row] = new Tile[g_Cols]{};
// 		for (int col{ 0 };col < g_Cols; ++col)
// 		{
// 			bool isWalkable;
// 			if ((levelArr[row][col] == gr) || levelArr[row][col] == fl || levelArr[row][col] == gs)
// 			{
// 				isWalkable = true;
// 			}
// 			else
// 			{
// 				isWalkable = false;
// 			}
//
// 			Tile generatedTiles{
// 				Rectf{g_GridBorder.left + col * scaleWidth, g_GridBorder.top + row * scaleHeight, scaleHeight, scaleHeight },
// 				GetBlockSourceRect(levelArr[row][col]),
// 				isWalkable,
// 			};
// 			g_pGrid[row][col] = generatedTiles;
// 		}
// 	}
// }

void LoadLevel(int level)
{
	g_IsSubmitted = false;
	if (g_pGrid != nullptr)
	{
		ClearGridArray();
	}
	switch (level)
	{
		case 0:
			GenerateChallengeLevel();
			break;
		case 1:
			GenerateLevel1();
			break;
		case 2:
			GenerateLevel2();
			break;
		case 3:
			GenerateLevel3();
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
			col = 2;
			row = 0;
			break;
		case Blocks::water:
			col = 3;
			row = 0;
			break;
		case Blocks::waves:
			col = 4;
			row = 0;
			break;
		case Blocks::leftWater:
			col = 5;
			row = 0;
			break;
		case Blocks::rightWater:
			col = 6;
			row = 0;
			break;
		case Blocks::topWater1:
			col = 7;
			row = 0;
			break;
		case Blocks::topWater2:
			col = 29;
			row = 2;
			break;
		case Blocks::bottomWater:
			col = 8;
			row = 0;
			break;
		case Blocks::blCornerWater1:
			col = 9;
			row = 0;
			break;
		case Blocks::brCornerWater1:
			col = 10;
			row = 0;
			break;
		case Blocks::topEndWater:
			col = 11;
			row = 0;
			break;
		case Blocks::bottomEndWater:
			col = 12;
			row = 0;
			break;
		case Blocks::leftEndWater:
			col = 13;
			row = 0;
			break;
		case Blocks::rightEndWater:
			col = 14;
			row = 0;
			break;
		case Blocks::singleWater:
			col = 15;
			row = 0;
			break;
		case Blocks::tlCornerWater1:
			col = 16;
			row = 0;
			break;
		case Blocks::trCornerWater1:
			col = 17;
			row = 0;
			break;
		case Blocks::topBottomWater:
			col = 18;
			row = 0;
			break;
		case Blocks::leftRightWater:
			col = 19;
			row = 0;
			break;
		case Blocks::tlCornerWater2:
			col = 20;
			row = 0;
			break;
		case Blocks::trCornerWater2:
			col = 21;
			row = 0;
			break;
		case Blocks::blCornerWater2:
			col = 22;
			row = 0;
			break;
		case Blocks::brCornerWater2:
			col = 23;
			row = 0;
			break;
		case Blocks::intersectWater1:
			col = 24;
			row = 0;
			break;
		case Blocks::intersectWater2:
			col = 25;
			row = 0;
			break;
		case Blocks::intersectWater3:
			col = 26;
			row = 0;
			break;
		case Blocks::intersectWater4:
			col = 27;
			row = 0;
			break;
		case Blocks::intersectWater5:
			col = 28;
			row = 0;
			break;
		case Blocks::intersectWater6:
			col = 29;
			row = 0;
			break;
		case Blocks::hay:
			col = 10;
			row = 2;
			break;
		case Blocks::hayBorder:
			col = 9;
			row = 2;
			break;
		case Blocks::apple:
			col = 15;
			row = 4;
			break;
		case Blocks::cherry:
			col = 14;
			row = 4;
			break;
		case Blocks::bees:
			col = 16;
			row = 4;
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

	for (int row{ 0 };row < g_Rows;++row)
	{
		for (int col{ 0 };col < g_Cols; ++col)
		{
			DrawTexture(g_DefaultThemeTexture, g_pGrid[row][col].destRect, g_pGrid[row][col].sourceRect);
			SetColor(g_BorderColor);
			DrawRect(g_pGrid[row][col].destRect);
		}
	}
}

void AnimateFrame(float elapsedSec)
{
	if (g_CurrentTime > g_FrameTime)
	{
		AnimateBlocks();
		if (g_IsPathFound)
		{
			AnimateHorse(g_HorseSourceRect, g_HappyHorseInitialCol);
		}
		else
		{
			AnimateHorse(g_HappyHorseSourceRect, g_HappyHorseInitialCol);
		}
		g_CurrentTime = 0.f;
	}
	AnimateWalls(elapsedSec);
	AnimateHay(elapsedSec);
}


void AddWall(float mouseX, float mouseY)
{

	int rowIndex{ -1 };
	int colIndex{ -1 };

	for (int row{ 0 };row < g_Rows;++row) {
		for (int col{ 0 };col < g_Cols;++col)
		{
			if (IsMouseInRect(g_pGrid[row][col].destRect, Point2f{ mouseX, mouseY })) {
				bool hasSpecialTile{g_pGrid[row][col].hasApple || g_pGrid[row][col].hasCherry || g_pGrid[row][col].hasBees};
				if (!g_pGrid[row][col].isWalkable || hasSpecialTile) {
					break;
				}
				rowIndex = row;
				colIndex = col;
				break;
			}
		}
	}
	if (rowIndex == g_HorseRow && colIndex == g_HorseCol) {
		return;
	}

	if (rowIndex == -1) {
		return;
	}

	for (int i{ 0 };i < g_AmtWalls;++i) {
		const int row{ g_pWallsArr[i].gridRow };
		const int col{ g_pWallsArr[i].gridCol };
		if (row == rowIndex && col == colIndex) {
			UpdateWall(g_pWallsArr[i], -1, -1);
			g_pGrid[rowIndex][colIndex].hasWall = false;
			break;
		}
		if (row == -1 && col == -1) {
			UpdateWall(g_pWallsArr[i], rowIndex, colIndex);
			g_pGrid[rowIndex][colIndex].hasWall = true;
			break;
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

	if (col >= g_Cols || row >= g_Rows || col < 0 || row < 0) {
		g_IsPathFound = true;
		return;
	};

	const Tile block{ g_pGrid[row][col] };
	if (block.wasVisited) {
		return;
	}
	g_pGrid[row][col].wasVisited = true;

	if (block.hasWall || !block.isWalkable) {
		return;
	}
	

	Dfs(row,col-1);
	Dfs(row + 1, col);
	Dfs(row - 1, col);
	Dfs(row, col + 1);
}

#pragma region DrawFunctions
 void DrawHorse()
 {
 	const float horseScale{5.f};
 	Rectf destRect = g_pGrid[g_HorseRow][g_HorseCol].destRect;
 	destRect.width += horseScale;
 	destRect.height += horseScale;



	if (g_IsPathFound)
	{
		DrawTexture(g_DefaultThemeTexture, destRect, g_HorseSourceRect);
	}
	else
	{
		DrawTexture(g_DefaultThemeTexture, destRect, g_HappyHorseSourceRect);
	}
 }

void DrawWalls()
{
	SelectionSortWalls();
	for (int i{ 0 };i < g_AmtWalls;++i) {
		const Rectf wallSourceRect{
			g_TextureBlockWidth * g_pWallsArr[i].frames,
			g_TextureBlockHeight * 4.f,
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
		destRect.top -= destRect.height * 0.5f;
		destRect.height *= 1.5f;

		if (g_pGrid[rowIndex][colIndex].hasWall) {
			DrawTexture(g_DefaultThemeTexture, destRect, wallSourceRect);
		}
	}
}

void DrawHay()
{
	int hayIndex{0};
	for (int row{ 0 };row < g_Rows;++row)
	{
		for (int col{ 0 };col < g_Cols; ++col)
		{
			if (g_pGrid[row][col].wasVisited)
			{
				bool hasSpecialTile{g_pGrid[row][col].hasApple || g_pGrid[row][col].hasCherry || g_pGrid[row][col].hasBees};

				if (hasSpecialTile) {
					continue;
				}

				
				if (row + 1 >= g_Rows || row - 1 < 0 || col + 1 >= g_Cols || col - 1 < 0) {
					continue;
				}

				const bool blocksVisited = {
					g_pGrid[row + 1][col].wasVisited
					&&
					g_pGrid[row][col + 1].wasVisited
					&&
					g_pGrid[row-1][col].wasVisited
					&&
					g_pGrid[row][col-1].wasVisited
				};

				if (g_pGrid[row][col].isWalkable) {
					g_pHayArr[hayIndex] = g_pGrid[row][col].destRect;
					++hayIndex;
				}
				else if (!g_pGrid[row][col].isWalkable && blocksVisited) {
					DrawTexture(g_DefaultThemeTexture, g_pGrid[row][col].destRect, GetBlockSourceRect(hyb));
				}

			}
		}
	}
	g_HaySize = hayIndex;
	for (int i{ 0 };i < g_HaySize;++i)
	{
		DrawTexture(g_DefaultThemeTexture, g_pHayArr[i], g_HaySourceRect);
	}
}

#pragma endregion

#pragma region AnimationFunctions
void AnimateHorse(Rectf& horseRect, int horseInitialCol)
{
	if (g_IsPathFound)
	{
		horseInitialCol = g_HorseInitialCol;
		horseRect = g_HorseSourceRect;
	}
	else
	{
		horseInitialCol = g_HappyHorseInitialCol;
		horseRect = g_HappyHorseSourceRect;
	}

	const float maxLeft{ g_TextureBlockWidth * (horseInitialCol +1)};
	if (horseRect.left < maxLeft) {
		horseRect.left += horseRect.width;
	}
	else {
		horseRect.left -= horseRect.width;
	}
}


void AnimateWalls(float elapsedSec)
{
	for (int i{ 0 };i < g_AmtWalls;++i) {
		Wall wall{ g_pWallsArr[i] };

		g_pWallsArr[i].time += elapsedSec;

		if (wall.frames >= wall.maxFrames) {
			continue;
		}
		if (wall.time >= wall.frameTime) {
			++g_pWallsArr[i].frames;
		}
	}
}

void DrawButton(Button& button)
{
	const float width{ button.texture.width*2.f};
	const float height{ button.texture.height *1.5f };

	button.rect.left = button.position.x - width / 2 + button.texture.width / 2;
	button.rect.top = button.position.y - height / 2 + button.texture.height / 2;
	button.rect.width = width;
	button.rect.height = height;

	Color4f color{ button.RectColor };
	if (!button.isActive) {
		color.a = 0.5f;
	}

	SetColor(color);
	FillRect(button.rect);
	DrawTexture(button.texture, button.position);

}

void DrawScore()
{
	const Color4f textColor{1.f,1.f,1.f,1.f};
	DeleteTexture(g_ScoreTextTexture);
	UploadText("Score: " + std::to_string(g_Score), 18, g_ScoreTextTexture, textColor);

	const Point2f position{ g_GridBorder.left+ g_GridBorder.width, g_GridBorder.top+ g_GridBorder.height + 20.f};
	DrawTexture(g_ScoreTextTexture, position);
	
}

void DrawTextAndBtns()
{
	const float btnsMargin{ 50.f };

	g_SubmitButton.position = Point2f
	{
		g_GridBorder.left + g_GridBorder.width / 2 + btnsMargin,
		g_GridBorder.top + g_GridBorder.height + btnsMargin
	};

	g_ResetButton.position = Point2f
	{
		g_GridBorder.left + g_GridBorder.width / 2 - btnsMargin,
		g_GridBorder.top + g_GridBorder.height + btnsMargin
	};

	DrawButton(
		g_SubmitButton
	);
	DrawButton(
		g_ResetButton
	);

	DrawTexture(g_TitleText.texture, g_TitleText.position);

	DrawScore();

	DrawWallsText();
	DrawPrevAndNext();
}

void DrawPrevAndNext()
{
	DrawTexture(g_PrevButton.texture, g_PrevButton.position);
	DrawTexture(g_NextButton.texture, g_NextButton.position);
}

void ButtonHover(Button& button, Point2f mousePos)
{
	if (!button.isActive) {
		return;
	}

	Color4f defaultColor{ 1.f,1.f,1.f,1.f };
	Color4f hoverColor{ 0.90f,0.73f,0.03f,1.f };

	if (IsMouseInRect(button.rect, mousePos)) {
		button.RectColor = hoverColor;
	}
	else {
		button.RectColor = defaultColor;
	}
}

void UpdateScore()
{
	int score{0};
	for (int row{ 0 };row < g_Rows; ++row) {
		for (int col{ 0 };col < g_Cols; ++col) {
			if (g_pGrid[row][col].wasVisited && g_pGrid[row][col].isWalkable && !g_pGrid[row][col].hasWall)
			{
				++score;
				continue;
			}
			if (g_pGrid[row][col].hasApple)
			{
				score += 10;
			}
			if (g_pGrid[row][col].hasCherry)
			{
				score += 3;
			}
			if (g_pGrid[row][col].hasBees)
			{
				score -= 5;
			}
		}
	}
	g_Score = score;
}

void UploadTexts()
{
	Color4f black{ 0.f,0.f,0.f,1.f };
	Color4f white{ 1.f,1.f,1.f,1.f };
	Color4f gray{ 1.f,1.f,1.f,0.8f };
	const int defaultFontSize{18};
	const int defaultSmallFontSize{16};
	const int scoreFontSize{30};
	const int titleFontSize{30};

	UploadText("Submit", defaultFontSize,g_SubmitButton.texture, black);
	UploadText("Reset", defaultFontSize, g_ResetButton.texture, black);
	UploadText("Score: 0", defaultFontSize, g_ScoreTextTexture, white);
	UploadText("Walls: " + std::to_string(0) + "/" + std::to_string(g_AmtWalls), 18, g_WallsTextTexture, white);
	UploadText("< Prev", defaultSmallFontSize, g_PrevButton.texture, gray);
	UploadText("enclose.horse", titleFontSize, g_TitleText.texture, white);
	UploadText("Next >", defaultSmallFontSize, g_NextButton.texture, gray);
	UploadText("YOUR SCORE", scoreFontSize, g_ResultWindowYourScoreText, black);
	UploadText("0", scoreFontSize, g_ResultWindowScoreText, black);
	UploadText("x", 40, g_ResultWindowCloseText, white);
	UploadText("optimal score", defaultSmallFontSize, g_ResultWindowOptimalScoreText, black);
	UploadText("0", scoreFontSize, g_ResultWindowOptimalScore, black);

	g_SubmitButton.isActive = false;

	const float marginY{ 30.f };
	const float marginX{ 40.f };
	g_PrevButton.position = Point2f{ g_GridBorder.left,g_GridBorder.top - marginY };
	g_TitleText.position = Point2f{(g_GridBorder.left + g_GridBorder.width)/2 ,g_GridBorder.top - 2*marginY};
	g_NextButton.position = Point2f{ g_GridBorder.left + g_GridBorder.width - marginX,g_GridBorder.top - marginY };
	g_TitleText.position = Point2f{g_GridBorder.left + g_GridBorder.width / 2.f - g_TitleText.texture.width / 2.f, g_GridBorder.top - g_TitleText.texture.height - marginY};
}

void UploadText(std::string text, int fontSize, utils::Texture& texture, Color4f textColor)
{
	const std::string fontPath{ "./Schoolbell-Regular.ttf" };
	bool hasLoaded{
	TextureFromString
		(
			text,
			fontPath,
			fontSize,
			textColor,
			texture
		)
	};

	if (!hasLoaded) {
		std::cout << "Failed to load font: " << fontPath << "\n";
	}
}

int CountWalls()
{
	int count{g_AmtWalls};
	for (int i{ 0 };i < g_AmtWalls;++i) {
		if (g_pWallsArr[i].gridRow > -1) {
			--count;
		}
	}
	return count;
}

void DrawWallsText()
{
	const Color4f textColor{ 1.f,1.f,1.f,1.f };
	const std::string text{"Walls: " + std::to_string(CountWalls()) + "/" + std::to_string(g_AmtWalls)};
	DeleteTexture(g_WallsTextTexture);
	UploadText(text, 18, g_WallsTextTexture, textColor);

	const Point2f position{ g_GridBorder.left, g_GridBorder.top + g_GridBorder.height + 20.f };
	DrawTexture(g_WallsTextTexture, position);
}

void DeleteText()
{
	DeleteTexture(g_SubmitButton.texture);
	DeleteTexture(g_ResetButton.texture);
	DeleteTexture(g_ScoreTextTexture);
	DeleteTexture(g_WallsTextTexture);
	DeleteTexture(g_PrevButton.texture);
	DeleteTexture(g_TitleText.texture);
	DeleteTexture(g_NextButton.texture);
	DeleteTexture(g_ResultWindowYourScoreText);
	DeleteTexture(g_ResultWindowScoreText);
	DeleteTexture(g_ResultWindowCloseText);
	DeleteTexture(g_ResultWindowOptimalScoreText);
	DeleteTexture(g_ResultWindowOptimalScore);
}

void ClickPrevOrNext(Point2f mousePos)
{
	const Rectf prevRect{ g_PrevButton.position.x,g_PrevButton.position.y, g_PrevButton.texture.width, g_PrevButton.texture.height };
	const Rectf nextRect{ g_NextButton.position.x,g_NextButton.position.y, g_NextButton.texture.width, g_NextButton.texture.height };
	if (IsMouseInRect(prevRect,mousePos)) {
		if (g_Level-1 < 1) {
			return;
		}
		--g_Level;

		LoadLevel(g_Level);
	}
	if (IsMouseInRect(nextRect, mousePos)) {
		if (g_Level + 1 > g_LevelCount) {
			return;
		}
		++g_Level;
		LoadLevel(g_Level);
	}

}

void ClickTitle(Point2f mousePos)
{
	const Rectf titleRect{ g_TitleText.position.x,g_TitleText.position.y, g_TitleText.texture.width, g_TitleText.texture.height };
	if (IsMouseInRect(titleRect,mousePos)) {
		g_Level = 0;
		LoadLevel(g_Level);
	}
}

void ClickReset(Point2f mousePos)
{
	if (!IsMouseInRect(g_ResetButton.rect, mousePos)) {
		return;
	}
	for (int i{ 0 };i < g_AmtWalls;++i) {
		g_pWallsArr[i].gridRow = -1;
		g_pWallsArr[i].gridCol = -1;
	}

	g_IsPathFound = true;
	
	for (int row{ 0 };row < g_Rows;++row) {
		for (int col{ 0 };col < g_Cols;++col) {
			g_pGrid[row][col].hasWall = false;

		}
	}

	g_Score = 0;
}

void ClickSubmit(Point2f mousePos)
{
	if (!IsMouseInRect(g_SubmitButton.rect, mousePos) || g_IsPathFound) {
		return;
	}
	g_IsSubmitted = true;
}

void UpdatePath()
{
	for (int row{ 0 };row < g_Rows;++row) {
		for (int col{ 0 };col < g_Cols;++col) {
			g_pGrid[row][col].wasVisited = false;

		}
	}

	g_IsPathFound = false;
	Dfs(g_HorseRow, g_HorseCol);
	g_Score = 0;

	if (!g_IsPathFound) {
		UpdateScore();
		g_SubmitButton.isActive = true;
	}
	else {
		g_SubmitButton.isActive = false;
	}
}

void ChangeWallsAndHorsePos(int horseRow, int horseCol, int amtWalls, int optimalScore)
{
	if (g_pWallsArr != nullptr)
	{
		delete[] g_pWallsArr;
	}
	g_OptimalScore = optimalScore;

	g_AmtWalls = amtWalls;
	g_pWallsArr = new Wall[g_AmtWalls];
	g_HorseCol = horseCol;
	g_HorseRow = horseRow;

	if (g_pHayArr != nullptr) {
		delete[] g_pHayArr;
	}
	g_pHayArr = new Rectf[g_Rows * g_Cols];
	g_HaySourceRect = GetBlockSourceRect(hay);
}

void UpdateWall(Wall& wall, int row, int col)
{
	const int wallStartFrame{ 0 };

	wall.gridCol = col;
	wall.gridRow = row;
	wall.frames = wallStartFrame;
	wall.time = 0;
}

void AnimateBlocks()
{
	for (int row{ 0 };row < g_Rows;++row)
	{
		for (int col{ 0 };col < g_Cols;++col) {
			if (g_pGrid[row][col].hasWall) {
				continue;
			}

			if (g_pGrid[row][col].sourceRect.top == g_pGrid[row][col].rowAnim * g_TextureBlockHeight)
			{
				g_pGrid[row][col].sourceRect.top = (g_pGrid[row][col].rowAnim + 1) * g_TextureBlockHeight;
			}
			else
			{
				g_pGrid[row][col].sourceRect.top = g_pGrid[row][col].rowAnim * g_TextureBlockHeight;
			}
		}
	}
}

void SelectionSortWalls()
{
	for (int i{ 0 };i < g_AmtWalls;++i) {
		if (g_pWallsArr[i].gridRow == -1) {
			break;
		}
		for (int j{ i + 1 };j < g_AmtWalls;j++) {
			if (g_pWallsArr[j].gridRow == -1) {
				break;
			}

			if (g_pWallsArr[i].gridRow > g_pWallsArr[j].gridRow) {
				const Wall helper{g_pWallsArr[i]};
				g_pWallsArr[i] = g_pWallsArr[j];
				g_pWallsArr[j] = helper;
			}
		}
	}
}

void DrawResultWindow()
{
	if (!g_IsSubmitted) {
		return;
	}
	SetColor(0.f, 0.f, 0.f, 0.3f);
	const float width{400.f};
	const float height{500.f};
	const Color4f blackColor{ 0.f,0.f,0.f,1.f };
	FillRect(0, 0, g_WindowWidth, g_WindowHeight);
	SetColor(1.f, 1.f, 1.f, 1.f);
	FillRect(g_CenterPos.x - width/2, g_CenterPos.y-height/2, width, height);

	const Point2f yourScoreTextPosition{g_CenterPos.x- g_ResultWindowYourScoreText.width/2, g_CenterPos.y - height/4};
	DrawTexture(g_ResultWindowYourScoreText, yourScoreTextPosition);

	UploadText(std::to_string(g_Score), 52, g_ResultWindowScoreText, blackColor);
	const Point2f scoreTextPosition{ g_CenterPos.x-g_ResultWindowScoreText.width/2, g_CenterPos.y - height / 5};
	DrawTexture(g_ResultWindowScoreText, scoreTextPosition);

	const float marginY{ 50.f };
	g_ResultWindowClosePosition.x = g_CenterPos.x + width/2;
	g_ResultWindowClosePosition.y = g_CenterPos.y - height/2 - marginY;
	DrawTexture(g_ResultWindowCloseText, g_ResultWindowClosePosition);

	const Point2f optimalScoreTextPosition{ g_CenterPos.x - g_ResultWindowOptimalScoreText.width / 2, g_CenterPos.y + marginY };
	DrawTexture(g_ResultWindowOptimalScoreText, optimalScoreTextPosition);


	UploadText(std::to_string(g_OptimalScore), 24, g_ResultWindowOptimalScore, blackColor);
	const Point2f optimalScorePosition{ g_CenterPos.x - g_ResultWindowOptimalScore.width / 2, g_CenterPos.y + marginY*1.8f };
	DrawTexture(g_ResultWindowOptimalScore, optimalScorePosition);

}
void AnimateHay(float elapsedSec)
{
	float frameTime{0.09f};
	const int hayMaxFrame{17};
	const int grownHayFrame{14};

	g_HayTime += elapsedSec;
	if (g_HaySourceRect.left >= grownHayFrame * g_TextureBlockWidth) {
		frameTime = 0.5f;
	}

	if (g_HayTime < frameTime) {
		return;
	}

	g_HaySourceRect.left += g_TextureBlockWidth;
	if (g_HaySourceRect.left >= hayMaxFrame * g_TextureBlockWidth) {
		g_HaySourceRect.left = g_TextureBlockWidth * grownHayFrame;
	}
	g_HayTime = 0;
}
#pragma endregion