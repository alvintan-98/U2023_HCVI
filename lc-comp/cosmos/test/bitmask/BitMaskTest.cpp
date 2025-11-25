#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "cosmlib/time/LoopTimer.h"
#include "cosmlib/bitmask/BitMask.h"

#include "cosmlib/numeric/Random.h"

#include <set>
#include <string>
#include <fstream>
#include <vector>
#include <cstdlib>

using namespace LTXC;
using LTXC::Cosmos::BitMask;

class BitMaskTest : public Cosmos::UnitTest
{
public:
	BitMaskTest(int argc, char *argv[]);
	~BitMaskTest() {};
	void Run();

private:
	void testCreate();
	bool testSpeed();
	bool testIterShiftSpeed();
	void BitMaskTestLogicTests();
	void BitMaskSetIndexTests();
	void DoShiftTest();
	bool _testShift(const Cosmos::BitMask&);

	bool processInput(int argc, char *argv[]);
	void printHelp();
	bool checkSpeed;
	bool diffForce;
	bool speedOnly;
	bool dlogAll;

    unsigned int ranSeed;
    std::string testFile;
};

//----------------------------------------------------------------------------------
BitMaskTest::BitMaskTest(int argc, char *argv[]):
	checkSpeed(0), diffForce(0), speedOnly(0), dlogAll(0), ranSeed(0)
{
	bool error = false;
	try {
		error = processInput(argc, argv);
	}
	catch (char *str) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << " " << str << std::endl;
		error = 1;
	}
	if (error)
		printHelp();
}

bool BitMaskTest::processInput(int argc, char *argv[])
{
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if ((c = *cptr++) != '-') return (1);

		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if      (token == "checkspeed") checkSpeed = diffForce = 1;
		else if (token == "nodiff")     diffForce  = 0;
		else if (token == "speedonly")  speedOnly  = 1;
		else if (token == "dlogall")    dlogAll    = 1;
		else if (token == "seed")       ranSeed    = strtol(cptr,0,0);
		else if (token == "testfile")   testFile   = cptr;
		else if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
	}
	return (error);
}

//------------------------------------------------------------------------------------------------
void BitMaskTest::printHelp()
{
	std::cout << std::endl
			  << " BitMaskTest parameters: "                                               << std::endl
			  << "  -checkSpeed :: If given, speed tests run and test limits."                << std::endl
			  << "                 This forces an Output diff so Datalog shows differences."  << std::endl
			  << "  -speedOnly  :: Only run speed test."                                      << std::endl
			  << "  -seed=X     :: Use value X as the randon number seed value."              << std::endl
			  << "  -testfile=N :: FileName N as input to Sort test."                         << std::endl
			  << "  -noDiff     :: If given, with checkSpeed, no output diff is forced."      << std::endl
			  << "  -dlogAll    :: Dlog extra info where available."                          << std::endl
			  << "  -pause      :: Pause with CIN for attaching debugger."                    << std::endl
			  << std::endl;
}

//----------------------------------------------------------------------------------
void BitMaskTest::Run()
{
	std::cout << "// sizeof(BitMask()) == "<<sizeof(BitMask)<<std::endl;
	testSpeed();
	testIterShiftSpeed();
	if (!speedOnly) {
		testCreate();
		BitMaskTestLogicTests();
		BitMaskSetIndexTests();
		DoShiftTest();
	}
	if (diffForce) std::cout <<std::endl<< "xxxx Forcing Diff for unitTesting compare dump. xxxx"<<std::endl;
}


