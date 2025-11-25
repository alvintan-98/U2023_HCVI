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
// Module: MPT_ClockDividerCal.cpp
// Created: Mar 19, 2014
// Description:
//             Class defintion for MPT instrument Clock Divider Cal.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "MPT_ClockDividerCal.h"  //class definition.

// These header files include various API's useful for diagnostics.

#include "manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h" // For instrument table access.
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry

#include "common/MPT_CalfileTask.h"
#include "MPT_CalSupport.h"

#include "common/MPT_LevelsUtil.h"

#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "dcvFindLib.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"  //for MainStreet access.
#include "config/phx_lbrd_mainstreet/MP1_TcalFB.h"  // for MP1_TcalFB
#include "testerbus/manager/TesterBusIf.h"                      // for TesterBusIf
#include "support_lib/port_support/PortRsrcIter.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace PHX_MP1;

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

    Core::Instrument *lbMod0 = NULL;
    Core::Instrument *lbMod1 = NULL;
    Core::Instrument *curLB = NULL;

    //Map to store pointers to finger cards, indexed by slot number
    std::map <int, MP1_TcalFB*> fingerMap;

    const int TX_DA_FD_Group_TID   = 0;
    const int TX_DA_FD_Pin_TID     = 2000;
    const int TX_DA_FEA_Group_TID  = 4000;
    const int TX_DA_FEA_Pin_TID    = 6000;
    const int ATX_DA_FD_Group_TID  = 8000;
    const int ATX_DA_FD_Pin_TID    = 10000;
    const int ATX_DA_FEA_Group_TID = 12000;
    const int ATX_DA_FEA_Pin_TID   = 14000;

    const int TX_EN_FD_Group_TID   = 16000;
    const int TX_EN_FD_Pin_TID     = 18000;
    const int TX_EN_FEA_Group_TID  = 20000;
    const int TX_EN_FEA_Pin_TID    = 22000;
    const int ATX_EN_FD_Group_TID  = 24000;
    const int ATX_EN_FD_Pin_TID    = 26000;
    const int ATX_EN_FEA_Group_TID = 28000;
    const int ATX_EN_FEA_Pin_TID   = 30000;

    const int TREF_SYNC_TO_CLK_LSB   = 1024; // LSB of Tref (5nSLSB) TGEN_CTL to TREF_CLK_DLY (5pS steps)

    const int TX_OFFSET_DEFAULT =  1536;
    int _txOffset = TX_OFFSET_DEFAULT;

    const int ATX_OFFSET_DEFAULT = 1536;
    int _atxOffset = ATX_OFFSET_DEFAULT;

    const int CLKDIV_CHAR_PARAMS_DEBUG  = 0x1;
    const int CLKDIV_TREF_SEARCH_DEBUG  = 0x2;
    const int CLKDIV_TREF_SEARCH_DEBUG2 = 0x4;
    const int CLKDIV_TREF_CHAR_DEBUG    = 0x8;
    const int CLKDIV_MISC_DEBUG         = 0x10;
    const int CLKDIV_REG_DUMP           = 0x80;

 static bool readRegs(Core::Resource &rsrc)
  {
    bool status=true;
    unsigned int regArr[]={PE_TX_FRC_MODE,PE_TX_FRC,VGEN_CSR,TX_T0_OFFSET_PE,RX_CLK_DIV_OS,PE_TX_PHASE,PE_RX_PHASE,RX_CLK_DIV_OS,
                           PE_DRV_CTL,STARTUP_DLY,T0_OFFSET_CM,RX_T0_OFFSET_CM,TX_PORT2PORT_DESKEW,RX_PORT2PORT_DESKEW,PE_TX_BIT_SHIFT,
                           PE_RX_BIT_SHIFT,TX_CLK_DIV_OS,RX_CLK_DIV_OS,TX_CLK_DLY_OS,RX_CLK_DLY_OS,TX_PE_PHASE_ADJ,PE_CH_DA_PATH_CTL,
                           PE_CH_CMP_PATH_CTL,PE_CAL_CTL,CLKDIV_CTL,RX_T0_OFFSET_PE,TGEN_MOON_REF50_CNT,CLKDIV_CTL,REPDEC_RATE, RT_DELAY,
                           TGEN_CTL,TGEN_MOON_DDS_CNT,TGEN_MOON_FAIL_CNT,SEQ_CLK_CSR,REPDEC_RATE,TGEN_MOON_REF50_CNT,TGEN_MOON_CAL_CNT,
                           TX_PIN2PIN_DESKEW,PE_CH_EN_DLY,PE_CH_CMP_DLY,PE_CH_DA_DLY,TX_PE_CLK_DLY_ADJ,RX_PE_CLK_DLY_ADJ,RX_PE_PHASE_ADJ,
                           PE_CEN_FN_DLY_DAC_CTL,PE_CH_EN_PATH_CTL};


    string regArrName[]={"PE_TX_FRC_MODE","PE_TX_FRC","VGEN_CSR","TX_T0_OFFSET_PE","RX_CLK_DIV_OS","PE_TX_PHASE","PE_RX_PHASE","RX_CLK_DIV_OS",
                         "PE_DRV_CTL","STARTUP_DLY","T0_OFFSET_CM","RX_T0_OFFSET_CM","TX_PORT2PORT_DESKEW","RX_PORT2PORT_DESKEW","PE_TX_BIT_SHIFT",
                         "PE_RX_BIT_SHIFT","TX_CLK_DIV_OS","RX_CLK_DIV_OS","TX_CLK_DLY_OS","RX_CLK_DLY_OS","TX_PE_PHASE_ADJ","PE_CH_DA_PATH_CTL",
                         "PE_CH_CMP_PATH_CTL","PE_CAL_CTL","CLKDIV_CTL","RX_T0_OFFSET_PE","TGEN_MOON_REF50_CNT","CLKDIV_CTL","REPDEC_RATE", "RT_DELAY",
                         "TGEN_CTL","TGEN_MOON_DDS_CNT","TGEN_MOON_FAIL_CNT","SEQ_CLK_CSR","REPDEC_RATE","TGEN_MOON_REF50_CNT","TGEN_MOON_CAL_CNT",
                         "TX_PIN2PIN_DESKEW","PE_CH_EN_DLY","PE_CH_CMP_DLY","PE_CH_DA_DLY","TX_PE_CLK_DLY_ADJ","RX_PE_CLK_DLY_ADJ","RX_PE_PHASE_ADJ",
                         "PE_CEN_FN_DLY_DAC_CTL","PE_CH_EN_PATH_CTL" };



    int regArrLength = (sizeof( regArr))/(sizeof(regArr[0]));
    std::cout << " regArrLength"<<regArrLength<<std::endl;
    //----------------------------------------------------
    // ReadRegs
    //----------------------------------------------------
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());
    int slot  =0;
    for (Core::RsrcItemIter  rItr(rsrc); !rItr.atEnd(); ++rItr)
      {
        Core::HWContext::ResourcePusher pushit(hwc, *rItr);
        reg.setResource(hwc.getResource());
        slot  = rItr.getSlotId();
        int chNum = rItr.getInstrRelativeId();

        if ((chNum!=0)&&(chNum!=11))
          continue;

        std::cout << " Slot ="<< slot<< " chNum  ="<<chNum <<std::endl;

        for (int i=0; i<regArrLength; i++){
          int rd = reg.read(regArr[i]);
          std::cout <<regArrName[i]<<" 0x"<<std::hex << regArr[i] <<" = 0x"<< rd  <<std::dec<<std::endl;
        }

      }

    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(0 /*seg0*/));
    reg.setRegisterBus( regBus  );
    // Clear the previous Msync data before reading it.  Writing anything
    // to the DAT field should clear LAST.
    int rd1= reg.read(LTXC::PHX_MP1::SEG0::CPIN::EMSYNC_OP);

    std::cout <<" Seg0::EMSYNC_OP= 0x"<<std::hex << rd1  <<std::dec<<std::endl;


    return status;
  }


