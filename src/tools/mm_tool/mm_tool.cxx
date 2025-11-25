
/***************************************************************************
	Created: Mei-Mei Su

	Coding and Maintenance Information:

 ***************************************************************************/

/*
 * under the new build compilation scheme we use 1 C++ stdlib, whereas
 * in the legacy system there are 2 C++ libs in use in certain areas, including
 * this file further down 'break's the new build, but works in the old build.
 */
#include <string>
#include <c_varieties.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <ctype.h>
#include <curses.h>
#include <signal.h>
#include <assert.h>
#include <string.h>
#include <strings.h>
#include <stdarg.h>
#include <primitives.h>
#include <tr_typedefs.h>
/* Cannot include search.h because of the compile error:
	search.h", line 28: error: two bsearch()s with c linkage
	Need this fixed before the following section can be taken out -- MMS 3/18/94
#include <search.h>
*/
#ifdef LINUX
#define SIG_PF __sighandler_t
#endif
typedef struct entry { char *key, *data; } ENTRY;
typedef enum { FIND, ENTER } ACTION;
 
EXTERN_FUNCTION ( ENTRY *hsearch, (ENTRY, ACTION) );
EXTERN_FUNCTION ( int hcreate,    (unsigned) );
EXTERN_FUNCTION ( void hdestroy,  (_VOID_) );
 



void clean_exit();
void bus_error();
void Control_C();
int ProcessCommand(char *name, char *file = NULL);


#define BLANK_CHARS " \t,\r=\n!"
#define BLANK_CHARS_PLUS " \t,;\r=\n!"
#define TMP_TEMPLATE "MM_XXXXXX"
#define MAX_SYMBOL 1000


char *command_name = NULL;
/* char *vme_driver = "/dev/vme32d32"; vme32d32 is not supported on Solaris*/
char *vme_driver = NULL;
long mapped_size = 0x00010000;
unsigned long offset_mask = 0x0000FFFF;
unsigned long addr_mask = 0xFFFF0000;
unsigned long max_addr = 0;
int do_output = 1;
void *base_ptr = NULL;
unsigned long base_offset = 0x0;
unsigned long moving_base = base_offset;
int driver = 0;
FILE *outfile = NULL;
const int line_length = 100;
char line[16][line_length];
int line_number = 0;
char TmpBuf[1000];
char *symbols[MAX_SYMBOL];
int symbol_cnt = 0;
int RepeatCount = 0;


void
print_output(const char *fmt, ...)
{
	if (do_output) {
		va_list args;
		va_start (args, fmt);
		vfprintf(stderr,fmt, args);
		if (outfile != NULL) {
			vfprintf(outfile, fmt, args);
		}
	}

}

void
map_in(unsigned long offset)
{
	moving_base = base_offset + offset;
	if (base_ptr != NULL) {
		munmap((caddr_t) base_ptr, (int) mapped_size);
	}
	base_ptr = (void *) mmap((caddr_t) 0, (int) mapped_size, PROT_READ | PROT_WRITE,
		MAP_SHARED, driver, moving_base);
	if (base_ptr == (void *) -1) {
		perror("mmap");
		fprintf(stderr,"mapped_size = %08x moving_base = %08x\n", mapped_size, moving_base);
		exit(-1);
	}
	max_addr = ( moving_base + mapped_size);
}

static void
Help()
{
        fprintf(stderr,"quit                            Exit from program\n");
        fprintf(stderr,"r addr{;l|w|b}                  Read a memory location\n");
        fprintf(stderr,"w addr data {;n|l|w|b}          Write data to a memory location\n");
        fprintf(stderr,"base {addr}                     Set or display the current base address\n");
        fprintf(stderr,"define symbol value             Define a symbol to be equal to value\n");
        fprintf(stderr,"block {value}                   Define the block size (default 0xFF)\n");
        fprintf(stderr,"log [ on|off ]                  Log output to a file\n");
        fprintf(stderr,"show {name}                     Show all or a specific symbol\n");
        fprintf(stderr,"run file                        Run the commands in a file\n");
        fprintf(stderr,"bf start num value{;l|w|b}      Fill the memory with value\n");
        fprintf(stderr,"br start num {;l|w|b}           Read from memory\n");
}

