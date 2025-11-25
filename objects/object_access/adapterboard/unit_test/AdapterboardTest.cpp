// ****************************** Unison ***************************************
// AdapterboardTest.cpp
// Unit test code for Adapterboard Object Access
// ****************************** Unison ***************************************
// 

// IMPORT -- ENVISION LIBRARIES ************************************************
#include "TestProg.hxx"

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <dev/PinSupport.h>
#include <BaseObjSupport.h>

// IMPORT -- MORE ENVISION LIBRARIES *******************************************
#include <mtplib/mtp_client.hxx>

// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)
    {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

// ***************************************************************************** 
#define NUM_LOOPS	900000
// ***************************************************************************** 


TEST(ExternalAdapterboardTest1)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("a1", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    PinML g1 = "pin";
    CHECK(g1.ValidGroup());
    Adapterboard a1("a1");

    FloatML cal = a1.GetCalibrationRTD(g1);
    cal[SITE_1][0] = 5.0e-09;
    cal[SITE_1][1] = 4.0e-09;
    cal[SITE_1][2] = 3.0e-09;
    cal[SITE_1][3] = 2.0e-09;
    cal[SITE_5][3] = 5.0e-09;

    a1.SetCalibrationRTD(g1,cal);
    FloatML cal2 = a1.GetCalibrationRTD(g1);

    IntM size = cal.GetSize();
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        for(int it = 0; it < size[*si1]; it++)
        {
            CHECK_CLOSE(cal[*si1][it],cal2[*si1][it],1.0e-15);
        }
    }

    CHECK_EQUAL(4,a1.GetNumberOfPins());
    CHECK_EQUAL(5,a1.GetNumberOfSites());

    AdapterPinInfo pinS = a1.GetPinInfo(0);
    CHECK_EQUAL(StringS("pin1"),pinS.PinName);
    CHECK_EQUAL(StringS("pin3"),a1.GetPinInfo(2).PinName);
    CHECK_EQUAL(pinS.Channels,a1.GetPinInfo(PinM("pin1")).Channels);
    CHECK_EQUAL(StringS("pin2"),a1.GetPinInfo(PinM("pin2")).PinName);
    CHECK_EQUAL(a1.GetPinInfo(1).Channels,a1.GetPinInfo(PinM("pin2")).Channels);
    CHECK_EQUAL(a1.GetPinInfo(2).Channels,a1.GetPinInfo(PinM("pin3")).Channels);
    CHECK_EQUAL(a1.GetPinInfo(3).Channels,a1.GetPinInfo(PinM("pin4")).Channels);

    PinML pl1("pin");
    pinS = a1.GetPinInfo(pl1);

    CHECK_EQUAL(StringS("pin1"),pinS.PinName);
    CHECK_EQUAL(StringS("pin1"),a1.GetPinInfo(pl1).PinName);
    CHECK_EQUAL(pinS.Channels,a1.GetPinInfo(pl1).Channels);
    CHECK_EQUAL(a1.GetPinInfo(0).Channels,a1.GetPinInfo(pl1).Channels);

    pl1 = "pins2";
    pinS = a1.GetPinInfo(pl1);

    CHECK_EQUAL(StringS("pin4"),pinS.PinName);
    CHECK_EQUAL(StringS("pin4"),a1.GetPinInfo(pl1).PinName);
    CHECK_EQUAL(pinS.Channels,a1.GetPinInfo(pl1).Channels);
    CHECK_EQUAL(a1.GetPinInfo(3).Channels,a1.GetPinInfo(pl1).Channels);


    PinML pl2(a1.GetPinList());
    CHECK_EQUAL(StringS("PinML[4] = pin1,pin2,pin3,pin4"),pl2.GetText());

    Adapterboard a2 = a1;
    a2 = UTL_VOID;
    a2 = "a1";
    Adapterboard a3(a2);
    Adapterboard a4 = "a1";
    Adapterboard a5(UTL_VOID);
    CHECK(a5 == UTL_VOID);
    CHECK(a2 == a4);
    CHECK(a4 == a3);
    CHECK(a3 == a2);
}

