int window_has_focus = 0;
int window_is_fullscreen = 0;

SDL_Rect window_rect;
SDL_Window * window;

// XXX WINDOW STATE - need a FCL State handler
void window_debug() {
	debug_out(3, "window position: %d x %d", window_rect.x, window_rect.y);
	debug_out(3, "window dimensions: %d x %d", window_rect.w, window_rect.h);
}

#define window_file_ext ".cfg"
char window_state_file[256];

void window_state_set_filename(char * filename) {
	// xxx should set complete path
	strcpy(window_state_file, filename);
}

void window_state_load() {
	// XXX somewhere needs to check pos/size is visible on system
	//int display_count = SDL_GetNumVideoDisplays(window);
	//int display_current = SDL_GetWindowDisplayIndex(window);
	//SDL_Rect display_bounds = SDL_GetDisplayBounds(display_current, display_bounds);
	char * path = str_new(256);
	snprintf(path, 256+4, "%s%s", window_state_file, window_file_ext);
	//printf("%s\n", path);
	struct stat buffer;
	if (stat(path, &buffer) != 0) {
		window_rect = (SDL_Rect) { 100, 100, 1024, 576 };
	}
	else {
		FILE * fp = fopen(path, "rb");
		fread(&window_rect, sizeof(struct SDL_Rect), 1, fp);
		fclose(fp);
	}
	window_debug();
	SDL_SetWindowSize(window, window_rect.w, window_rect.h);
	SDL_SetWindowPosition(window, window_rect.x, window_rect.y);
}

void window_state_save() {
	if (window_is_fullscreen) return;
	SDL_GetWindowPosition(window, &window_rect.x, &window_rect.y);
	mouse.window_x = window_rect.x;
	mouse.window_y = window_rect.y;
	// XXX struggling to remember window size
	SDL_GetRendererOutputSize(SDL_GetRenderer(window), &window_rect.w, &window_rect.h);
//	SDL_GetWindowSize(window, &window_rect.w, &window_rect.h);
	window_debug();
	char * path = str_new(256);
	snprintf(path, 256+4, "%s%s", window_state_file, window_file_ext);
	debug_out(3, "saving %s", path);
	FILE * fp = fopen(path, "wb");
	fwrite(&window_rect, sizeof(struct SDL_Rect), 1, fp);
	fclose(fp);
}


// HELPERS


void window_fullscreen_toggle() {
	uint32_t flags = SDL_GetWindowFlags(window);
	if (flags & SDL_WINDOW_FULLSCREEN_DESKTOP) {
		SDL_SetWindowFullscreen(window, 0);
		window_is_fullscreen = 0;
	} 
	else {
		SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
		window_is_fullscreen = 1;
	}
}

// from here : https://en.wikipedia.org/wiki/16:9_aspect_ratio#Common_resolutions
uint16_t fcl_window_common_widths[16] = { 256, 426, 640, 848, 854, 960, 1024, 1280, 1366, 1600, 1920, 2560, 3200, 3840, 5120, 7680 };
uint16_t fcl_window_common_heights[16] = { 144, 240, 360, 480, 480, 540, 576, 720, 768, 900, 1080, 1440, 1800, 2160, 2880, 4320 };
void fcl_window_set_position(int pos_x, int pos_y) {
	SDL_SetWindowPosition(window, pos_x, pos_y);
}

/*
void fcl_window_center() {
	int pos_x = fcl_window_display_bounds.x + (fcl_window_display_bounds.w - fcl_window_width) / 2;
	int pos_y = fcl_window_display_bounds.y + (fcl_window_display_bounds.h - fcl_window_height) / 2;
	fcl_window_set_position(pos_x, pos_y);
}
*/

// focus window
void window_focus() {
	// XXX seems to be confusion here
	SDL_SetWindowAlwaysOnTop(window, SDL_TRUE);
//	SDL_SetWindowAlwaysOnTop(window, SDL_FALSE);
	SDL_RaiseWindow(window);
}
// force window on top
void window_ontop_set_true(SDL_Window * window) {
	SDL_SetWindowAlwaysOnTop(window, SDL_TRUE);
}
// disable force window top
void window_ontop_set_false(SDL_Window * window) {
	SDL_SetWindowAlwaysOnTop(window, SDL_FALSE);
}


// CORE 

void window_init(char * name) {
	SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengl");
	// default window start size?
	window = SDL_CreateWindow(name, window_rect.x, window_rect.y, window_rect.w, window_rect.h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_SHOWN);
	window_state_load();
}

void window_event(SDL_Event event) {
	// window position & size changes
	if (event.type == SDL_WINDOWEVENT) {
		if (event.window.event == SDL_WINDOWEVENT_MOVED || event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
			window_state_save();
		}
	}
	// alt+enter fullscreen
	if (event.type == SDL_KEYDOWN) {
		if (event.key.keysym.sym == SDLK_RETURN && (event.key.keysym.mod & KMOD_ALT) && event.key.repeat == 0) {
			window_fullscreen_toggle();
		}
	}
}

void window_update() {
	int flags = SDL_GetWindowFlags(window);
	window_has_focus = flags & SDL_WINDOW_INPUT_FOCUS;
}
