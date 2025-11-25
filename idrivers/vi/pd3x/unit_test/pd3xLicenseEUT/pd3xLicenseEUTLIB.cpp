//-----------------------------------------------------------------------------
// pd3xLicenseEUTLIB.cpp
//-----------------------------------------------------------------------------

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#include "stgcore/licensing/client/Licensing.h"
#include <RunTimeData.hxx>
#include "pd3xDriver.h"


// **************************************************************************************************************** //
// PD3X-HIGHSAMPLE = 80 channel mode minDelay >= 8.19us is free, 40 channel mode minDelay >= 5us is free,  else 1 licence per segment
// PD3X-HIGHACC  = range <= 6.25 1icense per segment
// **************************************************************************************************************** //


namespace {

    class LicenseRestriction {
    public:
	LicenseRestriction(int num_speed_keys, int num_acc_keys)
	{
            IMPORT_UT_CONTEXT();
            FILE *fp = fopen("license_restrictions.xml", "w");
            if (fp != NULL) {
                fprintf(fp, "<?xml version=\"1.0\"?>\n");      
                fprintf(fp, "<root>\n");
                fprintf(fp, "	<feature name=\"PD3X-HIGHSAMPLE\" count=\"%d\"/>\n", num_speed_keys);
                fprintf(fp, "	<feature name=\"PD3X-HIGHACC\" count=\"%d\"/>\n", num_acc_keys);
                fprintf(fp, "</root>\n");
                fclose(fp);
                
                // Load the new FNE license restriction file:
                try
                {
                    stgcore::Licensing::LoadLicenseRestrictions("./");
                }
                catch(std::exception &e)
                {
                    std::cout << "Exception for LTXC::Licensing::LoadLicenseRestrictions() " << e.what() << std::endl;
                    CHECK(false);
                }
            }
	}
	
	~LicenseRestriction()
	{
	    system("/bin/rm -f license_restrictions.xml");
	}
    };

};


//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------



