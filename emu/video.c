

void emu_frame() {
	// clear screen
	sdl_color_set_32(fvc_renderer, 0x07050aff);
	SDL_RenderClear(fvc_renderer);
	// nes emu main display
	SDL_UpdateTexture(ppu_dot_texture, NULL, ppu_dot_data, 256 * 4);
	SDL_RenderCopy(fvc_renderer, ppu_dot_texture, NULL, &(SDL_Rect) { 47, 0, 256, 240 });
	// debug palettes
	for (int i = 0; i < 32; i++) {
		int x = (i % 4) << 2;
		int y = (i >> 2) << 2;
		sdl_color_set_32(fvc_renderer, nes_pal[ppu_addr[0x3f00 + i] & 0x3f]);
		SDL_RenderFillRect(fvc_renderer, &(SDL_Rect) { x + 334, y, 4, 4 });
	}
	// alerts
	alert_render(fvc_renderer);
}
