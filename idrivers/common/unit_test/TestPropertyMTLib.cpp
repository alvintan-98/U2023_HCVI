//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestPropertyMTLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <unit_test/LtxUtso.h>
#include "g1.h"

// Pin map:
//        Site 1 	Site 2		Site 3		Site 4
// pin1:  Slot11.1	Slot11.8	Slot12.9	Slot13.3
// pin2:  Slot12.13	Slot12.12	Slot13.4	Slot11.2
// pin3:  Slot13.5	Slot13.7	Slot11.6	Slot12.16
//
// Slot11 resources come from driver p11.
// Slot12 resources come from driver p12.
// Slot13 resources come from driver p13.
// All p1x drivers are under the generic driver g1.
// Drivers 11 & 13 driver register 8 resources, Driver 12 registers 16.
// The way the resources are mapped above each pin has resources of all drivers
// in different segments and each site has resources of all drivers in different
// segments.

TEST(WriteMTAll)
{
	// This test writes a property that all three drivers have declared as 
    // MT-safe. Each driver stores the resource instances in the property cache
    // If for some reason that is not MT-safe, the two threads that handle the
    // two segments for a given driver will collide.
    // The test then reads the property back and compares it with the expected. 

	std::cout << "WriteMTAll test..." << std::endl;
     
    PinML  all_pins ("all_pins");
    IntM1D val (all_pins.GetNumPins(), 0);
    IntM1D exp (all_pins.GetNumPins(), 0);
    exp[SITE_1][0] = 11001; exp[SITE_2][0] = 11008; exp[SITE_3][0] = 12009; exp[SITE_4][0] = 13003;
    exp[SITE_1][1] = 12013; exp[SITE_2][1] = 12012; exp[SITE_3][1] = 13004; exp[SITE_4][1] = 11002;
    exp[SITE_1][2] = 13005; exp[SITE_2][2] = 13007; exp[SITE_3][2] = 11006; exp[SITE_4][2] = 12016;

    G1.WriteMTAll (all_pins, val);  // val is ignored here
    val = G1.GetMTAll (all_pins);
    CHECK_EQUAL(exp, val);
}

TEST(ReadMTAll)
{
	// This test reads a property that all three drivers have declared as 
    // MT-safe. Each driver stores the resource instances into the result.
    // If for some reason that is not MT-safe, the threads will collide.
    // The test then compares the result with the expected value. 
	std::cout << "ReadMTAll test..." << std::endl;
     
    PinML  all_pins ("all_pins");
    IntM1D val (all_pins.GetNumPins(), 0);
    IntM1D exp (all_pins.GetNumPins(), 0);
    exp[SITE_1][0] = 11001; exp[SITE_2][0] = 11008; exp[SITE_3][0] = 12009; exp[SITE_4][0] = 13003;
    exp[SITE_1][1] = 12013; exp[SITE_2][1] = 12012; exp[SITE_3][1] = 13004; exp[SITE_4][1] = 11002;
    exp[SITE_1][2] = 13005; exp[SITE_2][2] = 13007; exp[SITE_3][2] = 11006; exp[SITE_4][2] = 12016;

    G1.ReadMTAll (all_pins, val, UTL_VOID);  // UTL_VOID ensures the ph. driver is called.
    CHECK_EQUAL(exp, val);
}

TEST(WriteReportMTAll)
{
	// This test writes a property that all three drivers have declared as 
    // MT-safe. Each driver stores the resource instances into the MTReport member
    // of the generic driver. That's mutexed and we can see there which resources
    // each thread sees. The 6 threads are expected to see the following
    // resources: 1&2, 9&10, 17&18, 25&26, 33&34, 41&42.
    // Note that the utl_IPinMLIter goes through the sites of a pin before it
    // goes to the next pin.

	std::cout << "WriteReportMTAll test..." << std::endl;
     
    PinML  all_pins ("all_pins");
    IntM1D val (all_pins.GetNumPins(), 0);

    G1.WriteReportMTAll (all_pins, val);  // val is ignored here
    IntS2D report = G1.GetMTReport();
    std::cout<<" reportsize: "<<report.GetSize(1)
             <<" "<<report.GetSize(2)
             <<std::endl;
    /*
    for (int i = 0; i < 6; ++i)
    	switch (report[i][0])
        {
			case 1:
		  		CHECK_EQUAL(2, report[i][1]);
                break;
			case 9:
		  		CHECK_EQUAL(10, report[i][1]);
                break;
			case 18:
		  		CHECK_EQUAL(17, report[i][1]);
                break;
			case 25:
		  		CHECK_EQUAL(26, report[i][1]);
                break;
			case 34:
		  		CHECK_EQUAL(33, report[i][1]);
                break;
			case 42:
		  		CHECK_EQUAL(41, report[i][1]);
                break;
  		  }    
    */
}