void BitMaskTest::BitMaskTestLogicTests (){

	{
		BitMask maskSiga;
		BitMask maskNew1("584,472,712,664");
		std::cout << "used= " << maskSiga << std::endl;
		std::cout << "new = " << maskNew1 << std::endl;
		maskSiga |= maskNew1;
		BitMask maskNew2("592,456,720,648");
		std::cout << "used= " << maskSiga << std::endl;
		std::cout << "new = " << maskNew2 << std::endl;
		maskSiga |= maskNew2;
		BitMask maskNew3("389,518,837,774");
		std::cout << "used= " << maskSiga << std::endl;
		std::cout << "new = " << maskNew3 << std::endl;
		maskSiga |= maskNew3;
		std::cout << "used= " << maskSiga << std::endl;
	}


	BitMask maskM ("320-383");
	BitMask maskC ("840,888");
	int abf = 10;
	BitMask maskA ("6,8");
	BitMask maskB ("324,343");
	BitMask maskD ("6,8,343");
	BitMask maskDp("343,8,5");
	BitMask maskE ("372,840,888");

	BitMask maskEp("259,515");
	BitMask maskEj("515");
	std::cout << "mEp= " << maskEp << std::endl;
	maskEp = "259,515,525,530";
	std::cout << "mEp= " << maskEp << std::endl;
	maskEp -= 259;
	std::cout << "mEp= " << maskEp << std::endl;
	maskEp += 999;
	std::cout << "mEp= " << maskEp << std::endl;	
	maskEp |= maskEj;
	std::cout << "mEp= " << maskEp << std::endl;	
	maskEp -= 999;
	maskEp += 259;
	std::cout << "mEp= " << maskEp << std::endl;	
	maskEp |= maskEj;
	std::cout << "mEp= " << maskEp << std::endl;	

	maskEp = "888,840,373";
	std::cout << "mEp= " << maskEp << std::endl;

	BitMask maskEx(maskE);
	BitMask maskEy = maskE;
	maskEx = maskEx;
	maskEx.insert(1024,1024);

	std::cout << "mE = " << maskE  << std::endl;
	std::cout << "mEx= " << maskEx << std::endl;
	std::cout << "mEy= " << maskEy << std::endl;

	BitMask maskJ("0-127");
	maskEx = maskJ;
	maskEy.clear();
	BitMask maskK = maskM;

	std::cout << "mJ = " << maskJ  << std::endl;
	std::cout << "mK = " << maskK  << std::endl;
	std::cout << "mEx= " << maskEx << std::endl;
	std::cout << "mEy= " << maskEy << std::endl;
	
	maskK += 1;
	std::cout << "mK = " << maskK  << std::endl;

	BitMask maskL;
	for (int i = 256; (i < 275); i++) 
		maskL += i;

	std::cout << "mL = " << maskL  << std::endl;
	maskL += 1;
	std::cout << "mL = " << maskL  << std::endl;
	maskL += abf;

	std::cout << "mM = " << maskM  << std::endl;
	std::cout << "mA = " << maskA  << std::endl;
	std::cout << "mB = " << maskB  << std::endl;
	std::cout << "mC = " << maskC  << std::endl;
	std::cout << "mD = " << maskD  << std::endl;

	BitMask maskH("1,3,5,7,9,11,13,15,17");
	BitMask maskI("0,2,4,6,8,10,12,14,16,18");

	std::cout << "mM = " << maskM  << std::endl;
	std::cout << "mA = " << maskA  << std::endl;
	std::cout << "mB = " << maskB  << std::endl;
	std::cout << "mC = " << maskC  << std::endl;
	std::cout << "mD = " << maskD  << std::endl;
	std::cout << "mDp= " << maskDp << std::endl;
	std::cout << "mE = " << maskE  << std::endl;
	std::cout << "mEp= " << maskEp << std::endl;
	std::cout << "mH = " << maskH  << std::endl;
	std::cout << "mI = " << maskI << std::endl;
	std::cout << std::endl;

	BitMask maskAo;
	BitMask maskAa;
	maskAa  = maskA;
	maskAa &= maskM;
	maskAo  = maskA;
	maskAo |= maskM;

	BitMask maskBo;
	BitMask maskBa;
	maskBa  = maskB;
	maskBa &= maskM;
	maskBo  = maskB;
	maskBo |= maskM;

	BitMask maskCo;
	BitMask maskCa;
	maskCa  = maskC;
	maskCa &= maskM;
	maskCo  = maskC;
	maskCo |= maskM;

	BitMask maskDo;
	BitMask maskDa;
	maskDa  = maskD;
	maskDa &= maskM;
	maskDo  = maskD;
	maskDo |= maskM;

	BitMask maskEo;
	BitMask maskEa;
	maskEa  = maskE;
	maskEa &= maskM;
	maskEo  = maskE;
	maskEo |= maskM;

	BitMask maskFo;
	BitMask maskFa;
	maskFa  = maskA;
	maskFa &= maskC;
	maskFo  = maskC;
	maskFo |= maskA;


	BitMask maskHo;
	BitMask maskIo;
	maskHo  = maskH;
	maskHo ^= maskI;
	maskIo  = maskI ^ maskH;
	
	std::cout << "mA & mM = " << maskAa << std::endl;
	std::cout << "mB & mM = " << maskBa << std::endl;
	std::cout << "mC & mM = " << maskCa << std::endl;
	std::cout << "mD & mM = " << maskDa << std::endl;
	std::cout << "mE & mM = " << maskEa << std::endl;
	std::cout << "mA & mC = " << maskFa << std::endl;
	std::cout << std::endl;
	std::cout << "mA | mM = " << maskAo << std::endl;
	std::cout << "mB | mM = " << maskBo << std::endl;
	std::cout << "mC | mM = " << maskCo << std::endl;
	std::cout << "mD | mM = " << maskDo << std::endl;
	std::cout << "mE | mM = " << maskEo << std::endl;
	std::cout << "mA | mC = " << maskFo << std::endl;
	std::cout << " maskH ^= maskI = " << maskHo << std::endl;
	std::cout << "maskH ^ maskI = " << maskIo << std::endl;
	std::cout << std::endl;

	std::cout << (( maskHo ==  maskIo ) ? "maskHo == maskIo == True" : "maskHo == maskIo == False") << std::endl;
	std::cout << (( maskH !=  maskI ) ? "maskH != maskI == True" : "maskH != maskI == False") << std::endl;
	std::cout << ((maskA .hasIntersect( maskC)) ? "mA && mC == True" : "mA && mC == False") << std::endl;

	// Test -=  += operations
	BitMask tmpB = maskA - maskC;
	BitMask tmpD = maskA + maskC;
	std::cout << "tB = mA - mC == " << tmpB << std::endl;
	std::cout << "tD = mA + mC == " << tmpD << std::endl;
	std::cout << "tD - ma = mA + mC - mA == " << (tmpD - maskA) << std::endl;
	std::cout << "tD- mC = mA + mC - mC == " << (tmpD - maskC) << std::endl;

	// Test hasIntersect, hasUnion, hasConjuntion, isInclusive, isExclusive.
	std::cout << "mA Union       mC == " << ((maskA.hasUnion(maskC))      ? "True" : "False") << std::endl;
	std::cout << "mA Intersect   mC == " << ((maskA.hasIntersect(maskC))  ? "True" : "False") << std::endl;
	std::cout << "mA Intersect   tB == " << ((maskA.hasIntersect(tmpB))   ? "True" : "False") << std::endl;
	std::cout << "mA Intersect   tD == " << ((maskA.hasIntersect(tmpD))   ? "True" : "False") << std::endl;
	std::cout << "mA Conjunction mC == " << ((maskA.hasConjunction(maskC)) ? "True" : "False") << std::endl;
	std::cout << "mA Conjunction tB == " << ((maskA.hasConjunction(tmpB)) ? "True" : "False") << std::endl;
	std::cout << "mA Conjunction tD == " << ((maskA.hasConjunction(tmpD)) ? "True" : "False") << std::endl;
	std::cout << "mA isInclusive mC == " << ((maskA.isInclusive(maskC))   ? "True" : "False") << std::endl;
	std::cout << "mA isInclusive tB == " << ((maskA.isInclusive(tmpB))    ? "True" : "False") << std::endl;
	std::cout << "mA isInclusive tD == " << ((maskA.isInclusive(tmpD))    ? "True" : "False") << std::endl;
	std::cout << "mA isExclusive mC == " << ((maskA.isExclusive(maskC))   ? "True" : "False") << std::endl;
	std::cout << "mA isExclusive tB == " << ((maskA.isExclusive(tmpB))    ? "True" : "False") << std::endl;
	std::cout << "mA isExclusive tD == " << ((maskA.isExclusive(tmpD))    ? "True" : "False") << std::endl;


	BitMask bmA("10,20..520");
	BitMask bmB("297,299,306..520,760");
	BitMask bmC("0x200-0x227,0x240-0x267,0x280-0x297");
	std::cout << std::endl;
	std::cout << "BmaskA numBits="<<bmA.numBits()<<", Msk:"<<bmA<<std::endl;
	std::cout << "BmaskB:numBits="<<bmB.numBits()<<", Msk:"<<bmB<<std::endl;
	std::cout << "BmaskC:numBits="<<bmC.numBits()<<", Msk:"<<bmC<<std::endl;
	std::cout << "BmaskA.deltaBits(10,11)       = "<<bmA.deltaBits(10,11)<<std::endl;
	std::cout << "BmaskA.deltaBits(11,19)       = "<<bmA.deltaBits(11,19)<<std::endl;
	std::cout << "BmaskA.deltaBits(10,20)       = "<<bmA.deltaBits(10,20)<<std::endl;
	std::cout << "BmaskA.deltaBits(10,21)       = "<<bmA.deltaBits(10,21)<<std::endl;
	std::cout << "BmaskA.deltaBits(11,10)       = "<<bmA.deltaBits(11,10)<<std::endl;
	std::cout << "BmaskA.deltaBits( 9,11)       = "<<bmA.deltaBits( 9,11)<<std::endl;
	std::cout << "BmaskA.deltaBits(11, 9)       = "<<bmA.deltaBits(11, 9)<<std::endl;
	std::cout << "BmaskA.deltaBits(451,460)     = "<<bmA.deltaBits(451,460)<<std::endl;
	std::cout << "BmaskA.deltaBits(449,460)     = "<<bmA.deltaBits(449,460)<<std::endl;
	std::cout << "BmaskA.deltaBits(460,449)     = "<<bmA.deltaBits(460,449)<<std::endl;
	std::cout << "BmaskA.deltaBits(460,451)     = "<<bmA.deltaBits(460,451)<<std::endl;
	std::cout << "BmaskA.deltaBits(490,1029)    = "<<bmA.deltaBits(490,1029)<<std::endl;
	std::cout << "BmaskA.deltaBits(1029,490)    = "<<bmA.deltaBits(1029,490)<<std::endl;
	std::cout << "BmaskB.deltaBits(10,11)       = "<<bmB.deltaBits(10,11)<<std::endl;
	std::cout << "BmaskB.deltaBits(10,800)      = "<<bmB.deltaBits(10,800)<<std::endl;
	std::cout << "BmaskB.deltaBits(256,327)     = "<<bmB.deltaBits(256,327)<<std::endl;
	std::cout << "BmaskC.deltaBits(256,327)     = "<<bmC.deltaBits(256,327)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x200,0x210) = "<<bmC.deltaBits(0x200,0x210)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x250,0x260) = "<<bmC.deltaBits(0x250,0x260)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x260,0x290) = "<<bmC.deltaBits(0x260,0x290)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x240,0x280) = "<<bmC.deltaBits(0x240,0x280)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x240,0x290) = "<<bmC.deltaBits(0x240,0x290)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x260,0x270) = "<<bmC.deltaBits(0x260,0x270)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x260,0x280) = "<<bmC.deltaBits(0x260,0x280)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x260,0x290) = "<<bmC.deltaBits(0x260,0x290)<<std::endl;
	std::cout << "BmaskC.deltaBits(0x290,0xfff) = "<<bmC.deltaBits(0x290,0xfff)<<std::endl;
}