TEST(ExternalAdapterboardTest2)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("a2", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    PinML g1 = "pin";
    CHECK(g1.ValidGroup());
    Adapterboard a1("a2");

    FloatML cal = a1.GetCalibrationRTD(g1);
    cal[SITE_1][0] = 5.0e-09;
    cal[SITE_1][1] = 4.0e-09;
    cal[SITE_1][2] = 3.0e-09;
    cal[SITE_1][3] = 2.0e-09;
    cal[SITE_5][3] = 5.0e-09;

    a1.SetCalibrationRTD(g1,cal);
    FloatML cal2 = a1.GetCalibrationRTD(g1);

    IntM size = cal.GetSize();
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        for(int it = 0; it < size[*si1]; it++)
        {
            CHECK_CLOSE(cal[*si1][it],cal2[*si1][it],1.0e-15);
        }
    }

    CHECK_EQUAL(5,a1.GetNumberOfPins());
    CHECK_EQUAL(5,a1.GetNumberOfSites());

    AdapterPinInfo pinS = a1.GetPinInfo(0);
    CHECK_EQUAL(StringS("pin5"),pinS.PinName);
    CHECK_EQUAL(StringS("pin3"),a1.GetPinInfo(2).PinName);
    CHECK_EQUAL(pinS.Channels,a1.GetPinInfo(PinM("pin5")).Channels);
    CHECK_EQUAL(StringS("pin2"),a1.GetPinInfo(PinM("pin2")).PinName);
    CHECK_EQUAL(a1.GetPinInfo(1).Channels,a1.GetPinInfo(PinM("pin4")).Channels);
    //CHECK_EQUAL(a1.GetPinInfo(3).Channels,a1.GetPinInfo(PinM("pin2")).Channels);
    //CHECK_EQUAL(a1.GetPinInfo(2).Channels,a1.GetPinInfo(PinM("pin3")).Channels);
    //CHECK_EQUAL(a1.GetPinInfo(1).Channels,a1.GetPinInfo(PinM("pin4")).Channels);
    //CHECK_EQUAL(a1.GetPinInfo(0).Channels,a1.GetPinInfo(PinM("pin5")).Channels);

    PinML pl1("pin");
    pinS = a1.GetPinInfo(pl1);

    CHECK_EQUAL(StringS("pin1"),pinS.PinName);
    CHECK_EQUAL(StringS("pin1"),a1.GetPinInfo(pl1).PinName);
    CHECK_EQUAL(pinS.Channels,a1.GetPinInfo(pl1).Channels);
    CHECK_EQUAL(a1.GetPinInfo(4).Channels,a1.GetPinInfo(pl1).Channels);

    pl1 = "pins2";
    pinS = a1.GetPinInfo(pl1);

    CHECK_EQUAL(StringS("pin4"),pinS.PinName);
    CHECK_EQUAL(StringS("pin4"),a1.GetPinInfo(pl1).PinName);
    CHECK_EQUAL(pinS.Channels,a1.GetPinInfo(pl1).Channels);
    CHECK_EQUAL(a1.GetPinInfo(1).Channels,a1.GetPinInfo(pl1).Channels);

    Adapterboard a2 = a1;
    a2 = UTL_VOID;
    a2 = "a2";
    Adapterboard a3(a2);
    Adapterboard a4 = "a2";
    Adapterboard a5(UTL_VOID);
    CHECK(a5 == UTL_VOID);
    CHECK(a2 == a4);
    CHECK(a4 == a3);
    CHECK(a3 == a2);
    a1 = "a1";
    a2 = "a2";
    CHECK(a1 != a2);
}

TEST(SlotAndChannel)
{
    Adapterboard a2("a2"); CHECK(a2.Valid());

    AdapterPinInfo pinInfo = a2.GetPinInfo(0); // pin5
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_1]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_2]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_3]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_4]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_5]);
    CHECK_EQUAL(1,  pinInfo.Channels[SITE_1]);
    CHECK_EQUAL(2,  pinInfo.Channels[SITE_2]);
    CHECK_EQUAL(3,  pinInfo.Channels[SITE_3]);
    CHECK_EQUAL(4,  pinInfo.Channels[SITE_4]);
    CHECK_EQUAL(5,  pinInfo.Channels[SITE_5]);

    pinInfo = a2.GetPinInfo("pin4");
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_1]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_2]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_3]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_4]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_5]);
    CHECK_EQUAL(6,  pinInfo.Channels[SITE_1]);
    CHECK_EQUAL(7,  pinInfo.Channels[SITE_2]);
    CHECK_EQUAL(8,  pinInfo.Channels[SITE_3]);
    CHECK_EQUAL(9,  pinInfo.Channels[SITE_4]);
    CHECK_EQUAL(10, pinInfo.Channels[SITE_5]);

    pinInfo = a2.GetPinInfo("pin1");
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_1]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_2]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_3]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_4]);
    CHECK_EQUAL(1,  pinInfo.Slots[SITE_5]);
    CHECK_EQUAL(21, pinInfo.Channels[SITE_1]);
    CHECK_EQUAL(22, pinInfo.Channels[SITE_2]);
    CHECK_EQUAL(23, pinInfo.Channels[SITE_3]);
    CHECK_EQUAL(24, pinInfo.Channels[SITE_4]);
    CHECK_EQUAL(25, pinInfo.Channels[SITE_5]);
}

// ***************************************************************************** 

bool SetupSitesAndPins()
{
    return true;
}

bool PresetupAdapter()
{
    return true;
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("AdapterboardTest.uno",PresetupAdapter);
