
#define ALERT_MAX_COUNT 32
#define ALERT_ENTER_X 4.0f
#define ALERT_ENTER_Y ((float)SCREEN_H + 4.0f)
#define ALERT_TARGET_X 4.0f
#define ALERT_TARGET_Y ((float)SCREEN_H - 12.0f)
#define ALERT_STACK_Y 8.0f
#define ALERT_HOLD_FRAMES 180
#define ALERT_FADE_FRAMES 15
#define ALERT_APPROACH_FACTOR 0.2f

typedef enum alert_state {
	alert_state_enter,
	alert_state_hold,
	alert_state_fade,
} alert_state;

typedef struct alert_entry {
	int active;
	SDL_Texture *texture;
	float pos_x;
	float pos_y;
	float target_x;
	float target_y;
	int frame_age;
	uint8_t alpha;
	alert_state state;
	SDL_Rect dest;
} alert_entry;

alert_entry alerts[ALERT_MAX_COUNT] = { 0 };

void alert_init() {
	for (int i = 0; i < ALERT_MAX_COUNT; i++) {
		alerts[i].active = 0;
		alerts[i].texture = NULL;
	}
}

static void alert_release_slot(int index) {
	if (alerts[index].texture) {
		SDL_DestroyTexture(alerts[index].texture);
	}
	memset(&alerts[index], 0, sizeof(alert_entry));
}

static int alert_find_free_slot() {
	for (int i = 0; i < ALERT_MAX_COUNT; i++) {
		if (!alerts[i].active) return i;
	}
	return -1;
}

static void alert_compact_slots() {
	int write = 0;
	for (int read = 0; read < ALERT_MAX_COUNT; read++) {
		if (!alerts[read].active) continue;
		if (write != read) {
			alerts[write] = alerts[read];
			memset(&alerts[read], 0, sizeof(alert_entry));
		}
		write++;
	}
}

void alert_new(char* string, ...) {
	if (!string) return;

	char formatted[512];
	va_list args;
	va_start(args, string);
	vsnprintf(formatted, sizeof(formatted), string, args);
	va_end(args);
	string = formatted;

	int len = (int)strlen(string);
	if (len <= 0) return;

	for (int i = 0; i < ALERT_MAX_COUNT; i++) {
		if (alerts[i].active) {
			alerts[i].target_y -= ALERT_STACK_Y;
		}
	}

	int slot = alert_find_free_slot();
	if (slot < 0) {
		alert_release_slot(0);
		alert_compact_slots();
		slot = alert_find_free_slot();
		if (slot < 0) return;
	}

	int w = len * 8;
	int h = 8;
	int tex_w = w + 1;
	int tex_h = h + 1;
	SDL_Texture *texture = sdl_texture_create(fvc_renderer, tex_w, tex_h);
	SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
	SDL_Texture *text_texture = sdl_texture_create(fvc_renderer, w, h);
	SDL_SetTextureBlendMode(text_texture, SDL_BLENDMODE_BLEND);
	SDL_Texture *stashed_texture = SDL_GetRenderTarget(fvc_renderer);

	// Render text once into a temp texture per color, then blit into the alert texture.
	char_set_color(emu_pal[emu_black]);
	char_string_to_texture(fvc_renderer, text_texture, string);
	SDL_SetRenderTarget(fvc_renderer, texture);
	SDL_SetRenderDrawColor(fvc_renderer, 0, 0, 0, 0);
	SDL_RenderClear(fvc_renderer);
	SDL_Rect dst = { 1, 1, w, h };
	SDL_RenderCopy(fvc_renderer, text_texture, NULL, &dst);

	char_set_color(emu_pal[emu_yellow]);
	char_string_to_texture(fvc_renderer, text_texture, string);
	dst.x = 0;
	dst.y = 0;
	SDL_RenderCopy(fvc_renderer, text_texture, NULL, &dst);
	SDL_SetRenderTarget(fvc_renderer, stashed_texture);
	SDL_DestroyTexture(text_texture);

	alerts[slot].active = 1;
	alerts[slot].texture = texture;
	alerts[slot].pos_x = ALERT_ENTER_X;
	alerts[slot].pos_y = ALERT_ENTER_Y;
	alerts[slot].target_x = ALERT_TARGET_X;
	alerts[slot].target_y = ALERT_TARGET_Y;
	alerts[slot].frame_age = 0;
	alerts[slot].alpha = 255;
	alerts[slot].state = alert_state_enter;
	alerts[slot].dest = (SDL_Rect) { (int)ALERT_ENTER_X, (int)ALERT_ENTER_Y, tex_w, tex_h };
}

static void alert_update_motion(alert_entry *entry) {
	float dx = entry->target_x - entry->pos_x;
	float dy = entry->target_y - entry->pos_y;
	entry->pos_x += dx * ALERT_APPROACH_FACTOR;
	entry->pos_y += dy * ALERT_APPROACH_FACTOR;

	if ((int)entry->pos_x == (int)entry->target_x) entry->pos_x = entry->target_x;
	if ((int)entry->pos_y == (int)entry->target_y) entry->pos_y = entry->target_y;

	entry->dest.x = (int)entry->pos_x;
	entry->dest.y = (int)entry->pos_y;
}

void alert_render(SDL_Renderer *renderer) {
	for (int i = 0; i < ALERT_MAX_COUNT; i++) {
		if (!alerts[i].active) continue;
		alert_entry *entry = &alerts[i];

		alert_update_motion(entry);
		entry->frame_age++;
		if (entry->state == alert_state_enter) {
			entry->state = alert_state_hold;
		}

		if (entry->state == alert_state_hold && entry->frame_age >= ALERT_HOLD_FRAMES) {
			entry->state = alert_state_fade;
		}

		if (entry->state == alert_state_fade) {
			int fade_age = entry->frame_age - ALERT_HOLD_FRAMES;
			if (fade_age < 0) fade_age = 0;
			if (fade_age >= ALERT_FADE_FRAMES) {
				alert_release_slot(i);
				continue;
			}
			int alpha = 255 - (fade_age * 255) / ALERT_FADE_FRAMES;
			if (alpha < 0) alpha = 0;
			entry->alpha = (uint8_t)alpha;
		} else {
			entry->alpha = 255;
		}

		SDL_SetTextureAlphaMod(entry->texture, entry->alpha);
		SDL_RenderCopy(renderer, entry->texture, NULL, &entry->dest);
	}

	alert_compact_slots();
}