/************************************************************************
 * Pattern Sequencer Setup:
 ************************************************************************/
static bool SeqSetup(Core::Resource &rsrc)
{
  bool status=true;

  //----------------------------------------------------
  // Sequencer setup
  //----------------------------------------------------
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());

    // Disable force mode if in effect
    // reg.write(PE_TX_FRC_MODE, 0);

    // Halt the CPU and turn off AUX_MEM, clear the error bits
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
    reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
                        VGEN_CSR_AUX_MEM_LB_WE |
                        VGEN_CSR_AUX_MEM_LEN_WE);

  }

  return status;
}
  // return true if chNum is Atx chan
  bool checkifchAtx(int chNum){
    int atxCh[]={10,11,22,23,34,35,46,47,58,59,70,71,82,83};
    int arrLength = sizeof(atxCh)/sizeof(atxCh[0]);
    for (int i=0; i< arrLength; i++)
      if (chNum ==atxCh[i])
        return true;

    return false;
  }
};
// Get the Characterization parameter and limits from the xml file.
// also get the slot info
void MPT_ClockDividerCal::initTest(const utl_IPinML& iPins)
{
  bool n;
  if (DiagSupportLib::GetCharParameter("ClockDividerCalDebug", n ))
    debugEnable = (n == true);
  else
    debugEnable = false;

  unsigned int debugBits;
  if (DiagSupportLib::GetCharParameter("CalDebugBits", debugBits))
    DEBUG_BITS = debugBits;
  else
    DEBUG_BITS = 0;

  int tempInt;
  if (DiagSupportLib::GetCharParameter("AtxOffset", tempInt))
    _atxOffset = tempInt;
  else
    _atxOffset = ATX_OFFSET_DEFAULT;

  if (_atxOffset == -1)
      _atxOffset = ATX_OFFSET_DEFAULT;

  if (DiagSupportLib::GetCharParameter("TxOffset", tempInt))
    _txOffset = tempInt;
  else
    _txOffset = TX_OFFSET_DEFAULT;

  if (_txOffset == -1)
      _txOffset = TX_OFFSET_DEFAULT;

  if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
  {
      printf("TtxOffset = %d\n", _txOffset);
      printf("AtxOffset = %d\n", _atxOffset);
  }

  unsigned int exp=0;//, min, max;
  unsigned int trefLoSearch=0, trefHiSearch=0;
  unsigned int tref5psLoSearch=0, tref5psHiSearch=0;

  if (DiagSupportLib::GetCharParameter("TrefLoSearch", exp))
    trefLoSearch=  exp;
  if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
    std::cout<<"trefLoSearch = "<<trefLoSearch<<std::endl;

  if (DiagSupportLib::GetCharParameter("TrefHiSearch", exp))
    trefHiSearch= exp;
  if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
    std::cout<<"trefHiSearch= "<<trefHiSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("Tref5psLoSearch", exp))
    tref5psLoSearch=  exp;
  if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
    std::cout<<"tref5psLoSearch = "<<tref5psLoSearch<<std::endl;

  if (DiagSupportLib::GetCharParameter("Tref5psHiSearch", exp))
    tref5psHiSearch= exp;
  if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
    std::cout<<"tref5psHiSearch= "<<tref5psHiSearch<<std::endl;


  _trefCombinedLoSearch= (trefLoSearch * TREF_SYNC_TO_CLK_LSB)  + tref5psLoSearch;
  _trefCombinedHiSearch= (trefHiSearch * TREF_SYNC_TO_CLK_LSB)  + tref5psHiSearch;

  if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG) {
    std::cout<<"_trefCombinedLoSearch= "<<_trefCombinedLoSearch<<std::endl;
    std::cout<<"_trefCombinedHiSearch= "<<_trefCombinedHiSearch<<std::endl;
  }

   if (DiagSupportLib::GetCharParameter("ClkDivLoSearch", exp))
     _clkDivLoSearch=  exp;
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
     std::cout<<"_clkDivLoSearch = "<<_clkDivLoSearch<<std::endl;
   if (DiagSupportLib::GetCharParameter("ClkDivHiSearch", exp))
     _clkDivHiSearch= exp;
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
     std::cout<<"_clkDivHiSearch = "<<_clkDivHiSearch<<std::endl;

   DiagSupportLib::GetTaskLimits("TrefLimit", exp, _trefMin, _trefMax, 0, 0, 0);
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
     std::cout<<" Tref exp = "<<exp<<" _trefMin  = "<<_trefMin<<" _trefMax  = "<<_trefMax<<std::endl;

   DiagSupportLib::GetTaskLimits("Tref5psLimit", exp, _tref5psMin, _tref5psMax, 0, 0, 0);
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
     std::cout<<" Tref5ps exp = "<<exp<<" _tref5psMin  = "<<_tref5psMin<<" _tref5psMax  = "<<_tref5psMax<<std::endl;

   DiagSupportLib::GetTaskLimits("TrefCombinedDeltaLimit", exp, _trefCombinedDeltaMin, _trefCombinedDeltaMax, 0, 0, 0);
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
     std::cout<<" TrefCombinedDelta exp = "<<exp<<" _trefCombinedDeltaMin  = "<<_trefCombinedDeltaMin<<" _trefCombinedDeltaMax  = "<<_trefCombinedDeltaMax<<std::endl;

  DiagSupportLib::GetTaskLimits("ClkDivLimit", exp, _clkDivMin, _clkDivMax, 0, 0, 0);
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
     std::cout<<"CLKDIV exp = "<<exp<<" _clkDivMin  = "<<_clkDivMin<<" _clkDivMax  = "<<_clkDivMax<<std::endl;

   DiagSupportLib::GetTaskLimits("ClkDivDeltaLimit", exp, _clkDivDeltaMin, _clkDivDeltaMax, 0, 0, 0);
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
     std::cout<<"CLKDIVDelta exp = "<<exp<<" _clkDivDeltaMin  = "<<_clkDivDeltaMin<<" _clkDivDeltaMax  = "<<_clkDivDeltaMax<<std::endl;

   if (DiagSupportLib::GetCharParameter("LinearSearchRange", exp))
    _linearSearchRange= exp;
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
    std::cout<<" _linearSearchRange= "<<_linearSearchRange<<std::endl;

   if (DiagSupportLib::GetCharParameter("TCalTermCount", exp))
    _TCalTermCount= exp;
   if (debugPrint() & CLKDIV_CHAR_PARAMS_DEBUG)
    std::cout<<"_TCalTermCount = "<<_TCalTermCount<<std::endl;

  //look for loadboard(s) and finger card(s)
  const Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());
  for(Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr)
    {
      int slot = slotItr.getSlotId();
      int modNum = (slot < 32) ? 0 : 1;
      //printf("slot = %d, modNum = %d\n", slot, modNum);
      switch (modNum)
      {
      case 0:
	  if (lbMod0 == NULL)
	      lbMod0 = Phx_digitalUtils::getMainStreet(0);

	  curLB = lbMod0;
	  break;
      case 1:
 	  if (lbMod1 == NULL)
	      lbMod1 = Phx_digitalUtils::getMainStreet(1);

	  curLB = lbMod1;
	  break;
      }

      if (curLB != NULL)
      {
	  if (fingerMap[slot] == NULL)
	  {
	      fingerMap[slot] = MP1_TcalFB::instance(slot);
	      if (fingerMap[slot] == NULL)
	      {
		  printf ("Cannot find proper finger card for slot %d\n", slot);
	      }
	  }
      }
      else
	  printf("Cannot find LB for slot %d\n", slot);
   }
  Cosmos::MicroSecDelay::wait(300000);   //0.3sec dly for the I2c communication to settle.
}


