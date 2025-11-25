//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: dctm_lib.cxx
// Created: May 14, 2008
// Description:
//

#include "dctm_lib.h"
//#include <diagOpVar.hxx>
#include "Pca9501.cpp"              // Needed by Chicklet.cpp
#include "Chicklet.cpp"             // Needed by LbSupport.cpp
#include "LbSupport.h"              // For DcvLoadboardInterface::

//StiVi*                             pOviDriver = NULL;
//StiSba*                            pSbaDriver = NULL;
Dctm*                             pDctmDriver = NULL;
//StiMeterMan*                  pMeterManDriver = NULL;


// Passing in Operation variable
/*
void User_Select(Opvar_struct &Opt)
{

   DiagOpVar        MaxLines("MaxNumberDlogParameters", EXPR_INTEGER, FALSE, __FILE__, __LINE__);
   DiagOpVar        MaxFailLines("MaxNumberDlogFailures", EXPR_INTEGER, FALSE, __FILE__, __LINE__);
   DiagOpVar        SlotNo("SlotNums", EXPR_INTEGER, FALSE, __FILE__, __LINE__);
   DiagOpVar        ChannelNo("ChannelNums", EXPR_INTEGER, TRUE, __FILE__, __LINE__);
   DiagOpVar        SingleStep("SingleStepMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   DiagOpVar        BreakIn("BreakInTestNum", EXPR_INTEGER, FALSE, __FILE__, __LINE__);
   DiagOpVar        EnableAll("Enable_AllTests", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   DiagOpVar        EnableDCMeter("Enable_DC_Meter", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   DiagOpVar        EnableNoisePlots("Enable_Noise_Plots", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   DiagOpVar        EnableLowFrequencyNoiseTest("Enable_Low_Frequency_Noise_Test", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   DiagOpVar        FactoryMode("FactoryTestMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);

   Opt.MaxNumberDlogParameters = MaxLines.Int();
   Opt.MaxNumberDlogFailures   = MaxFailLines.Int();
   Opt.SlotNums                = SlotNo.Int();
   Opt.ChannelNums             = ChannelNo.Int();
   Opt.SingleStepMode          = SingleStep.Boolean();
   Opt.BreakInTestNum          = BreakIn.Int();
   Opt.Enable_AllTests         = EnableAll.Boolean();
   Opt.Enable_DC_Meter         = EnableDCMeter.Boolean();
   Opt.Enable_Noise_Plots      = EnableNoisePlots.Boolean();
   Opt.Enable_Low_Frequency_Noise_Test      = EnableLowFrequencyNoiseTest.Boolean();
   Opt.FactoryTestMode         = FactoryMode.Boolean();
}
*/
// Popup message to user.  The flag selection are:
//         FIRST_SEVERITY,
//         ERR_NO_LOG,            /* do not save on file */
//         ERR_ADVISORY,          /* display without ack */
//         ERR_EVERROR,           /* wait continue is pushed */
//         ERR_CONTINUE,          /* wait continue is pushed */
//         ERR_YES_NO,            /* wait yes/no is pushed */
//         ERR_SEVERE,            /* wait reset/continue is pushed */
//         ERR_XSEVERE,           /* wait reset is pushed */
//         ERR_FATAL,             /* wait ack is pushed */
//         ERR_SILENT_FATAL,      /* Silently exit the process without showing */
//         ERR_FORCED_FATAL,      /* if used in errorTool, wait ack is pushed */
//         ERR_INTERRUPT,         /* tpa interrupt acknowledgement */
//         UNKNOWN_SEVERITY,
//         LAST_SEVERITY

