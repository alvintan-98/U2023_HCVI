#include <vxWorks.h>
#include <sysLib.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <logLib.h>
#include <string.h>

#include <usrLib.h>
#include <ioLib.h>
#include <taskLib.h>
#include <unistd.h>

#include <wdLib.h>

static void
SetWatchDog()
{
	WDOG_ID DogId = wdCreate();
	if (DogId == NULL) {
		printf("Error in creating Watchdog\n");
	} else {
		if (wdStart(DogId, sysClkRateGet() * 5, (FUNCPTR)logMsg, (int) "Watchdog time out encountered\n") == ERROR) {
			printf("Error in starting Watchdog\n");
		}
	}
}


static int Run(FILE *fp, int prompt = 1, char *OldLine = NULL);

static char *
GetFile(char *&ptr)
{
        char *ret = ptr;
        if (ptr != NULL) {
                int length = 0;
                while (isspace(*ptr) && *ptr != '\n' && *ptr != '\0') {
                        ptr++;
                }
		ret = ptr;
                while (!isspace(*ptr) && *ptr != '#' && *ptr != '\n' && *ptr != '\0') {
                        length++;
                        ptr++;
                }
                if (*ptr != '\0' && length != 0) {
                        *ptr = '\0';
                        ptr++;
                }
                if (length == 0)  {
                        ret = NULL;
                }
        }
        return(ret);
}

static char *
GetWord(char *&ptr)
{
        char *ret = ptr;
        if (ptr != NULL) {
                int length = 0;
                while (!isalpha(*ptr) && !isdigit(*ptr) && !isalnum(*ptr) && !isxdigit(*ptr) && *ptr != '#' && *ptr != '\n' && *ptr != '\0') {
                        ptr++;
                }
		ret = ptr;
                while ((isalpha(*ptr) || isdigit(*ptr) || isalnum(*ptr) || isxdigit(*ptr)) && *ptr != '#' && *ptr != '\n' && *ptr != '\0') {
                        length++;
                        ptr++;
                }
                if (*ptr != '\0' && length != 0) {
                        *ptr = '\0';
                        ptr++;
                }
                if (length == 0)  {
                        ret = NULL;
                }
        }
        return(ret);
}


static int
GetLine(char *line, int count, FILE *fd, char *OldLine)
{
	if (feof(fd)) {
		return(0);
	} else {
		fgets(line, count, fd);
		if (feof(fd)) {
			return (0);
		} else {
			if (line[0] == 'p' || line[0] == 'P') {
				strcpy(line, OldLine);
			} else {
				strcpy(OldLine, line);
			}
			return(1);
		}
	}
}

static void
PrintBlockHelp()
{
	printf("b start_address number_of_locations start_data {repeat cnt|infinite} { read|write only } : read or write a block of memory with incrementing data\n");
}

static void
PrintLLHelp()
{
	printf("l : list directory content\n");
}


static void
PrintCDHelp()
{
	printf("c directory	: change directory\n");
}


static void
PrintWriteHelp()
{
	printf("w address/register value { repeat count/infinite } {verbose} : Write address to value\n");
}

static void
PrintSetTestHelp()
{
	printf("T address/register expected mask { repeat count/infinite } {noprint} : Set to expected value then test the address location\n");
}

static void
PrintTestHelp()
{
	printf("t address/register expected mask { repeat count/infinite } {noprint} : Test address for expected value\n");
}


static void
PrintReadHelp()
{
	printf("r address/register { repeat count/infinite } {noprint} : Read from address \n");
}

static void
PrintFileHelp()
{
	printf("f filename : Read and execute named file\n");
}


static void
Help()
{
	printf("quit\n");
	printf("help\n");
	printf("previous\n");
	printf("echo string\n");
	printf("stop		-- stop all the loops \n");
	PrintWriteHelp();
	PrintReadHelp();
	PrintTestHelp();
	PrintBlockHelp();
	PrintCDHelp();
	PrintLLHelp();
	PrintFileHelp();
}

volatile int MustStop = 0;

static void
WriteLoop(volatile unsigned long *address, unsigned long data, int count, int verbose)
{
	if (count > 0) {
		if (count > 1) printf("write 0x%08x to 0x%08x %d times\n", address, data, count);
		if (count == 1) printf("write 0x%08x to 0x%08x ", address, data);
		for(int cnt = 0; cnt < count; cnt++) {
			*address = data;
			if(verbose) printf("   readback 0x%08x\n", *address);
			if (count == 1 && !verbose) printf("\n");
		}
		if (count != 1) printf("writing Done 0x%08x\n", address);
	} else {
		if (verbose) {
			printf("write 0x%08x to 0x%08x looping... <RET> to stop\n", address, data);
		} else {
			printf("write 0x%08x to 0x%08x looping... type stop command to stop\n", address, data);
		}
		while(!MustStop) {
			*address = data;
			if(verbose) printf("   readback 0x%08x <RET> to stop\n", *address);
			taskDelay(sysClkRateGet()/1000);
		}
		printf("writing Done 0x%08x\n", address);
		exit(0);
	}
}

