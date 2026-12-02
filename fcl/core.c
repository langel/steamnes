#include <SDL.h>

SDL_Event fcl_event;
int fcl_running;

#include "./util/core.c"

#include "./audio.c"
#include "./window.c"
#include "./frame.c"
#include "./keyboard.c"
#include "./mouse.c"

#include "./fac.c"
#include "./fvc.c"


void fcl_init() {
	keyboard_init();
	mouse_init();
	SDL_Init(SDL_INIT_EVERYTHING);
	fcl_running = 1;
}

void fcl_shutdown() {
	fcl_running = 0;
	dpipe_kill++;
}

void fcl_pollevent(SDL_Event event) {
	window_event(event);
	mouse_event(event);
}

void fcl_update() {
	fvc_frame_next();
	keyboard_update();
	mouse_update();
	window_update();
	dpipe_update();
}

void fcl_quit() {
	SDL_Quit();
	dpipe_quit();
}