static void
usage(char *name, char *arg = NULL)
{
	if (arg != NULL) {
		fprintf(stderr,"Unknown argument %s\n", EV_NS(arg));
	}
	fprintf(stderr,"   %s { -d device } { -b base_addr } { -s block_size } { file }\n", EV_NS(name));
	exit(-1);
}

static unsigned long *
convert_addr(char *str, unsigned long &offset)
{
	ENTRY item;
	item.key = str;
	ENTRY *ret_item = hsearch(item, FIND);
	if (ret_item != NULL) {
		str = ret_item->data;
	}
	offset = strtoul(str, NULL, 0);
	if ( (offset + base_offset) >= max_addr || (offset + base_offset) < moving_base) { /* too big or small */
		map_in(offset & addr_mask);
	}
	
	unsigned long *ptr = (unsigned long *) ((unsigned long) base_ptr + (offset & offset_mask));
	return(ptr);
}

static unsigned long
convert_data(char *str)
{
	ENTRY item;
	item.key = str;
	ENTRY *ret_item = hsearch(item, FIND);
	if (ret_item != NULL) {
		str = ret_item->data;
	}
	return(strtoul(str, NULL, 0));
}

static void
PrintMemory(unsigned long *ptr, unsigned long offset, char *format, int full)
{
	if (format != NULL) {
		switch(*format) {
			case 'w'	: {
					unsigned short *Ptr = (unsigned short *) ((unsigned long) ptr & 0xFFFFFFFE);
					if (full) {
						print_output("0x%08X = ", offset & 0xFFFFFFFE);
					}
					print_output(" 0x%04X", *Ptr);
					} break;
			case 'b'	: {
					unsigned char *Ptr = (unsigned char *) ptr;
					if (full) {
						print_output("0x%08X = ", offset);
					}
					print_output(" 0x%02X", *Ptr);
					} break;
			default		: {
					unsigned long *Ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFC);
					if (full) {
						print_output("0x%08X = ", offset & 0xFFFFFFFC);
					}
					print_output(" 0x%08X", *Ptr);
					} break;
		}
	} else {
		unsigned long *Ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFC);
		if (full) {
			print_output("0x%08X = ", offset & 0xFFFFFFFC);
		}
		print_output(" 0x%08X", *Ptr);
	}
}

static void
ReadOneWord(char *addr, char *format)
{
	unsigned long offset;
	unsigned long *ptr = convert_addr(addr, offset);

	PrintMemory(ptr, offset, format, 1);
}

static void
BlockRead( char *addr, char *number_of, char *format)
{
        unsigned long offset;
        unsigned long *ptr = convert_addr(addr, offset);
	unsigned long increment = 4; /* long */

	if (format != NULL) {
		switch(*format) {
			case 'w'	: {
					ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFE);
					increment = 2;
					} break;
			case 'b'	: {
					increment = 1;
					} break;
			default		: {
					} break;
		}
	}
	if (increment == 4) {
		ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFC);
	}
	int total = (int) strtoul(number_of, NULL, 0);
	for(int cnt = 0; cnt < total; cnt++) {
		if ((cnt & 0x3) == 0 )  print_output("\n");
		PrintMemory(ptr, offset, format, 0);
		print_output(" ");
		ptr = ((unsigned long *) ((unsigned long) ptr + increment));
		offset += increment;
	}
	print_output("\n");
}