MPT_ClockDividerCal::MPT_ClockDividerCal()
{
    _charNoVal = -100.0;
    int cnt;
    //Null finger pointers
    for (cnt = 0; cnt < 20; cnt++)
      fingerMap[cnt] = NULL;

    for (cnt = 32; cnt < 42; cnt++)
      fingerMap[cnt] = NULL;
};


MPT_ClockDividerCal::~MPT_ClockDividerCal()
{
    _charNoVal = -100.0;
    int cnt;
    //Re-null the finger board pointers.
    //Null finger pointers
    for (cnt = 0; cnt < 20; cnt++)
      fingerMap[cnt] = NULL;

    for (cnt = 32; cnt < 42; cnt++)
      fingerMap[cnt] = NULL;
};


void MPT_ClockDividerCal::getSimVals(int simArr1[], int maxIdx, int chNum, bool isDirectionHi)
{
   if (isDirectionHi)
    {
      for (int i=0; i<maxIdx;i++){
        simArr1[i]=0;

        if ((i>=(maxIdx/4)+4)&&(i<((maxIdx/2)+(chNum&0xf))))
          simArr1[i]=(_TCalTermCount/2)-4;

        if (i==(maxIdx/2)+(chNum&0xf))
          simArr1[i]=(_TCalTermCount/2);

        if (i>(maxIdx/2)+(chNum&0xf))
          simArr1[i]=(_TCalTermCount/2)+50;
        if (i>=(maxIdx/2)+(chNum&0xf)+4)
          simArr1[i]=_TCalTermCount;
      }
    }
  else
    {
      for (int i=0; i<maxIdx;i++){
        simArr1[i]=_TCalTermCount;

        if ((i>=(maxIdx/4)+4)&&(i<((maxIdx/2)+(chNum&0xf))))
          simArr1[i]=(_TCalTermCount/2)+50;

        if (i==(maxIdx/2)+(chNum&0xf))
          simArr1[i]=(_TCalTermCount/2);

        if (i>(maxIdx/2)+(chNum&0xf))
          simArr1[i]=(_TCalTermCount/2)-4;
        if (i>=(maxIdx/2)+(chNum&0xf)+4)
          simArr1[i]=0;
      }
    }

#if 0
  if (chNum>1)
    return;
  cout  <<" maxIdx"<<maxIdx<<" simArr= "<<endl;
  for (int jj=0; jj<20;jj++){
    if (simArr1[jj] == (_TCalTermCount/2)) {cout <<endl; cout <<"simArr["<<jj<<"]="<<simArr1[jj]; cout <<endl;}
    cout <<simArr1[jj]<<", ";
  }
  cout <<endl;
  cout  <<" maxIdx"<<maxIdx<<" simArr= "<<endl;
  for (int jj=(maxIdx/2)-10; jj<((maxIdx/2)+50);jj++){
    if (simArr1[jj] == (_TCalTermCount/2)) {cout <<endl; cout <<"simArr["<<jj<<"]="<<simArr1[jj]; cout <<endl;}
    cout <<simArr1[jj]<<", ";
  }
  cout <<endl;
  cout  <<" maxIdx"<<maxIdx<<" simArr= "<<endl;
  for (int jj=(maxIdx)-30; jj<maxIdx;jj++){
    if (simArr1[jj] == (_TCalTermCount/2)) {cout <<endl; cout <<"simArr["<<jj<<"]="<<simArr1[jj]; cout <<endl;}
    cout <<simArr1[jj]<<", ";
  }
  cout <<endl;
#endif

}

int MPT_ClockDividerCal::locateEdge(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
                               int lowEnd, int highEnd, int RegAddr, int RegValOffset, int RegVal_we, bool &status, int testId, int simArr[], bool isDirectionHi)
{
  int increment = 0;
  int clkDly=0;
  int approximation = lowEnd;
  int start = (highEnd - lowEnd);
  // int center = approximation + start;
   short unsigned int detectorCount = 0;
  int linearMidpoint = start/2;
  int minCount=9999, maxCount=-9999;
  bool allDone;
  reg.setResource(hwc.getResource());
  int txBitShift = reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL;
  int tryNum = 0;
  bool bitShiftInc = false;

  do
  {
      // Perform successive approximation to find the 50% fail count
      allDone = true;
      increment = 0;
      clkDly = 0;
      approximation = lowEnd;
      start = (highEnd - lowEnd);
      detectorCount = 0;
      linearMidpoint = start/2;
      minCount=9999;
      maxCount=-9999;


      for(increment = start; increment > 0; increment /= 2)
      {
	  clkDly = approximation + increment; /*offset*/

	  if (clkDly>highEnd){ // When this happens it means that we are trying to find the edge past the delay limits.
	      cout<<"***************locateEdge:  Can't find the failing region. detectorCount = "<<detectorCount <<" clkDly ="<< clkDly<<", highEnd  ="<< highEnd<<endl;
	      approximation=-1;
	      break;
	  }
	  reg.setResource(hwc.getResource());
	  reg.write(RegAddr, (clkDly << RegValOffset)|RegVal_we);
	  if (!simMode){
	      fingerMap[slot]->startCounters(hwc, _TCalTermCount); // The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
	      Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS
	      fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);

	      if (detectorCount>_TCalTermCount){
		  cout<<"*****************#######****locateEdge: CounterVal exeeds limits ="<< detectorCount<<endl;
	      }

	  }
	  else
	      detectorCount = simArr[clkDly];

	  if (minCount>detectorCount){
	      minCount=detectorCount;
	  }
	  if (maxCount<detectorCount){
	      maxCount=detectorCount;
	  }

	  if (debugPrint() & CLKDIV_TREF_SEARCH_DEBUG){
	      cout<<"locateEdge: detectorCount = "<<detectorCount <<" increment = "<<increment <<" approximation = "<<approximation <<" clkDly = "<<clkDly
		  <<std::hex<<" clkDly =0x"<<clkDly<<std::dec<<endl;

	      if (debugPrint() & CLKDIV_TREF_SEARCH_DEBUG2)
		  DCV::GenericDlog::DLog(12340, "locateEdge: clkDly in BinarySearch After readSingleCounter",  clkDly,
					 0 , 10000, U_INT, "", slot, port);
	  }

	  // If < 50% were high include increment in approximation
	  if ( isDirectionHi){
	      if(detectorCount < (_TCalTermCount/2))
		  approximation += increment;
	  }
	  else{
	      if(detectorCount > (_TCalTermCount/2))
		  approximation += increment;
	  }

      } // for(increment = start;

      // no transition found, force a fail.
      if ((minCount>(_TCalTermCount/2))|| // minCount should be below 50% otherwise fail it
	  (maxCount<(_TCalTermCount/2))){ // maxCount should be above 50% otherwise fail it

	  if (debugPrint() & CLKDIV_TREF_SEARCH_DEBUG)
	      printf("locateEdge: BinarySearch failed to find an edge with a TX bit shift of %d.  Decrement to %d and try again\n",
		     txBitShift, txBitShift - 1);

	      //decrement bit shift and try again
	      allDone = false;
	      reg.setResource(hwc.getResource());
	      reg.write(PE_TX_BIT_SHIFT, (txBitShift - 1) & PE_TX_BIT_SHIFT_VAL);
	      bitShiftInc = true;

	      tryNum++;
      }
  } while ((!allDone) && (tryNum < 2));

   // no transition found, force a fail.
  if ((minCount>(_TCalTermCount/2))|| // minCount should be below 50% otherwise fail it
      (maxCount<(_TCalTermCount/2))){ // maxCount should be above 50% otherwise fail it

      if (debugPrint() & CLKDIV_TREF_SEARCH_DEBUG)
	  printf("locateEdge: BinarySearch failed to find an edge\n");
    approximation=-1;
    clkDly=-1;
  }

  status = DCV::GenericDlog::DLog(testId, "Binary search", clkDly,
                                   lowEnd, highEnd, U_INT, "", slot, chan);

  // if (!status)//Don't need to do the linear search if the binary failed.
  //  return -1;

   // Perform linear search to find 50% edge position
  const  int MaxLinearSearch(_linearSearchRange); // the area that the linear search will cover
  int detectedCountArr[MaxLinearSearch];
  int  startSearch = approximation - (MaxLinearSearch/2);
  int  stopSearch = approximation + (MaxLinearSearch/2);

  if (startSearch<0)
    startSearch=0;

  if (stopSearch<0)
   stopSearch =0;

  if (startSearch>highEnd)
    startSearch=highEnd;

  if (stopSearch>highEnd)
    stopSearch = highEnd;

  int searchStep = 0;
  for(int position = startSearch; position < stopSearch; position++) {

    clkDly = position; /*offset*/

    reg.setResource(hwc.getResource());
    reg.write(RegAddr, ( clkDly<< RegValOffset)|RegVal_we);

    if (!simMode){
      fingerMap[slot]->startCounters(hwc, _TCalTermCount);

      Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS

      fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);
      if (detectorCount>_TCalTermCount) // this should never happen
        cout<<"*****************#######**** counterVal exeeds limits ="<< detectorCount<<endl;
    }
    else
      detectorCount = simArr[clkDly];

    detectedCountArr[searchStep] = detectorCount;

    if (debugPrint() & CLKDIV_TREF_SEARCH_DEBUG){
        cout<<"detectedCountArr["<<searchStep<<"] ="<<detectedCountArr[searchStep] <<" position  = "<< position<<" startSearch = "
            << startSearch<<" stopSearch  = "<<stopSearch<<" clkDly = "<<clkDly <<std::hex<<" clkDly =0x"<<clkDly<<std::dec <<endl;
        if (debugPrint() &  CLKDIV_TREF_SEARCH_DEBUG2)
          DCV::GenericDlog::DLog(12349, "locateEdge:: in linear search", detectorCount ,
                                 0 , _TCalTermCount, U_INT, "", slot, port); // used to pause
      }


    searchStep++;
  }

  if (bitShiftInc)
  {
      reg.setResource(hwc.getResource());
      reg.write(PE_TX_BIT_SHIFT, txBitShift & PE_TX_BIT_SHIFT_VAL);
  }

  if (!status)
    return -1;

  int  closestTo50Prct=100000;// some big number
  int stepFound=0;
  for(int idx = 0; idx  < searchStep; idx++) {
    //  cout<<"Find closest One to 512 detectedCountArr["<<idx<<"] ="<<detectedCountArr[idx] <<" closestTo50Prct = "<< closestTo50Prct<< " abs detectedArr-MPATHALF ="<<abs (detectedCountArr[idx] - (int)(_TCalTermCount/2)) <<endl;

   if (abs (detectedCountArr[idx] - 127) < closestTo50Prct ){ // find the closest to 50% fail
     closestTo50Prct=abs (detectedCountArr[idx] - (int)(_TCalTermCount/2));
      stepFound = idx;
    }
  }

  linearMidpoint = stepFound + startSearch;

  return linearMidpoint;
}

