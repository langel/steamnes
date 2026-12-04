
SDL_Texture * alert_texture;

char alert_strings[SCREEN_H >> 3][SCREEN_W >> 8] = { 0 };

void alert_init() {
	alert_texture = sdl_texture_create(fvc_renderer, SCREEN_W, SCREEN_H);
	SDL_SetTextureBlendMode(alert_texture, SDL_BLENDMODE_BLEND);
}

void alert_new(const char *string) {
	strcpy(alert_strings[14], string);
}

void alert_render(SDL_Renderer * renderer) {
	char_set_color(emu_pal[emu_yellow]);
	sdl_color_set_clear(renderer);
	char_string_to_texture(renderer, alert_texture, "hellorld!");
}