/*
void Popup( char* Message, Severity flag)
{
   char             datastr[256];
   sprintf(datastr, Message);

   tr_error_handler (flag, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (datastr));
}

void connectDCLoadBusSPIO(int Test_SlotNum, int Test_ChanNum)
{
	unsigned char cage_number;

	HVLB_Map_struct HVLB_DCLoadBusSPIO_Map []=
	{
		{0,1,5,HVLB_SEL_12DL1B},{0,2,5,HVLB_SEL_12DL1B},{0,3,5,HVLB_SEL_34DL1B},{0,4,5,HVLB_SEL_34DL1B},
		{0,1,6,HVLB_SEL_56DL1B},{0,2,6,HVLB_SEL_56DL1B},{0,3,6,HVLB_SEL_78DL1B},{0,4,6,HVLB_SEL_78DL1B},
		{0,1,9,HVLB_SEL_12DL4B},{0,2,9,HVLB_SEL_12DL4B},{0,3,9,HVLB_SEL_34DL4B},{0,4,9,HVLB_SEL_34DL4B},
		{0,1,10,HVLB_SEL_56DL4B},{0,2,10,HVLB_SEL_56DL4B},{0,3,10,HVLB_SEL_78DL4B},{0,4,10,HVLB_SEL_78DL4B},
		{1,1,5,HVLB_SEL_12DL2B},{1,2,5,HVLB_SEL_12DL2B},{1,3,5,HVLB_SEL_34DL2B},{1,4,5,HVLB_SEL_34DL2B},
		{1,1,6,HVLB_SEL_56DL2B},{1,2,6,HVLB_SEL_56DL2B},{1,3,6,HVLB_SEL_78DL2B},{1,4,6,HVLB_SEL_78DL2B},
		{1,1,9,HVLB_SEL_12DL3B},{1,2,9,HVLB_SEL_12DL3B},{1,3,9,HVLB_SEL_34DL3B},{1,4,9,HVLB_SEL_34DL3B},
		{1,1,10,HVLB_SEL_56DL3B},{1,2,10,HVLB_SEL_56DL3B},{1,3,10,HVLB_SEL_78DL3B},{1,4,10,HVLB_SEL_78DL3B},
		{2,1,5,HVLB_SEL_12DL2A},{2,2,5,HVLB_SEL_12DL2A},{2,3,5,HVLB_SEL_34DL2A},{2,4,5,HVLB_SEL_34DL2A},
		{2,1,6,HVLB_SEL_56DL2A},{2,2,6,HVLB_SEL_56DL2A},{2,3,6,HVLB_SEL_78DL2A},{2,4,6,HVLB_SEL_78DL2A},
		{2,1,9,HVLB_SEL_12DL3A},{2,2,9,HVLB_SEL_12DL3A},{2,3,9,HVLB_SEL_34DL3A},{2,4,9,HVLB_SEL_34DL3A},
		{2,1,10,HVLB_SEL_56DL3A},{2,2,10,HVLB_SEL_56DL3A},{2,3,10,HVLB_SEL_78DL3A},{2,4,10,HVLB_SEL_78DL3A},
		{3,1,5,HVLB_SEL_12DL1A},{3,2,5,HVLB_SEL_12DL1A},{3,3,5,HVLB_SEL_34DL1A},{3,4,5,HVLB_SEL_34DL1A},
		{3,1,6,HVLB_SEL_56DL1A},{3,2,6,HVLB_SEL_56DL1A},{3,3,6,HVLB_SEL_78DL1A},{3,4,6,HVLB_SEL_78DL1A},
		{3,1,9,HVLB_SEL_12DL4A},{3,2,9,HVLB_SEL_12DL4A},{3,3,9,HVLB_SEL_34DL4A},{3,4,9,HVLB_SEL_34DL4A},
		{3,1,10,HVLB_SEL_56DL4A},{3,2,10,HVLB_SEL_56DL4A},{3,3,10,HVLB_SEL_78DL4A},{3,4,10,HVLB_SEL_78DL4A}
	};

	cage_number = (Test_SlotNum / OEM_TESTHEAD_SLOTS);

	if (cage_number == 0)
	{
       	//hvlb_switch_on(HVLB_SEL_DZ1); // Select SPIO DZ for quadrant 1
		hvlb_switch_on(HVLB_SEL_DQ1); // Select DC load bus (OVI 8 to Meter Lo, OVI 7 to Meter Hi) for quadrant 1
	}
	else if (cage_number == 1)
	{
		//hvlb_switch_on(HVLB_SEL_DZ2);
		hvlb_switch_on(HVLB_SEL_DQ2);
	}
	else if (cage_number == 2)
	{
		//hvlb_switch_on(HVLB_SEL_DZ3);
		hvlb_switch_on(HVLB_SEL_DQ3);
	}
    else if (cage_number == 3)
	{
       	//hvlb_switch_on(HVLB_SEL_DZ4);
		hvlb_switch_on(HVLB_SEL_DQ4);
	}

	int slotNum = Test_SlotNum % OEM_TESTHEAD_SLOTS;

	for (int i = 0; i < sizeof(HVLB_DCLoadBusSPIO_Map); i++)
	{
		if ((HVLB_DCLoadBusSPIO_Map[i].cage == cage_number) && (HVLB_DCLoadBusSPIO_Map[i].channel == Test_ChanNum%4) && (HVLB_DCLoadBusSPIO_Map[i].slot == slotNum))
		{
			hvlb_switch_on(HVLB_DCLoadBusSPIO_Map[i].switchValue);
			break;
		}
	}

	pDctmDriver->WaitWithSlotWrite(1000* 25, Test_SlotNum);
}

/////////////////////////////////////////////////////////

void connectDCMeasureBusSPIO(int Test_SlotNum, int Test_ChanNum)
{
	unsigned char cage_number;

	HVLB_Map_struct HVLB_DCMeasureBusSPIO_Map []=
	{
		{0,1,5,HVLB_SEL_12DM1B},{0,2,5,HVLB_SEL_12DM1B},{0,3,5,HVLB_SEL_34DM1B},{0,4,5,HVLB_SEL_34DM1B},
		{0,1,6,HVLB_SEL_56DM1B},{0,2,6,HVLB_SEL_56DM1B},{0,3,6,HVLB_SEL_78DM1B},{0,4,6,HVLB_SEL_78DM1B},
		{0,1,9,HVLB_SEL_12DM4B},{0,2,9,HVLB_SEL_12DM4B},{0,3,9,HVLB_SEL_34DM4B},{0,4,9,HVLB_SEL_34DM4B},
		{0,1,10,HVLB_SEL_56DM4B},{0,2,10,HVLB_SEL_56DM4B},{0,3,10,HVLB_SEL_78DM4B},{0,4,10,HVLB_SEL_78DM4B},
		{1,1,5,HVLB_SEL_12DM2B},{1,2,5,HVLB_SEL_12DM2B},{1,3,5,HVLB_SEL_34DM2B},{1,4,5,HVLB_SEL_34DM2B},
		{1,1,6,HVLB_SEL_56DM2B},{1,2,6,HVLB_SEL_56DM2B},{1,3,6,HVLB_SEL_78DM2B},{1,4,6,HVLB_SEL_78DM2B},
		{1,1,9,HVLB_SEL_12DM3B},{1,2,9,HVLB_SEL_12DM3B},{1,3,9,HVLB_SEL_34DM3B},{1,4,9,HVLB_SEL_34DM3B},
		{1,1,10,HVLB_SEL_56DM3B},{1,2,10,HVLB_SEL_56DM3B},{1,3,10,HVLB_SEL_78DM3B},{1,4,10,HVLB_SEL_78DM3B},
		{2,1,5,HVLB_SEL_12DM2A},{2,2,5,HVLB_SEL_12DM2A},{2,3,5,HVLB_SEL_34DM2A},{2,4,5,HVLB_SEL_34DM2A},
		{2,1,6,HVLB_SEL_56DM2A},{2,2,6,HVLB_SEL_56DM2A},{2,3,6,HVLB_SEL_78DM2A},{2,4,6,HVLB_SEL_78DM2A},
		{2,1,9,HVLB_SEL_12DM3A},{2,2,9,HVLB_SEL_12DM3A},{2,3,9,HVLB_SEL_34DM3A},{2,4,9,HVLB_SEL_34DM3A},
		{2,1,10,HVLB_SEL_56DM3A},{2,2,10,HVLB_SEL_56DM3A},{2,3,10,HVLB_SEL_78DM3A},{2,4,10,HVLB_SEL_78DM3A},
		{3,1,5,HVLB_SEL_12DM1A},{3,2,5,HVLB_SEL_12DM1A},{3,3,5,HVLB_SEL_34DM1A},{3,4,5,HVLB_SEL_34DM1A},
		{3,1,6,HVLB_SEL_56DM1A},{3,2,6,HVLB_SEL_56DM1A},{3,3,6,HVLB_SEL_78DM1A},{3,4,6,HVLB_SEL_78DM1A},
		{3,1,9,HVLB_SEL_12DM4A},{3,2,9,HVLB_SEL_12DM4A},{3,3,9,HVLB_SEL_34DM4A},{3,4,9,HVLB_SEL_34DM4A},
		{3,1,10,HVLB_SEL_56DM4A},{3,2,10,HVLB_SEL_56DM4A},{3,3,10,HVLB_SEL_78DM4A},{3,4,10,HVLB_SEL_78DM4A}
	};

	cage_number = (Test_SlotNum / OEM_TESTHEAD_SLOTS);

	if (cage_number == 0)
	{
       	//hvlb_switch_on(HVLB_SEL_DZ1); // Select SPIO DZ for quadrant 1
		hvlb_switch_on(HVLB_SEL_DQ1); // Select DC load bus (OVI 8 to Meter Lo, OVI 7 to Meter Hi) for quadrant 1
	}
	else if (cage_number == 1)
	{
		//hvlb_switch_on(HVLB_SEL_DZ2);
		hvlb_switch_on(HVLB_SEL_DQ2);
	}
	else if (cage_number == 2)
	{
		//hvlb_switch_on(HVLB_SEL_DZ3);
		hvlb_switch_on(HVLB_SEL_DQ3);
	}
    else if (cage_number == 3)
	{
       	//hvlb_switch_on(HVLB_SEL_DZ4);
		hvlb_switch_on(HVLB_SEL_DQ4);
	}

	int slotNum = Test_SlotNum % OEM_TESTHEAD_SLOTS;

	for (int i = 0; i < sizeof(HVLB_DCMeasureBusSPIO_Map); i++)
	{
		if ((HVLB_DCMeasureBusSPIO_Map[i].cage == cage_number) && (HVLB_DCMeasureBusSPIO_Map[i].channel == Test_ChanNum%4) && (HVLB_DCMeasureBusSPIO_Map[i].slot == slotNum))
		{
			hvlb_switch_on(HVLB_DCMeasureBusSPIO_Map[i].switchValue);
			break;
		}
	}

	pDctmDriver->WaitWithSlotWrite(1000* 25, Test_SlotNum);
}
*/
//------------------------------------------------------------------------------
void hvlb_switch_on(HVLB_SWITCHES selected_switch)
{
	DcvLoadboardInterface::close_switch(selected_switch);
} // hvlb_switch_on(unsigned int) */

