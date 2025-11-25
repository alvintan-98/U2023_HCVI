#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <evBoardStuff.hxx>

static int
TestWord(volatile unsigned long *Addr, unsigned long Mask, unsigned long expect, unsigned long &FailCount, 
	unsigned long &TotalTestCount, int verbose = 1)
{
	volatile unsigned long value = *Addr;
	TotalTestCount++;
	if ((value & Mask) != (expect & Mask)) {
		FailCount++;
		if (FailCount < 20) {
			if (verbose) printf("\t\tERROR: Address 0x%08X Expected  0x%08X got 0x%08X [total tested = 0x%08x fail count = 0x%08x]\n",
				(unsigned long) Addr, (expect & Mask), (value & Mask), TotalTestCount, FailCount);
		}
	}
	return(FailCount < 20);
}

class MemoryPatternObj
{
    public:
	enum PatternType {
		P_START,
		P_ZEROS,
		P_ONES,
		P_CHECKER,
		P_NCHECKER,
		P_UNIQUE,
		P_WALKONE,
		P_WALKZERO,
		P_END,
		P_USER_DEF
	};

	PatternType Type;
	unsigned long *Data;
	int Size;
	int DataCount;
	int Count;
	unsigned long Mask;

	MemoryPatternObj(unsigned long mask, PatternType type = P_START, int size = 0) {
		Mask = mask;
		Type = type;
		Data = NULL;
		Size = 0;
		DataCount = 0;
		Count = 0;
		if (type == P_USER_DEF) {
			Data = new unsigned long[size];
			Size = size;
		}
	}
	~MemoryPatternObj() {
		Count = 0;
		Size = 0;
		if (Data != NULL) {
			delete Data;
			Data = NULL;
		}
	}

	void Add(unsigned long data) {
		if (Size > DataCount) {
			Data[DataCount++] = data;
		} else {
			if (Data != NULL) {
				unsigned long *newData = new unsigned long[Size*2];
				for(int cnt = 0; cnt < Size; cnt++) {
					newData[cnt] = Data[cnt];
				}
				delete Data;
				Data = newData;
				Size = Size * 2;
				Data[DataCount++] = data;
			}
		}
	}

	void Reset() { Count = 0; }
	void ResetType() { Type = P_START; Reset(); }
	void NextType() { ((int) Type)++; }
	int LastType() { return (Type == P_END); }
	void SetType(PatternType type) { Type = type; Reset(); }
	unsigned long Get() ;
	const char *Heading() ;
	unsigned long Next();

	int GetSize() { return DataCount; }
	unsigned long *GetPtr() { return Data; }
};


unsigned long MemoryPatternObj::
Get()
{
	if (Type == P_START) {
        ((int) Type)++;
	}
	if (Type == P_END) {
		Type = P_START;
	}
	unsigned long val = 0;
	switch(Type) {
	case P_ZEROS:
		val = 0;
		break;
	case P_ONES:
		val = Mask;
		break;
	case P_CHECKER:
		if (Count & 1) {
			val = 0x55555555 & Mask;
		} else val = 0xAAAAAAAA & Mask;
		break;
	case P_NCHECKER:
		if  (!(Count & 1)) {
			val = 0x55555555 & Mask;
		} else val = 0xAAAAAAAA & Mask;
		break;
	case P_WALKONE:
		val = 1 << Count;
		if ((val & Mask) == 0) {
			Count = 0;
			val = 1;
		}
		break;
	case P_WALKZERO:
		val = 1 << Count;
		if ((val & Mask) == 0) {
			Count = 0;
			val = 1;
		}
		val = (~val & Mask);
		break;
	case P_UNIQUE:
		if (Count != 0 && (Count & Mask) == 0) {
			Count = 1;
		}
		val = Count & Mask;
		break;
	case P_USER_DEF:
		if (Count >= Size) {
			Count = 0;
		}
		if (Data != NULL) {
			val = Data[Count];
		}
		break;
	default:
		break;
	}
	return val;
}

