
#ifndef _LTXZIP_H
#define _LTXZIP_H







long file_size(char *name);
char* get_short_name (char* long_name);
void usage_exit(char *prog_name);
void print_ratios(char *input, char *output);
int read_decompressed_buffer(FILE* input, ltx_char* uncompressed_data, int& uncompressed_size);
int read_compressed_buffer(FILE* input, ltx_byte* compressed_data, int& compressed_size);
void write_compressed_buffer(FILE* outpt, int compressed_size, ltx_byte* compressed_data);
void write_uncompressed_buffer(FILE* output, int uncompressed_size, ltx_char* uncompressed_data);

void display_compressed_buffer(int compressed_size, ltx_byte* compressed_data);
void display_uncompressed_buffer(int uncompressed_size, ltx_char* uncompressed_data);

#endif
