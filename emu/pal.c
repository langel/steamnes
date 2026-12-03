
enum emu_palette_color {
	emu_black,
	emu_gray1,
	emu_gray2,
	emu_white,
	emu_green2,
	emu_cyan,
	emu_magenta,
	emu_pink,
	emu_green1,
	emu_blue,
	emu_purple,
	emu_red,
	emu_orange,
	emu_yellow,
	emu_brown,
	emu_tan,
	emu_palette_color_count,
};

uint32_t emu_pal[16] = {
	0x222323ff, 0x5f6162ff, 0xa4a9a5ff, 0xf0f6f0ff, 0x15de29ff, 0x11d7f2ff, 0xfd1ff3ff, 0xff9fcbff,
	0x1b9045ff, 0x0b79ecff, 0xad2bbeff, 0xcd0233ff, 0xe5802dff, 0xffd300ff, 0x653819ff, 0xe0ac69ff,
};
