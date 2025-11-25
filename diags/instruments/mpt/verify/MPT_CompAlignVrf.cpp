//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_CompAlignVrf.cpp
// Created: May 7, 2014
// Description:
//             Class implementation for MPT instrument compare align verification.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "MPT_CompAlignVrf.h"  //class definition.

// These header files include various API's useful for diagnostics.

#include "manager/ThreadInfo.h"

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Verify_TestID_Registry.h"  // for MPT_Verify_Registry

#include "common/MPT_CalfileTask.h"


#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "dcvFindLib.h"
#include "testerbus/manager/TesterBusIf.h"                      // for TesterBusIf

#include "include/thread_exception.hxx"  //temporary for ResetExecution

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace PHX_MP1;

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance()); 
  
    //To facilitate data collection it has been requested that we take the data in the order
    //that the pins appear on the VHDM connector on the MPT finger card, i.e.:
    //
    // 0 P3_D4 40
    // 1 P3_D2 38
    // 2 P3_D0 36
    // 3 P3_D6 42
    // 4 P3_D8 44
    // 5 P3_CP 46
    // 6 P2_D4 28
    // 7 P2_D2 26
    // 8 P2_D0 24
    // 9 P2_D6 30
    //10 P2_D8 32
    //11 P2_CP 34
    //12 P6_D4 76
    //13 P6_D2 74
    //14 P6_D0 72
    //15 P6_D6 78
    //16 P6_D8 80
    //17 P6_CP 82
    //18 P4_D4 52
    //19 P4_D2 50
    //20 P4_D0 48
    //21 P4_D6 54
    //22 P4_D8 56
    //23 P4_CP 58
    //24 P5_D4 64
    //25 P5_D2 62
    //26 P5_D0 60
    //27 P5_D6 66
    //28 P5_D8 68
    //29 P5_CP 70
    //30 P1_D4 16
    //31 P1_D2 14
    //32 P1_D0 12
    //33 P1_D6 18
    //34 P1_D8 20
    //35 P1_CP 22
    //36 P0_D4  4
    //37 P0_D2  2
    //38 P0_D0  0
    //39 P0_D6  6
    //40 P0_D8  8
    //41 P0_CP 10
    //42 P3_D5 41
    //43 P3_D3 39
    //44 P3_D1`37
    //45 P3_D7 43
    //46 P3_D9 45
    //47 P3_CN 47
    //48 P2_D5 29
    //49 P2_D3 27
    //50 P2_D1`25
    //51 P2_D7 31
    //52 P2_D9 33
    //53 P2_CN 35
    //54 P6_D5 77
    //55 P6_D3 75
    //56 P6_D1`73
    //57 P6_D7 79
    //58 P6_D9 81
    //59 P6_CN 83
    //60 P4_D5 53
    //61 P4_D3 51
    //62 P4_D1`49
    //63 P4_D7 55
    //64 P4_D9 57
    //65 P4_CN 59
    //66 P5_D5 65
    //67 P5_D3 63
    //68 P5_D1`61
    //69 P5_D7 67
    //70 P5_D9 69
    //71 P5_CN 71
    //72 P1_D5 17
    //73 P1_D3 15
    //74 P1_D1`13
    //75 P1_D7 19
    //76 P1_D9 21
    //77 P1_CN 23
    //78 P0_D5  5
    //79 P0_D3  3
    //80 P0_D1  1
    //81 P0_D7  7
    //82 P0_D9  9
    //83 P0_CN 11

    int pinOrderList[] = { 40, 38, 36, 42, 44, 46,   //0
			   28, 26, 24, 30, 32, 34,   //6
			   76, 74, 72, 78, 80, 82,   //12
			   52, 50, 48, 54, 56, 58,   //18
			   64, 62, 60, 66, 68, 70,   //24
			   16, 14, 12, 18, 20, 22,   //30
			   4,  2,  0,  6,  8, 10,    //36
			   41, 39, 37, 43, 45, 47, 
			   29, 27, 25, 31, 33, 35, 
			   77, 75, 73, 79, 81, 83, 
			   53, 51, 49, 55, 57, 59, 
			   65, 63, 61, 67, 69, 71, 
			   17, 15, 13, 19, 21, 23, 
			   5,  3,  1,  7,  9, 11 };

    typedef std::map <int, PinM> sortedPinMap;

    std::map <int, sortedPinMap > slotPinMap;