// same as - but using the iterator
static void subrMasks(const BitMask &mask1, const BitMask &mask2, BitMask &diffMask)
{
	diffMask = mask1;
	for (BitMask::iterator i(mask2.begin()); !i.atEnd(); i++)
		diffMask -= *i;
}

// same as | but using the iterator
static void addMasks(const BitMask &mask1, const BitMask &mask2, BitMask &diffMask)
{
	diffMask = mask1;
	for (BitMask::iterator i(mask2.begin()); !i.atEnd(); i++)
		diffMask += *i;
}

bool BitMaskTest::testSpeed()
{
	Cosmos::MicroSecDelay::wait(500000); // Allow Display / File IO to flushout prior to starting timing run.
	bool failed = false;

	Cosmos::LoopTimer fullTest   ("//FullTestTime       ::");
	Cosmos::LoopTimer timeAnd    ("// BitMask &=        ::");
	Cosmos::LoopTimer timeSub    ("// BitMask -=        ::");
	Cosmos::LoopTimer timeSubObj ("// BitMask = -       ::");
	Cosmos::LoopTimer timeOr     ("// BitMask |=        ::");
	Cosmos::LoopTimer timeOrAlloc("// BitMask |+alloc   ::");
	Cosmos::LoopTimer timePreItr ("// BitMask ++itr     ::");
	Cosmos::LoopTimer timeItrPost("// BitMask itr++     ::");

	fullTest.loop(1);
	BitMask	allPins;
	unsigned int preCount = allPins.getCreationCount();
	BitMask siteTbl[4];
	BitMask partTbl[20];

	siteTbl[0] = "0, 2, 6, 10-19, 30,34-66, 71";
	siteTbl[1] = "1, 3, 7, 9, 20-29, 31,35-67";
	siteTbl[2] = "4, 5, 8, 32,36-68, 72-82";
	siteTbl[3] = "33,37-69, 70, 83-95";
	for (int i = 0; (i < 4); i++)
		allPins |= siteTbl[i]; 
	for (int i = 0; (i < 4); i++)
		partTbl[i] = allPins - siteTbl[i];

	unsigned int count0 = allPins.getCreationCount();
	{
		BitMask	testPins(allPins);
		testPins = 0;
		while (timeAnd.loop(1000)) {
			testPins = allPins;
			for (int i = 0; (i < 4); i++)
				testPins &= siteTbl[i]; 
		}
	}
	unsigned int count1 = allPins.getCreationCount();
	{
		BitMask	testPins(allPins);
		testPins = 0;
		while (timeSub.loop(1000)) {
			testPins = allPins;
			for (int i = 0; (i < 4); i++)
				testPins -= siteTbl[i]; 
		}
	}
	unsigned int count2 = allPins.getCreationCount();
	{
		while (timeSubObj.loop(1000)) {
			for (int i = 0; (i < 4); i++)
				partTbl[i] = allPins - siteTbl[i];
		}
	}
	unsigned int count3 = allPins.getCreationCount();
	{
		BitMask testPins(allPins);
		while (timeOr.loop(1000)) {
			testPins = 0;
			for (int i = 0; (i < 4); i++)
				testPins |= siteTbl[i]; 
		}
	}
	unsigned int count4 = allPins.getCreationCount();
	{
		BitMask testPins(allPins);
		while (timeOrAlloc.loop(1000)) {
			testPins.clear();
			for (int i = 0; (i < 4); i++)
				testPins |= siteTbl[i]; 
		}
	}
	unsigned int count5 = allPins.getCreationCount();
	{
		BitMask	testPins(allPins);
		while (timePreItr.loop(1000)) {
			testPins = 0;
			for (BitMask::iterator itr = allPins.begin(); !itr.atEnd(); ++itr)
				testPins += *itr;
		}
	}
	unsigned int count6 = allPins.getCreationCount();
	{
		BitMask	testPins(allPins);
		while (timeItrPost.loop(1000)) {
			testPins = 0;
			for (BitMask::iterator itr = allPins.begin(); !itr.atEnd(); itr++)
				testPins += *itr;
		}
	}
	unsigned int postCount = allPins.getCreationCount();

	fullTest.loop(1);

	std::cout << fullTest    << ", createCount = "<<(count0-preCount)<< std::endl;
	std::cout << timeAnd     << ", createCount = "<<(count1-count0)<< std::endl;
	std::cout << timeSub     << ", createCount = "<<(count2-count1)<< std::endl;
	std::cout << timeSubObj  << ", createCount = "<<(count3-count2)<< std::endl;
	std::cout << timeOr      << ", createCount = "<<(count4-count3)<< std::endl;
	std::cout << timeOrAlloc << ", createCount = "<<(count5-count4)<< std::endl;
	std::cout << timePreItr  << ", createCount = "<<(count6-count5)<< std::endl;
	std::cout << timeItrPost << ", createCount = "<<(postCount-count6)<< std::endl;
	std::cout << " Total BitMask creation count = "
			  <<postCount<<" - "<<preCount<<" = "<<(postCount-preCount)<<std::endl;

	return !failed;
}