// Check for valid start point of fine (5pS LSB) TREF vernier. Since the fine TREF vernier
// doesn't span a full 5nS step of the coarse TREF vernier we need  to make sure we're not
// in an ambiguous point to start with.
// 1) Step coarse TREF vernier until we see MAX 1s with the fine TREF vernier at 0 and all 0s with
//    the fine TREF verner at MAX.
// 2) If we see less than MAX 1s with the fine TREF vernier at 0 then back up the coarse TREF
//    vernier by 1, increase TX_T0_OFFSET_PE by 0x100, and try again.
int MPT_ClockDividerCal::charTref(int slot,  int port, int chan,
				  LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
				  int lowEnd, int highEnd, 
				  bool &status, int testId, int simArr[])
{
    short unsigned int detectorCount;
    int txOff = 0;
    int tref5nsStart = 15;
    int tref5nsStop = 30;

    for (int clk5nSDly = tref5nsStart; clk5nSDly < tref5nsStop; clk5nSDly++)
    {
	reg.setResource(hwc.getResource());
	reg.write(TGEN_CTL, (clk5nSDly <<TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
	reg.write(TREF_CLK_DLY, 0 & TREF_CLK_DLY_VAL );
	Cosmos::MicroSecDelay::wait(1000);

	if (clk5nSDly == tref5nsStart)
	    txOff = 0;
	bool rangeOK;
	bool firstTry = true;

	do
	{
	    rangeOK = true;
	    fingerMap[slot]->startCounters(hwc, _TCalTermCount); // The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
	    Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS
	    fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);
	    if (detectorCount < 256)
	    {
		rangeOK = false;
		if (firstTry)
		{
		    clk5nSDly--;
		    reg.setResource(hwc.getResource());
		    reg.write(TGEN_CTL, (clk5nSDly <<TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
		    firstTry = false;
		}
		txOff += 0x100;
		DCV::GenericDlog::DLog(12341, "updating TX_T0_OFFSET_PE",  txOff, 0 , 1280, U_INT, "", slot, chan);
		reg.write(TX_T0_OFFSET_PE, txOff);
		Cosmos::MicroSecDelay::wait(1000);
	    }

	} while ((!rangeOK) && (txOff < 0x500));

	if (!rangeOK)
	    return (-1);

	int maxCnt = 0;
//	if (detectorCount == 256)
	{
	    reg.setResource(hwc.getResource());
	    reg.write(TREF_CLK_DLY, 1023 & TREF_CLK_DLY_VAL );
	    Cosmos::MicroSecDelay::wait(1000);
	    fingerMap[slot]->startCounters(hwc, _TCalTermCount); // The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
	    Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS
	    fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);
	    maxCnt = detectorCount;
	}

	if ((detectorCount < 256) && (debugPrint() & CLKDIV_TREF_CHAR_DEBUG))
	{
	    printf("S%02d.CH%02d  5nS = %4d", slot, chan, clk5nSDly);

	    for (int clk5pSDly = 0; clk5pSDly < 1024; clk5pSDly++)
	    {
		reg.setResource(hwc.getResource());
		reg.write(TREF_CLK_DLY, clk5pSDly & TREF_CLK_DLY_VAL );
		Cosmos::MicroSecDelay::wait(1000);
		//	  if (!simMode)
		{
		    fingerMap[slot]->startCounters(hwc, _TCalTermCount); // The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
		    Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS
		    fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);

		    if (detectorCount > _TCalTermCount)
		    {
			cout<<"*****************#######****locateTref: CounterVal exeeds limits ="<< detectorCount<<endl;
		    }
		}	    //	  else

		if (detectorCount == 256)
		    printf(".");
		else if (detectorCount == 0)
		    printf("0");
		else if (detectorCount > 127)
		    printf("+");
		else printf("-");
	    }  //5pS loop

	    printf("\n");
	    DCV::GenericDlog::DLog(12341, "dummy dlog",  0, 0 , 0, U_INT, "", slot, port);
	}

	if (maxCnt == 0)
	    break;

    }  //5nS loop

    return 0;
}

// uses 2 registers to find the location of Tref. TGEN_CTL (10:6, 5nS step) and TREF_CLK_DLY (9:0, 5pS step)
int MPT_ClockDividerCal::locateTref(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
                                    int lowEnd, int highEnd,  bool &status, int testId, int simArr[])
{
  int increment = 0;
  int clkDly=0, clk5nSDly=0, clk5pSDly=0;
  int approximation = lowEnd;
  int start = (highEnd - lowEnd);
  // int center = approximation + start;
   short unsigned int detectorCount = 0;
  int linearMidpoint = start/2;
  int minCount=9999, maxCount=-9999;
  // Perform successive approximation to find the 50% fail count
  for(increment = start; increment > 0; increment /= 2)
    {
      clkDly = approximation + increment; /*offset*/

      if (clkDly>highEnd){ // When this happens it means that we are trying to find the edge past the delay limits.
        cout<<"***************locateTref: Can't find the failing region. detectorCount = "<<detectorCount <<" clkDly ="<< clkDly<<", highEnd  ="<< highEnd<<endl;
        approximation=-1;
        break;
      }

      // clkDly is the combination of 5pS steps and 5nS steps. Lets split it up to 2 writes.
      clk5nSDly = clkDly/TREF_SYNC_TO_CLK_LSB; // take the 5nS steps
      clk5pSDly = clkDly%TREF_SYNC_TO_CLK_LSB;// This will take the Left over in 5pS steps

      reg.setResource(hwc.getResource());
      reg.write(TGEN_CTL, (clk5nSDly <<TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
      reg.write(TREF_CLK_DLY, clk5pSDly & TREF_CLK_DLY_VAL );
      if (!simMode){
        fingerMap[slot]->startCounters(hwc, _TCalTermCount); // The MSB and LSB bytes are swapped.=> 0x03ff swapped will be 0xff03
       Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS
         fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);

         if (detectorCount>_TCalTermCount){
           cout<<"*****************#######****locateTref: CounterVal exeeds limits ="<< detectorCount<<endl;
         }

      }
      else
        detectorCount = simArr[clkDly];

      if (minCount>detectorCount){
         minCount=detectorCount;
      }
      if (maxCount<detectorCount){
         maxCount=detectorCount;
      }

      if(debugPrint() & CLKDIV_TREF_SEARCH_DEBUG){
        cout<<"detectorCount = "<<detectorCount <<" increment = "<<increment <<" approximation = "<<approximation <<" clkDly = "<<clkDly
            <<std::hex<<" clkDly =0x"<<clkDly<<std::dec<<std::hex<<" clk5nSDly =0x"<<clk5nSDly<<" clk5pSDly =0x"<<clk5pSDly<<std::dec<<endl;

        if(debugPrint()  & CLKDIV_TREF_SEARCH_DEBUG)
          DCV::GenericDlog::DLog(12341, "locateTref in BinarySearch After readSingleCounter",  clkDly,
                                 0 , 30000, U_INT, "", slot, port);
      }

      // If < 50% were high include increment in approximation
        if(detectorCount > (_TCalTermCount/2)){
        approximation += increment;
      }
    } // for(increment = start;

   // no transition found, force a fail.
  if ((minCount>(_TCalTermCount/2))|| // minCount should be below 50% otherwise fail it
      (maxCount<(_TCalTermCount/2))){ // maxCount should be above 50% otherwise fail it
    approximation=-1;
    clkDly=-1;
  }

  status = DCV::GenericDlog::DLog(testId, "Binary search Combined Coarse and Fine Tref", clkDly,
                                   lowEnd, highEnd, U_INT, "", slot, chan);

  // if (!status)//Don't need to do the linear search if the binary failed.
  //  return -1;

   // Perform linear search to find 50% edge position
  const  int MaxLinearSearch(_linearSearchRange); // the area that the linear search will cover
  int detectedCountArr[MaxLinearSearch];
  int  startSearch = approximation - (MaxLinearSearch/2);
  int  stopSearch = approximation + (MaxLinearSearch/2);

  if (startSearch<0)
    startSearch=0;

  if (stopSearch<0)
   stopSearch =0;

  int searchStep = 0;
  for(int position = startSearch; position < stopSearch; position++) {

    clkDly = position; /*offset*/

    // clkDly is the combination of 5pS steps and 5nS steps. Lets split it up to 2 writes.
    clk5nSDly = clkDly/TREF_SYNC_TO_CLK_LSB; // take the 5nS steps
    clk5pSDly = clkDly%TREF_SYNC_TO_CLK_LSB;// This will take the Left over

    reg.setResource(hwc.getResource());
    reg.write(TGEN_CTL, (clk5nSDly <<TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
    reg.write(TREF_CLK_DLY, clk5pSDly & TREF_CLK_DLY_VAL );

    if (!simMode){
      fingerMap[slot]->startCounters(hwc, _TCalTermCount);

      Cosmos::MicroSecDelay::wait(_TCalTermCount+20);   //Number of counts times the period 1.02uS

      fingerMap[slot]->readSingleCounter(hwc, detectorCount,(short int) port);
      if (detectorCount>_TCalTermCount) // this should never happen
        cout<<"*****************#######**** counterVal exeeds limits ="<< detectorCount<<endl;
    }
    else
      detectorCount = simArr[clkDly];

    detectedCountArr[searchStep] = detectorCount;

    if(debugPrint() & CLKDIV_TREF_SEARCH_DEBUG){
        cout<<"detectedCountArr["<<searchStep<<"] ="<<detectedCountArr[searchStep] <<" position  = "<< position<<" startSearch = "
            << startSearch<<" stopSearch  = "<<stopSearch<<" clkDly = "<<clkDly <<std::hex<<" clkDly =0x"<<clkDly<<std::dec
            <<std::hex<<" clk5nSDly =0x"<<clk5nSDly<<" clk5pSDly =0x"<<clk5pSDly<<std::dec<<endl;
        if(debugPrint() & CLKDIV_TREF_SEARCH_DEBUG2)
          DCV::GenericDlog::DLog(12349, "locateEdge:: in linear search", detectorCount ,
                                 0 , _TCalTermCount, U_INT, "", slot, port); // used to pause
      }
    searchStep++;
  }

  if (!status)
    return -1;


  int  closestTo50Prct=100000;// some big number
  int stepFound=0;
  for(int idx = 0; idx  < searchStep; idx++) {
    //  cout<<"Find closest One to 512 detectedCountArr["<<idx<<"] ="<<detectedCountArr[idx] <<" closestTo50Prct = "<< closestTo50Prct<< " abs detectedArr-MPATHALF ="<<abs (detectedCountArr[idx] - (int)(_TCalTermCount/2)) <<endl;

   if (abs (detectedCountArr[idx] - 127) < closestTo50Prct ){ // find the closest to 50% fail
     closestTo50Prct=abs (detectedCountArr[idx] - (int)(_TCalTermCount/2));
      stepFound = idx;
    }
  }

  linearMidpoint = stepFound + startSearch;

  return linearMidpoint;
}


// routine to move Tref (2 registers) to find the meta stable point. Not currently used
LTXC::DCVAPI::DiagStatus MPT_ClockDividerCal::findTref(utl_IPinML& iPins, int testId, TRefCalPerPort tRefCalPerPort[])
{
  char dlogMsg[128];

  snprintf(dlogMsg, sizeof(dlogMsg), "Find Tref ");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);


  bool statusOK=true;
  int chNum, slot, port;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc;


  //The pins passed in already have been filtered to be the first pin per portTx and ATX (total of 14 pins max)
  //loop on every pin and determine the Tref value where it coincide with the Data of that pin.

  int minSkew=999999, maxSkew=-999999;
  //int minSkewChNum=0,maxSkewChNum =0;

  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    bool status=true;
    chNum= (*pinIter).GetBoardChannel();
    slot = (*pinIter).GetBoardSlot();
    port = chNum/12;

    int portTxAtx= (port*2);//Tx
    if (checkifchAtx (chNum))
      portTxAtx+=1;

    //    if(chNum!=6) // use channel 6 to find Tref
    //  continue;

    int maxIdx =(_trefCombinedHiSearch+1);
    int simArr1[maxIdx];
    getSimVals(simArr1, maxIdx, (chNum), false /*isDirectionHi*/); // get a sim value per Channel

    //rsrc = UTLTesterBusTranslator::instance()->getTesterBusResource(*pinIter);
    rsrc=pinIter->GetTesterBusResourceItem();
    PinML   tempPinM (UTL_GetPinMLFromPgid((*pinIter).GetPgid()));

    DIGITAL.SetVih(tempPinM, 3.0);
    DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_PATTERN);

    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    //  reg.setResource(hwc.getResource());
    charTref(slot, port, chNum, reg, hwc,_trefCombinedLoSearch , _trefCombinedHiSearch,
	     status, testId, simArr1);

    int trefVal = locateTref(slot, port, chNum, reg, hwc,_trefCombinedLoSearch , _trefCombinedHiSearch,
                             status, testId, simArr1);

    // clkDly is the combination of 5pS steps and 5nS steps. Lets split it up to 2 writes.
    int clk5nSDly = trefVal/TREF_SYNC_TO_CLK_LSB; // take the 5nS steps
    int clk5pSDly = trefVal%TREF_SYNC_TO_CLK_LSB;// This will take the Left over

    snprintf(dlogMsg, sizeof(dlogMsg), "Tref 5nS edge found");
    status&= DCV::GenericDlog::DLog((testId+100), dlogMsg,  clk5nSDly,
                                    _trefMin , _trefMax, U_INT, "", slot, chNum);

    snprintf(dlogMsg, sizeof(dlogMsg), "Tref 5pS edge found");
    status&= DCV::GenericDlog::DLog((testId+200), dlogMsg,  clk5pSDly,
                                    _tref5psMin , _tref5psMax, U_INT, "", slot, chNum);

    if (status){ //if this pin found Tref and passed then set Tref value.
      reg.setResource(hwc.getResource());
      reg.write(TGEN_CTL, (clk5nSDly <<TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
      reg.write(TREF_CLK_DLY, clk5pSDly & TREF_CLK_DLY_VAL );
      tRefCalPerPort[portTxAtx].val5nS = clk5nSDly;
      tRefCalPerPort[portTxAtx].val = clk5pSDly;

      if (maxSkew < trefVal){
        maxSkew = trefVal;
        //maxSkewChNum=chNum;
      }
      if (minSkew > trefVal){
        minSkew = trefVal;
        //minSkewChNum=chNum;
      }
    }

    //restore this pin to terminate to 50%
    //The termination is on when the pin driver is off, and off when the pin driver is on.
    DIGITAL.SetVih(tempPinM, 1.5);
    DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_HIGH);
    //DIGITAL.SetLoadMode(tempPinM, DIGITAL_LD_MODE_VTT);
    statusOK=status;
  }

//This test doesn't buy us anything.
//  1)  Ports are not currently aligned when this cal is run.
//  2)  Skew beteen ports is meaningless for this cal.
//  snprintf(dlogMsg, sizeof(dlogMsg), "Delta of all passing Tref; Pin=%d MinVal= %d, Pin=%d MaxVal=%d",minSkewChNum,minSkew,maxSkewChNum,maxSkew );
//  int   trefDelta = maxSkew-minSkew;
//  statusOK&= DCV::GenericDlog::DLog(testId+300, dlogMsg, trefDelta,
//                                    _trefCombinedDeltaMin, _trefCombinedDeltaMax, U_INT, "", slot, 0);



  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);
}// findTref()

// routine to setup Half rate.
LTXC::DCVAPI::DiagStatus MPT_ClockDividerCal::setupHalfRate(utl_IPinML& iPins, int slot)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  Core::Register &reg(hwc.getRegister());

  for (PortRsrcIter portItr(rsrcs); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    reg.setResource(chanRsrcs);
    Core::RsrcItemIter rItr(*portItr);
    //Set clocks to 1/2 rates
    setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 2, 0);  //Set TXCK & ATXCK to div 2, no delay
    setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 2, 0);  //Set TXCK & ATXCK to div 2, no delay

    //Dummy read to flush R/W pipeline. This is to ensure
    //serial write to clock divider is finished before
    //writing to the sync bit.
    if (reg.read(RATE_CLKDIV))
	;

    reg.write(CLKDIV_CTL, 1);  //Force LMK SYNC
    if (!simMode)
    {
	//1mS delay to allow VCO to settle after clock sync
	Cosmos::MicroSecDelay::wait(1000);
    }

    //Offset ATX port-2-port.  This was needed to make some pins pass
    //and we're not sure why.
    for (; !rItr.atEnd(); ++rItr)
    {
	int tmpChan = rItr.getInstrRelativeId();  //Core::RsrcItemIter(*portItr).getInstrRelativeId();
	int modChan = tmpChan % MAX_CHANNELS_PER_PORT_MP1;
	reg.setResource(*rItr);
	int wrVal = _txOffset;
	if (modChan == 0)
	{
//	    int tmpP2P = reg.read(TX_PORT2PORT_DESKEW) & TX_PORT2PORT_DESKEW_VAL;
	    //printf("Channel %d writing %d to TX_PORT2PORT_DESKEW\n", tmpChan, wrVal);
	    reg.write(TX_PORT2PORT_DESKEW, wrVal & TX_PORT2PORT_DESKEW_VAL);
	}
	else if (modChan == 10)
	{
//	    int tmpP2P = reg.read(TX_PORT2PORT_DESKEW) & TX_PORT2PORT_DESKEW_VAL;
	    wrVal = _atxOffset;
	    //printf("Channel %d writing %d to TX_PORT2PORT_DESKEW\n", tmpChan, wrVal);
	    reg.write(TX_PORT2PORT_DESKEW, wrVal & TX_PORT2PORT_DESKEW_VAL);
	}
    }
  }

  Cosmos::MicroSecDelay::wait(10000);

  return DCVAPI::DIAGSTATUS_FAIL;
}  // setupHalfRate()