//    std::map <int, sortedPinMap >::iterator slotPinMapItr;

    PinM searchPinM;
    PinM kingPinM;

    enum dcvAnswer
    {
	dcv_NONE               = 0x0000,
	dcv_YES                = 0x0002,   ///< - the User's choice was "Yes"
	dcv_OK                 = 0x0004,   ///< - the User's choice was "Ok"
	dcv_NO                 = 0x0008,   ///< - the User's choice was "No"
	dcv_CANCEL             = 0x0010    ///< - the User's choice was "Cancel"
    };

    enum dcvAnswerChoice
    {
	dcvAnswerType_OK            = 0x0004,   ///< - no choice is expected from the User (for GUI - only "Ok" button).
	dcvAnswerType_YESNO         = 0x000A,   ///< - the possible choices are "Yes" and "No".
	dcvAnswerType_OKCANCEL      = 0x0014,   ///< - the possible choices are "Ok" and "Cancel". 
	dcvAnswerType_YESNOCANCEL   = 0x001A    ///< - the possible choices are "Yes", "No" and "Cancel"
    };

    unsigned int kingSlotVar;
    unsigned int kingPinVar;
    unsigned int freqSelVar;

    double vilVar, vihVar, vohVar, vttVar;

    const unsigned int COMP_VRF_DEBUG_SHOW_PINS = 0x1;
    const unsigned int COMP_VRF_DEBUG_DUMP_SEARCH_DAT = 0x8;
    const unsigned int COMP_VRF_DEBUG_SEARCH_DEBUG = 0x10;
    const unsigned int COMP_VRF_DEBUG_SEARCH_DLOG  = 0x20;
    const unsigned int COMP_VRF_DEBUG_SEARCH_BP    = 0x40;
    typedef struct
    {
	int cDly;
	int fCnt;
    } fDat;

    typedef std::map <int, fDat> failDat;
    failDat failDatCoarse;
    failDat failDatFine;

    typedef std::map <int, double> compDat;
    compDat::iterator compDatIter;

    std::map <int, compDat> compRiseDat;  //by slot
    std::map <int, compDat> compFallDat;  //by slot
    std::map <int, compDat>::iterator rfDatIter;
};


// Get the Characterization parameter and limits from the xml file.
// also get the slot info
void MPT_CompAlignVrf::initTest() //const utl_IPinML& iPins)
{
    if (debugPrint()) 
	printf("executing MPT_CompAlignVrf::initTest\n");

    bool n;

  if (DiagSupportLib::GetCharParameter("CharDebug", n ))
    debugEnable = (n == true);
  else
    debugEnable = false;
 
  unsigned int debugBits;
  if (DiagSupportLib::GetCharParameter("CharDebugBits", debugBits))
    DEBUG_BITS = debugBits;
  else
    DEBUG_BITS = 0;

  unsigned int tmpInt;

  
  if (DiagSupportLib::GetCharParameter("KingPin", tmpInt))
  {
      kingPinVar = tmpInt;
      if (debugPrint()) 
	  std::cout << "kingPinVar = " << kingPinVar << std::endl;

  }
  else
  {
      kingPinVar = -1;
      std::cout << "char param KingPin not found" << std::endl;
  }

  if (DiagSupportLib::GetCharParameter("KingSlot", tmpInt))
  {
      kingSlotVar = tmpInt;
      if (debugPrint()) 
	  std::cout << "kingSlotVar = " << kingSlotVar << std::endl;
  }
  else
  {
      kingSlotVar = -1;
      std::cout << "char param KingSlot not found" << std::endl;
  }

  if (DiagSupportLib::GetCharParameter("FrequencySelect", tmpInt))
  {
      freqSelVar = tmpInt;
      if (debugPrint()) 
	  std::cout << "freqSelVar = " << freqSelVar << std::endl;
  }
  else
  {
      freqSelVar = 0;
      std::cout << "char paramfreqSelVar  not found" << std::endl;
  }


  double tmpDbl;

  if (DiagSupportLib::GetCharParameter("VilLevel", tmpDbl))
  {
      vilVar = tmpDbl;
      if (debugPrint()) 
	  std::cout << "vilVar = " << vilVar << std::endl;
  }
  else
  {
      vilVar = 0;
      std::cout << "char param VilLevel not found" << std::endl;
  }

  if (DiagSupportLib::GetCharParameter("VihLevel", tmpDbl))
  {
      vihVar = tmpDbl;
      if (debugPrint()) 
	  std::cout << "vihVar = " << vihVar << std::endl;
  }
  else
  {
      vihVar = 3.0;
      std::cout << "char param VihLevel not found" << std::endl;
  }

  if (DiagSupportLib::GetCharParameter("VohLevel", tmpDbl))
  {
      vohVar = tmpDbl;
      if (debugPrint()) 
	  std::cout << "vohVar = " << vohVar << std::endl;
  }
  else
  {
      vohVar = 0;
      std::cout << "char param VohLevel not found" << std::endl;
  }

  if (DiagSupportLib::GetCharParameter("VttLevel", tmpDbl))
  {
      vttVar = tmpDbl;
      if (debugPrint()) 
	  std::cout << "vttVar = " << vttVar << std::endl;
  }
  else
  {
      vttVar = 0;
      std::cout << "char param VttLevel not found" << std::endl;
  }

#if 0
  unsigned int tmpInt;

   if (DiagSupportLib::GetCharParameter("FrequencySelect", tmpInt))
       _FreqSel = tmpInt;
   else
       _FreqSel = 0;  //default to 533MHz

  if (debugPrint()) 
    std::cout<<"Frequency select = " << _FreqSel << std::endl;
#endif
}