namespace {
	bool doPrint(false);
	void doNothing(BitMask::RawBitVal i) {
		if (doPrint)
			std::cout<<" DoNothing func for no compiler optimization away of timeloops"<<std::endl;
	}
	void doNothing(const BitMask &bm) {
		if (doPrint)
			std::cout<<" DoNothing func for no compiler optimization away of timeloops"<<bm<<std::endl;
	}

	typedef std::set<int> ISet;
	ISet makeISet(const BitMask &msk) {
		ISet iSet;
		for(BitMask::iterator itr(msk.begin()); !itr.atEnd(); ++itr) {
			iSet.insert(*itr);
		}
		return iSet;
	}

	typedef std::vector<int> IVec;
	IVec makeIVec(const BitMask &msk) {
		IVec iVec;
		for(BitMask::iterator itr(msk.begin()); !itr.atEnd(); ++itr) {
			iVec.push_back(*itr);
		}
		return iVec;
	}

	int fillITbl(const BitMask &msk, int *tbl) {
		int num(0);
		for(BitMask::iterator itr(msk.begin()); !itr.atEnd(); ++itr, ++num) {
			tbl[num]=*itr;
		}
		return num;
	}

	BitMask shiftTestMask(int key, int adj) {
		// Size the bitMask to just fit in standard size 8 32bit words when aligned correctly, 
		//  but to need size+1 when not aligned cleanly.  This checks shifter capability for expansion.
		BitMask b; // Result = 0,3..63, 70,75..200, 237  normalized to key + adj values.
		int i(0), v(key+adj); 
		std::stringstream dstr;
		for (; i < 64; i+=3, v+=3)
			if (v >= 0) { b+=v; dstr<<v<<','; }
		i+= 7, v+= 7;
		for (; i < 204; i+=5, v+=5)
			if (v >= 0) { b+=v; dstr<<v<<','; }
		i+= 32, v+= 32;
		if (v >= 0) { b+=v; dstr<<v; }
		//std::cout<<" BitMask="<<b<<" :: "<<std::endl
		//				 <<"     str="<<dstr.str()<<std::endl;
		return b;
	}
}