//------------------------------------------------------------------------------
void hvlb_switch_off(HVLB_SWITCHES selected_switch)
{
	DcvLoadboardInterface::open_switch(selected_switch);
} // hvlb_switch_off(unsigned int) */

//------------------------------------------------------------------------------
void hclb_switch_on(HCLB_SWITCHES selected_switch)
{
	DcvLoadboardInterface::close_switch(selected_switch);
} // hclb_switch_on(unsigned int) */

//------------------------------------------------------------------------------
void hclb_switch_off(HCLB_SWITCHES selected_switch)
{
	DcvLoadboardInterface::open_switch(selected_switch);
} // hclb_switch_off(unsigned int) */

//------------------------------------------------------------------------------
// Method: 			IsUserSelectedRange
// Description:		Parses the UserSelected_RangeNums property and determines if
// 					the specified rngNum is found
// Preconditions:   UserSelected_RangeNums
// Inputs:			rngNum to check for
// Return:			true if rngNum is in UserSelected_RangeNums or UserSelected_RangeNums=0
// 					false if not
// Notes:			UserSelected_RangeNums must =0 for all Ranges to be selected.
// 					Current parsing only recognizes a single Range.
//------------------------------------------------------------------------------
/*
bool IsUserSelectedRange( int rngNum)
{
#define RNGARRAYMAX 10
    bool rtnBool = false;
    const int ALLRNGS = 0;
    const int NORNGS = 999;
    int userSelectedRngs[RNGARRAYMAX];
    for ( int arrayIndex=0; arrayIndex<RNGARRAYMAX; arrayIndex++)
    {
        userSelectedRngs[arrayIndex]=NORNGS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    // ??????userSelectedRngs[0] = UserSelected_RangeNums; // TODO: get working parsing a string into the array atoi( UserSelected_RangeNums.getSafeString() );
    //TODO: improve parse to handle multiple slots

    // Determine if rngNum is in UserSelected_Rngs
    for ( int arrayIndex=0; arrayIndex<RNGARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedRang: userSelectedRngs[%d]=%d, rngNum=%d\n", arrayIndex, userSelectedRngs[arrayIndex], rngNum); //debug
        if ( (userSelectedRngs[arrayIndex]==ALLRNGS) ||
             (userSelectedRngs[arrayIndex]==rngNum)   )
        {
            rtnBool=true;
            break;
        }
    }
    return(rtnBool);
} // IsUserSelectedRange( int rngNum )
*/