static void
write_data(unsigned long *ptr, unsigned long offset, unsigned long data, char *format, int full = 0)
{
	if (format != NULL) {
		switch(*format) {
			case 'w'	: {
					unsigned short *Ptr = (unsigned short *) ((unsigned long) ptr & 0xFFFFFFFE);
					unsigned short word = (unsigned short) data;
					*Ptr = word;
					if (full) {
						print_output("0x%08X = ", offset & 0xFFFFFFFE);
						print_output(" 0x%04X\n", *Ptr);
					}
					} break;
			case 'b'	: {
					unsigned char *Ptr = (unsigned char *) ptr;
					unsigned char word = (unsigned char) data;
					*Ptr = word;
					if (full) {
						print_output("0x%08X = ", offset);
						print_output(" 0x%02X\n", *Ptr);
					}
					} break;
			default		: {
					unsigned long *Ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFC);
					unsigned long word = (unsigned long) data;
					*Ptr = word;
					if (full) {
						print_output("0x%08X = ", offset & 0xFFFFFFFC);
						print_output(" 0x%08X\n", *Ptr);
					}
					} break;
		}
	} else {
		unsigned long *Ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFC);
		unsigned long word = (unsigned long) data;
		*Ptr = word;
		if (full) {
			print_output("0x%08X = ", offset & 0xFFFFFFFC);
			print_output(" 0x%08X\n", *Ptr);
		}
	}
}

static void
WriteOneWord(char *addr, char *data, char *format)
{
	unsigned long offset;
	int verbose = 1;
	unsigned long *ptr = convert_addr(addr, offset);
	
	if (format != NULL) {
		char *f_ptr = format;
		while(*f_ptr != '\0') {
			if (*f_ptr == 'n') { /* no echo */
				verbose = 0;
			} else {
				*format = *f_ptr;
			}
			f_ptr++;
		}
		*(format + 1) = '\0';
	}

	write_data(ptr, offset, convert_data(data), format, verbose);
}

static void
BlockLoad(char *addr, char *file, char *format)
{
	unsigned long offset;
	unsigned long *ptr = convert_addr(addr, offset);
	unsigned long increment = 4; /* long */

	if (format != NULL) {
		switch(*format) {
			case 'w'	: {
					ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFE);
					increment = 2;
					} break;
			case 'b'	: {
					increment = 1;
					} break;
			default		: {
					} break;
		}
	}
	if (increment == 4) {
		ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFC);
	}
	FILE *fd = fopen(file, "r");
	if (fd == NULL) {
		perror(file);
		return;
	}
    char* l;
	for(int cnt = 0; !feof(fd); cnt++) {
		TmpBuf[0] ='\0';
		fgets(TmpBuf, sizeof(TmpBuf), fd);
		char *next_word =  strtok_r(TmpBuf, BLANK_CHARS, &l);
		while(next_word != NULL) {
			write_data(ptr, offset, convert_data(next_word), format, 1);
			next_word = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			ptr = ((unsigned long *) ((unsigned long) ptr + increment));
			offset += increment;
		}
	}
}

static void
BlockFill(char *addr, char *number_of, char *data, char *format)
{
	unsigned long offset;
	unsigned long *ptr = convert_addr(addr, offset);
	unsigned long increment = 4; /* long */
	unsigned long total = strtoul(number_of, NULL, 0);
	unsigned long data_number = convert_data(data);

	if (format != NULL) {
		switch(*format) {
			case 'w'	: {
					ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFE);
					increment = 2;
					} break;
			case 'b'	: {
					increment = 1;
					} break;
			default		: {
					} break;
		}
	}
	if (increment == 4) {
		ptr = (unsigned long *) ((unsigned long) ptr & 0xFFFFFFFC);
	}
	while(total--) {
		write_data(ptr, offset, data_number, format, 0);
		ptr = ((unsigned long *) ((unsigned long) ptr + increment));
		offset += increment;
	}
}

static void
SetBlockSize(unsigned long blk_size)
{
	if (blk_size != 0) {
		if (!((blk_size) % 0x10)) { /* must be multiple of 0x10 */
			offset_mask = blk_size - 1;
			addr_mask = ~(blk_size - 1);
			mapped_size = blk_size;
		} else fprintf(stderr,"ERROR: block size must be a multiple of 0x10 \n");
	}
	fprintf(stderr,"block size is 0x%08X address mask is 0x%08X\n", offset_mask+1, addr_mask);
}

