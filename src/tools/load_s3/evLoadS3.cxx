
/* Load S3 format files into the VME memory */
/* MMS 10/20/93 */

#include <stdio.h>
#include <sysent.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <string.h>
#include <ctype.h>
#include <server_load_util.hxx>
#include <tr_typedefs.h>

#include <sys/types.h>
#include <sys/stat.h>

env_S3_binary_header header;

char line[1026];
char Line[0x10002];
char Device[20];
unsigned long TotalCount = 0;
unsigned long TotalLine = 0;
unsigned long Start = 0;
int TPA_driver = -1;
FILE *input = stdin;
unsigned long offset = 0;
int binary_format = 1;
int creation = 0;
char *filename = "stdin";

void
SafeExit(int num)
{
	if (input && input != stdin) {
		fclose(input);
	}
	if (TPA_driver != -1) {
		close(TPA_driver);
	}
	exit(num);
}

int
Check(unsigned char Sum, unsigned char CalcSum, int num)
{
	if (Sum == ((unsigned char) 0xFF - CalcSum)) {
		return(1);
	} else {
		fprintf(stderr,"ERROR: Checksum do not match ( Found %02X expected %02X ) Line %d\n",
			((unsigned char) 0xFF - CalcSum), Sum , num);
		fprintf(stderr,"       %s\n", EV_NS(line));
		SafeExit(-1);
	}
        return (-1);
}

unsigned char
GetByte(char *&Ptr)
{
	volatile char Tmp[3];
	unsigned int number = 0;
	Tmp[0] = *(Ptr++);
	Tmp[1] = *(Ptr++);
	if (Tmp[1] >= '0' && Tmp[0] <= '9') {
		number = ((unsigned int) (Tmp[0] - '0') * 16);
	} else if (Tmp[0] <= 'Z' && Tmp[0] >= 'A') {
		number = ((unsigned int) ((Tmp[0] - 'A') + 10) * 16);
	}
	if (Tmp[1] >= '0' && Tmp[1] <= '9') {
		number += ((unsigned int) (Tmp[1] - '0'));
	} else if (Tmp[1] <= 'Z' && Tmp[1] >= 'A') {
		number += ((unsigned int) ((Tmp[1] - 'A') + 10));
	}
	return((unsigned char) number);
	
}


unsigned char
GetByte(char *&Ptr, unsigned char &sum)
{
	unsigned char rtn = GetByte(Ptr);
	sum += rtn;
	return rtn;
}

void
usage(char *name)
{
	fprintf(stderr,"usage: %s {0|1|2|3} {-o offset} { input_file }\n", EV_NS(name));
	fprintf(stderr,"       if no input_file is given, then stdin is used\n");
	fprintf(stderr,"       %s loads a file in S3 format into the VME dual-port RAM\n", EV_NS(name));
	SafeExit(-1);
}

static char *base_addr = (char *) 0x80000000;
#include <sys/ioccom.h>

