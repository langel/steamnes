// XXX gonna try a string 8x8 pixel schema for now
// all char roms must have 256 characters

SDL_Texture * char_rom_texture;


void char_load_font(SDL_Renderer *renderer, unsigned char *char_array) {
	SDL_Texture * stashed_texture = SDL_GetRenderTarget(renderer);
	SDL_DestroyTexture(char_rom_texture);
	int data_length = 256 * 8;
	char_rom_texture = sdl_texture_create(renderer, data_length, 8);
	SDL_SetTextureBlendMode(char_rom_texture, SDL_BLENDMODE_BLEND);
	SDL_SetRenderTarget(renderer, char_rom_texture);
	sdl_color_set_clear(renderer);
	SDL_RenderClear(renderer);
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	for (int i = 0; i < data_length; i++) {
		unsigned char byte = char_array[i];
		unsigned char y = i % 8;
		for (unsigned char x = 0; x < 8; x++) {
			if ((1 << (7 - x)) & byte) {
				SDL_RenderDrawPoint(renderer, i - y + x, y);
			}
		}
	}
	SDL_SetRenderTarget(renderer, stashed_texture);
}

void char_set_color(uint32_t c) {
	sdl_texture_mod(char_rom_texture, c);
}

void char_bytes_to_texture(SDL_Renderer *renderer, SDL_Texture *target, const uint8_t *bytes, size_t len) {
	SDL_Texture *stashed_texture = SDL_GetRenderTarget(renderer);
	SDL_SetRenderTarget(renderer, target);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
	SDL_RenderClear(renderer);
	SDL_Rect src = { 0, 0, 8, 8 };
	SDL_Rect dest = { 0, 0, 8, 8 };
	for (int i = 0; i < len; i++) {
		src.x = bytes[i] * 8;
		SDL_RenderCopy(renderer, char_rom_texture, &src, &dest);
		dest.x += 8;
	}
	SDL_SetRenderTarget(renderer, stashed_texture);
}

void char_string_to_texture(SDL_Renderer *renderer, SDL_Texture *target, const char *string) {
	char_bytes_to_texture(renderer, target, (const uint8_t *)string, strlen(string));
}
