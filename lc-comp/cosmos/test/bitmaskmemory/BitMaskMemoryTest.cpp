#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/bitmask/BitMaskMemory.h"

using namespace LTXC;

class BitMaskMemoryTest : public Cosmos::UnitTest
{
public:
  void Run();
};


void BitMaskMemoryTest::Run()
{
	// declare and create a BitMaskMemory holding integers
	typedef Cosmos::BitMaskMemory<int> MyBMM;
	MyBMM bmm;
	Cosmos::BitMask primeBm("2,3,5,7,11,13,17,19,23,29,31,37,41,43,47"); // prime bit# < 50 are 1

	// assign 3 to all these bits, then display it
	std::cout << "------- iterate ------" << std::endl;
	bmm.assign (primeBm, 3);
	bmm.print(std::cout);
 	for(MyBMM::iterator it = bmm.iterate(); !it.atEnd(); ++it)
		std::cout << "bit: " << it.bit() << " value: " << it.data() << std::endl;

	Cosmos::BitMask lookupBm("10-40"); // this defines a subset that we will lookup on

	// alter a few values (set them to 33)
	std::cout << "------- find ... part 1 ------" << std::endl;
	Cosmos::BitMask primeSubsetBm("20-31"); // these 2 lines only select following bits: ...
	primeSubsetBm &= primeBm;        // ...   23 and 29 (as they are the only prime# in 20-30
	bmm.assign (primeSubsetBm, 33);
	bmm.print(std::cout);
	for(MyBMM::iterator it = bmm.find(lookupBm); !it.atEnd(); ++it)
		std::cout << "bit: " << it.bit() << " value: " << it.data() << std::endl;

	// redo the same test but this time, there is a boundary match (11 & 19 are prime, where 20 & 30 were not)
	std::cout << "------- find ... part 2 ------" << std::endl;
	primeSubsetBm = "11-19";
	primeSubsetBm &= primeBm;
	bmm.assign (primeSubsetBm, 333);
	bmm.print(std::cout);
	for(MyBMM::iterator it = bmm.find(lookupBm); !it.atEnd(); ++it)
		std::cout << "bit: " << it.bit() << " value: " << it.data() << std::endl;

	// test the per value iterations
	std::cout << "------- iteratePerValue  ------" << std::endl;
	for(MyBMM::iterator it = bmm.iteratePerValue(); !it.atEnd(); ++it)
		std::cout << "bits: " << it.bitMask() << " value: " << it.data() << std::endl;

	// test per value findings
	std::cout << "------- findPerValue  ------" << std::endl;
	for(MyBMM::iterator it = bmm.findPerValue(lookupBm); !it.atEnd(); ++it)
		std::cout << "bits: " << it.bitMask() << " value: " << it.data() << std::endl;

	// Check that value 3 re-accumulates into the initial entry.
	primeSubsetBm = "29,17";
	primeSubsetBm &= primeBm;
	bmm.assign (primeSubsetBm, 3);
	std::cout << "------- findPerValue setting 17&29 back to 3 ------" << std::endl;
	bmm.print(std::cout);
	for(MyBMM::iterator it = bmm.findPerValue(lookupBm); !it.atEnd(); ++it)
		std::cout << "bits: " << it.bitMask() << " value: " << it.data() << std::endl;

	std::cout << "------- findPerValue  after clear value 33------" << std::endl;
	MyBMM bm2(bmm); // copy bmm.
	// Clear value 33.
	bmm.clear(33);
	bmm.print(std::cout);
	for(MyBMM::iterator it = bmm.findPerValue(lookupBm); !it.atEnd(); ++it)
		std::cout << "bits: " << it.bitMask() << " value: " << it.data() << std::endl;

	std::cout << "------- findPerValue on bm2 created from bmm ------" << std::endl;
	bm2.print(std::cout);
	for(MyBMM::iterator it = bm2.findPerValue(lookupBm); !it.atEnd(); ++it)
		std::cout << "bits: " << it.bitMask() << " value: " << it.data() << std::endl;

	std::cout << "------- findPerValue on bm2 equal to bmm ------" << std::endl;
	bm2 = bmm;
	bm2.print(std::cout);
	for(MyBMM::iterator it = bm2.findPerValue(lookupBm); !it.atEnd(); ++it)
		std::cout << "bits: " << it.bitMask() << " value: " << it.data() << std::endl;

	// now test that the clear function works (check that we get rid of everything...)
	std::cout << "------- iterate ... the come-back ------" << std::endl;
	bmm.clear();
	bmm.assign (lookupBm, 3333);
	bmm.print(std::cout);
	for(MyBMM::iterator it = bmm.iterate(); !it.atEnd(); ++it)
		std::cout << "bit: " << it.bit() << " value: " << it.data() << std::endl;

	// now test that the clear function works (check that we get rid of everything...)
	std::cout << "------- iterate ... the come-back ------" << std::endl;
	bm2.erase();
	bm2.assign (lookupBm, 3333);
	bm2.print(std::cout);
	for(MyBMM::iterator it = bm2.iterate(); !it.atEnd(); ++it)
		std::cout << "bit: " << it.bit() << " value: " << it.data() << std::endl;

	// now test that an empty memory will not crash... 
	std::cout << "------- last but not least ------" << std::endl;
	bmm.clear();
	bmm.print(std::cout);
	for(MyBMM::iterator it = bmm.iterate(); !it.atEnd(); ++it)
		std::cout << "bit: " << it.bit() << " value: " << it.data() << std::endl;

	std::cout << "this last should be empty" << std::endl;
}

int main()
{
  BitMaskMemoryTest test;
  test.DoRun();
}