void
DoCommand(char *str, random_data& rand_buf)
{
	char *cmd = strdup(str);
    char* l;
	char *ptr = strtok_r(cmd, BLANK_CHARS, &l);
	if (ptr != NULL) {
		if (!strcasecmp(ptr, "help")) {
			Help();
		} else if (!strcasecmp(ptr, "quit") || (ptr[0] == 'q' && ptr[1] == '\0')) {
			fprintf(stderr,"\nBYE\n");
			clean_exit();
		} else if (!strcasecmp(ptr, "r")) {
			char *addr = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			char *format = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			if (addr != NULL) {
				ReadOneWord(addr, format);
				print_output("\n");
			} else {
				fprintf(stderr,"ERROR: bad argument: 'r addr{;l|w|b}'\n");
			}
		} else if (!strcasecmp(ptr, "w")) {
			char *addr = strtok_r(NULL, BLANK_CHARS, &l);
			char *data = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			char *format = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			if (addr != NULL && data != NULL ) {
				WriteOneWord(addr, data, format);
			} else {
				fprintf(stderr,"ERROR: bad argument: 'w addr data {;n|l|w|b}'\n");
			}
		} else if (!strcasecmp(ptr, "block")) {
			ptr = strtok_r(NULL, BLANK_CHARS, &l);
			unsigned long blk_size = 0;
			if (ptr != NULL) {
				blk_size = strtoul ( ptr, NULL, 0);
			}
			SetBlockSize(blk_size);
		} else if (!strcasecmp(ptr, "base")) {
			ptr = strtok_r(NULL, BLANK_CHARS, &l);
			if (ptr != NULL) {
				base_offset = strtoul ( ptr, NULL, 0);
				map_in(0);
			}
			fprintf(stderr,"Base address is 0x%08X\n", base_offset);
		} else if (!strcasecmp(ptr, "define")) {
			ENTRY item;
			ENTRY *ret_item;
			char *name = strtok_r(NULL, BLANK_CHARS, &l);
			char *data = strtok_r(NULL, BLANK_CHARS, &l);
			if (name != NULL && data != NULL) {
				item.key = strdup(name);
				item.data = strdup(data);
				if ((ret_item = hsearch(item, FIND)) != NULL) {
					free(ret_item->data);
					ret_item->data = strdup(data);
				} else {
					hsearch(item, ENTER);
					symbols[symbol_cnt++] = item.key;
				}
				fprintf(stderr,"defined %s == %s\n", EV_NS(item.key), EV_NS(item.data));
			} else fprintf(stderr,"ERROR: bad argument: 'define symbol addr'\n");
		} else if (!strcasecmp(ptr, "log")) {
			ptr = strtok_r(NULL, BLANK_CHARS, &l);
			if (ptr != NULL && !strcasecmp(ptr,"on")) { /* turn logging on */
				if (outfile != NULL) { /* already on */
					fprintf(stderr,"Logging is on already!\n");
				} else {
					strcpy(TmpBuf,TMP_TEMPLATE);
					ev_mktemp(TmpBuf, rand_buf);
					strcat(TmpBuf,".Log");
					outfile = fopen(TmpBuf,"w");
					if (outfile != NULL) {
						fprintf(stderr,"Logging to file %s\n", EV_NS(TmpBuf));
					}
				}
			} else if (ptr != NULL && !strcasecmp(ptr,"off")) { /* turn logging on */
				if (outfile == NULL) { /* already off */
					fprintf(stderr,"Logging is off already!\n");
				} else {
					fclose(outfile);
					outfile = NULL;
				}
			} else fprintf(stderr,"ERROR: bad argument: 'log [ on | off ]'\n");
		} else if (!strcasecmp(ptr, "show")) {
			char *name = strtok_r(NULL, BLANK_CHARS, &l);
			ENTRY item;
			ENTRY *ret_item;
			if(name == NULL) {
				for(int cnt = 0; cnt < symbol_cnt; cnt++) {
					item.key = symbols[cnt];
					ret_item = hsearch(item, FIND);
					print_output("%s = ", item.key);
					if (ret_item != NULL) {
						print_output("%s\n", ret_item->data);
					} else print_output("Not Defined\n");
				}
			} else {
				item.key = name;
				ret_item = hsearch(item, FIND);
				print_output("%s = ", item.key);
				if (ret_item != NULL) {
					print_output("%s\n", ret_item->data);
				} else print_output("Not Defined\n");
			}
		} else if (!strcasecmp(ptr, "run")) {
			char *filename = strtok_r(NULL, BLANK_CHARS, &l);
			if (filename != NULL) {
				line_number++;
				ProcessCommand(command_name, filename);
			} else fprintf(stderr,"ERROR: bad argument: 'run file'\n");
		} else if (!strcasecmp(ptr, "bf")) {
			char *addr = strtok_r(NULL, BLANK_CHARS, &l);
			char *number_of = strtok_r(NULL, BLANK_CHARS, &l);
			char *data = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			char *format = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			if (addr != NULL && number_of != NULL && data != NULL) {
				BlockFill(addr, number_of, data, format);
			} else fprintf(stderr,"ERROR: bad argument: 'bf start number_of value{;l|w|b}'\n");
		} else if (!strcasecmp(ptr, "br")) {
			char *addr = strtok_r(NULL, BLANK_CHARS, &l);
			char *number_of = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			char *format = strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			if (addr != NULL && number_of != NULL) {
				BlockRead(addr, number_of, format);
			} else fprintf(stderr,"ERROR: bad argument: 'br start number_of {;l|w|b}'\n");
		} else if (!strcasecmp(ptr, "bl")) {
			char *addr =  strtok_r(NULL, BLANK_CHARS, &l);
			char *filename =  strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			char *format =  strtok_r(NULL, BLANK_CHARS_PLUS, &l);
			if (addr != NULL && filename != NULL) {
				BlockLoad(addr, filename, format);
			} else fprintf(stderr,"ERROR: bad argument: 'bl start file {;l|w|b}'\n");
		} else if (!strcasecmp(ptr, "history")) {
			for(int cnt = (line_number - 15 >= 0 ? line_number - 15 : 0) ; cnt <= line_number; cnt++) {
				fprintf(stderr,"%3d: %s", cnt, EV_NS(line[cnt & 0xF]));
			}
		} else if (!strcasecmp(ptr, "quiet")) {
			do_output = !do_output;
			fprintf(stderr,"Echo is %s\n", EV_NS((do_output ? "on" : "off")));
		} else if (!strcasecmp(ptr, "repeat")) {
			char *count = strtok_r(NULL, BLANK_CHARS, &l);
			if (count != NULL) {
				char *new_ptr = count + strlen(count) + 1;
				new_ptr[strlen(new_ptr)-1] = 
					( new_ptr[strlen(new_ptr)-1] == '\n' ? '\0': new_ptr[strlen(new_ptr)-1]);
				RepeatCount = (int) strtoul(count, NULL, 0);
				fprintf(stderr,"Repeat \"%s\" %s times\n", 
					EV_NS(new_ptr),
					EV_NS((RepeatCount < 0 ? "Forever (^C to quite program)" : count)));
				while(RepeatCount) {
					DoCommand(new_ptr, rand_buf);
					if (RepeatCount > 0) RepeatCount--;
				}
			} else fprintf(stderr,"ERROR: bad argument: 'repeat cnt command'\n");
		} else {
			fprintf(stderr,"Unknown command: %s\n", EV_NS(ptr));
		}

	}
	free(cmd);
}

