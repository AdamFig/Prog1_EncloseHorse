#include "game.h"
#include <iostream>
using namespace utils;
using namespace BlockCodes;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	


	UploadTexts();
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
	

	DrawTextAndBtns();
	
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
	DeleteText();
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
	if (e.button == SDL_BUTTON_LEFT) {
		Point2f mousePos{static_cast<float>(e.x), static_cast<float>(e.y)};


		ResetWalls(mousePos);
		ClickPrev(mousePos);
		for (int row{ 0 };row < g_Rows;++row) {
			for (int col{0};col<g_Cols;++col)
			{
				g_pGrid[row][col].wasVisited = false;
			}
		}

		AddWall(static_cast<float>(e.x), static_cast<float>(e.y));
		g_IsPathFound = false;
		Dfs(g_HorseRow, g_HorseCol);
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
	g_AmtWalls = 20;
	g_pWallsArr = new Wall[g_AmtWalls];
	g_HorseCol = 10;
	g_HorseRow = 10;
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
	//AnimateHay(elapsedSec);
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

	int rowIndex{ -1 };
	int colIndex{ -1 };

	for (int row{ 0 };row < g_Rows;++row) {
		for (int col{ 0 };col < g_Cols;++col)
		{
			if (IsMouseInRect(g_pGrid[row][col].destRect, Point2f{ mouseX, mouseY })) {
				if (!g_pGrid[row][col].isWalkable) {
					break;
				}
				rowIndex = row;
				colIndex = col;
				break;
			}
		}
	}


	const int wallStartFrame{ 15 };
	if (rowIndex == -1) {
		return;
	}

	for (int i{ 0 };i < g_AmtWalls;++i) {
		const int row{ g_pWallsArr[i].gridRow };
		const int col{ g_pWallsArr[i].gridCol };
		if (row == rowIndex && col== colIndex) {
			g_pGrid[rowIndex][colIndex].hasWall = false;
			g_pWallsArr[i].gridCol = -1;
			g_pWallsArr[i].gridRow = -1;
			g_pWallsArr[i].frames = wallStartFrame;
			g_pWallsArr[i].time = 0;
			break;
		}
		else if(row==-1 && col==-1){
			g_pGrid[rowIndex][colIndex].hasWall = true;
			g_pWallsArr[i].gridCol = colIndex;
			g_pWallsArr[i].gridRow = rowIndex;
			g_pWallsArr[i].frames = wallStartFrame;
			g_pWallsArr[i].time = 0;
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

	if (col >= g_Cols || row >= g_Rows || col <= 0 || row <= 0) {
		g_IsPathFound = true;
		return;
	};

	const Tile block{ g_pGrid[row][col] };
	if (block.wasVisited) {
		return;
	}
	
	if (block.hasWall || !block.isWalkable) {
		return;
	}
	
	g_pGrid[row][col].wasVisited = true;

	Dfs(row,col-1);
	Dfs(row + 1, col);
	Dfs(row - 1, col);
	Dfs(row, col + 1);
}

#pragma region DrawFunctions
 void DrawHorse()
 {
 	int horseRow{g_HorseRow};
 	int horseCol{g_HorseCol};

 	const float horseScale{5.f};
 	Rectf destRect = g_pGrid[horseRow][horseCol].destRect;
 	destRect.width += horseScale;
 	destRect.height += horseScale;



 	if (g_IsPathFound)
 	{
 		DrawTexture(g_pGrid[horseRow][horseCol].texture, destRect, g_HorseSourceRect);
 	}
 	else
 	{
 		DrawTexture(g_pGrid[horseRow][horseCol].texture, destRect, g_HappyHorseSourceRect);
 	}
 }

void DrawWalls()
{
	for (int i{ 0 };i < g_AmtWalls;++i) {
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

	
	for (int row{ 0 };row < g_Rows;++row)
	{
		for (int col{ 0 };col < g_Cols; ++col)
		{
			if (g_pGrid[row][col].wasVisited)
			{
				DrawTexture(g_DefaultThemeTexture, g_pGrid[row][col].destRect, haySourceRect);

	for (int i{ 0 };i < g_GridArrSize;++i) {
		if (g_Path[i]) {
			DrawTexture(g_DefaultThemeTexture, g_GridArr[i].destRect, haySourceRect);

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
	for (int i{ 0 };i < g_AmtWalls;++i) {
		Wall wall{ g_pWallsArr[i] };

		g_pWallsArr[i].time += elapsedSec;

		const int index{ g_WallsArr[i].gridArrIndex };
		

		Rectf destRect{ g_GridArr[index].destRect };
		destRect.top -= g_TextureBlockHeight;
		destRect.height += g_TextureBlockHeight;

		if (g_GridArr[index].hasWall) {
			DrawTexture(g_DefaultThemeTexture, destRect, wallSourceRect);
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

	SetColor(button.RectColor);
	FillRect(button.rect);
	DrawTexture(button.texture, button.position);

}

void DrawScore()
{
	const Color4f textColor{1.f,1.f,1.f,1.f};
	UploadText("Score: " + std::to_string(g_Score), 18, g_ScoreTextTexture, textColor);

	const Point2f position{g_MainGridRect.left+g_MainGridRect.width, g_MainGridRect.top+g_MainGridRect.height + 20.f};
	DrawTexture(g_ScoreTextTexture, position);
	
}

void DrawTextAndBtns()
{
	const float btnsMargin{ 50.f };

	g_SubmitButton.position = Point2f
	{
		g_MainGridRect.left + g_MainGridRect.width / 2 + btnsMargin,
		g_MainGridRect.top + g_MainGridRect.height + btnsMargin
	};

	g_ResetButton.position = Point2f
	{
		g_MainGridRect.left + g_MainGridRect.width / 2 - btnsMargin,
		g_MainGridRect.top + g_MainGridRect.height + btnsMargin
	};

	DrawButton(
		g_SubmitButton
	);
	DrawButton(
		g_ResetButton
	);

	DrawScore();

	DrawWallsText();
	DrawPrevAndNext();
}

void DrawPrevAndNext()
{
	const float marginY{30.f};
	const float marginX{40.f};
	
	DrawTexture(g_PrevButton.texture, Point2f{g_MainGridRect.left,g_MainGridRect.top-marginY});
	DrawTexture(g_NextButton.texture, Point2f{ g_MainGridRect.left+g_MainGridRect.width-marginX,g_MainGridRect.top - marginY });
}

void ButtonHover(Button& button, Point2f mousePos)
{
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
	for (int i{ 0 };i < g_GridArrSize;++i) {
		if (g_Path[i]) {
			++score;
		}
	}
	g_Score = score;
}

void UploadTexts()
{
	Color4f blackTextColor{ 0.f,0.f,0.f,1.f };
	Color4f whiteTextColor{ 1.f,1.f,1.f,1.f };
	Color4f grayTextColor{ 1.f,1.f,1.f,0.8f };

	UploadText("Submit", 18,g_SubmitButton.texture, blackTextColor);
	UploadText("Reset", 18, g_ResetButton.texture, blackTextColor);
	UploadText("Score: 0", 18, g_ScoreTextTexture, whiteTextColor);
	UploadText("Walls: " + std::to_string(CountWalls()) + "/" + std::to_string(g_WallArrSize), 18, g_WallsTextTexture, whiteTextColor);
	UploadText("< Prev", 16, g_PrevButton.texture, grayTextColor);
	UploadText("Next >", 16, g_NextButton.texture, grayTextColor);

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
	int count{0};
	for (int i{ 0 };i < g_WallArrSize;++i) {
		if (g_WallsArr[i].gridArrIndex != -1) {
			++count;
		}
	}
	return count;
}

void DrawWallsText()
{
	const Color4f textColor{ 1.f,1.f,1.f,1.f };
	const std::string text{"Walls: " + std::to_string(CountWalls()) + "/" + std::to_string(g_WallArrSize)};
	UploadText(text, 18, g_WallsTextTexture, textColor);

	const Point2f position{ g_MainGridRect.left, g_MainGridRect.top + g_MainGridRect.height + 20.f };
	DrawTexture(g_WallsTextTexture, position);
}

void DeleteText()
{
	DeleteTexture(g_SubmitButton.texture);
	DeleteTexture(g_ResetButton.texture);
	DeleteTexture(g_ScoreTextTexture);
	DeleteTexture(g_WallsTextTexture);
	DeleteTexture(g_PrevButton.texture);
	DeleteTexture(g_NextButton.texture);
}

void ClickPrev(Point2f mousePos)
{
	const Rectf rect{ g_PrevButton.position.x,g_PrevButton.position.y, g_PrevButton.texture.width, g_PrevButton.texture.height };
	if (IsMouseInRect(rect,mousePos)) {
		std::cout << "Prev clicked\n";
	}
}

void ResetWalls(Point2f mousePos)
{
	if (!IsMouseInRect(g_ResetButton.rect, mousePos)) {
		return;
	}
	for (int i{ 0 };i < g_WallArrSize;++i) {
		g_WallsArr[i].gridArrIndex = -1;
	}

	g_IsPathFound = true;
	
	for (int i{ 0 };i < g_GridArrSize;++i) {
		g_Path[i] = false;
		g_GridArr[i].hasWall = false;
	}

	g_Score = 0;
}

void UpdateLogic(Point2f mousePos)
{
	for (int i{ 0 };i < g_GridArrSize;++i) {
		g_Path[i] = false;
	}

	AddWall(mousePos.x, mousePos.y);
	g_IsPathFound = false;
	g_Score = 0;
	Dfs(GetIndex(10, 10, g_Cols));
	if (!g_IsPathFound) {
		UpdateScore();

	}
	else {
		g_Score = 0;
	}
}
		if (wall.frames >= wall.maxFrames) {
			continue;
		}
		if (wall.time >= wall.frameTime) {
			++g_pWallsArr[i].frames;
		}
	}
}


// TODO: Switch out the copied wall stuff for the new hay animations
//void AnimateHay(float elapsedSec)
//{
//	float animationSpeed{0.1f};
//
//	for (int i{ 0 };i < 20;++i) {
//		Hay hay{ g_HayArr[i] };
//		if (hay.gridArrIndex == -1) {
//			continue;
//		}
//		g_HayArr[i].time += elapsedSec * animationSpeed;
//
//		if(hay.frames >= hay.maxFrames){
//			continue;
//		}
//		if (hay.time >= hay.frameTime) {
//			++g_HayArr[i].frames;
//			g_HayArr[i].time = 0.f;
//		}
//	}
//}
#pragma endregion

#pragma endregion