const char *MemoryPatternObj::
Heading()
{
	if (Type == P_START) {
         ((int) Type)++;
	}
	if (Type == P_END) {
		Type = P_START;
	}
	const char *ret = NULL;
	switch(Type) {
	case P_ZEROS:
		ret = "All Zero";	
		break;
	case P_ONES:
		ret = "All One";
		break;
	case P_CHECKER:
		ret = "Checker Board";
		break;
	case P_NCHECKER:
		ret = "Checker Board Not";
		break;
	case P_WALKONE:
		ret = "Walking One";
		break;
	case P_WALKZERO:
		ret = "Walking Zero";
		break;
	case P_UNIQUE:
		ret = "Unique Data per address";
		break;
	case P_USER_DEF:
		ret = "User Defined";
		break;
	default:
		break;
	}
	return ret;
}

unsigned long MemoryPatternObj::
Next()
{
	Count++;
	return Get();
}


class MemoryTestObj
{
	volatile unsigned long *Start;
	volatile unsigned long *End;
	unsigned long Mask;
	unsigned long FailCount;
	unsigned long TotalTestCount;
	int Verbose;
	
    public:
	void Set(unsigned long start, unsigned long end, unsigned long mask, int verbose = 0) {
		Start = (unsigned long *) start;
		End = (unsigned long *) end;
		Mask = mask;
		FailCount = 0;
		TotalTestCount = 0;
		Verbose = verbose;
	}
	MemoryTestObj(unsigned long start, unsigned long end, unsigned long mask) {
		Set(start,end,mask);
	}
	MemoryTestObj() {
		Set(0,0,0);
	}

	~MemoryTestObj() {}
	void Dump(FILE *fd = stdout);
	int Check(MemoryPatternObj &pattern);
	void Fill(MemoryPatternObj &pattern);
	int FillCheck(MemoryPatternObj &pattern);
};

void MemoryTestObj::
Dump(FILE *fd)
{
	printf(" Address 0x%08X - 0x%08X Mask 0x%08X ", (unsigned long) Start, (unsigned long) End, Mask);
}

int MemoryTestObj::
Check(MemoryPatternObj &pattern)
{
	pattern.Reset();
	unsigned long FailCount = 0;
	unsigned long TotalTestCount = 0;
	volatile unsigned long *ptr = Start;
	if (Verbose) printf("\nChecking Memory for %s Pattern\n", pattern.Heading());
	while(ptr < End) {
		if (!TestWord(ptr, Mask, pattern.Get(), FailCount, TotalTestCount, Verbose)) {
			if (Verbose) printf("*** Test Aborted ***\n");
			break;
		}
		pattern.Next();
		ptr++;
	}
	if (Verbose) printf("Total Test Count = 0x%08x Total Failed Count = 0x%08X\n", TotalTestCount, FailCount);
	return(FailCount);
}

void MemoryTestObj::
Fill(MemoryPatternObj &pattern)
{
	volatile unsigned long *ptr = Start;
	pattern.Reset();
	while(ptr < End) {
		*ptr = pattern.Get();
		pattern.Next();
		ptr++;
	}
}

int MemoryTestObj::
FillCheck(MemoryPatternObj &pattern)
{
	unsigned long FailCount = 0;
	unsigned long TotalTestCount = 0;
	volatile unsigned long *ptr = Start;
	pattern.Reset();
	if (Verbose) printf("\nWriting and Checking Memory for %s Pattern\n", pattern.Heading());
	while(ptr < End) {
		*ptr = pattern.Get();

		if (!TestWord(ptr, Mask, pattern.Get(), FailCount, TotalTestCount, Verbose)) {
			if (Verbose) printf("*** Test Aborted ***\n");
			break;
		}
		pattern.Next();
		ptr++;
	}
	if (Verbose) printf("Total Test Count = 0x%08x Total Failed Count = 0x%08X\n", TotalTestCount, FailCount);
	return(FailCount);
}


