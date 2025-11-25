////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  SpecTest.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TestProg.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

using namespace std;

//------------------------------------------------------------------------------
void SetFlowContextVars(bool state)
{
    EVO_Flow::DoingOnLoadFlow = (state) ? TRUE : FALSE;
}

//------------------------------------------------------------------------------
SpecCategoryInfo DCCat[] = 
{
   { "StdSpec_DNT",   0, 0 },
   { "StdSpec_VX500", 1, 3 },
   { "StdSpec_VX4",   2, 6 },
   { "StdSpec_VX5",   3, 9 },
   { "StdSpec_VX6",   4, 12 },
   { "StdSpec_FX1",   5, 15 }
};

struct CAT_VALUE_INFO
{
      const char* Name;
      const char* Typ;
      const char* Min;
      const char* Max;
};

CAT_VALUE_INFO Vsupply_CatV[] =
{
   { "StdSpec_DNT", "5V", "4.75V", "5.25V" },
   { "StdSpec_VX500", "5V", "4.75V", "5.25V" },
   { "StdSpec_VX4", "4.75V", "4.5125V", "4.75V" },
   { "StdSpec_VX5", "3.4V", "3.3V", "3.5V" },
   { "StdSpec_VX6", "3.4V", "3.3V", "3.5V" },
   { "StdSpec_FX1", "5V", "4.75V", "5.25V" }
};
CAT_VALUE_INFO VIL_CatV[] =
{
   { "StdSpec_DNT", "0V", "-500mV", "350mV" },
   { "StdSpec_VX500", "0V", "-500mV", "350mV" },
   { "StdSpec_VX4", "0V", "-500mV", "350mV" },
   { "StdSpec_VX5", "0V", "-500mV", "350mV" },
   { "StdSpec_VX6", "0V", "-500mV", "350mV" },
   { "StdSpec_FX1", "0V", "-500mV", "350mV" }
};
CAT_VALUE_INFO VIH_CatV[] =
{
   { "StdSpec_DNT", "4V", "3V", "5.25V" },
   { "StdSpec_VX500", "4V", "3V", "5.25V" },
   { "StdSpec_VX4", "4V", "3V", "4.75V" },
   { "StdSpec_VX5", "3.3V", "3.2V", "3.4V" },
   { "StdSpec_VX6", "3.3V", "3.2V", "3.4V" },
   { "StdSpec_FX1", "4V", "3V", "5.25V" }
};
CAT_VALUE_INFO VOL_CatV[] =
{
   { "StdSpec_DNT", "1.2V", "0V", "400mV" },
   { "StdSpec_VX500", "1.2V", "0V", "400mV" },
   { "StdSpec_VX4", "1.2V", "0V", "400mV" },
   { "StdSpec_VX5", "1.2V", "0V", "400mV" },
   { "StdSpec_VX6", "1.2V", "0V", "400mV" },
   { "StdSpec_FX1", "1.2V", "0V", "400mV" }
};
CAT_VALUE_INFO VOH_CatV[] =
{
   { "StdSpec_DNT", "1.8V", "2.4V", "5.25V" },
   { "StdSpec_VX500", "1.8V", "2.4V", "5.25V" },
   { "StdSpec_VX4", "1.8V", "2.4V", "4.75V" },
   { "StdSpec_VX5", "1.8V", "2.4V", "3.5V" },
   { "StdSpec_VX6", "1.8V", "2.4V", "3.5V" },
   { "StdSpec_FX1", "1.8V", "2.4V", "5.25V" }
};
CAT_VALUE_INFO IOH_CatV[] =
{
   { "StdSpec_DNT", "-1mA", "0A", "-2mA" },
   { "StdSpec_VX500", "-1mA", "0A", "-2mA" },
   { "StdSpec_VX4", "-1mA", "0A", "-2mA" },
   { "StdSpec_VX5", "-1mA", "0A", "-2mA" },
   { "StdSpec_VX6", "-1mA", "0A", "-2mA" },
   { "StdSpec_FX1", "-1mA", "0A", "-2mA" }
};
CAT_VALUE_INFO IOL_CatV[] =
{
   { "StdSpec_DNT", "2mA", "0A", "4mA" },
   { "StdSpec_VX500", "2mA", "0A", "4mA" },
   { "StdSpec_VX4", "2mA", "0A", "4mA" },
   { "StdSpec_VX5", "2mA", "0A", "4mA" },
   { "StdSpec_VX6", "2mA", "0A", "4mA" },
   { "StdSpec_FX1", "2mA", "0A", "4mA" }
};
CAT_VALUE_INFO VREF_CatV[] =
{
   { "StdSpec_DNT", "1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "1.5V", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO Icc_stat_CatV[] =
{
   { "StdSpec_DNT", "200uA", "UTL_VOID", "1mA" },
   { "StdSpec_VX500", "200uA", "UTL_VOID", "1mA" },
   { "StdSpec_VX4", "200uA", "UTL_VOID", "1mA" },
   { "StdSpec_VX5", "200uA", "UTL_VOID", "1mA" },
   { "StdSpec_VX6", "200uA", "UTL_VOID", "1mA" },
   { "StdSpec_FX1", "200uA", "UTL_VOID", "1mA" }
};
CAT_VALUE_INFO Icc_dyn_CatV[] =
{
   { "StdSpec_DNT", "10mA", "5mA", "81.4286mA" },
   { "StdSpec_VX500", "10mA", "5mA", "81.4286mA" },
   { "StdSpec_VX4", "10mA", "5mA", "81.4286mA" },
   { "StdSpec_VX5", "10mA", "5mA", "81.4286mA" },
   { "StdSpec_VX6", "10mA", "5mA", "81.4286mA" },
   { "StdSpec_FX1", "10mA", "5mA", "81.4286mA" }
};
CAT_VALUE_INFO IDD_compliance_CatV[] =
{
   { "StdSpec_DNT", "40mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "40mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "40mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "40mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "40mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "40mA", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO Iin_CatV[] =
{
   { "StdSpec_DNT", "0A", "-1uA", "1uA" },
   { "StdSpec_VX500", "0A", "-1uA", "1uA" },
   { "StdSpec_VX4", "0A", "-1uA", "1uA" },
   { "StdSpec_VX5", "0A", "-1uA", "1uA" },
   { "StdSpec_VX6", "0A", "-1uA", "1uA" },
   { "StdSpec_FX1", "0A", "-1uA", "1uA" }
};
CAT_VALUE_INFO Iout_CatV[] =
{
   { "StdSpec_DNT", "1uA", "-20uA", "20uA" },
   { "StdSpec_VX500", "1uA", "-20uA", "20uA" },
   { "StdSpec_VX4", "1uA", "-20uA", "20uA" },
   { "StdSpec_VX5", "1uA", "-20uA", "20uA" },
   { "StdSpec_VX6", "1uA", "-20uA", "20uA" },
   { "StdSpec_FX1", "1uA", "-20uA", "20uA" }
};
CAT_VALUE_INFO Imax_CatV[] =
{
   { "StdSpec_DNT", "2mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "2mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "2mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "2mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "2mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "2mA", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO Icont_CatV[] =
{
   { "StdSpec_DNT", "100uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "100uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "100uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "100uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "100uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "100uA", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO Opens_limit_CatV[] =
{
   { "StdSpec_DNT", "-1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "-1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "-1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "-1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "-1.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "-1.4V", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO Shorts_limit_CatV[] =
{
   { "StdSpec_DNT", "-200mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "-200mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "-200mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "-200mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "-200mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "-200mV", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO Vcont_CatV[] =
{
   { "StdSpec_DNT", "-1.9V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "-1.9V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "-1.75V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "-1.75V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "-1.9V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "-1.5V", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO VDD_shorts_CatV[] =
{
   { "StdSpec_DNT", "500mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "500mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "500mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "500mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "500mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "500mV", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO VDD_opens_CatV[] =
{
   { "StdSpec_DNT", "5.25V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "5.25V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "4.75V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "3.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "3.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "5.25V", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO VDD_os_dly_CatV[] =
{
   { "StdSpec_DNT", "2ms", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "2ms", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "2ms", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "2ms", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "2ms", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "2ms", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO IDD_shorts_CatV[] =
{
   { "StdSpec_DNT", "5mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "5mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "5mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "5mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "5mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "5mA", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO IDD_opens_CatV[] =
{
   { "StdSpec_DNT", "50uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "50uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "50uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "50uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "50uA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "50uA", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO IDD_OS_max_CatV[] =
{
   { "StdSpec_DNT", "20mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "20mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "20mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "20mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "20mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "20mA", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO SCM_Id_CatV[] =
{
   { "StdSpec_DNT", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "1121", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO DUT_Id_CatV[] =
{
   { "StdSpec_DNT", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "7420", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "1121", "UTL_VOID", "UTL_VOID" }
};

CAT_VALUE_INFO Cin1_CatV[] =
{
   { "StdSpec_DNT", "UTL_VOID", "0F", "70pF" },
   { "StdSpec_VX500", "UTL_VOID", "0F", "70pF" },
   { "StdSpec_VX4", "UTL_VOID", "0F", "70pF" },
   { "StdSpec_VX5", "UTL_VOID", "0F", "70pF" },
   { "StdSpec_VX6", "UTL_VOID", "0F", "70pF" },
   { "StdSpec_FX1", "UTL_VOID", "0F", "70pF" }
};
CAT_VALUE_INFO Cin2_CatV[] =
{
   { "StdSpec_DNT", "UTL_VOID", "0F", "20pF" },
   { "StdSpec_VX500", "UTL_VOID", "0F", "20pF" },
   { "StdSpec_VX4", "UTL_VOID", "0F", "20pF" },
   { "StdSpec_VX5", "UTL_VOID", "0F", "20pF" },
   { "StdSpec_VX6", "UTL_VOID", "0F", "20pF" },
   { "StdSpec_FX1", "UTL_VOID", "0F", "20pF" }
};
CAT_VALUE_INFO Cdiff_CatV[] =
{
   { "StdSpec_DNT", "UTL_VOID", "UTL_VOID", "25pF" },
   { "StdSpec_VX500", "UTL_VOID", "UTL_VOID", "25pF" },
   { "StdSpec_VX4", "UTL_VOID", "UTL_VOID", "25pF" },
   { "StdSpec_VX5", "UTL_VOID", "UTL_VOID", "25pF" },
   { "StdSpec_VX6", "UTL_VOID", "UTL_VOID", "25pF" },
   { "StdSpec_FX1", "UTL_VOID", "UTL_VOID", "25pF" }
};
CAT_VALUE_INFO Xtal1_freq_CatV[] =
{
   { "StdSpec_DNT", "UTL_VOID", "49.5MHz", "50.5MHz" },
   { "StdSpec_VX500", "UTL_VOID", "49.5MHz", "50.5MHz" },
   { "StdSpec_VX4", "UTL_VOID", "49.5MHz", "50.5MHz" },
   { "StdSpec_VX5", "UTL_VOID", "49.5MHz", "50.5MHz" },
   { "StdSpec_VX6", "UTL_VOID", "49.5MHz", "50.5MHz" },
   { "StdSpec_FX1", "UTL_VOID", "49.5MHz", "50.5MHz" }
};
CAT_VALUE_INFO Xtal2_freq_CatV[] =
{
   { "StdSpec_DNT", "UTL_VOID", "9.75MHz", "10.25MHz" },
   { "StdSpec_VX500", "UTL_VOID", "9.75MHz", "10.25MHz" },
   { "StdSpec_VX4", "UTL_VOID", "9.75MHz", "10.25MHz" },
   { "StdSpec_VX5", "UTL_VOID", "9.75MHz", "10.25MHz" },
   { "StdSpec_VX6", "UTL_VOID", "9.75MHz", "10.25MHz" },
   { "StdSpec_FX1", "UTL_VOID", "9.75MHz", "10.25MHz" }
};
CAT_VALUE_INFO Sync_pin_freq_CatV[] =
{
   { "StdSpec_DNT", "UTL_VOID", "950KHz", "1.05MHz" },
   { "StdSpec_VX500", "UTL_VOID", "950KHz", "1.05MHz" },
   { "StdSpec_VX4", "UTL_VOID", "950KHz", "1.05MHz" },
   { "StdSpec_VX5", "UTL_VOID", "950KHz", "1.05MHz" },
   { "StdSpec_VX6", "UTL_VOID", "950KHz", "1.05MHz" },
   { "StdSpec_FX1", "UTL_VOID", "950KHz", "1.05MHz" }
};
CAT_VALUE_INFO CAL_VIL_CatV[] =
{
   { "StdSpec_DNT", "0V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "0V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "0V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "0V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "0V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "0V", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO CAL_VIH_CatV[] =
{
   { "StdSpec_DNT", "4V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "4V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "4V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "3.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "3.5V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "4V", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO CAL_IOH_CatV[] =
{
   { "StdSpec_DNT", "-30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "-30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "-30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "-30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "-30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "-10mA", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO CAL_IOL_CatV[] =
{
   { "StdSpec_DNT", "30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "30mA", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "10mA", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO CAL_VREF_CatV[] =
{
   { "StdSpec_DNT", "2V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "2V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "2V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "1.75V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "1.75V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "2V", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO CAL_VIL_ON_OFF_CatV[] =
{
   { "StdSpec_DNT", "1V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "1V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "1V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "875mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "875mV", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "1V", "UTL_VOID", "UTL_VOID" }
};
CAT_VALUE_INFO CAL_VIH_ON_OFF_CatV[] =
{
   { "StdSpec_DNT", "3V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX500", "3V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX4", "3V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX5", "2.625V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_VX6", "2.625V", "UTL_VOID", "UTL_VOID" },
   { "StdSpec_FX1", "3V", "UTL_VOID", "UTL_VOID" }
};

struct PARAM_INFO
{
      const char* Name;
      SV_TYPE     Type;
      const char* Unit;
      const char* Typ;
      const char* Min;
      const char* Max;
      const char* Meas;
      const char* Selected;
      CAT_VALUE_INFO*  CatV;
};

PARAM_INFO DCParam[] = 
{
   { "Vsupply",              SV_FLOAT, "V", "5V", "4.75V", "5.25V", "UTL_VOID", "5.25V", Vsupply_CatV },
   { "VIL",                  SV_FLOAT, "V", "0V", "-500mV", "350mV", "UTL_VOID", "350mV", VIL_CatV },
   { "VIH",                  SV_FLOAT, "V", "4V", "3V", "5.25V", "UTL_VOID", "3V", VIH_CatV },
   { "VOL",                  SV_FLOAT, "V", "1.2V", "0V", "400mV", "UTL_VOID", "UTL_VOID", VOL_CatV },
   { "VOH",                  SV_FLOAT, "V", "1.8V", "2.4V", "5.25V", "UTL_VOID", "UTL_VOID", VOH_CatV },
   { "IOH",                  SV_FLOAT, "A", "-1mA", "0A", "-2mA", "UTL_VOID", "UTL_VOID", IOH_CatV },
   { "IOL",                  SV_FLOAT, "A", "2mA", "0A", "4mA", "UTL_VOID", "4mA", IOL_CatV },
   { "VREF",                 SV_FLOAT, "V", "1.5V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "1.5V", VREF_CatV },
   { "Icc_stat",             SV_FLOAT, "A", "200uA", "UTL_VOID", "1mA", "UTL_VOID", "1mA", Icc_stat_CatV },
   { "Icc_dyn",              SV_FLOAT, "A", "10mA", "5mA", "81.4286mA", "UTL_VOID", "81.4286mA", Icc_dyn_CatV },
   { "IDD_compliance",       SV_FLOAT, "A", "40mA", "UTL_VOID", "UTL_VOID", "UTL_VOID", "40mA", IDD_compliance_CatV },
   { "Iin",                  SV_FLOAT, "A", "0A", "-1uA", "1uA", "UTL_VOID", "0A", Iin_CatV },
   { "Iout",                 SV_FLOAT, "A", "1uA", "-20uA", "20uA", "UTL_VOID", "1uA", Iout_CatV },
   { "Imax",                 SV_FLOAT, "A", "2mA", "UTL_VOID", "UTL_VOID", "UTL_VOID", "2mA", Imax_CatV },
   { "Icont",                SV_FLOAT, "A", "100uA", "UTL_VOID", "UTL_VOID", "UTL_VOID", "100uA", Icont_CatV },
   { "Opens_limit",          SV_FLOAT, "V", "-1.5V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "-1.5V", Opens_limit_CatV },
   { "Shorts_limit",         SV_FLOAT, "V", "-200mV", "UTL_VOID", "UTL_VOID", "UTL_VOID", "-200mV", Shorts_limit_CatV },
   { "Vcont",                SV_FLOAT, "V", "-1.9V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "-1.9V", Vcont_CatV },
   { "VDD_shorts",           SV_FLOAT, "V", "500mV", "UTL_VOID", "UTL_VOID", "UTL_VOID", "500mV", VDD_shorts_CatV },
   { "VDD_opens",            SV_FLOAT, "V", "5.25V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "5.25V", VDD_opens_CatV },
   { "VDD_os_dly",           SV_FLOAT, "s", "2ms", "UTL_VOID", "UTL_VOID", "UTL_VOID", "2ms", VDD_os_dly_CatV },
   { "IDD_shorts",           SV_FLOAT, "A", "5mA", "UTL_VOID", "UTL_VOID", "UTL_VOID", "5mA", IDD_shorts_CatV },
   { "IDD_opens",            SV_FLOAT, "A", "50uA", "UTL_VOID", "UTL_VOID", "UTL_VOID", "50uA", IDD_opens_CatV },
   { "IDD_OS_max",           SV_FLOAT, "A", "20mA", "UTL_VOID", "UTL_VOID", "UTL_VOID", "20mA", IDD_OS_max_CatV },
   { "SCM_Id",               SV_FLOAT, "", "7420", "UTL_VOID", "UTL_VOID", "UTL_VOID", "7420", SCM_Id_CatV },
   { "DUT_Id",               SV_FLOAT, "", "7420", "UTL_VOID", "UTL_VOID", "UTL_VOID", "7420", DUT_Id_CatV },
   { "Cin1",                 SV_FLOAT, "F", "UTL_VOID", "0F", "70pF", "UTL_VOID", "70pF", Cin1_CatV },
   { "Cin2",                 SV_FLOAT, "F", "UTL_VOID", "0F", "20pF", "UTL_VOID", "20pF", Cin2_CatV },
   { "Cdiff",                SV_FLOAT, "F", "UTL_VOID", "UTL_VOID", "25pF", "UTL_VOID", "25pF", Cdiff_CatV },
   { "Xtal1_freq",           SV_FLOAT, "Hz", "UTL_VOID", "49.5MHz", "50.5MHz", "UTL_VOID", "50.5MHz", Xtal1_freq_CatV },
   { "Xtal2_freq",           SV_FLOAT, "Hz", "UTL_VOID", "9.75MHz", "10.25MHz", "UTL_VOID", "10.25MHz", Xtal2_freq_CatV },
   { "Sync_pin_freq",        SV_FLOAT, "Hz", "UTL_VOID", "950KHz", "1.05MHz", "UTL_VOID", "1.05MHz", Sync_pin_freq_CatV },
   { "CAL_VIL",              SV_FLOAT, "V", "0V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "0V", CAL_VIL_CatV },
   { "CAL_VIH",              SV_FLOAT, "V", "4V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "4V", CAL_VIH_CatV },
   { "CAL_IOH",              SV_FLOAT, "A", "-30mA", "UTL_VOID", "UTL_VOID", "UTL_VOID", "-30mA", CAL_IOH_CatV },
   { "CAL_IOL",              SV_FLOAT, "A", "30mA", "UTL_VOID", "UTL_VOID", "UTL_VOID", "30mA", CAL_IOL_CatV },
   { "CAL_VREF",             SV_FLOAT, "V", "2V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "2V", CAL_VREF_CatV },
   { "CAL_VIL_ON_OFF",       SV_FLOAT, "V", "1V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "1V", CAL_VIL_ON_OFF_CatV },
   { "CAL_VIH_ON_OFF",       SV_FLOAT, "V", "3V", "UTL_VOID", "UTL_VOID", "UTL_VOID", "3V", CAL_VIH_ON_OFF_CatV }
};

struct PARAM_MASK_INFO
{
   const char*     Name;
   PARAM_MASK_TYPE Mask;
   int             CatIndex;
};

PARAM_MASK_INFO DCMaskTypical[] =
{
   { "Vsupply", PARAM_TYP, -1 },
   { "VIL", PARAM_TYP, -1 },
   { "VIH", PARAM_TYP, -1 },
   { "VOL", PARAM_TYP, -1 },
   { "VOH", PARAM_TYP, -1 },
   { "IOH", PARAM_TYP, -1 },
   { "IOL", PARAM_TYP, -1 },
   { "Iin", PARAM_TYP, -1 },
   { "Iout", PARAM_TYP, -1 },
   { "Icc_stat", PARAM_TYP, -1 },
   { "Icc_dyn", PARAM_TYP, -1 },
   { "Icont", PARAM_TYP, -1 },
   { "Shorts_limit", PARAM_TYP, -1 },
   { "Opens_limit", PARAM_TYP, -1 },
   { "Vcont", PARAM_TYP, -1 },
   { "VDD_shorts", PARAM_TYP, -1 },
   { "VDD_opens", PARAM_TYP, -1 },
   { "VDD_os_dly", PARAM_TYP, -1 },
   { "IDD_shorts", PARAM_TYP, -1 },
   { "IDD_opens", PARAM_TYP, -1 },
   { "VREF", PARAM_TYP, -1 },
   { "Imax", PARAM_TYP, -1 },
   { "IDD_OS_max", PARAM_TYP, -1 },
   { "Cin1", PARAM_MAX, -1 },
   { "Cin2", PARAM_MAX, -1 },
   { "Cdiff", PARAM_MAX, -1 },
   { "Xtal1_freq", PARAM_MAX, -1 },
   { "Sync_pin_freq", PARAM_MAX, -1 },
   { "SCM_Id", PARAM_TYP, -1 },
   { "DUT_Id", PARAM_TYP, -1 },
   { "IDD_compliance", PARAM_TYP, -1 },
   { "Xtal2_freq", PARAM_MAX, -1 },
   { "CAL_VIL", PARAM_TYP, -1 },
   { "CAL_VIH", PARAM_TYP, -1 },
   { "CAL_IOH", PARAM_TYP, -1 },
   { "CAL_IOL", PARAM_TYP, -1 },
   { "CAL_VREF", PARAM_TYP, -1 },
   { "CAL_VIL_ON_OFF", PARAM_TYP, -1 },
   { "CAL_VIH_ON_OFF", PARAM_TYP, -1 }
};

PARAM_MASK_INFO DCMaskWorstCase[] =
{
   { "Vsupply", PARAM_MAX, -1 },
   { "VIL", PARAM_MAX, -1 },
   { "VIH", PARAM_MIN, -1 },
   { "VOL", PARAM_MAX, -1 },
   { "VOH", PARAM_MIN, -1 },
   { "IOH", PARAM_MAX, -1 },
   { "IOL", PARAM_MAX, -1 },
   { "Iin", PARAM_TYP, -1 },
   { "Iout", PARAM_TYP, -1 },
   { "Icc_stat", PARAM_MAX, -1 },
   { "Icc_dyn", PARAM_MAX, -1 },
   { "Icont", PARAM_TYP, -1 },
   { "Shorts_limit", PARAM_TYP, -1 },
   { "Opens_limit", PARAM_TYP, -1 },
   { "Vcont", PARAM_TYP, -1 },
   { "VDD_shorts", PARAM_TYP, -1 },
   { "VDD_opens", PARAM_TYP, -1 },
   { "VDD_os_dly", PARAM_TYP, -1 },
   { "IDD_shorts", PARAM_TYP, -1 },
   { "IDD_opens", PARAM_TYP, -1 },
   { "VREF", PARAM_TYP, -1 },
   { "Imax", PARAM_TYP, -1 },
   { "IDD_OS_max", PARAM_TYP, -1 },
   { "CAL_VIL", PARAM_TYP, -1 },
   { "CAL_VIH", PARAM_TYP, -1 },
   { "CAL_IOH", PARAM_TYP, -1 },
   { "CAL_IOL", PARAM_TYP, -1 },
   { "CAL_VREF", PARAM_TYP, -1 },
   { "CAL_VIL_ON_OFF", PARAM_TYP, -1 },
   { "CAL_VIH_ON_OFF", PARAM_TYP, -1 }
};

struct MASK_INFO
{
      int              Id;
      const char*      Name;
      PARAM_MASK_TYPE  Default;
      int              NumParams;
      PARAM_MASK_INFO* Param;
      int              NumSpecs;
      const char*      SpecName;
};

MASK_INFO DCMask[] =
{
   { 2, "DC_typical",    PARAM_NO_MASK_TYPE, 39, DCMaskTypical,   1, "DC_spec_table" },
   { 3, "DC_worst_case", PARAM_NO_MASK_TYPE, 30, DCMaskWorstCase, 1, "DC_spec_table" }
};

// TESTINT IMPLEMENTATION ******************************************************
TEST(LoadingSpec)
{
   EVO_Spec* spec_ptr = (EVO_Spec*)TR_FindSymbol( "DC_spec_table", EV_SPEC );
   CHECK( spec_ptr );

   EVO_Parameter* param_ptr = (EVO_Parameter*)TR_FindSymbol( "IDD_compliance",
                                                             EV_PARAM );
   CHECK( param_ptr );
}

//------------------------------------------------------------------------------
TEST(Spec)
{
   StringS name( "DC_spec_table" );
   Spec spec( name );
   CHECK( spec.Valid() );

   CHECK_EQUAL( 2, spec.GetIdentifier() );
   CHECK_EQUAL( 6, spec.GetNumberOfCategories() );

   for( int ii = 0; ii < 6; ++ii )
   {
      SpecCategoryInfo sci = spec.GetCategoryInfo( ii );
      CHECK_EQUAL( DCCat[ii].Name,        sci.Name );
      CHECK_EQUAL( DCCat[ii].Value,       sci.Value );
      CHECK_EQUAL( DCCat[ii].ParamOffset, sci.ParamOffset );
   }

   EVO_Spec* spec_ptr = (EVO_Spec*)TR_FindSymbol( "DC_spec_table", EV_SPEC );
   CHECK( spec_ptr );
   spec_ptr->SetActiveCategory( 1 );
   SpecCategoryInfo sci = spec.GetActiveCategory();
   CHECK_EQUAL( DCCat[1].Name,        sci.Name );
   CHECK_EQUAL( DCCat[1].Value,       sci.Value );
   CHECK_EQUAL( DCCat[1].ParamOffset, sci.ParamOffset );

   spec_ptr->SetActiveCategory( 0 );
   sci = spec.GetActiveCategory();
   CHECK_EQUAL( DCCat[0].Name,        sci.Name );
   CHECK_EQUAL( DCCat[0].Value,       sci.Value );
   CHECK_EQUAL( DCCat[0].ParamOffset, sci.ParamOffset );

   CHECK_EQUAL( 2, spec.GetNumberOfMasks() );
   for( int ii = 0; ii < 2; ii++ )
   {
      Mask mask = spec.GetMask( ii );
      CHECK( mask.Valid() );

      CHECK_EQUAL( DCMask[ii].Id,        mask.GetIdentifier() );
      CHECK_EQUAL( DCMask[ii].Name,      mask.GetName() );
      CHECK_EQUAL( DCMask[ii].Default,   mask.GetDefaultMask() );
      CHECK_EQUAL( DCMask[ii].NumParams, mask.GetNumberOfParameters() );
      for( int jj = 0; jj < DCMask[ii].NumParams; ++jj )
      {
         Parameter param = mask.GetParameter( jj );
         CHECK_EQUAL(jj, mask.FindParameter(param) );
         CHECK_EQUAL( DCMask[ii].Param[jj].Name, param.GetName() );
         CHECK_EQUAL( DCMask[ii].Param[jj].Mask, mask.GetMask( jj ));
         CHECK_EQUAL( DCMask[ii].Param[jj].CatIndex,
                      mask.GetMaskCategory( jj ));
      }
      cerr << "-- 1 expected error --" << endl;
      CHECK_EQUAL(-1, mask.FindParameter(UTL_VOID) );
      cerr << "----------------------" << endl;
      CHECK_EQUAL( DCMask[ii].NumSpecs, mask.GetNumberOfSpecs() );
      for( int jj = 0; jj < DCMask[ii].NumSpecs; ++jj )
      {
         Spec sp = mask.GetSpec( jj );
         CHECK_EQUAL( DCMask[ii].SpecName, sp.GetName() );
      }
      int mm = 3;
      int type1 = ( DCMask[ii].Param[mm].Mask + 1 ) % PARAM_NO_MASK_TYPE;
      PARAM_MASK_TYPE type = (PARAM_MASK_TYPE)type1;
      
      mask.ChangeMask( mm, type );
      CHECK_EQUAL( type, mask.GetMask( mm ));
      CHECK_EQUAL( -1,   mask.GetMaskCategory( mm ));

      mm = 4;
      mask.ChangeMask( mm, type, 3 );
      CHECK_EQUAL( type, mask.GetMask( mm ));
      if(( type == PARAM_MEAS ) || ( type == PARAM_SELECTED ) ||
         ( type == PARAM_NO_MASK_TYPE ))
         CHECK_EQUAL( -1, mask.GetMaskCategory( mm ));
      else
         CHECK_EQUAL( 3, mask.GetMaskCategory( mm ));

      mm = 5;
      mask.ChangeMask( mm, type, -1 );
      CHECK_EQUAL( type, mask.GetMask( mm ));
      CHECK_EQUAL( -1, mask.GetMaskCategory( mm ));
   }

   int total_getexpr_cat = 0;

   CHECK_EQUAL( 40, spec.GetNumberOfParameters() );
   for( int ii = 0; ii < 39; ii++ )
   {
      Parameter param = spec.GetParameter( ii );
      CHECK( param.Valid() );
      CHECK_EQUAL( DCParam[ii].Name, param.GetName() );
      CHECK_EQUAL( spec,             param.GetSpec() );
      CHECK_EQUAL( ii,               param.GetSpecIndex() );
      CHECK_EQUAL( DCParam[ii].Type, param.GetType() );
      CHECK_EQUAL( DCParam[ii].Unit, (const char*)param.GetUnits() );

      Expression expr;
      expr = param.GetExpression( PARAM_TYP );
      CHECK_EQUAL( DCParam[ii].Typ, expr.GetValue().GetText() );

      expr = param.GetExpression( PARAM_MIN );
      CHECK_EQUAL( DCParam[ii].Min, expr.GetValue().GetText() );

      expr = param.GetExpression( PARAM_MAX );
      CHECK_EQUAL( DCParam[ii].Max, expr.GetValue().GetText() );

      expr = param.GetExpression( PARAM_MEAS );
      CHECK_EQUAL( DCParam[ii].Meas, expr.GetValue().GetText() );

      expr = param.GetExpression( PARAM_SELECTED );
      CHECK_EQUAL( DCParam[ii].Selected, expr.GetValue().GetText() );

      for( int jj = 0; jj < 6; ++jj )
      {
         int category = jj;

         expr = param.GetExpression( DCParam[ii].CatV[jj].Name, PARAM_TYP );
         CHECK_EQUAL( DCParam[ii].CatV[jj].Typ, expr.GetValue().GetText() );

         expr = param.GetExpression( DCParam[ii].CatV[jj].Name, PARAM_MIN );
         CHECK_EQUAL( DCParam[ii].CatV[jj].Min, expr.GetValue().GetText() );

         expr = param.GetExpression( DCParam[ii].CatV[jj].Name, PARAM_MAX );
         CHECK_EQUAL( DCParam[ii].CatV[jj].Max, expr.GetValue().GetText() );

         if (strcmp(DCParam[ii].CatV[jj].Typ, "UTL_VOID") != 0)
         {
             expr = param.GetExpression( category, PARAM_TYP );
             CHECK_EQUAL( DCParam[ii].CatV[jj].Typ, expr.GetValue().GetText() );
             ++total_getexpr_cat;
         }

         if (strcmp(DCParam[ii].CatV[jj].Min, "UTL_VOID") != 0)
         {
             expr = param.GetExpression( category, PARAM_MIN );
             CHECK_EQUAL( DCParam[ii].CatV[jj].Min, expr.GetValue().GetText() );
             ++total_getexpr_cat;
         }

         if (strcmp(DCParam[ii].CatV[jj].Max, "UTL_VOID") != 0)
         {
             expr = param.GetExpression( category, PARAM_MAX );
             CHECK_EQUAL( DCParam[ii].CatV[jj].Max, expr.GetValue().GetText() );
             ++total_getexpr_cat;
         }
      }
   }
   CHECK_EQUAL(390, total_getexpr_cat); // Make sure the count is consistent

   CHECK_EQUAL(UTL_VOID, spec.GetActiveMask());
   EVO_Mask* mask_ptr = (EVO_Mask*)TR_FindSymbol( "DC_typical", EV_MASK );
   if (mask_ptr)
       spec_ptr->SetActiveMask(mask_ptr);
   CHECK_EQUAL("DC_typical", spec.GetActiveMask());
}

TEST(Param)
{
   Parameter p1("VIH");
   CHECK(p1.Valid());
   FloatM v1("Site(1V,2V,3V,4V)");
   CHECK(p1.SetMeasureValue(v1) == true);
   FloatM v1b = p1.GetExpression(PARAM_MEAS).GetFloatValue();
   CHECK(v1b.Valid());
   CHECK_EQUAL(v1, v1b);

   Parameter p2("Icc_stat");
   CHECK(p2.Valid());
   FloatM v2("Site(1uA,2uA,3uA,4uA)");
   CHECK(p2.SetMeasureValue(v2) == true);
   FloatM v2b = p2.GetExpression(PARAM_MEAS).GetFloatValue();
   CHECK(v2b.Valid());
   CHECK_EQUAL(v2, v2b);

   Parameter p3("Xtal1_freq");
   CHECK(p3.Valid());
   FloatM v3("Site(1MHz,2MHz,3MHz,4MHz)");
   CHECK(p3.SetMeasureValue(v3) == true);
   FloatM v3b = p3.GetExpression(PARAM_MEAS).GetFloatValue();
   CHECK(v3b.Valid());
   CHECK_EQUAL(v3, v3b);

   SetFlowContextVars(true);			// needed to insure SetParameterValue does not fault

   CHECK(p1.SetParameterValue("StdSpec_VX500", PARAM_TYP, "3V"));
   CHECK(p1.GetExpression("StdSpec_VX500", PARAM_TYP).GetFloatValue() == 3.0);
   CHECK(p1.SetParameterValue("StdSpec_VX4", PARAM_MIN, "3.2V"));
   CHECK(p1.GetExpression("StdSpec_VX4", PARAM_MIN).GetFloatValue() == 3.2);
   CHECK(p1.SetParameterValue("StdSpec_FX1", PARAM_MAX, "3.4V"));
   CHECK(p1.GetExpression("StdSpec_FX1", PARAM_MAX).GetFloatValue() == 3.4);
   Parameter pempty("Empty");
   CHECK(pempty.SetParameterValue("StdSpec_VX500", PARAM_TYP, "1V"));
   CHECK(pempty.GetExpression("StdSpec_VX500", PARAM_TYP).GetFloatValue() == 1);
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL( "./spec.uno" )
