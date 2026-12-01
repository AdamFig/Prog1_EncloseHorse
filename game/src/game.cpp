#include "game.h"
#include "iostream"
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitSprites();
	InitGridArr();


}

// Draw your game objects here.
void Draw()
{
	
	ClearBackground(); // Clear the background with a default color
	//DrawGrid();
	DrawRect(g_MainGridRect);
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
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

}
void DrawEmptyBlockTexture(utils::Texture texture, Point2f position)
{
	const Rectf emptyBlockSourceRect{
		0,
		0,
		g_DefaultThemeTexture.width / g_TextureCols,
		g_DefaultThemeTexture.height / g_TextureRows
	};
	
	DrawTexture(texture, position, emptyBlockSourceRect);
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

	const float width{ g_DefaultThemeTexture.width / g_TextureCols };
	const float height{ g_DefaultThemeTexture.height / g_TextureRows };

	for (int row{ 0 };row < g_Cols;++row) {
		for (int col{ 0 };col < g_Cols; ++col) {

			g_GridArr[GetIndex(row, col, g_TextureCols)].texture = g_DefaultThemeTexture;
			g_GridArr[GetIndex(row, col, g_TextureCols)].position = Point2f{col*width, row*height};
		}
	}
}

void DrawGrid()
{
	const Rectf emptyBlockSourceRect{
		0,
		0,
		g_DefaultThemeTexture.width / g_TextureCols,
		g_DefaultThemeTexture.height / g_TextureRows
	};
	for (int i{ 0 };i < g_GridArrSize;++i) {
		DrawTexture(g_GridArr[i].texture, g_GridArr[i].position, emptyBlockSourceRect);
	}
}

#pragma endregion