void
evMemoryTest(int &Status, int verbose, int flag, int mode)
{
	MemoryPatternObj Ones(0xFFFFF, MemoryPatternObj::P_ONES);
	MemoryPatternObj Zeros(0xFFFFF, MemoryPatternObj::P_ZEROS);
	MemoryPatternObj Unique(0xFFFFF, MemoryPatternObj::P_UNIQUE);
	MemoryPatternObj WalkOne(0xFFFFF, MemoryPatternObj::P_WALKONE);
	MemoryPatternObj NChecker(0xFFFFF, MemoryPatternObj::P_NCHECKER);
	MemoryPatternObj Checker(0xFFFFF, MemoryPatternObj::P_CHECKER);
	MemoryPatternObj WalkZero(0xFFFFF, MemoryPatternObj::P_WALKZERO);

	MemoryTestObj Array[10];
	for(int cnt = 0; cnt < 8; cnt++) {
		Array[cnt].Set(0x28000000+(0x1000000*cnt),0x280FFFFF+(0x1000000*cnt),0x3FFFF, verbose);
	}
	Array[cnt++].Set(0x27000000,0x2707FFFF,0x3FFFF, verbose);
	Array[cnt++].Set(0x26000000,0x2607FFFF,0x3FFFF, verbose);

	for(cnt = 0; cnt < 10; cnt++) {
		int code = 0xFF00;
		if (flag & (0x1 << cnt)) {
			int FailCount = 0;
			printf("Testing ");
			Array[cnt].Dump();
			if (mode & 0x001) {
				code = code & ~0x0100;
				Array[cnt].Fill(Ones);
				FailCount += Array[cnt].Check(Ones);
				code = code | ( FailCount ? 0x0001 : 0x0000);
			}
			if (mode & 0x002) {
				if (!FailCount)  {
					code = code & ~0x0200;
					Array[cnt].Fill(Unique);
					FailCount += Array[cnt].Check(Unique);
					code = code | ( FailCount ? 0x0002 : 0x0000);
				}
			}
			if (mode & 0x004) {
				if (!FailCount)  {
					code = code & ~0x0400;
					if (code & 0x0200) {
						Array[cnt].Fill(Unique);
					}
					Array[(cnt + 1) & 0x7].Fill(WalkOne);
					FailCount += Array[cnt].Check(Unique);
					code = code | ( FailCount ? 0x0004 : 0x0000);
				}
			}
			if (mode & 0x008) {
				if (!FailCount)  {
					code = code & ~0x0800;
					if ((code & 0x0600) == 0x0600) {
						Array[cnt].Fill(Unique);
					}
					FailCount += Array[cnt].Check(Unique);
					for(int tcnt = 0; tcnt < 8; tcnt+=2) {
						if (tcnt != cnt) Array[tcnt].Fill(Ones);
					}
					FailCount += Array[cnt].Check(Unique);
					code = code | ( FailCount ? 0x0008 : 0x0000);
				}
			}
			if (mode & 0x010) {
				if (!FailCount)  {
					code = code & ~0x1000;
					Array[cnt].Fill(NChecker);
					FailCount += Array[cnt].Check(NChecker);
					code = code | ( FailCount ? 0x0010 : 0x0000);
				}
			}
			if (mode & 0x020) {
				if (!FailCount)  {
					code = code & ~0x2000;
					Array[cnt].Fill(Checker);
					FailCount += Array[cnt].Check(Checker);
					code = code | ( FailCount ? 0x0010 : 0x0000);
				}
			}
			if (mode & 0x040) {
				if (!FailCount)  {
					code = code & ~0x4000;
					Array[cnt].Fill(WalkZero);
					FailCount += Array[cnt].Check(WalkZero);
					code = code | ( FailCount ? 0x0010 : 0x0000);
				}
			}
			if (FailCount) {
				Status |= (1 << cnt);
				printf("*** Failed *** Code = 0x%04x\n", code);
			} else {
				printf("    Passed     Code = 0x%04x\n", code);
			}
		}
	}
}

