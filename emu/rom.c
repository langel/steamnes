
enum rom_header_types {
	Archaic,
	iNES07,
	iNES,
	NES2,
	unknown,
};
enum rom_header_types rom_header_type;

char* rom_filename;
uint8_t* rom_header;
char rom_header_type_str[16];
int rom_mapper;
int rom_has_trainer;
int rom_chr_size;
int rom_chr_start;
uint8_t* rom_chr_data;
int rom_prg_size;
int rom_prg_start;
uint8_t* rom_prg_data;

const char* const rom_nt_arrangements[2] = {
	"vertical", 
	"horizontal",
};


int rom_load(char* filename) {
	// XXX TODO
	// chr and prg ram
	// NES2.0 higher mapper nybble
	rom_filename = malloc(strlen(filename) + 1);
	strcpy(rom_filename, filename);
	debug_out(1, "opening %s", filename);
	FILE* rom = fopen(filename, "rb");
	if (rom == NULL) {
		debug_out(1, "failed to access %s", filename);
		alert_new("failed to access %s", filename);
		return 1;
	}
	rom_header = malloc(16);
	fread(rom_header, 16, 1, rom);
	// zero out rom properties 
	rom_header_type = unknown;
	rom_mapper = 0;
	rom_has_trainer = 0;
	rom_prg_size = 0;
	rom_chr_size = 0;
	rom_chr_start = 0;
	strcpy(rom_header_type_str, "NO HEADER");
	char header_check[5] = {'N', 'E', 'S', 0x1A, 0x0};
	for (int i = 0; i < 4; i++) {
		if (rom_header[i] != header_check[i]) {
			debug_out(1, "failed to identify NES header");
			alert_new("failed to identify NES header");
			return 1;
		}
	}
	// HEADER ANALYSIS
	// byte 4 PRG ROM data (16384 * x bytes)
	rom_prg_size = rom_header[4] << 14;
	// byte 5 CHR ROM data, if present (8192 * y bytes)
	rom_chr_size = rom_header[5] << 13;
	// byte 6 has mapper lo bits, trainer, misc.
	if (rom_header[6] & 0x04) {
		rom_has_trainer = 512;
	}
	rom_mapper = rom_header[6] >> 4;
	ppu_nt_arrangement = rom_header[6] & 0x01;
	// HEADER TYPE & MAPPER
	// byte 7 has mapper hi bits, NES2 flag, misc.
	if ((rom_header[7] & 0x04) == 0x04) {
		rom_header_type = Archaic;
		strcpy(rom_header_type_str, "Archaic");
	}
	else {
		rom_mapper += (rom_header[7] & 0xf0);
		if ((rom_header[7] & 0x0C) == 0x00) {
			// xxx header bytes 12-15 should be 0
			rom_header_type = iNES;
			strcpy(rom_header_type_str, "iNES");
		}
		if ((rom_header[7] & 0x0C) == 0x08) {
			// xxx byte 9 should not indicate exceeding rom image size
			//     otherwise is iNES0.7
			rom_header_type = NES2;
			strcpy(rom_header_type_str, "NES2.0");
		}
	}
	debug_out(3, "%s header found", rom_header_type_str);
	debug_out(3, "Mapper ID %i", rom_mapper);
	debug_out(3, "nametable arrangement: %s", rom_nt_arrangements[ppu_nt_arrangement]);
	// PRG LOADER
	rom_prg_start = 16 + rom_has_trainer;
	rom_prg_data = malloc(rom_prg_size);
	memset(rom_prg_data, 0, rom_prg_size);
	fseek(rom, rom_prg_start, SEEK_SET);
	// XXX copy prg to cpu_addr -- where does this live?
	fread(rom_prg_data, rom_prg_size, 1, rom);
	debug_out(3, "PRG ROM data size %i", rom_prg_size);
	// CHR LOADER
	rom_chr_start = rom_prg_start + rom_prg_size;
	rom_chr_data = malloc(rom_chr_size);
	memset(rom_chr_data, 0, rom_chr_size);
	fseek(rom, rom_chr_start, SEEK_SET);
	fread(rom_chr_data, rom_chr_size, 1, rom);
	debug_out(3, "CHR ROM data size %i", rom_chr_size);
	// load more rom data . . .
	switch (rom_mapper) {
		case 0:
			// NROM128
			if (rom_prg_size >> 14 == 1) {
				debug_out(3, "Mapper %i NROM-128", rom_mapper);
				memcpy(cpu_addr + 0x8000, rom_prg_data, rom_prg_size);
				memcpy(cpu_addr + 0xc000, rom_prg_data, rom_prg_size);
				memcpy(ppu_addr, rom_chr_data, rom_chr_size);
			}
			// NROM256
			else {
				debug_out(3, "Mapper %i NROM-256", rom_mapper);
				memcpy(cpu_addr + 0x8000, rom_prg_data, rom_prg_size);
				memcpy(ppu_addr, rom_chr_data, rom_chr_size);
			}
			break;
		default:
			debug_out(0, "Mapper %i type unsupported!", rom_mapper);
			alert_new("Mapper %i type unsupported!", rom_mapper);
			fclose(rom);
			free(rom_header);
			return 1;
	}
	// shut it down
	fclose(rom);
	free(rom_header);
	return 0;
}