// routine to setup Full rate.
LTXC::DCVAPI::DiagStatus MPT_ClockDividerCal::setupFullRate(utl_IPinML& iPins, int slot)
{
  // return (DCVAPI::DIAGSTATUS_PASS);
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  Core::Register &reg(hwc.getRegister());


  //Set the TXCK and ALTXCK to full rate (DIV=1) and increment TX_CLK_DIV_OS to refind Metastability as seen by the Finger board FPGA.
  for (PortRsrcIter portItr(rsrcs); !portItr.atEnd(); ++portItr) {
    Core::Resource chanRsrcs(*portItr);
    reg.setResource(chanRsrcs);
    // Core::RsrcItemIter rItr(*portItr);
    //int chNum = rItr.getInstrRelativeId();
    //slot = rItr.getSlotId();
    setClkRateReg(reg, RATE_CLK_TXCK1_SEL, 0, 0);  //Set TXCK & ATXCK to full rate, no delay
    setClkRateReg(reg, RATE_CLK_TXCK2_SEL, 0, 0);  //Set TXCK & ATXCK to full rate, no delay
  }
  Cosmos::MicroSecDelay::wait(10000);

  return DCVAPI::DIAGSTATUS_FAIL;
}//setupFullRate ()

// routine to calibrate ClockDiv alignments.
LTXC::DCVAPI::DiagStatus MPT_ClockDividerCal::calClockDiv(utl_IPinML& iPins, int testId, TRefCalPerPort tRefCalPerPort[])
{
  char dlogMsg[128];
  int const MaxPortTxAtx=   MAX_PORT_PER_BOARD_MP1*2;
  //CalPerPin calPerPin[MAX_CHANNELS_PER_BOARD_MP1];
  //CalPerPort calPerPort[MaxPortTxAtx];

  snprintf(dlogMsg, sizeof(dlogMsg), "Calibrate ClockDiv ");
  DCV::GenericDlog::DLogSubtitle(dlogMsg);
  bool statusOK=true;

  // initialize the arrays:
  /*for (int i=0; i<MAX_CHANNELS_PER_BOARD_MP1; i++){
    calPerPin[i].val = 0;
    calPerPin[i].isPass = false;
  }*/

  /*for (int i=0; i<MaxPortTxAtx; i++){
    calPerPort[i].val = 0x800;
    calPerPort[i].isPass = false;
  }*/

  //Do ClockDiv alignments

  //Loop on every port and find the 50% fail density (as close as possible)
  //This will be done in 3 steps.:

  //create an ipinMl with the first pin selected from each port tx and Atx.
  int  portTxAtx=0, chNum=0, port =0;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  const Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
  Core::Resource firstRsrc =rsrcs.getFirstResourceItem();
  LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(firstRsrc.getInstrInfo()));

  int minSkew=999999, maxSkew=-999999;
  //int minSkewChNum=0,maxSkewChNum =0;
  int slot=0;

  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){

    bool status=true;
    chNum= (*pinIter).GetBoardChannel();
    int maxIdx =(_clkDivHiSearch+1);
    int simArr1[maxIdx];
    getSimVals(simArr1, maxIdx, (chNum), true /*isDirectionHi*/); // get a sim value per Channel

    port=chNum/12;
    portTxAtx=  (port*2);//Tx
    if (checkifchAtx (chNum))
      portTxAtx+=1;

    slot = (*pinIter).GetBoardSlot();
    Core::Resource rsrc((*pinIter).GetTesterBusResourceItem());

    // restore Tref for this port
    reg.setResource(rsrc);  //Set reg to current resource
    reg.write(TGEN_CTL, ((tRefCalPerPort[portTxAtx].val5nS) <<TGEN_CTL_T0_SYNC_SEL_OFFSET) | TGEN_CTL_T0_SYNC_SEL_WE);
    reg.write(TREF_CLK_DLY,  tRefCalPerPort[portTxAtx].val & TREF_CLK_DLY_VAL );

    PinML   tempPinM (UTL_GetPinMLFromPgid((*pinIter).GetPgid()));

    DIGITAL.SetVih(tempPinM, 3.0);
    DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_PATTERN);
    Core::HWContext::ResourcePusher pushit1(hwc, rsrc);
    reg.setResource(hwc.getResource());

    int clkOffs = locateEdge(slot, port, chNum, reg, hwc,_clkDivLoSearch , _clkDivHiSearch,
                             TX_CLK_DIV_OS, TX_CLK_DIV_OS_VAL_OFFSET, 0 /*write protect*/,
                             status, testId, simArr1, true/*isDirectionHi*/);

    snprintf(dlogMsg, sizeof(dlogMsg), "Adjusting clk Div");
    status= DCV::GenericDlog::DLog((testId+100), dlogMsg,  clkOffs,
                                    _clkDivMin , _clkDivMax, U_INT, "", slot, chNum);
    statusOK&=status;

    if( status){
      if (checkifchAtx (chNum))
        calData.timing.clockDivOffset.atx.accessElement()[port].setD(clkOffs);
      else
        calData.timing.clockDivOffset.tx.accessElement()[port].setD(clkOffs);

      if (maxSkew < clkOffs){
        maxSkew = clkOffs;
        //maxSkewChNum=chNum;
      }
      if (minSkew > clkOffs){
        minSkew = clkOffs;
        //minSkewChNum=chNum;
      }
    }
    //restore this pin to terminate to 50%
    DIGITAL.SetVih(tempPinM, 1.5);
    DIGITAL.SetDriveMode(tempPinM, DIGITAL_DRV_MODE_HIGH);

  }