static UINT32 Buffer[1000];
static UINT32 Buffer_Expect[1000];
int
evDMATest_i(int adrc, int datc, int off, int size, int verbose)
{
	UINT32 offset = (((adrc * 2) + datc) << 24);
	volatile UINT32 *ptr = (UINT32 *) (0x28000000 + offset);
	if(verbose) printf("DMA Test Testing 0x%08X\n", ptr);
	for(int cnt = 100; cnt < 900; cnt++) {
		Buffer_Expect[cnt-100] = (adrc << 8 | datc << 9 |((cnt+adrc+datc) | ((cnt+adrc+datc) << 12))) & 0x3FFFF;
		*ptr++ = Buffer_Expect[cnt-100];
	}
	for(cnt = 0; cnt< 800; cnt++) Buffer[cnt] = 0;
	evHugoDMA(adrc, datc, off, size, Buffer);
	int haveerror = 0;
	int haveerroraddr = 0;
	int errcnt = 0;
	int havezeroproblem = 0;
	for(cnt = 0; cnt< size; cnt++) {
		if ((Buffer[cnt]) != (Buffer_Expect[cnt+(off/4)])){
			if (!haveerror && cnt) haveerroraddr = cnt;
			if (cnt == 0) {
				havezeroproblem = 1;
			} else {
				haveerror = 1;
				errcnt++;
			}
			// if(verbose) printf("ERROR: [%04d]0x%08X != 0x%08X \n", cnt, Buffer[cnt], Buffer_Expect[cnt+(off/4)]);
			if (errcnt > 10) {
				if(verbose) printf("too many errors -- aborting --\n");
				break;
			}
		}
	}

	if (haveerror || havezeroproblem) {
		if (verbose) printf("*** FAILED *** \n");
		if (havezeroproblem) {
			if (verbose) printf("\t Only Location 0 fails \n");
			if (verbose) printf("\t[%04d]0x%08X%s0x%08X \n", 0, Buffer[0], 
				Buffer[0] != Buffer_Expect[(off/4)] ? "!=" : "  ",Buffer_Expect[(off/4)]);
		} else {
			if (size < 20) {
				for(cnt = 0; cnt < size; cnt++) {
				    if(verbose) printf("\t[%04d]0x%08X%s0x%08X \n", cnt, Buffer[cnt], 
					Buffer[cnt] != Buffer_Expect[cnt+(off/4)] ? "!=" : "  ",
					Buffer_Expect[cnt+(off/4)]);
				}
			} else {
				for(cnt = (haveerroraddr > 10 ? haveerroraddr-10: 0) ; cnt < (haveerroraddr +10 < size ? haveerroraddr + 10 : size) ; cnt++) {
				    if(verbose) printf("\t[%04d]0x%08X%s0x%08X \n", cnt, Buffer[cnt], 
					Buffer[cnt] != Buffer_Expect[cnt+(off/4)] ? "!=" : "  ",Buffer_Expect[cnt+(off/4)]);
				}
			}
		}
				
	} else {
		printf("\nPASSED\n");
		for(cnt = 0; cnt < (size > 10 ? 10:size); cnt++) {
			    if(verbose) printf("\t[%04d]0x%08X    0x%08X \n", cnt, Buffer[cnt], Buffer_Expect[cnt+(off/4)]);
		}
	}
	return(!haveerror);
}

void 
evDMATest(int &Status, int verbose, int flag, int mode)
{
	int BitCnt = 0;
	printf("Testing DMA function ");
	for(int Addr = 0 ; Addr < 4; Addr++) {
		for(int datc = 0; datc < 2; datc++) {
			if ((flag & (1 << BitCnt))) {
				if (!evDMATest_i(Addr, datc, 0, 701, verbose)) {
					Status |= (1 << BitCnt);
				}
			}
			BitCnt++;
		}
	}
	if (Status) {
		printf("DMA Function Failed 0x%08X\n", Status);
	} else printf("\n");
}

void 
evRegTest(int &Status, int verbose, int flag, int mode)
{
	printf("Register Test Not Supported yet!\n");
}
 

int
evBoardTest(int flag)
{
	int TotalStatus = 0;
	int Status = 0;

	evMemoryTest(Status, 0, 0xFFFF, 0x09);
	evHugoRMWStatus(Status);
	TotalStatus |= Status;
					      
	Status = 0;                        
	evRegTest(Status, 0, 0xFFFF, 0x09);                  
	Status <= 12;           
	evHugoRMWStatus(Status);
	TotalStatus |= Status;                               
							     
	Status = 0;                        
	evDMATest(Status, 0, 0xFFFF, 0x09);
	Status <= 16;           
	evHugoRMWStatus(Status);
	TotalStatus |= Status;                               

	return(TotalStatus);
}

