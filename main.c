// gives program stdout access
//#define SDL_MAIN_HANDLED
#define SCREEN_W 350
#define SCREEN_H 240

int frame_counter;

#include "./lib/core.c"
#include "./fcl/core.c"
#include "./nes/core.c"
#include "./emu/core.c"

void core_init() {
	fcl_init();
	//audio_init(32000, 2, 1024, AUDIO_F32SYS, &audio_callback);
	window_state_set_filename("snw");
	window_init("SteamNES");
	window_ontop_set_true(window);
	dpipe_init("main.c");
	fvc_init(SCREEN_W, SCREEN_H);
	alert_init();

	char_load_font(fvc_renderer, emu_font);
	char_set_color(0xffffffff);
	debug_out(1, "%d %8X", emu_yellow, emu_pal[emu_yellow]);
	//font_init();
	//grafx_init();
	//map_grafx_init();
	//state_controller_init();
	//printf("init\n");
}


int main(int argc, char* args[]) {

	debug_output_target = all;
	debug_level = 4;
	debug_out(1, "SteamNES");

	core_init();
	frame_set_fps(60);
	
	int error = rom_load("game_rom.nes");
	alert_new("game_rom.nes");
	if (error) {
		debug_out(0, "failed to load or identify rom file");
		return 0;
	}

	mbu_init();
	mbu_start();

	while (fcl_running && nes_running) {
		SDL_SetRenderTarget(fvc_renderer, fvc_texture);
		// process frame
		mbu_frame();
		// output frame
		emu_frame();

		dpipe_update();
		frame_counter++;
		frame_wait_next();
		//debug_out(3, "%x %x", cpu_addr[0x400a], cpu_addr[0x400b] & 0x7);
		fcl_update();
		if (keys[SDL_SCANCODE_ESCAPE]) fcl_shutdown();

		// xxx this should be elsewhere?
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			fcl_pollevent(event);
			// drag'n'drop file
			if (event.type == SDL_DROPFILE) {
				alert_new((char *)basename(strdup(event.drop.file)));
				error = rom_load(event.drop.file);
				if (error) {
					debug_out(0, "failed to load or identify rom file");
					return 0;
				}
				mbu_init();
				mbu_start();
				window_focus();
			}
			if (event.type == SDL_QUIT) fcl_shutdown();
		}

	} 
	if (controller) SDL_GameControllerClose(controller);
	fcl_quit();
	return 0;
}