bool BitMaskTest::testIterShiftSpeed()
{
	Cosmos::MicroSecDelay::wait(500000); // Allow Display / File IO to flushout prior to starting timing run.
	bool failed = false;

	Cosmos::LoopTimer timeItrBS("// BitMaskIter big/sparse ::");
	Cosmos::LoopTimer timeItrSm("// BitMaskIter small      ::");
	Cosmos::LoopTimer timeISetS("// std::set<int>::        ::");
	Cosmos::LoopTimer timeISSOp("// std::set<int>::Optimize::");
	Cosmos::LoopTimer timeIVecS("// std::vector<int>::     ::");
	Cosmos::LoopTimer timeIVSOp("// std::vector<int>::Optim::");
	Cosmos::LoopTimer timeITbl ("// int tbl[]::            ::");
	Cosmos::LoopTimer timeIInc ("// inc::                  ::");

	Cosmos::LoopTimer timeE384("// BitMask::extract(384)   ::");
	Cosmos::LoopTimer timeE400("// BitMask::extract(400)   ::");
	Cosmos::LoopTimer timeS384("// BitMask::shift(384)     ::");
	Cosmos::LoopTimer timeS400("// BitMask::shift(400)     ::");

	Cosmos::LoopTimer timeP264("// BitMask::shift(+264)    ::");
	Cosmos::LoopTimer timeP257("// BitMask::shift(+257)    ::");
	Cosmos::LoopTimer timeP256("// BitMask::shift(+256)    ::");
	Cosmos::LoopTimer timeP255("// BitMask::shift(+255)    ::");
	Cosmos::LoopTimer timeP253("// BitMask::shift(+253)    ::");
	Cosmos::LoopTimer timeP248("// BitMask::shift(+248)    ::");

	Cosmos::LoopTimer timeN264("// BitMask::shift(-264)    ::");
	Cosmos::LoopTimer timeN257("// BitMask::shift(-257)    ::");
	Cosmos::LoopTimer timeN256("// BitMask::shift(-256)    ::");
	Cosmos::LoopTimer timeN255("// BitMask::shift(-255)    ::");
	Cosmos::LoopTimer timeN253("// BitMask::shift(-253)    ::");
	Cosmos::LoopTimer timeN248("// BitMask::shift(-248)    ::");

	Cosmos::LoopTimer timeE272("// BitMask::extract(272)   ::");
	Cosmos::LoopTimer timeE264("// BitMask::extract(264)   ::");
	Cosmos::LoopTimer timeE256("// BitMask::extract(256)   ::");
	Cosmos::LoopTimer timeE255("// BitMask::extract(255)   ::");

	BitMask	bmBigSp("1024,1143,1247,1350,1472,1938,2012,2129,2247,2671"); // Like a 10 pin rsrc.
	BitMask	bmSmall("0,1,5,10,17,18,20,33,37,38"); // Like a 10 slot slotList.
	ISet isSm(makeISet(bmSmall));
	IVec ivSm(makeIVec(bmSmall));
	int itbl[256];
	int isz(fillITbl(bmSmall,itbl));
	int iCnt(0);
	int tCnt(0);

	while (timeItrBS.loop(1000))
		for(BitMask::iterator itr(bmBigSp.begin()); !itr.atEnd(); ++itr)
			doNothing(*itr);

	while (timeItrSm.loop(1000))
		for(BitMask::iterator itr(bmSmall.begin()); !itr.atEnd(); ++itr)
			doNothing(*itr);

	while (timeISetS.loop(1000))
		for(ISet::const_iterator itr(isSm.begin()); itr != isSm.end(); ++itr)
			doNothing(*itr);

	while (timeISSOp.loop(1000))
		for(ISet::const_iterator itr(isSm.begin()), end(isSm.end()); itr != end; ++itr)
			doNothing(*itr);

	while (timeIVecS.loop(1000))
		for(IVec::const_iterator itr(ivSm.begin()); itr != ivSm.end(); ++itr, ++tCnt)
			doNothing(*itr);
	while (timeIVSOp.loop(1000)) {
		iCnt = 0;
		for(IVec::const_iterator itr(ivSm.begin()), end(ivSm.end()); itr != end; ++itr) {
			++iCnt;
			doNothing(*itr);
		}
	}
	while (timeITbl.loop(1000)) 
		for(int i(0); i < isz; ++i, ++tCnt)
			doNothing(itbl[i]);

	while (timeIInc.loop(1000))
		for(int i(0); i < isz; ++i, ++tCnt)
			doNothing(i);

	// Mask normalization timings.  As used in register manipulation methods.
	BitMask base384("384,386..399,400,404..499,639");
	BitMask base400("400,404..499,500,502..515,655");
	BitMask extract384(base384);
	BitMask extract400(base400);
	BitMask shift384(base384);
	BitMask shift400(base400);
	BitMask tmpTime1(base400);

	while (timeE384.loop(1000)) {
		extract384 = 0;
		for(int i(384), j=0; i <= base384.last(); i+=64, j+=64) {
			BitMask::RawBitVal mask(base384.extract(i));
			extract384.insert(j,mask);
		}
		doNothing(extract384);
	}
	while (timeE400.loop(1000)) {
		extract400 = 0;
		for(int i(400), j=0; i <= base400.last(); i+=64, j+=64) {
			BitMask::RawBitVal mask(base400.extract(i));
			extract400.insert(j,mask);
		}
		doNothing(extract400);
	}
 	while (timeS384.loop(1000)) {
		shift384 = base384;
		shift384.shift(-384);
		doNothing(shift384);
	}
	while (timeS400.loop(1000)) {
		shift400 = base400;
		shift400.shift(-400);
		doNothing(shift400);
	}
	while (timeP264.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(264);
		doNothing(tmpTime1);
	}
	while (timeP257.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(257);
		doNothing(tmpTime1);
	}
	while (timeP256.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(256);
		doNothing(tmpTime1);
	}
	while (timeP255.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(255);
		doNothing(tmpTime1);
	}
	while (timeP253.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(253);
		doNothing(tmpTime1);
	}
	while (timeP248.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(248);
		doNothing(tmpTime1);
	}
	while (timeN264.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(-264);
		doNothing(tmpTime1);
	}
	while (timeN257.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(-257);
		doNothing(tmpTime1);
	}
	while (timeN256.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(-256);
		doNothing(tmpTime1);
	}
	while (timeN255.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(-255);
		doNothing(tmpTime1);
	}
	while (timeN253.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(-253);
		doNothing(tmpTime1);
	}
	while (timeN248.loop(1000)) {
		tmpTime1 = base400;
		tmpTime1.shift(-248);
		doNothing(tmpTime1);
	}
	while (timeE272.loop(1000))
		doNothing(base400.extract(272));
	while (timeE264.loop(1000))
		doNothing(base400.extract(264));
	while (timeE256.loop(1000))
		doNothing(base400.extract(256));
	while (timeE255.loop(1000))
		doNothing(base400.extract(255));

	std::cout << timeItrBS<< ", mask:"<<bmBigSp<< std::endl;
	std::cout << timeItrSm<< ", mask:"<<bmSmall<< std::endl;
	std::cout << timeISetS<< ", size="<<isSm.size()<< std::endl;
	std::cout << timeISSOp<< std::endl;
	std::cout << timeIVecS<< ", size="<<ivSm.size()<< std::endl;
	std::cout << timeIVSOp<< ", count="<<iCnt<< std::endl;
	std::cout << timeITbl << ", size="<<isz<< std::endl;
	std::cout << timeIInc << ", dummyCnt="<<tCnt<<std::endl;
	std::cout << timeE384 << ", base384= "<<base384<<", shifted= "<<extract384<<std::endl;
	std::cout << timeE400 << ", base400= "<<base400<<", shifted= "<<extract400<<std::endl;
	std::cout << timeS384 << ", shifted= "<<shift384<<std::endl;
	std::cout << timeS400 << ", shifted= "<<shift400<<std::endl;
	std::cout << timeP264<<std::endl;
	std::cout << timeP257<<std::endl;
	std::cout << timeP256<<std::endl;
	std::cout << timeP255<<std::endl;
	std::cout << timeP253<<std::endl;
	std::cout << timeP248<<std::endl;
	std::cout << timeN264<<std::endl;
	std::cout << timeN257<<std::endl;
	std::cout << timeN256<<std::endl;
	std::cout << timeN255<<std::endl;
	std::cout << timeN253<<std::endl;
	std::cout << timeN248<<std::endl;
	std::cout << timeE272<<std::endl;
	std::cout << timeE264<<std::endl;
	std::cout << timeE256<<std::endl;
	std::cout << timeE255<<std::endl;

	for(int i=384; i<512; i+=5) {
		BitMask baseMsk(shiftTestMask(i,0));
		for(int j=256; j > -640; j-=3) {
			BitMask expMsk(shiftTestMask(i,j));
			BitMask shiftMsk(baseMsk);
			shiftMsk.shift(j);
			if (shiftMsk != expMsk) {
				std::cout << " *** Bad shift="<<i<<","<<j
						  <<", base="<<baseMsk<<", shft="<<shiftMsk<<", exp="<<expMsk<<std::endl;
				failed = true;
			}
			else if (dlogAll)
				std::cout << " BitMaskShift: "<<i<<","<<j
						  <<", base="<<baseMsk<<", shft="<<shiftMsk<<", exp="<<expMsk<<std::endl;
		}
	}
	return failed;
}