static void read_from_tester(char* buff)
{
     StringS s;
     try
     {
	 IO.Scan (IO.Stdin, "%s", s);
//     printf("input string  %s\n", (const char*) s);
     }
     catch (LTXC::Exception::ResetExecution &e)
     {
	 printf("Error seen!\n");
     };

     if (s.Length() > 255)  // parameter buff has length 256
         strncpy(buff,(const char*)s,255);
     else    
         strcpy (buff, (const char*)s);
}

static dcvAnswer GetAnswer(const char* szQuestion, dcvAnswerChoice type, dcvAnswer defaultAnswer)
{
    char buffer[256];

    printf(szQuestion);
    switch (type)
    {
    case dcvAnswerType_OK:
	printf("\n Enter any character to continue:");
	read_from_tester(buffer);
	return  dcv_OK;

    case  dcvAnswerType_YESNO:
	printf("\n Enter y for YES / n for NO:");
	read_from_tester(buffer);

	if (buffer != 0)
	{
	    buffer[0] = tolower(buffer[0]);

	    if (strncmp(buffer,"n", 1)==0) 
	    { return dcv_NO; }

	    return dcv_YES;
	}

	return dcv_CANCEL;

    case dcvAnswerType_OKCANCEL:
	printf("\n Enter o for OK / c for CANCEL:");
	read_from_tester(buffer);

	if (buffer != 0)
	{
	    buffer[0] = tolower(buffer[0]);

	    if (strncmp(buffer,"c", 1)==0)
	    { return dcv_CANCEL; }

	    return dcv_OK;
	}

	return dcv_CANCEL;

    case dcvAnswerType_YESNOCANCEL:
	printf("\n Enter y for YES / n for NO / c for CANCEL:");
	read_from_tester(buffer);

	if (buffer != 0)
	{
	    buffer[0] = tolower(buffer[0]);

	    if (strncmp(buffer,"n", 1)==0)
	    { return dcv_NO; }

	    if (strncmp(buffer,"c", 1)==0)
	    { return dcv_CANCEL; }

	    return dcv_YES;
	}

	return dcv_CANCEL;
    }

    return defaultAnswer;
}