void
OpenDrivers(int num)
{
	sprintf(Device,"/dev/tpa%d",num);
	printf("Using %s:\n", EV_NS(Device));
	if((TPA_driver = open(Device, O_RDWR)) == -1) {
		printf("%d\n", TPA_driver);
		perror("open device");
		SafeExit(-1);
	} else {
		base_addr = (char *) ((unsigned long) base_addr | (((unsigned long) num) << 24));
#ifdef __STDC__
if (ioctl (TPA_driver, (_IOW('a',3,u_int)), &base_addr) < 0) {
#else
		if (ioctl (TPA_driver, (_IOW(a,3,u_int)), &base_addr) < 0) {
#endif
			perror ("ioctl");
			SafeExit (1);
		}

		Start = (unsigned long) mmap((caddr_t) 0, 0x1000000, PROT_READ | PROT_WRITE,
						MAP_SHARED, TPA_driver, 0);
		if (Start == 0xFFFFFFFF) {
			perror("mmap");
			SafeExit(-1);
		}
	}
}

int 
ProcessArgs(int argc, char **argv)
{
	int cnt = 1;
	while (argc > 1) {
		if (isdigit(argv[cnt][0])) { /* select device */
			if (TPA_driver == -1) {
				OpenDrivers(atoi(argv[cnt]));
			} else {
				usage(argv[0]);
			}
		} else if (argv[cnt][0] != '-') {
			if (input == stdin) {
				fprintf(stderr,"Reading %s \n", EV_NS(argv[cnt]));
				filename = new char[strlen(argv[cnt] + 1)];
				strcpy(filename, argv[cnt]);
				if ((input = fopen(argv[cnt], "r")) == NULL) { 
					perror(argv[cnt]);
					SafeExit(-1);
				}
			} else { /* more than a file */
				usage(argv[0]);
			}
		} else {
			switch(argv[cnt][1]) {
				case 'c'	: /* create binary file from S3 Ascii */
					creation = 1;
					break;
				case 'o'	: /* offset */
					argc--;
					cnt++;
					if (argc > 1) {
						offset = strtoul(argv[cnt], NULL, 0);
						printf("using offset 0x%08X\n", offset);
					} else {
						usage(argv[0]);
					}
					break;
				case 's'	: /* use ascii S3 format */
					binary_format = 0;
					break;
				default		:
					usage(argv[0]);
					break;
			}
		}
		argc--;
		cnt++;
	}
	return(cnt);
}

unsigned long
checksum(unsigned char *start, unsigned char *end)
{
	unsigned char value = 0;
	while(start != end) {
		value += *start++;

	}
	return(~value);
}

void
Do_binary()
{
	while(fread( (char *) &header,  sizeof(env_S3_binary_header), 1, input)) {
		if (header.hdr_checksum == checksum((unsigned char *) &(header.size), (unsigned char *) &(header.blk_checksum))) {
			unsigned char *addr_ptr = ((unsigned char *) ( Start + (header.addr) + offset));                                      
			printf("Loading 0x%08X bytes starting from 0x%08X\n", header.size, header.addr + offset);

			fread((char *) addr_ptr, (int) header.size, 1, input);
			unsigned long cks = checksum(addr_ptr, ((unsigned char *) ((unsigned long) addr_ptr + header.size)));
			if (header.blk_checksum != cks) {
				printf("checksum %08X do not match %08X\n", cks, header.blk_checksum);
			}
		} else {
			fprintf(stderr,"Error invalid checksum !\n");
			SafeExit(-1);
		}
	}
}

void
Create_Binary()
{
	int cnt=0;
	header.blk_checksum = 0;
	header.hdr_checksum = 0;
	header.size = 0;
	header.addr = 0;
	strncpy((char *) header.comment, filename, sizeof(header.comment));
	while(fgets(line, 1024, input) != 0) {
		if (line[0] == 'S') { /* S-record */
			unsigned char Sum = 0;
			char *ptr = &(line[2]);
			int LineLen = strlen(line);
			int Count = GetByte(ptr, Sum);
			switch( line[1] ) {
				case '0'	: /* Header */ {
					GetByte(ptr, Sum);	/* skip the empty stuff */
					Count--;
					GetByte(ptr, Sum);
					Count--;
					for(cnt = 0; cnt < Count-1; cnt++) {
						Line[cnt] = GetByte(ptr, Sum);
					}
					Line[cnt] = 0;
					fprintf(stderr,"Loading %s (%x)\n", EV_NS(Line), Check(GetByte(ptr), Sum, __LINE__));
					} break;
				case '3'	: /* A S3 data record */ {
					unsigned long Address = 0;
					for(cnt = 0; cnt < 4; cnt++) {
						Address = ( Address << 8) | GetByte(ptr, Sum);
						Count--;
					}
					TotalLine++;
					unsigned long off = Address - (header.addr + header.size);
					if (off < 4 && header.size + off < 0x10000) {
						while(off--) {
							Line[header.size] = (char) 0;
							header.size += 1;
						}
					}
					if (Address != header.addr + header.size || header.size + Count > 0x10000) {
						fprintf(stderr,"Create new block Address = %08X (header.addr = %08X size = %08X) %08X \n",
							Address, header.addr, header.size, Address-(header.addr + header.size));
						if (header.size != 0) {
							header.blk_checksum = checksum((unsigned char *) &(Line[0]), (unsigned char *) &(Line[header.size]));
							header.hdr_checksum = checksum((unsigned char *) &(header.size), (unsigned char *) &(header.blk_checksum));
							fwrite((char *) &header,sizeof(env_S3_binary_header), 1, stdout);
							fwrite(Line, (int) header.size, 1, stdout);
						}
						header.blk_checksum = 0;
						header.hdr_checksum = 0;
						header.size = 0;
						header.addr = Address;
					}
						
					for(cnt = 0; cnt < Count-1; cnt++) {
						TotalCount++;
						Line[header.size] = GetByte(ptr, Sum);
						header.size += 1;
					}
					Check(GetByte(ptr), Sum, __LINE__);
					
					} break;

				case '5'	: /* Record Count Record */ {
					{
						fprintf(stderr,"Create new block (header.addr = %08X size = %08X) END \n",
							header.addr, header.size);
						if (header.size != 0) {
							header.blk_checksum = checksum((unsigned char *) &(Line[0]), (unsigned char *) &(Line[header.size]));
							header.hdr_checksum = checksum((unsigned char *) &(header.size), (unsigned char *) &(header.blk_checksum));
							fwrite((char *) &header,sizeof(env_S3_binary_header), 1, stdout);
							fwrite(Line, (int) header.size, 1, stdout);
						}
						header.blk_checksum = 0;
						header.hdr_checksum = 0;
						header.size = 0;
					}
					unsigned long RecordCnt = 0;
					for(cnt = 0; cnt < Count-1; cnt++) {
						RecordCnt = (RecordCnt << 8) | GetByte(ptr, Sum);
					}
					Check(GetByte(ptr), Sum, __LINE__);
                                        while (TotalLine > 0xFFFF) { /* the count in the file is only 16 bits */
                                                TotalLine = TotalLine >> 4;
                                        }
					if (RecordCnt != TotalLine) {
						fprintf(stderr,"Total Record Count read %d, do not match exprected %d\n",
							TotalLine, RecordCnt);
							SafeExit(-1);
					}
					} break;
				default		:
					break;
			}
		}

					
		for(cnt = 0; cnt < sizeof (line) ; cnt++) {
			line[cnt] = ' ' ;
		}
	}
	fprintf(stderr,"Total of 0x%08X bytes converted... Have a nice day. \n", TotalCount);
}
void
Do_S3()
{
	int cnt=0;
	while(fgets(line, 1024, input) != 0) {
		if (line[0] == 'S') { /* S-record */
			unsigned char Sum = 0;
			char *ptr = &(line[2]);
			int LineLen = strlen(line);
			int Count = GetByte(ptr, Sum);
			switch( line[1] ) {
				case '0'	: /* Header */ {
					GetByte(ptr, Sum);	/* skip the empty stuff */
					Count--;
					GetByte(ptr, Sum);
					Count--;
					for(cnt = 0; cnt < Count-1; cnt++) {
						Line[cnt] = GetByte(ptr, Sum);
					}
					Line[cnt] = 0;
					printf("Loading %s (%x)\n", EV_NS(Line), Check(GetByte(ptr), Sum, __LINE__));
					} break;
				case '3'	: /* A S3 data record */ {
					unsigned long Address = 0;
					for(cnt = 0; cnt < 4; cnt++) {
						Address = ( Address << 8) | GetByte(ptr, Sum);
						Count--;
					}
					unsigned char *addr_ptr = ((unsigned char *) ( Start + (Address) + offset));
					TotalLine++;
					for(cnt = 0; cnt < Count-1; cnt++) {
						TotalCount++;
						*addr_ptr++ = GetByte(ptr, Sum);
					}
					Check(GetByte(ptr), Sum, __LINE__);
					
					} break;

				case '5'	: /* Record Count Record */ {
					unsigned long RecordCnt = 0;
					for(cnt = 0; cnt < Count-1; cnt++) {
						RecordCnt = (RecordCnt << 8) | GetByte(ptr, Sum);
					}
                                        while (TotalLine > 0xFFFF) { /* the count in the file is only 16 bits */
                                                TotalLine = TotalLine >> 4;
                                        }
					Check(GetByte(ptr), Sum, __LINE__);
					if (RecordCnt != TotalLine) {
						fprintf(stderr,"Total Record Count read %d, do not match exprected %d\n",
							TotalLine, RecordCnt);
							SafeExit(-1);
					}
					} break;
				default		:
					break;
			}
		}

					
		for(cnt = 0; cnt < sizeof (line) ; cnt++) {
			line[cnt] = ' ' ;
		}
	}
	printf("Total of 0x%08X bytes loaded... Have a nice day. \n", TotalCount);
}

int
main(int argc, char **argv)
{
	ProcessArgs(argc, argv);
	if (creation) {
		Create_Binary();
	} else {
		if (TPA_driver == -1) {
			OpenDrivers(0);
		}
		if (!binary_format) {
			Do_S3();
		} else {
			Do_binary();
		}
	}
	SafeExit(0);
	return 0;
}

#if 0
const char *
EV_NS(const char *str)
{
   return str ? str : "(null)";
}
 
char *
EV_NS(char *str)
{
   return str ? str : "(null)";
}

#endif
