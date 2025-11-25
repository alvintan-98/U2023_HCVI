/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk DIG Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include "dignh_hardware.h"
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

DIGNH_HARDWARE::DIGNH_HARDWARE(){
//logStatus("CREATING DIGNHHardware");
  myDDS[DIG_BRICK_1]=NULL;
  myDDS[DIG_BRICK_2]=NULL;
  //  myADC[DIG_BRICK_1]=NULL;
  //myADC[DIG_BRICK_2]=NULL;

}

DIGNH_HARDWARE::~DIGNH_HARDWARE()
{
}
  
#ifdef BOB
// Start digitizer sampling based on trigger event
NH_IO_STATUS DIGNH_HARDWARE::Start              (unsigned int slot, unsigned int pin, const char *waveName, bool triggered, bool singlestep, 
					     unsigned short utpAverage , bool dualSync ,unsigned int points, unsigned int loops ){
  logStatus("IN: DIGNH_HARDWARE::Start pin=%d wave=%s triggered=%d singleStep=%d utp=%d dualSync=%d points=%d loops=%d",
	    pin,waveName,triggered,singlestep,utpAverage,dualSync,points, loops);
  //BOB  DIG_IO::StartWaveform(slot,0,points,loops==0?1:loops,DIG_SAMPLE_TRANSPARENT,true);
  return NH_STS_OK;
}

// Start digitizer sampling based on trigger event
NH_IO_STATUS DIGNH_HARDWARE::Start              (unsigned int slot, unsigned int pin, const char *waveName1, unsigned short utpAverage1, const char *waveName2, 
					     unsigned short utpAverage2, bool triggered, bool singlestep, bool dualSync  ){
  if(waveName2)
    logStatus("IN: DIGNH_HARDWARE::Start#2 pin=%d wave1=%s utpAvg1=%d, wave2=%s utpAvg2=%d,triggered=%d singleStep=%d  dualSync=%d",
	      pin,waveName1,utpAverage1,waveName2,utpAverage2,triggered,singlestep,dualSync);
  else
    logStatus("IN: DIGNH_HARDWARE::Start#2 pin=%d wave1=%s utpAvg1=%d, triggered=%d singleStep=%d  dualSync=%d",
	      pin,waveName1,utpAverage1,triggered,singlestep,dualSync);
  return NH_STS_OK;
}
#endif

void DIGNH_HARDWARE::AddHardware(int slot){
  logStatus("IN: DIGNH_HARDWARE::AddHardware Adding dds slot=%d",slot);
  Cosmos::BitMask const &nhSlots = Core::TesterBus::InstrumentTable::getInstrumentTable().getLabeledSlots(BOARD_NAME_NIGHTHAWK); // available only after testerBusIf.initBus()
  unsigned brick((slot % 2) + 1);
  bool isFirstBrick(brick == 1);

  if (!nhSlots[slot])
    logStatus("ERROR: Invalid slot number=%d for NIGHTHAWK DIG hardware",slot);
  else {
    SetNHBrickSlot(brick,slot);
    if(isFirstBrick) SetFPGAMode(slot);
  }

  if(isFirstBrick){
    myDDS[DIG_BRICK_1]=new NH_DDS(slot,DIG);
    //SetCPIMode(slot);
  }else
    myDDS[DIG_BRICK_2]=new NH_DDS(slot,DIG);

  if(Core::TesterBusIf().isSimMode())
    return;
  std::string DigCalFactorFile(Cosmos::FileUtil::getArchPath());
  DigCalFactorFile += "/testers/";
  DigCalFactorFile += getenv("LTX_TESTER");
  DigCalFactorFile += "/calfiles/";
  DigCalFactorFile += "DigFactors.txt";
  if(Cosmos::FileUtil::fileExists(DigCalFactorFile)){
    std::cout << " DigCalFactorFile exists" << DigCalFactorFile<< std::endl;
    logStatus("DigCalFactorFile exists %s ",DigCalFactorFile.c_str());
  }
  else{
    std::cout << " DigCalFactorFile doesnt exist setting nominals" << std::endl;  
    logStatus("DigCalFactorFile doesnt exist %s  ", DigCalFactorFile.c_str());
  }  
  logStatus("END: DIGNH_HARDWARE" );
}