//The idea for this search is to find the data transition point using RX_T0_OFFSET_PE
double MPT_CompAlignVrf::pinSearch(Core::HWContext &hwc, PinM searchPin, int &status, int polarity)
{
    status = 1;

    Core::Register &reg(hwc.getRegister());  //Used for register access

    utl_IPinML compIPin(UTL_GetInternalPinML(searchPin));
    Core::Resource compRsrc(compIPin.GetFilteredTesterBusResource());
//    Core::HWContext::ResourcePusher pushit(hwc,compRsrc );
    reg.setResource(compRsrc);  //Set reg to current resource

    int chNum = compRsrc.getInstrRelativeId();
    if (debugPrint() & COMP_VRF_DEBUG_SEARCH_DLOG)
    {
	printf("MPT_CompAlignVrf::pinSearch -- Searching pin %d", chNum);
	if (polarity == 0)
	    printf(" rising\n");
	else
	    printf(" falling\n");
    }

    if (simMode)
    {
	return ((chNum + 1000) * 1e-12);
    }

    failDatCoarse.clear();

    signed int compDly = 0;
    signed int comDlyMax = 3500;

    bool transFound = false;
    //bool loHiFound = false;
    signed int initFailCnt, failCnt;
    signed int firstTransPt = -1;
    signed int coarseInc = 25;

    switch (freqSelVar)
    {
    case 1:  //640MHz
    case 4:  //582MHz
	compDly = 0x200;
	break;
    case 2:  //800MHz
    case 5:  //711MHz
	compDly = 0x400;
	break;
    default:
	compDly = 0;  //533MHz
    }

    reg.write(RX_T0_OFFSET_PE, compDly);

    if (!simMode)
    { Cosmos::MicroSecDelay::wait(10000); }  //10mS

    if (!simMode)
    {
//	loader->start("myCompSeq10", hwc, 1.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
	if (polarity == 0)
	{
	    loader->start("myCompSeq01", hwc, 0, true);

	    if (debugPrint() & COMP_VRF_DEBUG_SEARCH_BP)
		DCV::GenericDlog::DLog(0,
				       0, 0,
				       0,
				       0, 0, 0,
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_NONE,
				       "breakpoint after myCompSeq01", 0);
	}
	else
	{
	    loader->start("myCompSeq10", hwc, 0, true);

	    if (debugPrint() & COMP_VRF_DEBUG_SEARCH_BP)
		DCV::GenericDlog::DLog(0,
				       0, 0,
				       0,
				       0, 0, 0,
				       DCV::DLOG_SCALE_NONE,
				       DCV::DLOG_UNIT_NONE,
				       "breakpoint after myCompSeq10", 0);
	}
	{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
    }

    reg.setResource(compRsrc);  //Set reg to current resource

    initFailCnt = reg.read(PFC_FAIL_CNT);
    if (debugPrint() & COMP_VRF_DEBUG_SEARCH_DEBUG)
	printf("Initial fail count = %d\n", initFailCnt);

    int stepCnt = 0;

    failDatCoarse[stepCnt].cDly = compDly;
    failDatCoarse[stepCnt].fCnt = failCnt;

    if (!simMode)
    {
	compDly++;
	do
	{
	    reg.write(RX_T0_OFFSET_PE, compDly);
	    if (!simMode)
	    {
		Cosmos::MicroSecDelay::wait(10000);  //10mS

		if (polarity == 0)
		    loader->start("myCompSeq01", hwc, 0, true);
		else
		    loader->start("myCompSeq10", hwc, 0, true);

		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    reg.setResource(compRsrc);  //Set reg to current resource

	    failCnt = reg.read(PFC_FAIL_CNT);

 	    failDatCoarse[stepCnt].cDly = compDly;
  	    failDatCoarse[stepCnt].fCnt = failCnt;

	    if (debugPrint() & COMP_VRF_DEBUG_SEARCH_DLOG)
		printf("Fail count = %d at RX_T0_OFFSET_PE of 0x%X\n", failCnt, compDly);

	    if (simMode)
		transFound = true;

	    if (failCnt != initFailCnt)
	    {
//		if (((initFailCnt < 128) && (failCnt == 256) && (!loHiFound)) || (initFailCnt > 128))
		{
		    if (firstTransPt == -1)
		    {
			firstTransPt = compDly;

			if (debugPrint() & COMP_VRF_DEBUG_SEARCH_DLOG) 
			    printf("Found first fail count difference.  Fail count = %d at RX_T0_OFFSET_PE of 0x%X\n", failCnt, firstTransPt);
		    }
		}
	    }

	    if (failCnt < (initFailCnt / 2))
//	    if ((initFailCnt < 128) && (failCnt == 256) && (!loHiFound))
//	    {
//		initFailCnt = failCnt;
//		loHiFound = true;
//	    }
//	    else if ((initFailCnt == 256) && (failCnt < 128))
		transFound = true;
	    else
	    {
		compDly += 25;
		stepCnt++;
	    }
	} while ((compDly < comDlyMax) && !transFound);
    }

    bool allDone = false;
    if (!transFound)
    {
	status = -1;
	return -1.0e-12;
    }
    else
    {

	if (debugPrint() & COMP_VRF_DEBUG_DUMP_SEARCH_DAT)
	{
	    failDat::iterator fDatItr(failDatCoarse.begin());
	    for (; fDatItr != failDatCoarse.end(); fDatItr++)
	    {
		if ((*fDatItr).second.fCnt == 0)
		    printf("0");
		else if ((*fDatItr).second.fCnt == initFailCnt)
		    printf("1");
		else if ((*fDatItr).second.fCnt == (initFailCnt / 2))
		    printf("X");
		else if ((*fDatItr).second.fCnt < (initFailCnt / 2))
		    printf("-");
		else if ((*fDatItr).second.fCnt > (initFailCnt / 2))
		    printf("+");
	    }
	    printf("\n");
	}

	stepCnt = 0;
	transFound = false;
	//loHiFound = false;

	compDly = firstTransPt - coarseInc;
	firstTransPt = -1;

	if (debugPrint() & COMP_VRF_DEBUG_SEARCH_DLOG) 
	    printf("Resetting RX_T0_OFFSET_PE to first transition point - %d\n", compDly);

	reg.write(RX_T0_OFFSET_PE, compDly);
	if (!simMode)
	{
	    Cosmos::MicroSecDelay::wait(10000);  //10mS

	    if (polarity == 0)
		loader->start("myCompSeq01", hwc, 0, true);
	    else
		loader->start("myCompSeq10", hwc, 0, true);

	    { Cosmos::MicroSecDelay::wait(10000); }  //10mS
	}

	reg.setResource(compRsrc);  //Set reg to current resource

	failCnt = reg.read(PFC_FAIL_CNT);
	failDatFine[stepCnt].cDly = compDly;
	failDatFine[stepCnt].fCnt = failCnt;

	if (failCnt < (initFailCnt - 20))
	{
	    printf("Found fail count of %d instead of expected fail count of %d at beining of fine search!\n", failCnt, initFailCnt);
	    status = -1;
	    return -1.0e-12;
	}

	do
	{
	    reg.write(RX_T0_OFFSET_PE, compDly);
	    if (!simMode)
	    {
		Cosmos::MicroSecDelay::wait(10000);  //10mS

		if (polarity == 0)
		    loader->start("myCompSeq01", hwc, 0, true);
		else
		    loader->start("myCompSeq10", hwc, 0, true);

		{ Cosmos::MicroSecDelay::wait(10000); }  //10mS
	    }

	    reg.setResource(compRsrc);  //Set reg to current resource

	    failCnt = reg.read(PFC_FAIL_CNT);
	    if (debugPrint() & COMP_VRF_DEBUG_SEARCH_DLOG) 
		printf("Fail count = %d at RX_T0_OFFSET_PE of 0x%X\n", failCnt, compDly);

	    if (simMode)
		transFound = true;

	    if (failCnt != initFailCnt)
	    {
//		if (((initFailCnt < 128) && (failCnt == 256) && (!loHiFound)) || (initFailCnt > 128))
		{
		    if (firstTransPt == -1)
		    {
			firstTransPt = compDly;

			if (debugPrint() & COMP_VRF_DEBUG_SEARCH_DLOG) 
			    printf("Found first fail count difference.  Fail count = %d at RX_T0_OFFSET_PE of 0x%X\n", failCnt, firstTransPt);
		    }
		}
	    }

//	    if ((initFailCnt < 128) && (failCnt == 256) && (!loHiFound))
//	    {
//		initFailCnt = failCnt;
//		loHiFound = true;
//	    }
//	    else if ((initFailCnt == 256) && (failCnt < 128))
//		transFound = true;
	    if (failCnt < (initFailCnt / 2))
	    {
		transFound = true;
		if (!(debugPrint() & COMP_VRF_DEBUG_SEARCH_DLOG))
		{
		    allDone = true;
		}
		else
		{
		    stepCnt++;
		    compDly += 4;
		}
	    }
	    else
	    {
		failDatFine[stepCnt].cDly = compDly;
		failDatFine[stepCnt].fCnt = failCnt;
		stepCnt++;
		compDly += 4;
	    }
	} while ((compDly < comDlyMax) && !allDone);  //transFound);
    }

    if (!transFound)
    {
	status = -1;
	return -1.0e-12;
    }
    else
    {
	if (debugPrint() & COMP_VRF_DEBUG_DUMP_SEARCH_DAT)
	{
	    printf("initFailCnt = %d, div2 = %d\n", initFailCnt, initFailCnt / 2);
	    int maxFail = 255;
	    int halfFail = 128;
	    failDat::iterator fDatItr(failDatFine.begin());
	    for (; fDatItr != failDatFine.end(); fDatItr++)
	    {
		if ((*fDatItr).second.fCnt == 0)
		    printf("0");
		else if ((*fDatItr).second.fCnt >= maxFail)
		    printf("1");
		else if ((*fDatItr).second.fCnt == halfFail)
		    printf("X");
		else if ((*fDatItr).second.fCnt < halfFail)
		    printf("-");
		else if ((*fDatItr).second.fCnt > halfFail)
		    printf("+");
	    }
	    printf("\n");
	}

	return compDly * 1.22070375e-12;
    }
}

MPT_CompAlignVrf::MPT_CompAlignVrf()
{
    _kingPin = -1;
    _kingSlot = -1;
};

DCVAPI::DiagStatus MPT_CompAlignVrf::Execute(const utl_IPinML& iPins)
{
    using namespace UTL;
    int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    GenericDlog::useRegistry(MPT_vrf_Registry);
    GenericDlog::DLogTestTitle("Compare Timing Vrf");

    initTest();

    double perVal = 1.875e-9;
    switch (freqSelVar)
    {
    case 0:
	perVal = 1.875e-9;  //533MHz
 	printf("Running at 533MHz (1.875nS)\n");
	break;
    case 1:
	perVal = 1.5625e-9;  //640MHz
 	printf("Running at 640MHz (1.5625nS)\n");
	break;
    case 2:
	perVal = 1.25e-9;  //800MHz
 	printf("Running at 800MHz (1.25nS)\n");
	break;
    case 3:
	perVal = 0.9375e-9;  //1066MHz
 	printf("Running at 1066MHz (0.9375nS)\n");
	break;
    case 4:
	perVal = 1.71875e-9;  //582MHz
 	printf("Running at 582MHz (1.71875nS)\n");
	break;
    case 5:
	perVal = 1.40625e-9;  //711MHz
 	printf("Running at 711MHz (1.40625nS)\n");
	break;
    case 6:
	perVal = 1.09375e-9;  //911MHz
 	printf("Running at 911MHz (1.09375nS)\n");
	break;
    default:
	perVal = 1.875e-9;  //533MHz
	break;
    }

    loader->setPeriod(hwc, perVal);
    std::string tempFilePath = GetPatternFilePath("mpt","compVrf.pat");
    loader->load(tempFilePath.c_str(), hwc, true);


    PinML Modified_pinMl; //AllPins except pins 9,11,21,23,33,35,45,47,57,59,71,83
    int curSlotNum = -1;

    //  We need to iterate over the IPinML to build a PinML
    for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++)
    {
	int chNum = (*pinIter).GetBoardChannel();
//	int portNum = chNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

	for (int tmpCnt = 0; tmpCnt < MAX_CHANNELS_PER_BOARD_MP1; tmpCnt++)
	{
	    if (chNum == pinOrderList[tmpCnt])
	    {
		PinM tempPinM(utl_PinMCast((*pinIter).GetPgid()));
		if (tempPinM.ValidPin())
		{
		    int slotNum = (*pinIter).GetBoardSlot();;
		    if (slotNum != curSlotNum)
		    {
			//init map
			for (int tmpCnt = 0; tmpCnt < MAX_CHANNELS_PER_BOARD_MP1; tmpCnt++)
			    slotPinMap[slotNum][tmpCnt] = NULL;

			curSlotNum = slotNum;
		    }

		    if ((slotNum == kingSlotVar) && (chNum == kingPinVar))
		    {
			kingPinM = tempPinM;
			_kingPin = chNum;
			_kingSlot = slotNum;
			printf("Using slot %d, channel %d as king pin\n", _kingSlot, _kingPin);
		    }
		    else
		    {
			slotPinMap[slotNum][tmpCnt] = tempPinM;

			Modified_pinMl += tempPinM;
			if (debugPrint() & COMP_VRF_DEBUG_SHOW_PINS) 
			    printf("Adding slot %d, channnel %d, tmpCnt %d\n",  slotNum, pinOrderList[tmpCnt], tmpCnt);
		    }
		}
		break;
	    }
	}
    }

    if (_kingPin == -1)
    {
	printf("Cannot find king pin slot %d, channel %d - ABORTING!", kingSlotVar, kingPinVar);
	return (DCVAPI::DIAGSTATUS_FAIL);
    }

    if (debugPrint() & COMP_VRF_DEBUG_SHOW_PINS) 
    {
	for (std::map <int, sortedPinMap >::iterator slotMapItr = slotPinMap.begin(); slotMapItr != slotPinMap.end(); slotMapItr++)
	{
	    int slotNum = (*slotMapItr).first;
	    for (std::map <int, PinM >::iterator pinMapItr = (*slotMapItr).second.begin(); pinMapItr != (*slotMapItr).second.end(); pinMapItr++)
	    {
		if ((*pinMapItr).second != NULL)
		{
		    utl_IPinML tmpIPin(UTL_GetInternalPinML((*pinMapItr).second));
		    utl_IPinMLIter pinIter (tmpIPin.Begin());
		    int chNum = (*pinIter).GetBoardChannel();
		    printf("Found pin order slot %d, channel %d\n", slotNum, chNum);
		}
	    }
	}
    }

    utl_IPinML  iPinsModified = UTL_GetInternalPinML(Modified_pinMl);

// initTest(iPinsModified);

    PinML  pins_Ml = UTL_GetPinMLFromPgid(iPinsModified.GetPgid());
  
    DIGITAL.SetVil(pins_Ml, vilVar);
    DIGITAL.SetVih(pins_Ml, vihVar);
    DIGITAL.SetVoh(pins_Ml, vohVar);
    DIGITAL.SetVref(pins_Ml, vttVar);  //this should be automatic (vih - vil) / 2

    DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_OFF); 
    DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);
    DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_OFF);
  
    DIGITAL.Connect(pins_Ml, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetVil(kingPinM, vilVar);
    DIGITAL.SetVih(kingPinM, vihVar);
    DIGITAL.SetDriveMode(kingPinM, DIGITAL_DRV_MODE_PATTERN); 
    DIGITAL.SetLoadMode(kingPinM, DIGITAL_LD_MODE_OFF);
//    DIGITAL.SetDriveState(kingPinM, DIGITAL_DRV_STATE_LOW);
    DIGITAL.Connect(kingPinM, DIGITAL_DCL_TO_DUT);

    compRiseDat.clear();
    compFallDat.clear();

    dcvAnswer myAnswer = dcv_CANCEL;
    for (std::map <int, sortedPinMap >::iterator slotPinMapItr = slotPinMap.begin(); slotPinMapItr != slotPinMap.end(); slotPinMapItr++)
    {
	int slotNum = (*slotPinMapItr).first;
	for (std::map <int, PinM >::iterator pinMapItr = (*slotPinMapItr).second.begin(); pinMapItr != (*slotPinMapItr).second.end(); pinMapItr++)
	{
	    int tmpCnt = (*pinMapItr).first;
	    if ((*pinMapItr).second != NULL)
	    {
		int chNum = pinOrderList[tmpCnt];
		int portNum = chNum / LTXC::MAX_CHANNELS_PER_PORT_MP1;
		int modChan = chNum % LTXC::MAX_CHANNELS_PER_PORT_MP1;
		char tmpBuf[128];
		bool negClkPin = false;

		if ((portNum < 5) && ((modChan == 9) || (modChan == 11)))
		{
		    snprintf(tmpBuf, sizeof(tmpBuf), "Skip neg-clock slot %d, pin %d?", slotNum, chNum);
  		    negClkPin = true;
		}
		else if ((portNum > 4) && (modChan == 11))
		{
		    snprintf(tmpBuf, sizeof(tmpBuf), "Skip neg-clock slot %d, pin %d?", slotNum, chNum);
  		    negClkPin = true;
		}
		else
		    snprintf(tmpBuf, sizeof(tmpBuf), "Measure slot %d, pin %d?", slotNum, chNum);

		myAnswer = GetAnswer(tmpBuf, dcvAnswerType_YESNOCANCEL, dcv_NO);
		if (myAnswer == dcv_CANCEL)
		    break;

		if (myAnswer == dcv_YES)
		{
		    if (negClkPin)
			;
		    else
		    {
			int measStat = 0;
			dcvAnswer failAnswer = dcv_NONE;

			utl_IPinML compIPin(UTL_GetInternalPinML((*pinMapItr).second));
			Core::Resource compRsrc(compIPin.GetFilteredTesterBusResource());
			reg.setResource(compRsrc);  //Set reg to current resource

			reg.write(PIN_STATE, PIN_STATE_CMP_EN | PIN_STATE_CMP_EN_WE);

			reg.write(CGEN_INPUT_FILT_CSR,
				  CGEN_INPUT_FILT_CSR_QUAL_WE                |
				  0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
				  2 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC range set by SEQ
				  CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
				  2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
				  1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

			do
			{
			    double pinMeas = pinSearch(hwc, (*pinMapItr).second, measStat, 0);
			    if (measStat < 0)
			    {
				failAnswer = GetAnswer("Search failed - retry?", dcvAnswerType_YESNO, dcv_NO);
			    }
			    else
			    {
				snprintf(tmpBuf, sizeof(tmpBuf), "Pin %d comp LO -> HI", pinOrderList[tmpCnt]);
				DCV::GenericDlog::DLog(0,
						       slotNum, chNum,
						       pinMeas,
						       0, 1000e-12, 1900e-12,
						       DCV::DLOG_SCALE_PICO,
						       DCV::DLOG_UNIT_SEC,   //HEX16,
						       tmpBuf, 0);

				compRiseDat[slotNum][chNum] = pinMeas;
			    }
		    
			} while ((measStat <= 0) && (failAnswer != dcv_NO));

			if (measStat <= 0)
			{
			    DCV::GenericDlog::DLog(0,
						   slotNum, chNum,
						   measStat,
						   0, 0, 0,
						   DCV::DLOG_SCALE_NONE,
						   DCV::DLOG_UNIT_NONE,
						   "Measurement failure comp LO -> HI", 0);
			}

			do
			{
			    double pinMeas = pinSearch(hwc, (*pinMapItr).second, measStat, 1);
			    if (measStat < 0)
			    {
				failAnswer = GetAnswer("Search failed - retry?", dcvAnswerType_YESNO, dcv_NO);
			    }
			    else
			    {
				snprintf(tmpBuf, sizeof(tmpBuf), "Pin %d comp HI -> LO", pinOrderList[tmpCnt]);
				DCV::GenericDlog::DLog(0,
						       slotNum, chNum,
						       pinMeas,
						       0, 1000e-12, 1900e-12,
						       DCV::DLOG_SCALE_PICO,
						       DCV::DLOG_UNIT_SEC,   //HEX16,
						       tmpBuf, 0);

				compFallDat[slotNum][chNum] = pinMeas;
			    }
		    
			} while ((measStat <= 0) && (failAnswer != dcv_NO));

			if (measStat <= 0)
			{
			    DCV::GenericDlog::DLog(0,
						   slotNum, chNum,
						   measStat,
						   0, 0, 0,
						   DCV::DLOG_SCALE_NONE,
						   DCV::DLOG_UNIT_NONE,
						   "Measurement failure comp HI -> LO", 0);
			}

			reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);
		    }  //if !negClkPin
		}
	    }

	    if (myAnswer == dcv_CANCEL)
		break;
	}

	if (myAnswer == dcv_CANCEL)
	    break;
    }

    for (rfDatIter = compRiseDat.begin(); rfDatIter != compRiseDat.end(); rfDatIter++)  //slot loop
    {
	printf("Slot %d rising edge\n", (*rfDatIter).first);
	for (compDatIter = (*rfDatIter).second.begin(); compDatIter != (*rfDatIter).second.end(); compDatIter++)
  	    printf("   %2d   ", (*compDatIter).first);
	printf("\n");

	for (compDatIter = (*rfDatIter).second.begin(); compDatIter != (*rfDatIter).second.end(); compDatIter++)
	{
  	    printf(" %6.3f ", (*compDatIter).second * 1e9);
	}

	printf("\n");
    }

    printf("\n");

    for (rfDatIter = compFallDat.begin(); rfDatIter != compFallDat.end(); rfDatIter++)  //slot loop
    {
	printf("Slot %d falling edge\n", (*rfDatIter).first);
	for (compDatIter = (*rfDatIter).second.begin(); compDatIter != (*rfDatIter).second.end(); compDatIter++)
  	    printf("   %2d   ", (*compDatIter).first);
	printf("\n");

	for (compDatIter = (*rfDatIter).second.begin(); compDatIter != (*rfDatIter).second.end(); compDatIter++)
	{
  	    printf(" %6.3f ", (*compDatIter).second * 1e9);
	}

	printf("\n");
    }

#if 0
  Core::Resource rsrc(iPinsModified.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  
  Core::Register &reg(hwc.getRegister());  //Used for register access
  int slot =0;
  //Loop on all slots - setup clock divider
  for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
      //
      //Do basic setup of hardware 
      //
      slot = slotItr.getSlotId();
      
      Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
      reg.setResource(hwc.getResource());  //Set reg to current resource
      reg.write(CLKDIV_CTL, CLKDIV_CTL_VAR200_SYNC);  //Sync Tref
      //Setup loopback path
      reg.write(PE_CH_DA_PATH_CTL,
                PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE     
                );       
      
      // Compare A path ctl
      reg.write(PE_CH_CMP_PATH_CTL,
                PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE       | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG  |
                PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE       |
                PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE     );
      
     // Compare A path ctl
      reg.write(PIN_STATE, 
                PIN_STATE_CMP_EN_WE | PIN_STATE_CMP_EN   );
      
      //configure the Drive Data Differential N channels to receive the data from the P channels.
      //For example in PE0, pin channel 9 and 11 will get the data from pin channel 8 and 10.
      // This is needed because there is no MemCh for ch9,11,21,.. With the folling setting we will be able to 
      // get the pattern out using the patterns from the channels neighbor.(ie: ch9 will get the pattern from ch8)
      Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
      diffNegRsrcs &= hwc.getResource(); // only select this segment.
      reg.setResource(diffNegRsrcs);
      // Data Path Ctl
      reg.write(PE_CH_DA_PATH_CTL,
                PE_CH_DA_PATH_CTL_1_2_POL_WE          |
                PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   | (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET)
                );
    }
    
  // Loop on slots selected and calibrate the following:
  //Port2Port TX and ATX, Pin2Pin, Enable and FEA
  
  PinGroupFilter filtGrpBy1(iPinsModified, 1 );
  SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    // int slot = (*slotItr).first;
    utl_IPinML thisSlotIPinMl =((*slotItr).second);
  }
  
#endif

  loader->abort(hwc);
  
  DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_OFF);
  DIGITAL.Disconnect(pins_Ml, DIGITAL_DCL_TO_DUT);

  DIGITAL.SetDriveMode(kingPinM, DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(kingPinM, DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveState(kingPinM, DIGITAL_DRV_STATE_OFF);
  DIGITAL.Disconnect(kingPinM, DIGITAL_DCL_TO_DUT);
  
  
  if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
    return (DCVAPI::DIAGSTATUS_FAIL);
  else
    return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_CompAlignVrf::Execute