//------------------------------------------------------------------------------
// Method: 			ArrayConnect90Percent
// Description:		Calculates the turn-on time where the meter measurement crosses 90% of the force voltage
// Preconditions:
// Inputs:          Double array , unsinged int size of array and force voltage
// Return:          Time in uSec
// Notes:
//------------------------------------------------------------------------------
/*
double ArrayConnect90Percent(const double *data,unsigned int size, double fv)
{
	unsigned int i;
	double crossTime;

	for ( i = 0;  i < size;  i++ )
	{
		if (data[i] < 0.9*fv)
			continue;
		else
			break;
	}
	i++;
	crossTime = 1.02e-6*i;
    return ( crossTime );
} //  ArrayConnect90Percent(const double *data,unsigned int size, double fv)
*/

//------------------------------------------------------------------------------
// Method: 			ArrayDisconnect90Percent
// Description:		Calculates the turn-on time where the meter measurement crosses 10% of the force voltage
// Preconditions:
// Inputs:          Double array , unsinged int size of array and force voltage
// Return:          Time in uSec
// Notes:
//------------------------------------------------------------------------------
/*
double ArrayDisconnect10Percent(const double *data,unsigned int size, double fv)
{
	unsigned int i;
	double crossTime;

	for ( i = 0;  i < size;  i++ )
	{
		if (data[i] > 0.1*fv)
			continue;
		else
			break;
	}
	i++;
	crossTime = 1.02e-6*i;
    return ( crossTime );
} //  ArrayDisconnect90Percent(const double *data,unsigned int size, double fv)
*/

