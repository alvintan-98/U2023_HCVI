///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemXSdmlHUT.cpp
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
using namespace std;

#define NUM_SAMPLES (3)

BoolS InventoryUnitPresent(StringS InstrumentName )
{
	BoolS		slotValid( false );
	for ( int	slot = 0; slot < 256; slot++ )
	{
		StringS1D	hwType = SYS.GetHardwareType( slot, slotValid );
		if ( slotValid )
		{
			for ( int type = 0; type < hwType.GetSize(); ++type )
			{
				if (hwType[ type ] == InstrumentName)	// if there are multiple types 
				{
					return true;
				}
			}
		}
	}
    return false;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(Connect_SYS_DIGITAL_MODE_LOCAL)
{
    PinML digPins = "dig1 + dig2 + dig3 + dig4";
    CHECK(digPins.Valid());
    PinM dvmPin = "dvm";
    CHECK(dvmPin.Valid());

    double sviH[4] = { 2.5, 4.5, 5.0,  3.0 };
    double sviL[4] = { 0.5, 0.6, 0.75, 0.25};
    FloatS1D viH(sviH);
    FloatS1D viL(sviL);
    FloatM measured_vih;
    FloatM measured_vil;
    FloatM sim_value;
    FloatM lowLimit;
    FloatM highLimit;
    FloatM delta;
    StringS volts("V");
    TMResultM testResult = TM_NOTEST;
    Sites savedActiveSites(ActiveSites);
    
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();

    const FloatS range(6.0);
    const FloatS resolution(1e-4);
    const FloatS tolerance = 1.0e-01;
   
    const unsigned int numHwNames(3);
    const unsigned int numCages(4);

    const char *hwNames[numHwNames] = {"FX1", "FX2", "FXHV"};

    //                                                              Hw
    //                                  cage0  cage1  cage2  cage3  present
    //                                  -----  -----  -----  -----  -------
    bool ok[numHwNames][numCages+1] = { false, false, false, false, false, // FX1
                                        false, false, false, false, false, // FX2
                                        false, false, false, false, false  // FXHV
    };

    for (int hwIndex = 0; hwIndex < numHwNames; ++hwIndex) {
        if ( InventoryUnitPresent( hwNames[hwIndex] ) ) {
            ok[hwIndex][4] = true;
        }
    }

    DMM.Initialize(dvmPin);
    DMM.SetMeasureMode(dvmPin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples(dvmPin, NUM_SAMPLES);

    cout << "Running Pin Connect Test..." << endl;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
        // LTXC::Cosmos::CpuTickTime startTime;

        SITE activeSite(*siter);
        RunTime.SetActiveSites( activeSite );

        cout << "  testing site " << activeSite << endl;

        int pinIndex = 0;
        for (UTL::PinMLIter piter = digPins.Begin(); !piter.End(); ++piter) 
        {
            //------------------------------------------------------------------
            PinM digPin(*piter);

            DIGITAL.Connect (digPin, DIGITAL_DCL_TO_DUT); // Connects the DCL to DUT
            SYS.Connect (digPin, SYS_PATH_DUT, SYS_DIGITAL_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); // Connects the CALBUS to DUT 

            //------------------------------------------------------------------
            IntM slot = digPin.GetSlotNumber();
            int cage = slot[activeSite] / 32;
            utl_IPinMLIter ipinter = UTL_GetInternalPinML(digPin).Begin();
            int hwType = (*ipinter).GetHardwareType();
            const char * hwTypeName = mgr->GetHardwareTypeName( hwType );
            for (int hwIndex = 0; hwIndex < numHwNames; ++hwIndex) {
                if ( strcmp( hwNames[hwIndex], hwTypeName ) == 0 ) {
                    ok[hwIndex][cage] = true;
                }
            }

            //------------------------------------------------------------------
            DIGITAL.SetVih(digPins, viH[pinIndex]);
            DIGITAL.SetVil(digPins, viL[pinIndex]);

            //------------------------------------------------------------------
            sim_value = viH[pinIndex];
            DIGITAL.SetDriveMode(digPin, DIGITAL_DRV_MODE_HIGH);
            DMM.Measure(dvmPin, range, resolution, measured_vih, sim_value);

            //------------------------------------------------------------------
            delta = tolerance * viH[pinIndex];
            lowLimit = viH[pinIndex] - delta;
            highLimit = viH[pinIndex] + delta;
            testResult = DLOG.Value( digPin, measured_vih, lowLimit, highLimit, volts, "Vih", "Fail1", UTL_VOID, UTL_VOID, ER_PASS, true  );
            CHECK( testResult == TM_PASS );

            //------------------------------------------------------------------
            sim_value = viL[pinIndex];
            DIGITAL.SetDriveMode(digPin, DIGITAL_DRV_MODE_LOW);
            DMM.Measure(dvmPin, range, resolution, measured_vil, sim_value);

            //------------------------------------------------------------------
            delta = tolerance * viL[pinIndex] + 5.0e-2;
            lowLimit = viL[pinIndex] - delta;
            highLimit = viL[pinIndex] + delta;
            testResult = DLOG.Value( digPin, measured_vil, lowLimit, highLimit, volts, "Vil", "Fail1"  );
            CHECK( testResult == TM_PASS );

            //------------------------------------------------------------------
            pinIndex++;
            if ( pinIndex > 3 ) {
                pinIndex = 0;
            }

            //------------------------------------------------------------------
            SYS.Disconnect (digPin, dvmPin); // Disconnects the CALBUS from DUT 
            DIGITAL.Disconnect(digPin, DIGITAL_ALL_PATHS);
        }

        RunTime.SetActiveSites( savedActiveSites );

        // LTXC::Cosmos::CpuTickTime stopTime;
        // std::cout << "  execution time (seconds) " << stopTime.time(startTime) << std::endl;
    }

    //------------------------------------------------------------------
    cout << endl;
    cout << "Boards/cages tested" << endl;
    cout << "Board type    Cage  Status" << endl;
    cout << "----------    ----  ------" << endl;
    for (int hwIndex = 0; hwIndex < numHwNames; ++hwIndex) {
        if ( ok[hwIndex][4] ) {
            for (int cageIndex = 0; cageIndex < numCages; ++cageIndex) {
                if ( ok[hwIndex][cageIndex] ) {
                    cout << "    "
                         << setw(6)
                         << hwNames[hwIndex]
                         << "       "
                         << cageIndex 
                         << "  Tested"  
                         << endl;
                }
            }
        }
        else {
            cout << "    "
                 << setw(6)
                 << hwNames[hwIndex]
                 << "          No board in tester"
                 << endl;
        }
    }
    cout << endl;
}