void BitMaskTest::testCreate()
{
	BitMask	allPins;
	BitMask siteTbl[4];
	BitMask instTbl[8];
	BitMask partTbl[20];

	siteTbl[0] = "0,4,8,12,16,20-39";
	siteTbl[1] = "1,5,9,13,17,40-59";
	siteTbl[2] = "2,6,10,14,18,60-79";
	siteTbl[3] = "3,7,11,15,19,80-99";
	for (int i = 0; (i < 4); i++)
		allPins |= siteTbl[i];

	instTbl[0] = "0,4..96";
	instTbl[1] = "1,5..97";
	instTbl[2] = "2,6..98";
	instTbl[3] = "3,7..99";

	partTbl[0] = partTbl[1] = "0-99";
	partTbl[0] -= partTbl[1];
	
	partTbl[5] = allPins - siteTbl[3];
	subrMasks(allPins, siteTbl[3], partTbl[2]);

	partTbl[3] = siteTbl[1] | siteTbl[3];
	addMasks(siteTbl[1], siteTbl[3], partTbl[6]);

	for (BitMask::iterator i = siteTbl[0].begin(); (i < siteTbl[0].end()); ++i)
		partTbl[4] += *i;

	std::cout << "AllPins          = " << allPins     << std::endl;
	std::cout << "site0            = " << siteTbl[0]  << std::endl;
	std::cout << "site1            = " << siteTbl[1]  << std::endl;
	std::cout << "site2            = " << siteTbl[2]  << std::endl;
	std::cout << "site3            = " << siteTbl[3]  << std::endl;
	std::cout << "part0            = " << partTbl[0]  << std::endl;
	std::cout << "all-part0        = " << partTbl[1]  << std::endl;
	std::cout << "all-site3        = " << partTbl[2]  << std::endl;
	std::cout << "all-site3        = " << partTbl[5]  << std::endl;
	std::cout << "site1+site3      = " << partTbl[3]  << std::endl;
	std::cout << "site1+site3      = " << partTbl[6]  << std::endl;
	std::cout << "part4            = " << partTbl[4]  << std::endl;

	std::cout << "AllPins & site1  = " << (allPins&siteTbl[1])     << std::endl;
	std::cout << "AllPins & site3  = " << (allPins&siteTbl[3])     << std::endl;
	std::cout << "Site1|Site3      = " << (siteTbl[1]|siteTbl[3])  << std::endl;

	std::cout << "site0 & Inst0    = " << (siteTbl[0] & instTbl[0])  << std::endl;
	std::cout << "site0 & Inst1    = " << (siteTbl[0] & instTbl[1])  << std::endl;
	std::cout << "site1 & Inst2    = " << (siteTbl[1] & instTbl[2])  << std::endl;
	std::cout << "site2 & Inst3    = " << (siteTbl[2] & instTbl[3])  << std::endl;

	std::cout.unsetf( std::ios_base::dec );
	std::cout.setf( std::ios_base::hex );
	std::cout << "\n";
	std::cout << "Site0.Mask[0]    = 0x" << siteTbl[0].extract(0)  << std::endl;
	std::cout << "Site0.Mask[1]    = 0x" << siteTbl[0].extract(1)  << std::endl;
	std::cout << "Site0.Mask[2]    = 0x" << siteTbl[0].extract(2)  << std::endl;
	std::cout << "Site0.Mask[3]    = 0x" << siteTbl[0].extract(3)  << std::endl;
	std::cout << "Site0.Mask[4]    = 0x" << siteTbl[0].extract(4)  << std::endl;
	std::cout << "site0&Inst0.Mask = 0x" << (siteTbl[0] & instTbl[0]).extract(0)  << std::endl;

	std::cout.unsetf( std::ios_base::hex );
	std::cout.setf( std::ios_base::dec );
}