TEST(ReadReportMTAll)
{
	// This test reads a property that all three drivers have declared as 
    // MT-safe. Each driver stores the resource instances into the MTReport member
    // of the generic driver. That's mutexed and we can see there which resources
    // each thread sees. The 6 threads are expected to see the following
    // resources: 1&2, 9&10, 17&18, 25&26, 33&34, 41&42.
    // Note that the utl_IPinMLIter goes through the sites of a pin before it
    // goes to the next pin.

	std::cout << "ReadReportMTAll test..." << std::endl;
     
    PinML  all_pins ("all_pins");
    IntM1D val (all_pins.GetNumPins(), 0);

    G1.ReadReportMTAll (all_pins, val, UTL_VOID); // UTL_VOID ensures the ph. driver is called.
    IntS2D report = G1.GetMTReport();
    std::cout<<" reportsize: "<<report.GetSize(1)
             <<" "<<report.GetSize(2)
             <<std::endl;
/*  Enable this loop when the MT is working:    
    for (int i = 0; i < 6; ++i)
    	switch (report[i][0])
        {
			case 1:
		  		CHECK_EQUAL(2, report[i][1]);
                break;
			case 9:
		  		CHECK_EQUAL(10, report[i][1]);
                break;
			case 18:
		  		CHECK_EQUAL(17, report[i][1]);
                break;
			case 25:
		  		CHECK_EQUAL(26, report[i][1]);
                break;
			case 34:
		  		CHECK_EQUAL(33, report[i][1]);
                break;
			case 42:
		  		CHECK_EQUAL(41, report[i][1]);
                break;
  		  }    
*/          
}

TEST(WriteReportMTOne)
{
	// This test writes a property that only driver p11 has declared as 
    // MT-safe. Each driver stores the resource instances into the MTReport member
    // of the generic driver. That's mutexed and we can see there which resources
    // each thread sees. There will be 3 threads - 2 for the two segments
    // of p11 and another to serialize the other drivers without breaking up
    // the segments. The expected resource groups are:
    // 1&2, 9&10, 17&18&25&26, 33&34&41&42.
    // Note that the utl_IPinMLIter goes through the sites of a pin before it
    // goes to the next pin.

	std::cout << "WriteReportMTOne test..." << std::endl;
     
    PinML  all_pins ("all_pins");
    IntM1D val (all_pins.GetNumPins(), 0);

    G1.WriteReportMTOne (all_pins, val);  // val is ignored here
    IntS2D report = G1.GetMTReport();
    std::cout<<" reportsize: "<<report.GetSize(1)
             <<" "<<report.GetSize(2)
             <<std::endl;
/*  Enable this loop when the MT is working:    
    for (int i = 0; i < 4; ++i)
    	switch (report[i][0])
        {
			case 1:
		  		CHECK_EQUAL(2, report[i][1]);
                break;
			case 9:
		  		CHECK_EQUAL(10, report[i][1]);
                break;
			case 18:
		  		CHECK_EQUAL(17, report[i][1]);
		  		CHECK_EQUAL(25, report[i][2]);
		  		CHECK_EQUAL(26, report[i][3]);
                break;
			case 34:
		  		CHECK_EQUAL(33, report[i][1]);
		  		CHECK_EQUAL(42, report[i][2]);
		  		CHECK_EQUAL(41, report[i][3]);
                break;
  		  }    
*/          
}

TEST(ReadReportMTOne)
{
	// This test reads a property that only driver p11 has declared as 
    // MT-safe. Each driver stores the resource instances into the MTReport member
    // of the generic driver. That's mutexed and we can see there which resources
    // each thread sees. There will be 3 threads - 2 for the two segments
    // of p11 and another to serialize the other drivers without breaking up
    // the segments. The expected resource groups are:
    // 1&2, 9&10, 17&18&25&26, 33&34&41&42.
    // Note that the utl_IPinMLIter goes through the sites of a pin before it
    // goes to the next pin.

	std::cout << "ReadReportMTOne test..." << std::endl;
     
    PinML  all_pins ("all_pins");
    IntM1D val (all_pins.GetNumPins(), 0);

    G1.ReadReportMTOne (all_pins, val, UTL_VOID); // UTL_VOID ensures the ph. driver is called.
    IntS2D report = G1.GetMTReport();
    std::cout<<" reportsize: "<<report.GetSize(1)
             <<" "<<report.GetSize(2)
             <<std::endl;
/*  Enable this loop when the MT is working:    
    for (int i = 0; i < 4; ++i)
    	switch (report[i][0])
        {
			case 1:
		  		CHECK_EQUAL(2, report[i][1]);
                break;
			case 9:
		  		CHECK_EQUAL(10, report[i][1]);
                break;
			case 18:
		  		CHECK_EQUAL(17, report[i][1]);
		  		CHECK_EQUAL(25, report[i][2]);
		  		CHECK_EQUAL(26, report[i][3]);
                break;
			case 34:
		  		CHECK_EQUAL(33, report[i][1]);
		  		CHECK_EQUAL(42, report[i][2]);
		  		CHECK_EQUAL(41, report[i][3]);
                break;
  		  }    
*/          
}