int
evBdTest()
{
	int Status = 0;
	int done = 0;
	while(!done) {
		printf("DPRO Lite Board Test: \n");
		printf("\t a - All Tests\n");
		printf("\t m - Memory Test\n");
		printf("\t d - DMA Test\n");
		printf("\t r - Register Test\n");
		printf("\t q - quit\n");
		printf(" -> ");
		char ret[100];
		fgets(ret, 100, stdin);
		switch(ret[0]) {
			case 'a' : {
				Status = 0;
				evMemoryTest(Status, 1, 0xFFFFFFFF, 0xFFFFFFFF);
				evDMATest(Status, 1, 0xFFFFFFFF, 0xFFFFFFFF);
				if (Status) {
					printf("*** FAIL ***\n");
				} else {
					printf("*** PASS ***\n");
				}
			} break;
			case 'q' : {
				done = 1;
			} break;
			case 'd' : {
				int done = 0;
				unsigned long Flag = 0xFFFFFFFF;
				unsigned long Mode = 0xFFFFFFFF;
				while(!done) {
					Status = 0;
					printf("DPRO Lite DMA  Test  memory selected = 0x%08X Tests selected = 0x%08X \n", Flag, Mode);
					printf("\t a - select All Tests\n");
					printf("\t b - select memory banks to run\n");
					printf("\t t - select tests to run\n");
					printf("\t r - run selected memory test\n");
					printf("\t q - quit\n");
					printf(" d-> ");
					fgets(ret, 100, stdin);
					switch(ret[0]) {
						case 'q' : done = 1;
							break;
						case 'a' : {
							Mode = 0xFFFFFFFF;
							Flag = 0xFFFFFFFF;
						} break;
						case 'b' : {
							printf("Enter bit map of memories to run [ie: 0x9 is memory 0 and memory 3] -> ");
							fgets(ret, 100, stdin);
							Flag = strtoul(ret, NULL, 0);
						} break;
						case 't' : {
							printf("Enter bit map of Tests to run -> ");
							fgets(ret, 100, stdin);
							Mode = strtoul(ret, NULL, 0);
						} break;
						case 'r' : {
							evDMATest(Status, 1, Flag, Mode);
							if (Status) {
								printf("*** FAIL ***\n");
							} else {
								printf("*** PASS ***\n");
							}
						} break;
						default: {
							printf("??\n");
						} break;
					}
				}
			} break;
			case 'm' : {
				int done = 0;
				unsigned long Flag = 0xFFFFFFFF;
				unsigned long Mode = 0xFFFFFFFF;
				while(!done) {
					Status = 0;
					printf("DPRO Lite Memory Test  memory selected = 0x%08X Tests selected = 0x%08X \n", Flag, Mode);
					printf("\t a - select All Tests\n");
					printf("\t b - select memory banks to run\n");
					printf("\t t - select tests to run\n");
					printf("\t r - run selected memory test\n");
					printf("\t q - quit\n");
					printf(" m-> ");
					fgets(ret, 100, stdin);
					switch(ret[0]) {
						case 'q' : done = 1;
							break;
						case 'a' : {
							Mode = 0xFFFFFFFF;
							Flag = 0xFFFFFFFF;
						} break;
						case 'b' : {
							printf("Enter bit map of memories to run [ie: 0x9 is memory 0 and memory 3] -> ");
							fgets(ret, 100, stdin);
							Flag = strtoul(ret, NULL, 0);
						} break;
						case 't' : {
							printf("Enter bit map of Tests to run -> ");
							fgets(ret, 100, stdin);
							Mode = strtoul(ret, NULL, 0);
						} break;
						case 'r' : {
							evMemoryTest(Status, 1, Flag, Mode);
							if (Status) {
								printf("*** FAIL ***\n");
							} else {
								printf("*** PASS ***\n");
							}
						} break;
						default: {
							printf("??\n");
						} break;
					}
				}
				} break;
			case 'r' : {
				Status = 0;
				evRegTest(Status, 1, 0xFFFFFFFF, 0xFFFFFFFF);
				if (Status) {
					printf("*** FAIL ***\n");
				} else {
					printf("*** PASS ***\n");
				}
				
			} break;
			default : {
				printf("??");
			} break;
		}
	}
	
}