void BitMaskTest::BitMaskSetIndexTests() 
{
    std::set<BitMask> maskSet;
    if (testFile.empty()) {
        unsigned int startSeed(LTXC::Cosmos::rand_r());
        if (ranSeed != 0) startSeed = ranSeed;
        unsigned int seed(startSeed);

        for(int x=0;  x<50; ++x) {
            BitMask tMsk;
            int num = rand_r(&seed) & 0x1f; // Limit to 32 entries max in each bitmask.
            for(int y=0; y<num; ++y)
                tMsk += (rand_r(&seed) & 0xfff);
            maskSet.insert(tMsk);

            tMsk += (rand_r(&seed) & 0xfff);
            maskSet.insert(tMsk);
        }
        std::cout<<std::endl
                 <<"// BitMask set/map index object test: TblSize= "<<maskSet.size()
                 <<", Seed=0x"<<std::hex<<startSeed<<std::dec<<std::endl;
	}
    else {
        char buf[8192];
        std::ifstream inFile(testFile.c_str(), std::ios::in);
        while (inFile) {
            inFile.getline(buf, sizeof(buf));
            if (buf[0]!=0)
                maskSet.insert(BitMask(buf));
            else 
                maskSet.insert(BitMask());
        }
        std::cout<<std::endl
                 <<"// BitMask set/map index object test: TblSize= "<<maskSet.size()
                 <<", InFile="<<testFile<<std::endl;
    }

	for(std::set<BitMask>::iterator bItr(maskSet.begin()); bItr != maskSet.end(); ++bItr) {
		std::set<BitMask>::iterator fItr(maskSet.find(*bItr));
		if (fItr == maskSet.end())
			std::cout<<"  *** Could not find: "<<*bItr<<std::endl;
		else
			std::cout<<"//    Found         : "<<*bItr<<std::endl;
	}
}

