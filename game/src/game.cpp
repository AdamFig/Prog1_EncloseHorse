#include "game.h"
#include <iostream>
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	

	InitTiles();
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
	

	InitGridArr();
	AddBlock(Blocks::bottomLeftWave, 0, GetIndex(10,5,g_Cols), false);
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
	//if (key == SDLK_r) {
	//	g_IsHorseClosed = !g_IsHorseClosed;

	//	
	//}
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
void InitTiles()
{
	std::string defaultThemePath{"./enclose_horse_default.png"};
	UploadTexture(defaultThemePath, g_DefaultThemeTexture);

}

void Deletions()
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
#pragma endregion

#pragma region GridCalculations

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
			g_GridArr[GetIndex(row, col, g_Cols)].destRect = Rectf{g_GridBorder.left + col* scaleWidth, g_GridBorder.top + row* scaleHeight, scaleWidth, scaleHeight };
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

	if (g_IsPathFound)
	{
		DrawTexture(g_GridArr[horseIndex].texture, destRect, g_HorseSourceRect);
	}
	else
	{
		DrawTexture(g_GridArr[horseIndex].texture, destRect, g_HappyHorseSourceRect);
	}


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

	if (isWalkable)
	{
		Tile block{
			g_DefaultThemeTexture,
			destRect,
			sourceRect,
			false
		};
	}
	else
	{
		Tile block{
			g_DefaultThemeTexture,
			destRect,
			sourceRect,
			true
		};
	}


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
	float animationSpeed{0.1f};

	for (int i{ 0 };i < g_WallArrSize;++i) {
		Wall wall{ g_WallsArr[i] };
		if (wall.gridArrIndex == -1) {
			continue;
		}
		g_WallsArr[i].time += elapsedSec * animationSpeed;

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

#pragma endregion