static void
TestLoop(volatile unsigned long *address,  unsigned long expected, unsigned long mask, int count, int verbose)
{
	if (count > 0) {
		if (count > 1) printf("Test 0x%08x %d times\n", address, count);
		for(int cnt = 0; cnt < count; cnt++) {
			if (verbose) printf("0x%08x ==  ", address);
			volatile unsigned long val = *address;
			if ((val & mask) != (expected & mask)) {
				if (!verbose) printf("0x%08x ==  ", address);
				printf("FAILED(cnt = %d)  expected 0x%08x Got ", cnt, expected & mask);
				if (!verbose) printf(" 0x%08x \n", val & mask);
			}
			if (verbose) printf(" 0x%08x \n", val & mask);
		}
		if (count != 1) printf("Reading Done 0x%08x\n", address);
	} else {
		if (!verbose) printf("Test 0x%08x Looping type stop command to stop\n", address, count);
		int cnt = 0;
		while(!MustStop) {
			if (verbose) printf("0x%08x ==  ", address);
			volatile unsigned long val = *address;
			if ((val & mask) != (expected & mask)) {
				if (!verbose) printf("0x%08x ==  ", address);
				printf("FAILED(cnt = %d)  expected 0x%08x Got ", cnt, expected & mask);
				if (!verbose) printf(" 0x%08x Looping ... <RET> to stop\n", val & mask);
			}
			if (verbose) printf(" 0x%08x Looping ... <RET> to stop\n", val & mask);
			cnt++;
			taskDelay(sysClkRateGet()/1000);
		}
		printf("Testing Done 0x%08x\n", address);
		exit(0);
	}
}

static void
BlockLoop_i(volatile unsigned long *address,  int addrcnt, unsigned long data, int option)
{
	volatile unsigned long *ptr = address;
	int noprint = option & 0xf00;
	option &= 0xff;
	switch(option) {
		case 0: {
			for(int cnt = 0; cnt < addrcnt; cnt++) {
				*ptr++ = data +cnt;
			}
			ptr = address;
			int errcnt = 0;

			for(cnt = 0; cnt < addrcnt; cnt++) {
				volatile unsigned long val = *ptr;
				if ((val  & 0x3FFFF) != ((data + cnt) & 0x3FFFF)) {
					if (errcnt < 10) {
						if (!noprint) printf("Fail: got 0x%08X expect 0x%08X (second read 0x%08X) \n", (val & 0x3FFFF), ((data + cnt) & 0x3FFFF), (*ptr & 0x3FFFF));
						errcnt++;
					}
				}
				ptr++;
			}
		} break;
		case 1: {
			volatile unsigned long *val = new unsigned long[addrcnt];
			volatile unsigned long *valptr = val;
			for(int cnt = 0; cnt < addrcnt; cnt++) {
				*valptr++ = *ptr++;
			}
			delete val;
		} break;
		default: {
			for(int cnt = 0; cnt < addrcnt; cnt++) {
				*ptr++ = (data + cnt);
			}
		} break;
	}
}

static void
BlockLoop(volatile unsigned long *address,  int addrcnt, unsigned long data, int count, int option)
{
	printf("Block %s starting at address 0x%08X for %d counts with incrementing data from 0x%08X %s\n",
			(option == 0 ? "Read/Write" : (option == 1 ? "Read" : "Write")),
			address, addrcnt, data,
			(count > 0 ? " ": "loop forever"));
	if (count > 0) {
		for(int cnt = 0; cnt < count; cnt++) {
			BlockLoop_i(address, addrcnt, data, option | 0x100);	
		}
		if (count != 1) printf("Done\n");
	} else {
		while(!MustStop) {
			BlockLoop_i(address, addrcnt, data, option | 0x100);	
		}
		printf("Done\n");
		exit(0);
	}
}


static void
ReadLoop(volatile unsigned long *address,  int count, int verbose)
{
	if (count > 0) {
		if (count > 1) printf("Read 0x%08x %d times\n", address, count);
		for(int cnt = 0; cnt < count; cnt++) {
			if (verbose) printf("read  0x%08x ==", address);
			volatile unsigned long val = *address;
			if (verbose) printf(" 0x%08x \n", val);
		}
		if (count != 1) printf("Reading Done 0x%08x\n", address);
	} else {
		if (!verbose) printf("Read 0x%08x Looping type stop command to stop\n", address, count);
		while(!MustStop) {
			if (verbose) printf("read  0x%08x ==", address);
			volatile unsigned long val = *address;
			if (verbose) printf(" 0x%08x Looping ... <RET> to stop\n", val);
			taskDelay(sysClkRateGet()/1000);
		}
		printf("Reading Done 0x%08x\n", address);
		exit(0);
	}
}

