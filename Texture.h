#pragma once

#include "GameConfig.h"

class Texture
{
public:
	Texture();
	virtual ~Texture();
	void SetRect(const int& x, const int& y) { rect.x = x; rect.y = y; }
	SDL_Rect getRect() const { return rect; }
	SDL_Texture* getObject() const { return mTexture; }
	virtual bool loadFromFile(std::string path, SDL_Renderer* screen);
	void render(SDL_Renderer* des, const SDL_Rect* clip = NULL);
	void clean();
	int getWidth() const { return rect.w; }
	int getHeight() const { return rect.h; }

	//kiem tra pixel (x, y) cua anh co mau hay trong suot (dung cho va cham pixel)
	bool isOpaque(int x, int y) const;

protected:
	SDL_Texture* mTexture;
	SDL_Rect rect;

	//mask alpha: 1 = pixel co mau, 0 = pixel trong suot
	std::vector<Uint8> alphaMask;
	int maskW;
	int maskH;

	void buildAlphaMask(SDL_Surface* surface);
};