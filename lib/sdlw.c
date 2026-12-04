

SDL_Color sdl_color_32(uint32_t c) {
	return (SDL_Color) { c >> 24, (c >> 16) & 0xff, (c >> 8) & 0xff, c & 0xff };
}

void sdl_color_set_32(SDL_Renderer * renderer, uint32_t i) {
	SDL_Color c = sdl_color_32(i);
	SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
}

void sdl_color_set_clear(SDL_Renderer * renderer) {
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
}

SDL_Texture * sdl_texture_create(SDL_Renderer * renderer, int w, int h) {
        return SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, w, h);
}

void sdl_texture_mod(SDL_Texture * texture, uint32_t i) {
	SDL_Color c = sdl_color_32(i);
	SDL_SetTextureColorMod(texture, c.r, c.g, c.b);
}