//------------------------------------------------------------------------------
// Method: 			HasUserRequestedReset
// Description:		Determines if the user has pressed reset button
// Preconditions:
// Inputs:
// Return:			true= reset has been pressed
// 					false= reset has not been pressed
// Notes:
//------------------------------------------------------------------------------

//bool HasUserRequestedReset()
//{
//    bool rtnBool = false;
//    if ( tr_sp->reset_flag != EVs_RUN_MODE )
//    {
//        rtnBool=true;
//    }
//    else
//    {
//        rtnBool=false;
//    }
//
//    return(( bool )0 );
//} // HasUserRequestedReset()



//------------------------------------------------------------------------------
// Method: 			IsUserSelectedSlot
// Description:		Parses the UserSelected_SlotNums property and determines if
// 					the specified slotNum is found.
// Preconditions:
// Inputs:			slotNum to determine if it is selected
// Return:			true if slotNum is in UserSelected_SlotNums or UserSelected_SlotNums=0
// 					false if not
// Notes:			UserSelected_SlotNums must =0 for any slot to be selected.
// 					Current parsing only recognizes a single slot.
//------------------------------------------------------------------------------
/*
bool IsUserSelectedSlot(int opvar_slotNum, int slotNum)
{
#define ARRAYMAX 10
    bool rtnBool = false;
    const int ALLSLOTS = 0;
    const int NOSLOTS = 999;
    int userSelectedSlots[ARRAYMAX];
    for ( int arrayIndex=0; arrayIndex<ARRAYMAX; arrayIndex++)
    {
        userSelectedSlots[arrayIndex]=NOSLOTS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedSlots[0] = opvar_slotNum; // TODO: get working to parse a string atoi( UserSelected_SlotNums.getSafeString() );
    //TODO: improve parse to handle multiple slots and ignore errors in input string
    // Return true if slotNum is in UserSelected_Slots or if the a selected slot is 0.
    for ( int arrayIndex=0; arrayIndex<ARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedSlot: userSelectedSlots[%d]=%d, slotNum=%d\n", arrayIndex, userSelectedSlots[arrayIndex], slotNum); //debug
        if ( (userSelectedSlots[arrayIndex]==ALLSLOTS) ||
             (userSelectedSlots[arrayIndex]==slotNum)   )
        {
            rtnBool=true;
            break;
        }
    }

    return(rtnBool);
} // IsUserSelectedSlot( int slotNum)
*/