int
ProcessCommand(char *name, char *file)
{
	FILE *fd = stdin;
	if (file != NULL) {
		fd = fopen(file,"r");
		if (fd == NULL) { 
			perror("fopen");
			fd = stdin;
		}
	}
    char* l;
	struct random_data rand_buf;
	while(!feof(fd)) {
		fprintf(stderr,"%s : ", EV_NS(name));
		if (file != NULL) {
			fprintf(stderr,"<%s> ", EV_NS(file));
		}
		line[line_number & 0xF][0] = '\0';
		fgets(line[line_number & 0xF], line_length, fd);
		if (strlen(line[line_number & 0xF]) != 0) {
			if (file != NULL) {
				fprintf(stderr,"%s", EV_NS(line[line_number & 0xF]));
			}
			if (line[line_number & 0xF][0] == '!') { /* repeat */
				if (line[ line_number & 0xF] [1] == '!') {
					DoCommand(line[(line_number-1) & 0xF], rand_buf);
				} else {
					char *ptr = strtok_r(line[line_number & 0xF], BLANK_CHARS, &l);
					long num;
					if (ptr != NULL && isdigit(*ptr)) {
						num = strtoul(ptr, NULL, 0);
						if (num > line_number - 16 && num < line_number) {
							strcpy(line[line_number & 0xF], line[num & 0xF]);
							DoCommand(line[line_number & 0xF], rand_buf);
							line_number++;
						} else {
							fprintf(stderr,"line %d is no longer in the history log\n", num);
						}
					} else {
						for(num = line_number-1; (ptr != NULL) && num > (line_number-15) && 
							(strncasecmp(line[num & 0xF], ptr, strlen(ptr))) ; num--) {
						}
						if (num > (line_number - 15)) {
							strcpy(line[line_number & 0xF], line[num & 0xF]);
							DoCommand(line[line_number & 0xF], rand_buf);
							line_number++;
						} else {
							fprintf(stderr,"%s is not found in the history log\n", EV_NS(ptr));
						}
					}
				}
			} else {
				DoCommand(line[line_number & 0xF], rand_buf);
				line_number++;
			}
		}
	}
	fprintf(stderr,"\n");
	return(1);
}

