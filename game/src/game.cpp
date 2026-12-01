#include "game.h"
#include "iostream"
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitSprites();
	g_TextureBlockWidth = g_DefaultThemeTexture.width / g_TextureCols;
	g_TextureBlockHeight = g_DefaultThemeTexture.height / g_TextureRows;
	InitGridArr();


}

// Draw your game objects here.
void Draw()
{
	
	ClearBackground(); // Clear the background with a default color
	DrawGrid();
	DrawRect(g_MainGridRect);
	DrawHorse();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	g_CurrentTime += elapsedSec;
	UpdateFrame();
}

// Delete textures and free other resources here.
void End()
{
	DeleteSprites();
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
	//g_EmptyBlock.position = Point2f{ g_WindowWidth / 2, g_WindowHeight / 2 };
	//g_EmptyBlock.cols = 1;
	//g_EmptyBlock.texture = g_DefaultThemeTexture;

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

	const float scale{ g_GridWidth / g_Cols};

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
			g_GridArr[GetIndex(row, col, g_Cols)].destRect = Rectf{g_MainGridRect.left + col*scale, g_MainGridRect.top + row*scale, scale, scale};
		}
	}
}

void DrawGrid()
{

	for (int i{ 0 };i < g_GridArrSize;++i) {
		DrawTexture(g_GridArr[i].texture, g_GridArr[i].destRect, g_GridArr[i].sourceRect);
		SetColor(1.f, 1.f, 1.f, 0.1f);
		DrawRect(g_GridArr[i].destRect.left, g_GridArr[i].destRect.top, g_GridArr[i].destRect.width, g_GridArr[i].destRect.height);
	}
}

void UpdateFrame()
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
void DrawHorse()
{
	const Rectf horseSourceRect{
		g_TextureBlockWidth*27,
		g_TextureBlockHeight*2.f,
		g_TextureBlockWidth*2.f,
		g_TextureBlockHeight*2.f
	};
	const Rectf happyHorseSourceRect{
		g_TextureBlockWidth*21,
		g_TextureBlockHeight*3,
		g_TextureBlockWidth*2.f,
		g_TextureBlockHeight*2.f
	};

	int horseRow{10};
	int horseCol{10};
	int horseIndex{horseRow*horseCol};

	DrawTexture(g_GridArr[horseIndex].texture, g_GridArr[horseIndex].destRect, horseSourceRect);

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
#pragma endregion