bool BitMaskTest::_testShift(const Cosmos::BitMask &refMask)
{
	bool failed(false);
	for(int i = 0; i < 80; ++i) {
		BitMask upShift(refMask);
		upShift.shift(i);

		BitMask mnShift;
		for(BitMask::iterator itr(refMask.begin()); !itr.atEnd(); ++itr)
			mnShift += (*itr + i);

		BitMask dnShift(mnShift);
		dnShift.shift(-i);

		bool pfail(false);
		if ((upShift != mnShift) ||
			(dnShift != refMask)) {
			if (!failed || dlogAll) pfail = true; // Always print first fail.
			failed = true;
		}
		if (pfail || dlogAll) {
			std::cout<<(pfail?"***":"   ")
					 <<"Shift["<<i
					 <<"]  "<<refMask<<((dnShift != refMask)?"!=":"==")<<dnShift
					 <<";   "<<mnShift<<((upShift != mnShift)?"!=":"==")<<upShift
					 <<std::endl;
		}
		if (failed && !dlogAll) return true;
	}
	return failed;
}

void BitMaskTest::DoShiftTest() 
{
	bool failed(false);
	failed |= _testShift(BitMask("0,1,4,6"));
	failed |= _testShift(BitMask("0,1,8,10"));
	failed |= _testShift(BitMask("0,1,17,19"));
	failed |= _testShift(BitMask("0,1,29,31"));
}

int main(int argc, char*argv[])
{
	BitMaskTest test(argc, argv);
	test.DoRun();
}