// Sample Rate License check
// Verify License PASS.  Sample rates that don't require a license
TEST(SampleRateLicensePass)
{
    // disable threaded exection for PropertyManager calls. This thread execution was causing
    // an error for VI.MeasureVAverage to be reported twice (1 per site) when the EUT was run
    // on some machines, other machines would only report the error once. Disabling threading
    // causes the error to only be reported once on all machines..
    setenv("UTL_PROPERTY_EXECMODE", "1", 1);


    // verify sample rates that do not require a license pass with 0 licencses
    int numHiSampleRateLicenseKeys = 0; // RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
    int numHightAccuracyLicenseKeys = 0; // RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");

    { // SW License Fail
        // Load LicenseRestriction File with zero license for all features
        LicenseRestriction licenseRestriction(numHiSampleRateLicenseKeys, numHightAccuracyLicenseKeys);


        PinML pins("pgAll");
        PinML loSampleRatePins("pgLoSampleRate");
        PinML hiSampleRatePins("pgHiSampleRate");
        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        
        // Measure

        // 80 channel mode, Delay >= 8.19us, 0 Licenses required, PASS
        VI.SetMeasureDelay(loSampleRatePins, 10e-6);
        FloatM1D utlVoidM1D(loSampleRatePins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM1D resultM1D;
        VI.MeasureVAverage(loSampleRatePins, resultM1D, utlVoidM1D); 

        // 40 channel mode,  4.12us <=  Delay < 5us, 0 Licenses required, PASS
        VI.SetMeasureDelay(hiSampleRatePins, 8.19e-6, 4.5e-6);
        utlVoidM1D = UTL_VOID;
        VI.MeasureVAverage(hiSampleRatePins, resultM1D, utlVoidM1D); 

        VI.SetMeasureDelay(hiSampleRatePins, 8.19e-6, 5e-6); // restore back the default measure min delay
        VI.Disconnect(pins);

    }
}

// Sample Rate License check
// Verify License FAIL 0 licenses available, Sample rates do require 1 or more licenses
TEST(SampleRateLicenseFail)
{
    // verify sample rates that do require a license FAIL with 0 licencses
     int numHiSampleRateLicenseKeys = 0; // RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
    int numHightAccuracyLicenseKeys = 0; // RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");

    { // SW License Fail
        // Load LicenseRestriction File with zero license for all features
        LicenseRestriction licenseRestriction(numHiSampleRateLicenseKeys, numHightAccuracyLicenseKeys);

        PinML pins("pgAll");
        PinML loSampleRatePins("pgLoSampleRate");
        PinML hiSampleRatePins("pgHiSampleRate");

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        
        // Measure

        // 80 channel mode, minDelay < 8.19us, no Licenses available, License checkout FAIL
        VI.SetMeasureDelay(loSampleRatePins, 8.10e-6);
        FloatM1D utlVoidM1D(loSampleRatePins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM1D resultM1D;
        VI.MeasureVAverage(loSampleRatePins, resultM1D, utlVoidM1D); 

	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
	CHECK_EQUAL(numLicenseKeys, 0);

        // 40 channel mode, Delay < 4.12us, no license available error, License checkout FAIL
        VI.SetMeasureDelay(hiSampleRatePins, 8.19e-6, 4.11e-6);
        utlVoidM1D = UTL_VOID;
        VI.MeasureVAverage(hiSampleRatePins, resultM1D, utlVoidM1D);

	numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
	CHECK_EQUAL(numLicenseKeys, 0);


        VI.Disconnect(pins);

    }
}

// Sample Rate License check
// Verify License PASS, licenses available, Sample rates do require 1 or more licenses
TEST(SampleRateLicensePassLicensesAvailable)
{
    // verify sample rates that do require a license pass with 2 licencses for 2 required segments
    int numHiSampleRateLicenseKeys = 2; // RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
    int numHightAccuracyLicenseKeys = 0; // RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");

    PinML pins("pgAll");
    PinML loSampleRatePin("pin5");  // signle pin (requires 1 segement license)
    PinML loSampleRatePins("pgLoSampleRate");
    PinML hiSampleRatePin("pin1");
    PinML hiSampleRatePins("pgHiSampleRate");
    

    { // SW License PASS
        // Load LicenseRestriction File with 2 PD3X_HIGHSAMPLE licenses
        LicenseRestriction licenseRestriction(2, numHightAccuracyLicenseKeys);

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        
        // Measure

        // 80 channel mode, Delay < 8.19us, 2 Licenses available, OK checkout license
        VI.SetMeasureDelay(loSampleRatePin, 8.10e-6);

        // verify 2 PD3X-HIGHSAMPLE license keys are checked out 
	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
	CHECK_EQUAL(numLicenseKeys, 2);


        FloatM1D utlVoidM1D(loSampleRatePin.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM1D resultM1D;
        VI.MeasureVAverage(loSampleRatePin, resultM1D, utlVoidM1D); 

        // 40 channel mode, Delay < 4.12us, 2 license available, OK  (checked out)
        VI.SetMeasureDelay(hiSampleRatePin, 8.19e-6, 4.1e-6);
        utlVoidM1D = UTL_VOID;
        VI.MeasureVAverage(hiSampleRatePin, resultM1D, utlVoidM1D);
        VI.Disconnect(pins);

	numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
	CHECK_EQUAL(numLicenseKeys, 2);

    }

    {

        // Load LicenseRestriction File with 2 license for all features

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        
        // Measure

        // 80 channel mode, minDelay < 8.19us, 2 Licenses available, FAIL requires 4 keys
        VI.SetMeasureDelay(loSampleRatePins, 8.10e-6);
        FloatM1D utlVoidM1D(loSampleRatePins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM1D resultM1D;
        VI.MeasureVAverage(loSampleRatePins, resultM1D, utlVoidM1D); 
	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
	CHECK_EQUAL(numLicenseKeys, 2);

        // 40 channel mode, Delay < 4.12us, 2 license available, FAIL requires 4 keys
        VI.SetMeasureDelay(hiSampleRatePins, 8.19e-6, 4.1e-6);
        utlVoidM1D = UTL_VOID;
        VI.MeasureVAverage(hiSampleRatePins, resultM1D, utlVoidM1D);

	numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
	CHECK_EQUAL(numLicenseKeys, 2);

        VI.Disconnect(pins);
    }

    {
        // Load LicenseRestriction File with 4 license for PD3X_HISAMPLE
        LicenseRestriction licenseRestriction(4, numHightAccuracyLicenseKeys);

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        
        // Measure

        // 80 channel mode, minDelay < 8.19us, 4 Licenses available, PASS requires 4 keys
        VI.SetMeasureDelay(loSampleRatePins, 8.10e-6);
        FloatM1D utlVoidM1D(loSampleRatePins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM1D resultM1D;
        VI.MeasureVAverage(loSampleRatePins, resultM1D, utlVoidM1D); 
	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
	CHECK_EQUAL(numLicenseKeys, 4);

        // 40 channel mode, Delay < 4.12us, 4 license available, PASS requires 4 keys
        VI.SetMeasureDelay(hiSampleRatePins, 8.19e-6, 4.11e-6);
        utlVoidM1D = UTL_VOID;
        VI.MeasureVAverage(hiSampleRatePins, resultM1D, utlVoidM1D);

	numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
	CHECK_EQUAL(numLicenseKeys, 4);

        VI.Disconnect(pins);

    }
}


// Accuracy License check
// Verify License PASS.  Accuracy range > 6.25V,  does not require a license
TEST(AccuracyLicensePass)
{
    // verify accuracy with range > 6.25V  that do not require a license pass with 0 licencses
    int numHiSampleRateLicenseKeys = 4; // RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
    int numHightAccuracyLicenseKeys = 0; // RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
    PinML pins("pgAll");
    

    { // SW License PASS
        // Load LicenseRestriction File with 4 PD3X_HIGHSAMPLE licenses, 0 PD3X-HIGHACC Licenses
        LicenseRestriction licenseRestriction(numHiSampleRateLicenseKeys, numHightAccuracyLicenseKeys);

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // measure voltage range, vrange set to 10v -> 12.5V range,  PASS
        VI.SetMeasureVRange(pins, 10.0);
        CHECK_EQUAL(MAX_MV_RANGE_12p5V, VI.GetMeasureVRange(pins));

	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
	CHECK_EQUAL(numLicenseKeys, 0);


        // measure voltage range, vrange set to 12.5V range, no license checked out for High Accuracy range, stay at 12.5V range, PASS
        VI.SetMeasureVRange(pins, 6.0);
        CHECK_EQUAL(MAX_MV_RANGE_12p5V, VI.GetMeasureVRange(pins));

	numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
	CHECK_EQUAL(numLicenseKeys, 0);


        VI.Disconnect(pins);
    }
}

// Accuracy License check
// Verify License FAIL 0 licenses available, High Accuracy Range <= 6.25 do require 1 or more licenses
TEST(HighAccuracyLicenseFail)
{
    // verify accuracy with range <= 6.25V  that do require a license fail with 0 licencses
    int numHiSampleRateLicenseKeys = 4; // RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
    int numHightAccuracyLicenseKeys = 0; // RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
    PinML pins("pgAll");

    { // SW License Fail
        // Load LicenseRestriction File with zero license for all features
        LicenseRestriction licenseRestriction(numHiSampleRateLicenseKeys, numHightAccuracyLicenseKeys);

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set to high accuracy mode before using 6.25V range
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);

        // measure voltage range, vrange set to 12.5V range, no license checked out for High Accuracy range, stay at 12.5V range, PASS
        VI.SetMeasureVRange(pins, 6.0);
        CHECK_EQUAL(MAX_MV_RANGE_12p5V, VI.GetMeasureVRange(pins));

	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
	CHECK_EQUAL(numLicenseKeys, 0);


        VI.Disconnect(pins);


    }
}

// Accuracy License check
// High Accuracy License PASS, licenses available, High Accuracy mode require 1 or more licenses
TEST(HighAccuracyLicensePassLicensesAvailable)
{
    // verify sample rates that do not require a license pass with 0 licencses
    int numHiSampleRateLicenseKeys = 4; // RunTime.GetCheckedOutLicenses("PD3X-HIGHSAMPLE");
    int numHightAccuracyLicenseKeys = 2; // RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
    PinML pins("pgAll");
    PinML pin("pin1");

    { // SW License Fail
        // Load LicenseRestriction File with zero license for all features
        LicenseRestriction licenseRestriction(numHiSampleRateLicenseKeys, numHightAccuracyLicenseKeys);

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set to high accuracy mode before using 6.25V range, requires 2 licenses, PASS
        VI.SetAccuracy(pin, VI_ACCURACY_HIGH);

        // measure voltage range, vrange set to 6v -> 6.25 range, requires 2 licenses PASS
        VI.SetMeasureVRange(pin, 6.0);
        
        FloatM1D vrange(92, MAX_MV_RANGE_12p5V);
        vrange[SITE_1][0] = 6.25;
        vrange[SITE_2][0] = 6.25;
        CHECK_EQUAL(vrange, VI.GetMeasureVRange(pins));

	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
	CHECK_EQUAL(numLicenseKeys, 2);



        VI.Disconnect(pins);
    }

    { // SW License FAIL
        // Load LicenseRestriction File with 4 PDX_HISAMPLE and 2 PD3X-HIGHACC

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        // initialize all pins to 12.5 range to avoid mixing vaues (6.25V and 12.5) left from previous test
        VI.SetMeasureVRange(pins, 12.5);

        // Set to high accuracy mode before using 6.25V range, requires 8 licenses, FAIL on 2 are available
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);

        // measure voltage range, vrange set to 12.5V range, 2  license available requires 8, reverts to 12.5V range
        VI.SetMeasureVRange(pins, 6.0);
        CHECK_EQUAL(MAX_MV_RANGE_12p5V, VI.GetMeasureVRange(pins));

	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
	CHECK_EQUAL(numLicenseKeys, 2);

        VI.Disconnect(pins);
    }

    { // SW License PASS
        // Load LicenseRestriction File with zero license for all features
        LicenseRestriction licenseRestriction(numHiSampleRateLicenseKeys, 8);

        CHECK(pins.Valid());
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set to high accuracy mode before using 6.25V range, requires 8 licenses, 8 available, PASS
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);

        // measure voltage range, vrange set to 6v -> 6.25 range, requires 8 licenses PASS
        VI.SetMeasureVRange(pins, 6.0);
        CHECK_EQUAL(MAX_MV_RANGE_6p25V, VI.GetMeasureVRange(pins));

	int numLicenseKeys = RunTime.GetCheckedOutLicenses("PD3X-HIGHACC");
	CHECK_EQUAL(numLicenseKeys, 8);


        VI.Disconnect(pins);
    }

}
















