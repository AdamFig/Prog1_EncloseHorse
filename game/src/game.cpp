#include "game.h"
#include "iostream"
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	

	InitSprites();
	UploadTexts();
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
	

	InitGridArr();
	AddBlock(Blocks::bottomLeftWave, 0, GetIndex(10,5,g_Cols));
}

// Draw your game objects here.
void Draw()
{
	
	ClearBackground(0.13f, 0.42f, 0.24f); // Clear the background with a default color
	DrawGrid();
	if (!g_IsPathFound) {
		DrawHay();
	}
	DrawRect(g_MainGridRect);
	
	DrawHorse();
	DrawWalls();
	DrawTextAndBtns();
	
	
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
	DeleteSprites();
	DeleteText();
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
	//if (key == SDLK_r) {
	//	g_IsHorseClosed = !g_IsHorseClosed;

	//	
	//}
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
		UpdateLogic(mousePos);


		ResetWalls(mousePos);
		ClickPrev(mousePos);
	}
}



#pragma endregion inputHandling

#pragma region myFunctionDefinitions
int RandomNumber (const int min, const int max)
{
	return std::rand() % (max - min + 1) + min;
}

void InitSprites()
{
	std::string defaultThemePath{"./enclose_horse_default.png"};
	UploadTexture(defaultThemePath, g_DefaultThemeTexture);

}

void DeleteSprites()
{
	DeleteTexture(g_DefaultThemeTexture);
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

void InitGridArr()
{
	const Rectf emptyBlockSourceRect{
		0,
		0,
		g_TextureBlockWidth,
		g_TextureBlockHeight
	};
	const Rectf grassBlockSourceRect{
		g_TextureBlockWidth,
		0,
		g_TextureBlockWidth,
		g_TextureBlockHeight
	};
	const Rectf flowerBlockSourceRect{
		g_TextureBlockWidth*27,
		0,
		g_TextureBlockWidth,
		g_TextureBlockHeight
	};

	const float scaleWidth{ g_GridWidth / g_Cols};
	const float scaleHeight{ g_GridHeight / g_Cols };

	for (int row{ 0 };row < g_Cols;++row) {
		for (int col{ 0 };col < g_Cols; ++col) {

			Rectf sourceRect{emptyBlockSourceRect};

			if (RandomNumber(1, 10) == 10)
			{
				sourceRect = grassBlockSourceRect;
			}
			if (RandomNumber(1, 10) == 5)
			{
				sourceRect = flowerBlockSourceRect;
			}

			g_GridArr[GetIndex(row, col, g_Cols)].texture = g_DefaultThemeTexture;
			g_GridArr[GetIndex(row, col, g_Cols)].sourceRect = sourceRect;
			g_GridArr[GetIndex(row, col, g_Cols)].destRect = Rectf{g_MainGridRect.left + col* scaleWidth, g_MainGridRect.top + row* scaleHeight, scaleWidth, scaleHeight };
		}
	}
}

void DrawGrid()
{
	
	for (int i{ 0 };i < g_GridArrSize;++i) {
		DrawTexture(g_GridArr[i].texture, g_GridArr[i].destRect, g_GridArr[i].sourceRect);
		SetColor(g_BorderColor);
		DrawRect(g_GridArr[i].destRect);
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

}
void DrawHorse()
{
	

	
	//const Rectf happyHorseSourceRect{
	//	g_TextureBlockWidth*21,
	//	g_TextureBlockHeight*3,
	//	g_TextureBlockWidth*2.f,
	//	g_TextureBlockHeight*2.f
	//};

	int horseRow{10};
	int horseCol{10};
	int horseIndex{GetIndex(horseRow, horseCol, g_Cols)};
	
	const float horseScale{5.f};
	Rectf destRect = g_GridArr[horseIndex].destRect;
	destRect.width += horseScale;
	destRect.height += horseScale;



	DrawTexture(g_GridArr[horseIndex].texture, destRect, g_HorseSourceRect);

}



void UpdateHorse()
{
	if (g_CurrentTime > g_FrameTime)
	{
		for (int i{ 0 };i < g_GridArrSize;++i)
		{
			if (g_GridArr[i].sourceRect.top == 0.f)
			{
				g_GridArr[i].sourceRect.top = g_TextureBlockHeight;
			}
			else
			{
				g_GridArr[i].sourceRect.top = 0.f;
			}
		}
		g_CurrentTime = 0.f;
	}
}


void AddBlock(Blocks colSrc, int rowSrc, int index)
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




	Sprite block{
		g_DefaultThemeTexture,
		destRect,
		sourceRect,
		true
	};
	g_GridArr[index] = block;
}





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

void AddWall(float mouseX, float mouseY)
{
	

	const Rectf defaultGrassSourceRect{
		0,
		0,
		g_TextureBlockWidth,
		g_TextureBlockHeight
	};

	int gridIndex{-1};
	for (int i{ 0 };i < g_GridArrSize;++i) {
		if (IsMouseInRect(g_GridArr[i].destRect, Point2f{ mouseX, mouseY })) {
			if (g_GridArr[i].hasBlock) {
				break;
			}
			
			gridIndex = i;

			break;
		}
	}

	if (gridIndex > -1) {
		for (int i{ 0 };i < g_WallArrSize;++i) {
			const int index{ g_WallsArr[i].gridArrIndex};


			if (index ==-1) {
				g_WallsArr[i].gridArrIndex = gridIndex;
				g_WallsArr[i].frames = 15;
				g_WallsArr[i].time = 0;
				g_GridArr[gridIndex].hasWall = true;


				break;
			}
			else if(index == gridIndex) {
				g_WallsArr[i].gridArrIndex = -1;
				g_WallsArr[i].frames = 15;
				g_WallsArr[i].time = 0;
				g_GridArr[gridIndex].hasWall = false;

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
	const Sprite block{ g_GridArr[index] };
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

void AnimateWalls(float elapsedSec)
{
	for (int i{ 0 };i < g_WallArrSize;++i) {
		Wall wall{ g_WallsArr[i] };
		if (wall.gridArrIndex == -1) {
			continue;
		}
		g_WallsArr[i].time += elapsedSec;

		if(wall.frames>=wall.maxFrames){
			continue;
		}
		if (wall.time >= wall.frameTime) {
			++g_WallsArr[i].frames;
		}
		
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

#pragma endregion