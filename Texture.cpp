#include "Texture.h"

Texture::Texture()
{
	mTexture = nullptr;
	rect.x = 0;
	rect.y = 0;
	rect.w = 0;
	rect.h = 0;
	maskW = 0;
	maskH = 0;
}

Texture::~Texture()
{
	clean();
}

bool Texture::loadFromFile(std::string path, SDL_Renderer* screen)
{
	//giai phong texture cu truoc khi load texture moi (tranh leak)
	clean();

	SDL_Texture* newTexture = nullptr;
	SDL_Surface* loadedSurface = IMG_Load(path.c_str());
	if (loadedSurface != nullptr) {
		newTexture = SDL_CreateTextureFromSurface(screen, loadedSurface);
		if (newTexture != nullptr) {
			rect.w = loadedSurface->w;
			rect.h = loadedSurface->h;
			buildAlphaMask(loadedSurface);
		}
		SDL_FreeSurface(loadedSurface);
	}
	else {
		printf("Unable to load %s: %s\n", path.c_str(), IMG_GetError());
	}
	mTexture = newTexture;
	return mTexture != nullptr;
}

void Texture::buildAlphaMask(SDL_Surface* surface)
{
	alphaMask.clear();
	maskW = 0;
	maskH = 0;

	//chuyen ve dinh dang RGBA de doc kenh alpha
	SDL_Surface* converted = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGBA32, 0);
	if (converted == nullptr) {
		return;
	}

	SDL_LockSurface(converted);
	maskW = converted->w;
	maskH = converted->h;
	alphaMask.resize(maskW * maskH);
	for (int y = 0; y < maskH; y++) {
		const Uint8* row = (const Uint8*)converted->pixels + y * converted->pitch;
		for (int x = 0; x < maskW; x++) {
			Uint8 alpha = row[x * 4 + 3];
			alphaMask[y * maskW + x] = alpha > ALPHA_THRESHOLD ? 1 : 0;
		}
	}
	SDL_UnlockSurface(converted);
	SDL_FreeSurface(converted);
}

bool Texture::isOpaque(int x, int y) const
{
	if (x < 0 || y < 0 || x >= maskW || y >= maskH) {
		return false;
	}
	return alphaMask[y * maskW + x] != 0;
}

void Texture::render(SDL_Renderer* des, const SDL_Rect* clip)
{
	SDL_Rect renderQuad;
	renderQuad = { rect.x, rect.y, rect.w, rect.h };
	if (clip != nullptr) {
		renderQuad.w = clip->w;
		renderQuad.h = clip->h;
	}
	SDL_RenderCopy(des, mTexture, clip, &renderQuad);
}

void Texture::clean()
{
	if (mTexture != nullptr) {
		SDL_DestroyTexture(mTexture);
		mTexture = nullptr;
		rect.w = 0;
		rect.h = 0;
	}
	alphaMask.clear();
	maskW = 0;
	maskH = 0;
}