#if 0
//------------------------------------------------------------------------------
// Method: 			IsUserSelectedChannel
// Description:		Parses the UserSelected_ChanNums property and determines if
// 					the specified chanNum is found
// Preconditions:
// Inputs:			chanNum to check for
// Return:			true if chanNum is in UserSelected_ChannelNums or UserSelected_ChannelNums=0
// 					false if not
// Notes:			UserSelected_ChannelNums must =0 for any channel to be selected.
// 					Current parsing only recognixes a single channel.
//------------------------------------------------------------------------------
bool IsUserSelectedChannel(Opvar_struct opvar, int chanNum)
{
#define ARRAYMAX 10
    bool rtnBool = false;
    const int ALLCHANS = 0;
    const int NOCHANS = 999;
    int userSelectedChans[ARRAYMAX];
    for ( int arrayIndex=0; arrayIndex<ARRAYMAX; arrayIndex++)
    {
        userSelectedChans[arrayIndex]=NOCHANS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedChans[0] = opvar.ChannelNums; // TODO: get working parsing a string into the array atoi( UserSelected_ChannelNums.getSafeString() );
    //TODO: improve parse to handle multiple slots

    // Determine if slotNum is in UserSelected_Slots
    for ( int arrayIndex=0; arrayIndex<ARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedChannel: userSelectedChans[%d]=%d, chanNum=%d\n", arrayIndex, userSelectedChans[arrayIndex], chanNum); //debug
        if ( (userSelectedChans[arrayIndex]==ALLCHANS) ||
             (userSelectedChans[arrayIndex]==chanNum)   )
        {
            rtnBool=true;
            break;
        }
    }   return(rtnBool);

} /* IsUserSelectedChannel( int chanNum) */

#endif

/*
//---------------------------------------------------------------------
void breakInTest( char* message, char* testname)
{
   BreakInTest::create()->now( message, testname );

}

void breakOnFail( char* message, char* testname)
{
   BreakOnFail::create()->now( message, testname );

}
*/

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
