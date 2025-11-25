#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"

#include "testerbus/manager/TesterBusIf.h"

#include <sstream>
#include <fstream>
#include <iomanip>

using namespace LTXC;

//----------------------------------------------------------------------------------
class TBus : public Cosmos::UnitTest
{
public:
	TBus(int argc, char *argv[]);
	~TBus() {};
	void Run();

private:
	bool processInput(int argc, char *argv[]);
	void printHelp();

	int displayAll;
	bool doCheck;
};

//----------------------------------------------------------------------------------
TBus::TBus(int argc, char *argv[]):
	displayAll(0), doCheck(true)
{
	bool error = false;
	try {
		error = processInput(argc, argv);
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << err.what() << std::endl;
		error = 1;
	}
	if (error)
		printHelp();
}

bool TBus::processInput(int argc, char *argv[])
{
	doCheck = true;
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if (((c = *cptr++) != '-') && (c != '?')) {
			error = true;
			continue;
		}
		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
		else if (token == "displayall") displayAll = 1;
		else if (token == "nocheck")    doCheck    = false;
		else error = 1;
	}
	return (error);
}

void TBus::printHelp() {
	std::cout << std::endl
			  << " testerBusTest [options]: "           << std::endl
			  << "  -pause      :: Pause with CIN for attaching debugger." << std::endl
			  << "  -noCheck    :: Do not run data access tests."          << std::endl
			  << "  -displayall :: Display all test info."                 << std::endl
			  << std::endl;
}

void TBus::Run()
{
	if (doCheck) {
		UT_CONFIRM(Core::TesterBusIf().isSimMode());
		std::cout << std::endl;
	}
	else std::cout << "No files given for scanning."<< std::endl;
}

namespace {
	void printIt(const char *name, void *intbl, int sz) {
		unsigned long long *tbl = (unsigned long long *) intbl;
		std::cout<<std::endl<<" Word print: "<<name<<std::endl<<std::hex<<std::setfill('0');
		for(int i(0); i < sz; ++i) {
			union {
				unsigned long long whole;
				unsigned  int  dword[2];
				unsigned short word[4];
				unsigned char  bytes[8];
			} splitter;
			splitter.whole = tbl[i];

			std::cout<<" 0x"<<std::setw(16)<<splitter.whole<<" ==";
			for(int j(0); j < 2; ++j)
				std::cout<<(char)' '<<std::setw(8)<<splitter.dword[j];
			std::cout<<" ==";
			for(int j(0); j < 4; ++j)
				std::cout<<(char)' '<<std::setw(4)<<(int)splitter.word[j];
			std::cout<<" ==";
			for(int j(0); j < 8; ++j)
				std::cout<<(char)' '<<std::setw(2)<<(int)splitter.bytes[j];
			std::cout<<std::endl;
		}
		std::cout<<std::dec<<std::setfill(' ');
	}

	void shortWalk(unsigned char *tbl, int sz) {
		std::cout<<std::endl<<" ShortWalk print: "<<std::endl<<std::hex<<std::setfill('0');
		sz -= 8;
		for(int i(0); i < sz; ++i) {
			std::cout<<" ByteIndex["<<i<<"]= 0x"
					 <<std::setw(4)<<*((unsigned short*)&tbl[i])
					 <<std::endl;
		}
		std::cout<<std::dec<<std::setfill(' ');
	}

	void intWalk(unsigned char *tbl, int sz) {
		std::cout<<std::endl<<" IntWalk print: "<<std::endl<<std::hex<<std::setfill('0');
		sz -= 8;
		for(int i(0); i < sz; ++i) {
			std::cout<<" ByteIndex["<<i<<"]= 0x"
					 <<std::setw(8)<<*((unsigned int*)&tbl[i])
					 <<std::endl;
		}
		std::cout<<std::dec<<std::setfill(' ');
	}

	void longWalk(unsigned char *tbl, int sz) {
		std::cout<<std::endl<<" LongWalk print: "<<std::endl<<std::hex<<std::setfill('0');
		sz -= 8;
		for(int i(0); i < sz; ++i) {
			std::cout<<" ByteIndex["<<i<<"]= 0x"
					 <<std::setw(16)<<*((unsigned long long*)&tbl[i])
					 <<std::endl;
		}
		std::cout<<std::dec<<std::setfill(' ');
	}

	void shiftIt(unsigned int rval, int numbits)
	{
		std::cout<<" shiftIt 0x"<<std::hex<<std::setfill('0');
		rval >>= 32-numbits;
		std::cout<<std::setw(8)<<rval;
		std::cout<<std::dec<<std::setfill(' ')<<std::endl;
	}

	unsigned long long tbl1[] = { 0x8070605004030201LL,   0x8877665544332211LL };
	unsigned int       tbl2[] = { 0x04030201, 0x80706050, 
								  0x44332211, 0x88776655 };
	unsigned short     tbl3[] = { 0x0201, 0x0403, 0x6050, 0x8070, 
								  0x2211, 0x4433, 0x6655, 0x8877 };
	unsigned char      tbl4[] = { 0x01, 0x02, 0x03, 0x04, 0x50, 0x60, 0x70, 0x80, 
								  0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88 };
}

int main(int argc, char *argv[])
{
	TBus test(argc, argv);
	test.DoRun();

	printIt("LL   Tbl:", tbl1, sizeof(tbl1)/sizeof(long long));
	printIt("Int  Tbl:", tbl2, sizeof(tbl2)/sizeof(long long));
	printIt("ShortTbl:", tbl3, sizeof(tbl3)/sizeof(long long));
	printIt("Char Tbl:", tbl4, sizeof(tbl4)/sizeof(long long));

	shortWalk(tbl4, sizeof(tbl4));
	intWalk  (tbl4, sizeof(tbl4));
	longWalk (tbl4, sizeof(tbl4));

	shiftIt(0xffffffff, 14);
}