//This test doesn't buy us anything as skew beteen ports is meaningless for this cal.
//  snprintf(dlogMsg, sizeof(dlogMsg), "Delta of all passing clk Div; Pin=%d MinVal= %d, Pin=%d MaxVal=%d",minSkewChNum,minSkew,maxSkewChNum,maxSkew );
//  int  clkDivDelta  = maxSkew-minSkew;
//  statusOK&= DCV::GenericDlog::DLog(testId+200, dlogMsg, clkDivDelta,
//                                      _clkDivDeltaMin, _clkDivDeltaMax, U_INT, "", slot, 0);

  //Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher pushit2(hwc, rsrcs);
  calData.timing.clockDivOffset.atx.writeDataToHw(hwc); // write to HW
  calData.timing.clockDivOffset.tx.writeDataToHw(hwc); // write to HW

  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);
}//calClockDiv ()

//1.	Set TXCK and ALTXCK to 533 1/3 MHz (full rate) in DIV2mode. (Moon count period should equal 1.020 msecond). TREF should be at the same setting as for Driver alignment
//2.	Issue sync and rewrite the calibration frequency to realign the moon counters
//3.	Set the pattern on channel 0 to output a 50% duty cycle (17 consecutive 1's followed by 17 consecutive ZEROS) at moon period sourced from pattern memory
//4.	Set the AN_IN source DAC to a fixed level of 1.5 volts
//5.	Set Channel 0 to VIL = 0 V, VIH = 3 V
//6.	Set channels 1-11 to static 1.5 V
//7.	Set PE Comparator levels to -0.5 Volts.
//8.	Set TX_CLK_DIV_OS = 0x0 and TX_T0_OFFSET_PE =0x0
//9.	Set other timing registers to their cal values
//10.	Adjust TREF delay to find the metastable point on port0  as measured by the TCAL fail counter.
//11.	Switch the TXCK to full rate mode
//11.5  Delay the data by 3 ui's using the StartupDly 0x1200 (4608).  ui is 1875ps; Step size for startUp_dly is 1.220703125ps
//      4608 * 1.220703125 = 1875.
//12.	Increment TX_CLK_DIV_OS to refind the metastable point as seen by the TCAL fail count FPGA.
//13.	The value in TX_CLK_DIV_OS is now the calibrated value.
//ALTXCK divider offset calibration
//1.	Set the AN_IN source DAC to a fixed level of 1.5 volts
//2.	Set channels 10 drivers to VOL=0 and VOH=3
//3.	Set channels 0-9 and 11 to static 1.5 V
//4.	Set PE Comparator levels to -0.5 Volts.