void
ProcessArgs(int argc, char *argv[])
{
	
	for(int cnt = 1; cnt < argc; cnt++) {
		if (argv[cnt][0] == '-') { 
			switch(argv[cnt][1]) {
				case 'd'	: /* device */
					if (argv[cnt][2] != '\0') {
						vme_driver = strdup(&(argv[cnt][2]));
						if (vme_driver == NULL) {
							perror("malloc");
						}
					} else if ((++cnt ) < argc) {
						vme_driver = strdup(argv[cnt]);
						if (vme_driver == NULL) {
							perror("malloc");
						}
					} else usage(argv[0]);
					break;
				case 'b'	: /* base address */
					if (argv[cnt][2] != '\0') {
						base_offset = strtoul(&(argv[cnt][2]), NULL, 0);
					} else if ((++cnt ) < argc) {
						base_offset = strtoul(argv[cnt], NULL, 0);
					} else usage(argv[0]);
					break;
				case 's'	: /* block size */
					{
					unsigned long block_size = 0;
					if (argv[cnt][2] != '\0') {
						block_size = strtoul(&(argv[cnt][2]), NULL, 0);
					} else if ((++cnt ) < argc) {
						block_size = strtoul(argv[cnt], NULL, 0);
					} else usage(argv[0]);
					SetBlockSize(block_size);
					}
					break;
				default		:
					usage(argv[0], argv[cnt]);
					break;
			}
		} else { /* must be a file to run */
			if(vme_driver == NULL){
				usage(argv[0]);
				exit(-1);
			}
			if ((driver = open(vme_driver, O_RDWR)) == -1) {
				perror("open");
				exit(-1);
			}

			fprintf(stderr,"Base address is 0x%08X\n", base_offset);
			map_in(0);
			ProcessCommand(argv[0], argv[cnt]);
			fprintf(stderr,"\n");
		}
	}
			
}

int
main(int argc, char *argv[])
{
	sigset(SIGINT,(SIG_PF) Control_C);
	sigset(SIGBUS,(SIG_PF) bus_error);
	sigset(SIGSEGV,(SIG_PF) bus_error);

	hcreate(MAX_SYMBOL);

	ProcessArgs(argc, argv);
	if(vme_driver == NULL){
		usage(argv[0]);
		return -1;
	}
	fprintf(stderr,"%s running using %s\n", EV_NS(argv[0]), EV_NS(vme_driver));
	if ((driver = open(vme_driver, O_RDWR)) == -1) {
		perror("open");
		return -1;
	}

	fprintf(stderr,"Base address is 0x%08X\n", base_offset);
	map_in(0);
	command_name = strdup(argv[0]);
	ProcessCommand(argv[0]);
	hdestroy();
	return 0;
}

void
clean_exit()
{
	exit(0);
}

void
Control_C()
{
	if (RepeatCount) {
		RepeatCount = 0;
	} else clean_exit();
}
void
bus_error()
{
	fprintf(stderr,"Bus Error\n");
	exit(-1);
}