static unsigned long *
GetAddress(char *ptr)
{
	if (ptr == NULL) return NULL;
	if (isdigit(*ptr)) {
		unsigned long val = strtoul(ptr, NULL, 0);
		if (val < 0x20000000 || val >= 0x40000000) {
			val = 0;
		}
		return((unsigned long *) val);
	} else {
		return(NULL);
	}
}

static int
GetCount(char *ptr)
{
	int count = 1;
	if (ptr == NULL) return 1;
	if (*ptr == 'i' || *ptr == 'I') {
		return -1;
	} else if (isdigit(*ptr)) {
		count = strtol(ptr, NULL, 0);
	}
	return(count);
}

static unsigned long
GetData(char *data)
{
	if (data != NULL) {
		return(strtoul(data, NULL, 0));
	} else return 0;
}



static int
DoCommand(char *ptr, char *OldLine)
{
	int ret = 1;
	char *word = GetWord(ptr);
	if (word != NULL) {
		switch(*word) {
			case 'b' : {
				char*word = GetWord(ptr);
				unsigned long *StartAddr = GetAddress(word);
				char *AddrCnt = GetWord(ptr);
				char *StartData = GetWord(ptr);
				char *RptCnt = GetWord(ptr);
				char *Option = GetWord(ptr);
				if (StartAddr == NULL || AddrCnt == NULL || StartData == NULL) {
					PrintBlockHelp();
				} else {
					int Type = 0;
					int RepeatCnt = 1;
					if (RptCnt != NULL) { 
						if (*RptCnt == 'i' || *RptCnt == 'I') {
							RepeatCnt = -1;
						} else if (*RptCnt == 'r' || *RptCnt == 'R') {
							Type = 1;
						} else if (*RptCnt == 'w' || *RptCnt == 'W') {
							Type = 2;
						} else RepeatCnt = GetCount(RptCnt);
					}
					if (Option != NULL) { 
						if (*Option == 'r' || *Option == 'R') {
							Type = 1;
						} else if (*Option == 'w' || *Option == 'W') {
							Type = 2;
						}
					}
					if (RepeatCnt < 0) {
						MustStop = 0;
						int tid = taskSpawn("BlockLoop", 50, 0, 2000, (FUNCPTR) BlockLoop,(int) StartAddr,(int) GetData(AddrCnt),(int) GetData(StartData), RepeatCnt,(int) Type,0,0,0,0,0);
					} else {
						BlockLoop( StartAddr,GetData(AddrCnt),GetData(StartData),RepeatCnt,Type);
					}
				}

			} break;
			case 'e' :
				printf("%s", ptr);
			case '#' :
				break;
			case 's' :
				MustStop = 1;
				break;
			case 'h' :
				Help();
				break;
			case 'f' : {
				char *filename = GetFile(ptr);
				if (filename != NULL) {
					printf("Running File :%s:\n", filename);
					FILE *fp = fopen(filename, "r");
					if (fp == NULL) {
						printf("Cannot open %s\n", filename);
					} else {
						Run(fp, 0, OldLine);
						fclose(fp);
					}
				} else PrintFileHelp();
				} break;
			case 'l' :
			case 'L' : {
				ll(".");
				} break;
			case 'c' :
			case 'C' : {
				char *Dir = GetFile(ptr);
				char buf[1000];
				if (Dir != NULL) {
					chdir(Dir);
					cd(Dir);
					getcwd(&buf[0], 1000);
					printf("current dir: %s\n", buf);
				}
				} break;
			case 't' : 
			case 'T' : {
				char *addressword = GetWord(ptr);
				char *dataword = GetWord(ptr);
				char *maskword = GetWord(ptr);
				char *countword = GetWord(ptr);
				int verbose = 1;
				if (addressword == NULL || dataword == NULL || maskword == NULL) {
					PrintTestHelp();
				} else {
					volatile unsigned long *address = GetAddress(addressword);
					unsigned long data = GetData(dataword);
					unsigned long mask = GetData(maskword);
					int count = GetCount(countword);
					if (address != NULL) {
						if (countword != NULL) {
							if (isdigit(*countword) || (*countword == 'i' || *countword == 'I')) {
								countword = GetWord(ptr);
							}
							if (countword != NULL) {
								if (*countword == 'n' || *countword == 'N') {
									verbose = 0;
								}
							}
						}
						*address = data;
						if (count < 0) {
							MustStop = 0;
							int tid = taskSpawn("TestLoop", 50, 0, 2000, (FUNCPTR) TestLoop,(int) address,(int) data,(int) mask, count,verbose,0,0,0,0,0);
							if (verbose) {
								char ch = getchar();
								MustStop = 1;
							}
						} else {
							TestLoop(address,data,mask,count, verbose);
						}
					} else {
						printf("invalid address %s\n", addressword);
						PrintTestHelp();
					}
				}
				} break;
			case 'j' : {
				char *addressword = GetWord(ptr);
				char *dataword = GetWord(ptr);
				char *maskword = GetWord(ptr);
				char *countword = GetWord(ptr);
				int verbose = 1;
				if (addressword == NULL || dataword == NULL || maskword == NULL) {
					PrintTestHelp();
				} else {
					unsigned long *address = GetAddress(addressword);
					unsigned long data = GetData(dataword);
					unsigned long mask = GetData(maskword);
					int count = GetCount(countword);
					if (address != NULL) {
						if (countword != NULL) {
							if (isdigit(*countword) || (*countword == 'i' || *countword == 'I')) {
								countword = GetWord(ptr);
							}
							if (countword != NULL) {
								if (*countword == 'n' || *countword == 'N') {
									verbose = 0;
								}
							}
						}
						if (count < 0) {
							MustStop = 0;
							int tid = taskSpawn("TestLoop", 50, 0, 2000, (FUNCPTR) TestLoop,(int) address,(int) data,(int) mask, count,verbose,0,0,0,0,0);
							if (verbose) {
								char ch = getchar();
								MustStop = 1;
							}
						} else {
							TestLoop(address,data,mask,count, verbose);
						}
					} else {
						printf("invalid address %s\n", addressword);
						PrintTestHelp();
					}
				}
				} break;
			case 'w' : {
				char *addressword = GetWord(ptr);
				char *dataword = GetWord(ptr);
				char *countword = GetWord(ptr);
				int verbose = 0;
				if (addressword == NULL || dataword == NULL ) {
					PrintWriteHelp();
				} else {
					unsigned long *address = GetAddress(addressword);
					unsigned long data = GetData(dataword);
					int count = GetCount(countword);
					if (address != NULL) {
						if (countword != NULL) {
							if (isdigit(*countword) || (*countword == 'i' || *countword == 'I')) {
								countword = GetWord(ptr);
							}
							if (countword != NULL) {
								if (*countword == 'v' || *countword == 'V') {
									verbose = 1;
								}
							}
						}
						if (count < 0) {
							MustStop = 0;
							int tid = taskSpawn("WriteLoop", 50, 0, 2000, (FUNCPTR) WriteLoop,(int) address,(int) data,count,verbose,0,0,0,0,0,0);
							if (verbose) {
								char ch = getchar();
								MustStop = 1;
							}
						} else {
							WriteLoop(address,data,count, verbose);
						}
					} else {
						printf("invalid address %s\n", addressword);
						PrintWriteHelp();
					}
				}
					
				} break;
			case 'r' : {
				char *addressword = GetWord(ptr);
				char *countword = GetWord(ptr);
				if (addressword == NULL) {
					PrintReadHelp();
				} else {
					unsigned long *address = GetAddress(addressword);
					int verbose = 1;
					int count = 1;
					if (countword != NULL) {
						if (isdigit(*countword) || (*countword == 'i' || *countword == 'I')) {
							count = GetCount(countword);
							countword = GetWord(ptr);
						}
						if (countword != NULL) {
							if (*countword == 'n' || *countword == 'N') {
								verbose = 0;
							}
						}
					}
					if (address != NULL) {
						if (count < 0) {
							MustStop = 0;
							int tid = taskSpawn("ReadLoop", 50, 0, 2000, (FUNCPTR) ReadLoop,(int) address,count, verbose,0, 0,0,0,0,0,0);
							if (verbose) {
								char ch = getchar();
								MustStop = 1;
							}
						} else {
							ReadLoop(address,count, verbose);
						}
					} else {
						printf("invalid address %s\n", addressword);
						PrintReadHelp();
					}
				}
					
				} break;
			case 'q' :
				printf("BYE\n");
				ret = 0;
				break;
			default:
				break;
		}
	}
		
	return(ret);
}

static int
Run(FILE *fp, int prompt, char *OldLine)
{
	char line[1024];
	line[0] = '\0';
	if (prompt) printf("wktool> ");
	while(GetLine(line, 1023, fp, OldLine)) {
		if (!DoCommand(&(line[0]), OldLine)) {
			break;
		} else {
			if (prompt) printf("wktool> ");
		}
	}
}


void
wktool()
{

	char OldLine[1024];
	OldLine[0] = '\0';
	printf("\n\n*** wktool built %s\n\n", __DATE__);

	Run(stdin, 1, OldLine);
}