DCVAPI::DiagStatus MPT_ClockDividerCal::Execute(const utl_IPinML& iPins)
{
  using namespace UTL;

  GenericDlog::useRegistry(MPT_cal_Registry);
  GenericDlog::DLogTestTitle("TX Clock Divider Cal");

  initTest(iPins);

  //Init cal data in calfile structure
  MptInitCalfactors(iPins, MPT_ClockDivider_Cal);
  MptInitCalfactors(iPins, MPT_DrivePinDeskew_Cal);
  MptInitCalfactors(iPins, MPT_DrivePortDeskew_Cal);
  MptInitCalfactors(iPins, MPT_EnablePinDeskew_Cal);

  MPTLevelsUtil::getInstance()->SetDriverLevels(iPins, MPTLevelsUtil::AN_IN, 1.5);

  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

  Core::Register &reg(hwc.getRegister());  //Used for register access

  //Loop on all slots - setup HW
  for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
      //
      //Do basic setup of hardware
      //

      int slot = slotItr.getSlotId();
      //	printf("Initializing slot %d\n", slot);

      Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
      reg.setResource(hwc.getResource());  //Set reg to current resource

      if (fingerMap[slot] != NULL)
        reg.write(CAL_FB_CTL, CAL_FB_CTL_CON_FB3V3); // turn on the finger card power

      selectTRefSource(reg, mptTrefSrc50);  //Select clkref50 var200  clock for TREF
      reg.write(TX_T0_OFFSET_PE, 0);  //Make sure that this is 0 to begin with
      reg.write(T0_OFFSET_CM, 0);  //Make sure that this is 0 to begin with

      reg.write(TX_CLK_DIV_OS, 0);  //Make sure that this is 0 to begin with
      reg.write(STARTUP_DLY, 0 );  // Make sure that this is 0 to begin with

      reg.write(CAL_LOAD_CTL, CAL_LOAD_CTL_CON_TCAL_LVL  |CAL_LOAD_CTL_CON_TCAL_LVL_WE);  //Connect External Dac to Tcal Lvl

      reg.write(CLKDIV_CTL, CLKDIV_CTL_VAR200_SYNC);  //Sync Tref
      Cosmos::MicroSecDelay::wait(1000);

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

  PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());

  DIGITAL.SetVref(pins_Ml, 1.5);
  DIGITAL.SetVih(pins_Ml, 1.5);
  DIGITAL.SetVil(pins_Ml, 0.0);
  DIGITAL.SetVoh(pins_Ml, -0.5);

  // DIGITAL_DRV_MODE_PATTERN indicates that the driver is under pattern control.
  //DIGITAL_DRV_MODE_HIGH indicates that the driver is at the high level and that the pattern control is overridden.
  // DIGITAL_DRV_MODE_LOW indicates that the driver is at the low level and that the pattern control is overridden.
  // DIGITAL_DRV_MODE_OFF indicates that the driver is off and that the pattern control is overridden.
  // DIGITAL_DRV_MODE_ON indicates that the driver is on and that the pattern control is overridden.
  DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_HIGH);

  // DIGITAL_LD_MODE_OFF - disables any form of termination. This is the default mode upon initialization.
  // DIGITAL_LD_MODE_ACTIVE_LOAD - enable the programmable load under pattern control. The active load is on when the pin driver is off, and off when the pin driver is on.
  // DIGITAL_LD_MODE_VTT - DUT outputs to be terminated to Vref with a 50 Ohm load under pattern control. The termination is on when the pin driver is off, and off when the pin driver is on.
  // DIGITAL_LD_MODE_HVTT - DUT outputs to be terminated to Vref with a 50 Ohm load under pattern control. The termination is on when the pin driver is off, and off when the pin driver is on. HVTT is valid for FX2 and FX-HS digital only. The user must set a constraint for Vref (in the PackageTool > Pin Types > Show Parameters) greater than 6.5V to use HVTT above 6.5V. The use of transmission clamps is not allowed when HVTT is enabled.
  // DIGITAL_LD_MODE_RLOAD - enable the resistive load termination under pattern control. The termination is on when the pin driver is off, and off when the pin driver is on.
  DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);

  // DIGITAL_DRV_STATE_OFF indicates that the driver is currently off.
  //DIGITAL_DRV_STATE_LOW indicates that the driver is currently at the logic low level (Vil).
  // DIGITAL_DRV_STATE_HIGH indicates that the driver is currently at the logic high level (Vih).
  DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_HIGH);//sets the driver to the logic high level (Vih).

  DIGITAL.Connect(pins_Ml, DIGITAL_DCL_TO_DUT);

  int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;

  PinGroupFilter filtGrpBy1(iPins, 1 );
  SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());


  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    int slot = (*slotItr).first;
    utl_IPinML thisSlotIPinMl =((*slotItr).second);
    setupHalfRate(thisSlotIPinMl, slot); //
  }

  //Load the patterns on all the MPT boards.
  std::string fileName = GetPatternFilePath("mpt","ClockDividerCal.pat");
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  SeqSetup(rsrc);
  MP1SetPeriod::instance()->setCalibrationProgram(true);
  loader->load(fileName.c_str(), hwc, true);

  Core::HWContext::ResourcePusher pushit2(hwc, rsrc);  //Populate hwc with slotItr contents
  reg.setResource(hwc.getResource());  //Set reg to current resource
  reg.write(STARTUP_DLY, 0);  //Make sure this is 0
  reg.write(ST_LAT_DLY, 0);  //Make sure this is 0

  if(debugPrint() & CLKDIV_REG_DUMP)
    readRegs(rsrc);

  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    int slot = (*slotItr).first;
    utl_IPinML thisSlotIPinMl =((*slotItr).second);
    Core::Resource thisSlotRsrc(thisSlotIPinMl.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushitForThisSlot(hwc, thisSlotRsrc);
    int const MaxPortTxAtx=   MAX_PORT_PER_BOARD_MP1*2;
    TRefCalPerPort tRefCalPerPort[MaxPortTxAtx];

    for (int i=0; i<MaxPortTxAtx; i++){
      tRefCalPerPort[i].val5nS = 17;
      tRefCalPerPort[i].val = 850;
      tRefCalPerPort[i].isPass = false;
    }
    // resource=0,10,12,22,24,34,36,46,48,58,60,70,72,82

    PinGroupFilter filtByPin0 (thisSlotIPinMl, 12, 0);  // pin  0,12,24, ...
    PinGroupFilter filtByPin10(thisSlotIPinMl, 12, 10); // pin 10,22,34, ...

    utl_IPinML grp1_iPins(filtByPin0.PinMLGroup());
    utl_IPinML grp2_iPins(filtByPin10.PinMLGroup());

    // Transfer IPinML to PinML
    PinML grp1_ML = UTL_GetPinMLFromPgid(grp1_iPins.GetPgid());
    PinML grp2_ML = UTL_GetPinMLFromPgid(grp2_iPins.GetPgid());

    // Add two groups together
    PinML grp1And2_ML = grp1_ML + grp2_ML;

    utl_IPinML testPins = UTL_GetInternalPinML(grp1And2_ML);

    bool fingerStat=false;
    if ((fingerMap[slot] != NULL)||(simMode))
      fingerStat=true;

    DCV::GenericDlog::DLog(0, "Check Finger Board",  fingerStat,
                           TRUE , TRUE, U_BOOL, "", slot, 0);

    if ( fingerStat || (simMode)){

      loader->start("mySeq1", hwc, 0.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
      Cosmos::MicroSecDelay::wait(5000);   //5 msSec sec Settling time for the pattern to start

      calStatus |=   findTref(testPins, 0, tRefCalPerPort); // testId for Tref is from 0~10,000

      Core::HWContext::ResourcePusher pushit4(hwc, thisSlotRsrc);// TODO: Don't need to push it again.
      loader->clearFlag(hwc, 0);
      Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time for the loop to stop
      if(debugPrint()& CLKDIV_MISC_DEBUG)
        DCV::GenericDlog::DLog(12349, "Execute::loader->clearFlag ",  5, 0 , 10000, U_INT, "", slot, 0);

      setupFullRate(testPins, slot); //

      Core::Resource firstRsrc =thisSlotRsrc.getFirstResourceItem();
      reg.setResource(firstRsrc);
      int  startUpDly = reg.read(STARTUP_DLY);
      int ThreeUi_Off=4608; // There is a 3ui offset  between half and full rate; ui is 1875ps; Step size for startUp_dly is 1.220703125ps
      reg.write(STARTUP_DLY,startUpDly+ ThreeUi_Off);

      loader->start("mySeq1", hwc, 0.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);
      Cosmos::MicroSecDelay::wait(5000);   //5 msSec sec Settling time for the pattern to start

      calStatus |= calClockDiv  (testPins, 10000, tRefCalPerPort); // testId forclockDiv is from 10,000 ~20,000

      Core::HWContext::ResourcePusher pushit3(hwc, thisSlotRsrc);// TODO: Don't need to push it again.
      loader->clearFlag(hwc, 0);
      Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time for the loop to stop
    }
  }

  Core::HWContext::ResourcePusher pushit3(hwc, rsrc); // TODO: Don't need to push it again.
  loader->abort(hwc);
  loader->unload(hwc);

  if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
    return (DCVAPI::DIAGSTATUS_FAIL);
  else
    return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_ClockDividerCal::Execute

void MPT_ClockDividerCal::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint() & CLKDIV_MISC_DEBUG)
    printf("Executing MPT_ClockDividerCal::TaskCleanup\n");

  MP1SetPeriod::instance()->setCalibrationProgram(false);

  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());


  Core::Register &reg(hwc.getRegister());  //Used for register access

  //Loop on all slots - setup clock divider
  for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
      Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
      reg.setResource(hwc.getResource());  //Set reg to current resource
      reg.write(CAL_FB_CTL, CAL_FB_CTL_CON_FB3V3_RESET); // turn Off the finger card power
    }

  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  loader->abort(hwc);
  loader->unload(hwc);

  PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
  DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_OFF);
  DIGITAL.Disconnect(pins_Ml, DIGITAL_DCL_TO_DUT);

}
