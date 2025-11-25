//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Adel Sawaya
// Module: MPT_TimingChar.cpp
// Created: Feb 11, 2014
// Description:
//             Class defintion for MPT instrument characterization.
//
// History:
//           2014/02/11  -Adel- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "MPT_TimingChar.h"  //class definition.

// These header files include various API's useful for diagnostics.

#include "manager/ThreadInfo.h"

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Verify_TestID_Registry.h"  // for MPT_Verify_Registry

#include "dcvFindLib.h"

#include "common/MPT_CalfileTask.h"


#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"

#include "testerbus/manager/TesterBusIf.h"                      // for TesterBusIf
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "support_lib/port_support/PortRsrcIter.h"

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace PHX_MP1;

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
  MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

  const long FAIL_MAX = (PE_CAL_FAIL_CNT_FAIL_CNT >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET) + 1;
  const long HALF_FAIL = FAIL_MAX / 2;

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

    reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

    //Disable force mode if in effect
    // reg.write(PE_TX_FRC_MODE, 0);
    //reg.write(PE_TX_FRC, 0);

    // Disable force mode if in effect
    // reg.write(PE_TX_FRC_MODE, 0);

    // Halt the CPU and turn off AUX_MEM, clear the error bits
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
    reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT);
    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
                        VGEN_CSR_AUX_MEM_LB_WE |
                        VGEN_CSR_AUX_MEM_LEN_WE);


    //Set up data capture
    reg.write(CGEN_INPUT_FILT_CSR,
	      CGEN_INPUT_FILT_CSR_QUAL_WE                |
	      0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
	      2 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC range set by SEQ
	      CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
	      2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
	      1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

    reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
    reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);

    reg.write(CSC_DATA_PTR, 0);
    reg.write(CSC_FAIL_PTR, 0);
    reg.write(CGEN_DATA_LEN, 2720);  // limit how many vectors to capture
    reg.write(CGEN_FAIL_LEN, 2720);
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

/************************************************************************
 * setupHwForTest:
 ************************************************************************/
void MPT_TimingChar::setupHwForTest(Core::Resource &rsrc, bool isTx)
{

  unsigned int peBitShiftRegAddr=PE_RX_BIT_SHIFT;
  string peBitShiftRegName = "PE_RX_BIT_SHIFT";

  if (!isTx){
    peBitShiftRegAddr=PE_TX_BIT_SHIFT;
    peBitShiftRegName = "PE_TX_BIT_SHIFT";
  }

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register  &reg(hwc.getRegister());
  // loop on Tx pins only
  for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr) {
    //port=portItr.getInstrRelativeId();
    int slot    = portItr.getSlotId();
    Core::RsrcItemIter rItr(*portItr);
    int chan  = rItr.getInstrRelativeId();
    if (checkifchAtx(chan))
      continue;
    reg.setResource(*rItr);

    int val = reg.read(peBitShiftRegAddr) & PE_RX_BIT_SHIFT_VAL;
    int newVal=val-_BitShiftDelta;
    if (newVal<0) newVal=0;

    reg.write(peBitShiftRegAddr, newVal);
    int rxT0OffVal =_RxT0offsetCm;
    reg.write(RX_T0_OFFSET_CM, rxT0OffVal);
    int t0OffVal =_T0offsetCm;
    reg.write(T0_OFFSET_CM, t0OffVal);
    int valTxPeClk = reg.read(TX_PE_CLK_DLY_ADJ)&TX_PE_CLK_DLY_ADJ_VAL;
    int valRxPeClk = reg.read(RX_PE_CLK_DLY_ADJ)&RX_PE_CLK_DLY_ADJ_VAL;
    int rxclkdivOs = reg.read(RX_CLK_DIV_OS)&RX_CLK_DIV_OS_VAL;
    int txclkdivOs = reg.read(TX_CLK_DIV_OS)&TX_CLK_DIV_OS_VAL;
    int rxPort2Port = reg.read(RX_PORT2PORT_DESKEW) & RX_PORT2PORT_DESKEW_VAL;
    int txPort2Port = reg.read(TX_PORT2PORT_DESKEW) & TX_PORT2PORT_DESKEW_VAL;
    int peBitShift = reg.read(peBitShiftRegAddr);
    int rxT0OffsetPe  = reg.read(RX_T0_OFFSET_PE);
    int txT0OffsetPe  = reg.read(TX_T0_OFFSET_PE);
    int rxPhase  = reg.read(PE_RX_PHASE) & PE_RX_PHASE_VAL;
    int txPhase  = reg.read(PE_TX_PHASE) & PE_TX_PHASE_VAL;

    std::cout<<" Slot ="<< slot<<"chan   ="<<chan <<" Setting "<<peBitShiftRegName <<" from "<<val<< " to "<<newVal<<" and Setting T0_OFFSET_CM to "<< t0OffVal<<" and Setting RX_T0_OFFSET_CM to "<< rxT0OffVal;
    std::cout << "     PE_RX_PHASE  = "<< rxPhase << "  PE_TX_PHASE  = "<< txPhase << "  RX_PE_CLK_DLY_ADJ ="<<valRxPeClk<< " TX_PE_CLK_DLY_ADJ ="<<valTxPeClk<<"  TX_CLK_DIV_OS ="<<txclkdivOs<<"  RX_CLK_DIV_OS ="<<rxclkdivOs<<" RX_PORT2PORT_DESKEW  ="<<rxPort2Port<<" TX_PORT2PORT_DESKEW  ="<<txPort2Port<<" "<<std::hex<<peBitShiftRegName<<" =0x"<<peBitShift<<" RX_T0_OFFSET_PE  =0x"<<rxT0OffsetPe<<" TX_T0_OFFSET_PE  =0x"<<txT0OffsetPe<<std::dec<<endl;

  }

  // loop on all ATX resources
  Core::Resource allClocksRsrcs("MP1_CLOCK"); //"10,22..82, 11,23..83"
  allClocksRsrcs &=rsrc;
  for (PortRsrcIter portItr(allClocksRsrcs); !portItr.atEnd(); ++portItr) {
    // port=portItr.getInstrRelativeId();
    int slot    = portItr.getSlotId();
    Core::RsrcItemIter rItr(*portItr);
    int chan  = rItr.getInstrRelativeId();
    reg.setResource(*rItr);
    int val = reg.read(peBitShiftRegAddr) & PE_RX_BIT_SHIFT_VAL;
    int newVal=val-_BitShiftDelta;
    if (newVal<0) newVal=0;
    reg.write(peBitShiftRegAddr, newVal);
    int rxT0OffVal =_RxT0offsetCm;
    reg.write(RX_T0_OFFSET_CM, rxT0OffVal);
    int t0OffVal =_T0offsetCm;
    reg.write(T0_OFFSET_CM, t0OffVal);
    int valTxPeClk = reg.read(TX_PE_CLK_DLY_ADJ)&TX_PE_CLK_DLY_ADJ_VAL;
    int valRxPeClk = reg.read(RX_PE_CLK_DLY_ADJ)&RX_PE_CLK_DLY_ADJ_VAL;
    int rxclkdivOs = reg.read(RX_CLK_DIV_OS)&RX_CLK_DIV_OS_VAL;
    int txclkdivOs = reg.read(TX_CLK_DIV_OS)&TX_CLK_DIV_OS_VAL;
    int rxPort2Port = reg.read(RX_PORT2PORT_DESKEW) & RX_PORT2PORT_DESKEW_VAL;
    int txPort2Port = reg.read(TX_PORT2PORT_DESKEW) & TX_PORT2PORT_DESKEW_VAL;
    int peBitShift = reg.read(peBitShiftRegAddr);
    int rxT0OffsetPe  = reg.read(RX_T0_OFFSET_PE)  ;
    int txT0OffsetPe  = reg.read(TX_T0_OFFSET_PE)  ;
    int rxPhase  = reg.read(PE_RX_PHASE) & PE_RX_PHASE_VAL;
    int txPhase  = reg.read(PE_TX_PHASE) & PE_TX_PHASE_VAL;

    std::cout<<" Slot ="<< slot<<" chan   ="<<chan <<" ATX Setting "<<peBitShiftRegName <<" from "<<val<< " to "<<newVal<<" and Setting T0_OFFSET_CM to "<< t0OffVal<<" and Setting RX_T0_OFFSET_CM to "<< rxT0OffVal;
    std::cout << "     PE_RX_PHASE  = " << rxPhase << "  PE_TX_PHASE  ="<< txPhase << "  RX_PE_CLK_DLY_ADJ ="<<valRxPeClk<< " TX_PE_CLK_DLY_ADJ ="<<valTxPeClk<<"  TX_CLK_DIV_OS ="<<txclkdivOs<<"  RX_CLK_DIV_OS ="<<rxclkdivOs<<" RX_PORT2PORT_DESKEW  ="<<rxPort2Port<<" TX_PORT2PORT_DESKEW  ="<<txPort2Port<<" "<<std::hex<<peBitShiftRegName<<"  =0x"<<peBitShift<<" RX_T0_OFFSET_PE  =0x"<<rxT0OffsetPe<<" TX_T0_OFFSET_PE  =0x"<<txT0OffsetPe<<std::dec<<endl;

  }

  // Zero the following timing registers.
  for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
    reg.setResource(hwc.getResource());

    // These are per-port
    reg.write(TX_PORT2PORT_DESKEW, 0);
    reg.write(TX_T0_OFFSET_PE, 0);
    reg.write(RX_PORT2PORT_DESKEW, 0);
    reg.write(RX_T0_OFFSET_PE, 0);

    // These are global
    reg.write(STARTUP_DLY, 0);
    reg.write(ST_LAT_DLY, 0);
    reg.write(T0_OFFSET_CM, 0);
    reg.write(RX_T0_OFFSET_CM, 0);
  }

  if (!isTx){
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {

      int chan = rItr.getInstrRelativeId();
      int slot =  rItr.getSlotId();
      if ((chan!=81)&&(chan!=69))
        continue;
      reg.setResource(*rItr);

      int txPhase  = reg.read(PE_TX_PHASE) & PE_TX_PHASE_VAL;

      int val = reg.read(peBitShiftRegAddr) & PE_RX_BIT_SHIFT_VAL;
      int newVal=val-_BitShiftDelta;
      if (newVal<0) newVal=0;

      reg.write(peBitShiftRegAddr, newVal);

      std::cout<<" Slot ="<< slot<<" chan   ="<<chan <<" ch69/81 Setting "<<std::hex<<peBitShiftRegName <<" from 0x"<<val<< " to 0x"<<newVal<< "  PE_TX_PHASE  = 0x"<< txPhase<<std::dec<<endl;

        }
  } //if (!isTx){

}



// Get the Characterization parameter and limits from the xml file.
// also get the slot info
void MPT_TimingChar::initTest(const utl_IPinML& iPins)
{
  bool n;

  if (DiagSupportLib::GetCharParameter("TestRx", n ))
    _TestRx = (n == true);
  else
    _TestRx = false;

  if (DiagSupportLib::GetCharParameter("TestTx", n ))
    _TestTx = (n == true);
  else
    _TestTx = false;


  if (DiagSupportLib::GetCharParameter("CharDebug", n ))
    debugEnable = (n == true);
  else
    debugEnable = false;

  unsigned int debugBits;
  if (DiagSupportLib::GetCharParameter("CharDebugBits", debugBits))
    DEBUG_BITS = debugBits;
  else
    DEBUG_BITS = 0;

  unsigned int exp=0;//

  if (debugPrint())
    std::cout<<"\n _TestRx = "<<_TestRx<<" _TestTx = "<<_TestTx<<std::endl;

	int zz=0;
  if (DiagSupportLib::GetCharParameter("BitShiftDelta", zz))
    _BitShiftDelta= zz;
  if (debugPrint())
    std::cout<<"_BitShiftDelta = "<<_BitShiftDelta<<std::endl;

  if (DiagSupportLib::GetCharParameter("Port2PortLoSearch", exp))
    _port2PortLoSearch=  exp;
  if (debugPrint())
    std::cout<<"_port2PortLoSearch = "<<_port2PortLoSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("Port2PortHiSearch", exp))
    _port2PortHiSearch= exp;
   if (debugPrint())
    std::cout<<"_port2PortHiSearch = "<<_port2PortHiSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("Port2PortStepSize", exp))
    _port2PortStepSize= exp;
   if (debugPrint())
    std::cout<<"_port2PortStepSize = "<<_port2PortStepSize<<std::endl;

  if (DiagSupportLib::GetCharParameter("ClkDivOsLoSearch", exp))
    _ClkDivOsLoSearch=  exp;
  if (debugPrint())
    std::cout<<"_ClkDivOsLoSearch = "<<_ClkDivOsLoSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("ClkDivOsHiSearch", exp))
    _ClkDivOsHiSearch= exp;
   if (debugPrint())
    std::cout<<"_ClkDivOsHiSearch = "<<_ClkDivOsHiSearch<<std::endl;

   if (DiagSupportLib::GetCharParameter("ClkDivOsStepSize", exp))
    _ClkDivOsStepSize= exp;
   if (debugPrint())
    std::cout<<"_ClkDivOsStepSize = "<<_ClkDivOsStepSize<<std::endl;

   if (DiagSupportLib::GetCharParameter("T0offsetCm", exp))
    _T0offsetCm= exp;
   if (debugPrint())
    std::cout<<"_T0offsetCm = "<<_T0offsetCm<<std::endl;

   if (DiagSupportLib::GetCharParameter("RxT0offsetCm", exp))
    _RxT0offsetCm= exp;
   if (debugPrint())
    std::cout<<"_RxT0offsetCm = "<<_RxT0offsetCm<<std::endl;

  DiagSupportLib::GetTaskLimits("Port2PortLimit", exp, _port2PortMin, _port2PortMax, 0, 0, 0);
  if (debugPrint())
    std::cout<<"Port2Port exp = "<<exp<<" _port2PortMin  = "<<_port2PortMin<<" _port2PortMax  = "<<_port2PortMax<<std::endl;

  DiagSupportLib::GetTaskLimits("ClkDivOsLimit", exp, _ClkDivOsMin, _ClkDivOsMax, 0, 0, 0);
  if (debugPrint())
    std::cout<<"ClkDivOs exp = "<<exp<<" _ClkDivOsMin  = "<<_ClkDivOsMin<<" _ClkDivOsMax  = "<<_ClkDivOsMax<<std::endl;

  unsigned int tmpInt;

   if (DiagSupportLib::GetCharParameter("FrequencySelect", tmpInt))
       _FreqSel = tmpInt;
   else
       _FreqSel = 0;  //default to 533MHz

  if (debugPrint())
    std::cout<<"Frequency select = " << _FreqSel << std::endl;
}


MPT_TimingChar::MPT_TimingChar()
{
    _charNoVal = -100.0;
    _pFailCnt =32;
};


void MPT_TimingChar::getSimVals(int simArr1[], int maxIdx, int chNum)
{
  for (int i=0; i<maxIdx;i++){
    simArr1[i]=_pFailCnt;

    if ((i>=(maxIdx/4)+4)&&(i<((maxIdx/2)+(chNum&0xf))))
      simArr1[i]=(_pFailCnt/2)+4;

    if (i==(maxIdx/2)+(chNum&0xf))
      simArr1[i]=(_pFailCnt/2);

    if (i>(maxIdx/2)+(chNum&0xf))
      simArr1[i]=(_pFailCnt/2)-4;
    if (i>=(maxIdx/2)+(chNum&0xf)+4)
      simArr1[i]=0;
  }

#if 0
  if (chNum>1)
    return;
  cout  <<" maxIdx"<<maxIdx<<" simArr= "<<endl;
  for (int jj=((maxIdx/4)-4); jj<(maxIdx-(maxIdx/4));jj++){
    if (simArr1[jj] == (_pFailCnt/2)) {cout <<endl; cout <<"simArr["<<jj<<"]="<<simArr1[jj]; cout <<endl;}
    cout <<simArr1[jj]<<", ";
  }
  cout <<endl;
#endif

}

int MPT_TimingChar::locateEdgeLinear(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc, utl_IPinML iPins,
                                     int lowEnd, int highEnd, int RegAddr, int RegValOffset, int RegVal_we, bool &status, int testId, int simArr[], bool isTx)
{
  int clkDly=0;
  short unsigned int detectorCount = 0;

  int   stepSize=_port2PortStepSize;

  if(debugPrint())
    status = DCV::GenericDlog::DLog(testId, "starting search", clkDly,
                                    lowEnd, highEnd, U_INT, "", slot, chan);


   // Perform linear search to find 50% edge position

  const  int MaxLinearSearch = highEnd/stepSize; // the area that the linear search will cover
  int detectedCountArr[MaxLinearSearch];
  int  startSearch =lowEnd ;
  int  stopSearch = highEnd;

  if (startSearch<0)
    startSearch=0;

  if (stopSearch<0)
   stopSearch =0;

  int searchStep = 0;

    if(debugPrint())
        cout<<" startSearch = "<< startSearch<<" stopSearch  = "<<stopSearch<<" stepSize  = "<< stepSize <<endl;

  for(int position = startSearch; position < stopSearch; position+=stepSize) {

    clkDly = position; /*offset*/

    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter slotItr(allPinsRsrc); !slotItr.atEnd(); ++slotItr) {
		//int slot = (*slotItr).GetSlotId();
		Core::Resource slotRsrc(*slotItr);
		Core::HWContext::ResourcePusher pushit(hwc, slotRsrc);
		reg.setResource(hwc.getResource());
		int dat = ((clkDly<< RegValOffset)|RegVal_we);
		reg.write(RegAddr, dat);
#if 0
		cout << "Set reg 0x" << std::hex << RegAddr << " to value " << std::dec
			<< dat << " for resource " << hwc.getResource() << endl;
#endif
	}

    if (!simMode){
      if((debugPrint()& 0x2)==0x2)
        status = DCV::GenericDlog::DLog(testId, "before start", clkDly,
                                        lowEnd, highEnd, U_INT, "", slot, chan);

      loader->start("mySeq1", hwc, 1.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);

      if((debugPrint()& 0x2)==0x2)
        status = DCV::GenericDlog::DLog(testId, "After start", clkDly,
                                        lowEnd, highEnd, U_INT, "", slot, chan);

      Cosmos::MicroSecDelay::wait(_pFailCnt+20);   //Number of counts times the period 1.02uS

      detectorCount=reg.read(PFC_FAIL_CNT);

      if (detectorCount>_pFailCnt) // this should never happen
        cout<<"*****************#######**** counterVal exeeds limits ="<< detectorCount<<endl;
    }
    else
      detectorCount = simArr[clkDly];

    detectedCountArr[searchStep] = detectorCount;

       if(debugPrint()){
         // if (chan==10){
        cout<<"detectedCountArr["<<searchStep<<"] ="<<detectedCountArr[searchStep] <<" position  = "<< position
            <<" clkDly = "<<clkDly <<std::hex<<" clkDly =0x"<<clkDly<<std::dec <<endl;
        if((debugPrint()& 0x2)==0x2)
          DCV::GenericDlog::DLog(12349, "locateEdgeLinear:: in linear search", detectorCount ,
                                 0 , _pFailCnt, U_INT, "", slot, chan); // used to pause
      }
    searchStep++;
  }

  // Shmoo it on one line
     if(debugPrint()){
       cout<<"slot"<<slot<<" chan "<<setw(3)<<chan<<" Shmoo = ";
       for (int idx =0; idx<MaxLinearSearch; idx++){
         cout<<setw(3);
         if (detectedCountArr[idx]==0)
           cout<<"-";
         else
           cout<<detectedCountArr[idx];
       }
       cout<<endl;
     }

   int midpoint=-1 ;
   // Find latest position where every sample was one

   if (isTx){
     int latestOne = 0, earliestZero=0;
     for(latestOne = 0; latestOne < searchStep; latestOne++) {
       //cout <<" Find Latest One  ="<<latestOne <<" detectedCountArr ="<< detectedCountArr[latestOne]<<endl;

       if(detectedCountArr[latestOne] < (_pFailCnt-5)) {
         break;
       }
     }
     latestOne*=stepSize;
     latestOne -= 1;
     DCV::GenericDlog::DLog(testId+10, "Latest One", latestOne,
                            0 , highEnd, U_INT, "", slot, chan);


     // Find earliest position where every sample was zero
     for(earliestZero = searchStep - 1; earliestZero >= 0; earliestZero--) {
       //cout <<" Find earliestZero  ="<<earliestZero <<" detectedCountArr ="<< detectedCountArr[latestOne]<<endl;
       if(detectedCountArr[earliestZero] > 5) {
         break;
       }
     }
     earliestZero *=stepSize;
     earliestZero += 1;
     DCV::GenericDlog::DLog(testId+20, "Earliest Zero", earliestZero,
                            0, highEnd, U_INT, "", slot, chan);

   midpoint = (int) (((latestOne + earliestZero) / 2.0) +0.5);
   }
   else{
     int latestZero = 0, earliestOne=0;
     for(latestZero = 0; latestZero < searchStep; latestZero++) {
       //cout <<" Find Latest Zero  ="<<latestZero <<" detectedCountArr ="<< detectedCountArr[latestZero]<<endl;

       if(detectedCountArr[latestZero] > (5)) {
         break;
       }
     }
     latestZero*=stepSize;
     latestZero -= 1;
     DCV::GenericDlog::DLog(testId+10, "Latest Zero", latestZero,
                            0 , highEnd, U_INT, "", slot, chan);

     // Find earliest position where every sample was One
     for(earliestOne = searchStep - 1; earliestOne >= 0; earliestOne--) {
       //cout <<" Find earliestOne  ="<<earliestOne <<" detectedCountArr ="<< detectedCountArr[earliestOne]<<endl;
       if(detectedCountArr[earliestOne] < (_pFailCnt-5)) {
         break;
       }
     }
     earliestOne *=stepSize;
     earliestOne += 1;
     DCV::GenericDlog::DLog(testId+20, "Earliest One", earliestOne,
                            0, highEnd, U_INT, "", slot, chan);

     midpoint = (int) (((latestZero + earliestOne) / 2.0) +0.5);
   }

  return midpoint ;
}

int MPT_TimingChar::locateEdgeLinearTxRx(int slot,  int port, int chan, LTXC::Core::Register & reg, LTXC::Core::HWContext & hwc,
                                      int lowEnd, int highEnd, int RegAddr, int RegValOffset, int RegVal_we, int RegAddr2,
                                         bool &status, int testId, int readRxT0_Val, int detectedCountArr[],int MaxLinearSearch, int simArr[])
{
  int clkDly=0;
  short unsigned int detectorCount = 0;
  int   stepSize=_ClkDivOsStepSize;

  if(debugPrint())
    status = DCV::GenericDlog::DLog(testId, "starting search", clkDly,
                                    lowEnd, highEnd, U_INT, "", slot, chan);


  // Perform linear search to find 50% edge position

  int  startSearch =lowEnd ;
  int  stopSearch = highEnd;

  _pFailCnt =32;

  if (startSearch<0)
    startSearch=0;

  if (stopSearch<0)
   stopSearch =0;

  int searchStep = 0;
  int val_T0Offset =readRxT0_Val; // initial value of X_T0_OFFSET_PE

  if(debugPrint())
    cout<<" startSearch = "<< startSearch<<" stopSearch  = "<<stopSearch<<" stepSize  = "<< stepSize<<" val_T0Offset   = "<<val_T0Offset  <<endl;

  for(int position = startSearch; position < stopSearch; position+=stepSize) {

    clkDly = position; /*offset*/

    reg.setResource(hwc.getResource());
    reg.write(RegAddr, ( clkDly<< RegValOffset)|RegVal_we);

    val_T0Offset = readRxT0_Val+ (clkDly*4);
    if (val_T0Offset>0x1fff)
        cout<<"*******************val_T0Offset>0x1fff*********   detectedCountArr"<<searchStep<<"] ="<<detectedCountArr[searchStep] <<" position  = "<< position
            <<"; val_T0Offset  = "<<val_T0Offset <<std::hex<<"; val_T0Offset  =0x"<<val_T0Offset<<std::dec <<"; clkDly = "<<clkDly <<std::hex<<"; clkDly =0x"<<clkDly<<std::dec <<endl;


    reg.write(RegAddr2, val_T0Offset);

    if (!simMode){
      if((debugPrint()& 0x2)==0x2)
        status = DCV::GenericDlog::DLog(testId, "before start", clkDly,
                                        lowEnd, highEnd, U_INT, "", slot, chan);

      loader->start("mySeq1", hwc, 1.0/*0=Don't wait for pattern to finish*/, true /*doStartBurst*/);

      if((debugPrint()& 0x2)==0x2)
        status = DCV::GenericDlog::DLog(testId, "After start", clkDly,
                                        lowEnd, highEnd, U_INT, "", slot, chan);

      Cosmos::MicroSecDelay::wait(_pFailCnt+20);   //Number of counts times the period 1.02uS

      detectorCount=reg.read(PFC_FAIL_CNT);

      if (detectorCount>_pFailCnt) // this should never happen
        cout<<"*****************#######**** counterVal exeeds limits ="<< detectorCount<<endl;
    }
    else
      detectorCount = simArr[clkDly];

    detectedCountArr[searchStep] = detectorCount;

      if(debugPrint()){
        cout<<"detectedCountArr"<<searchStep<<"] ="<<detectedCountArr[searchStep] <<" position  = "<< position
            <<"; val_T0Offset  = "<<val_T0Offset <<std::hex<<"; val_T0Offset  =0x"<<val_T0Offset<<std::dec <<"; clkDly = "<<clkDly <<std::hex<<"; clkDly =0x"<<clkDly<<std::dec <<endl;
        if((debugPrint()& 0x2)==0x2)
          DCV::GenericDlog::DLog(12349, "locateEdgeLinear:: in linear search", detectorCount ,
                                 0 , _pFailCnt, U_INT, "", slot, port); // used to pause
         }

    searchStep++;
  }

  // Shmoo it on one line
  cout<<"slot"<<slot<<" chan "<<setw(3)<<chan<<" Shmoo = ";
  for (int idx =0; idx<MaxLinearSearch; idx++){
    cout<<setw(3);
    if (detectedCountArr[idx]==0)
      cout<<"-";
    else
      cout<<detectedCountArr[idx];
  }
  cout<<endl;
  int rdAddr = reg.read(RegAddr);
  int rdAddr2 =  reg.read(RegAddr2);
  int rx_T0_OffsetPE =  reg.read(RX_T0_OFFSET_PE);
  int tx_T0_OffsetPE =  reg.read(TX_T0_OFFSET_PE);
  if(debugPrint())
    cout<<std::dec<< " initial Val for T0_OFFSET_PE = "<< readRxT0_Val <<" rx_T0_OffsetPE   ="<<rx_T0_OffsetPE <<" tx_T0_OffsetPE ="<< tx_T0_OffsetPE <<" ClkDivOsRegAddr ="<<rdAddr  <<" T0offsetRegAddr ="<< rdAddr2 <<std::dec <<endl;

  return 0 ;
}

// find the center of the eye
LTXC::DCVAPI::DiagStatus MPT_TimingChar::doport2Port(utl_IPinML& iPins, int testId, CalPerPin calPerPin[], CalPerPort calPerPort[], bool isTx)
{
  char dlogMsg[128];

  unsigned int T0offsetRegAddr=RX_T0_OFFSET_PE;
  string T0offsetRegName = "RX_T0_OFFSET_PE";

  if (!isTx){
    T0offsetRegAddr=TX_T0_OFFSET_PE;
    T0offsetRegName = "TX_T0_OFFSET_PE";
  }

  int chNum, slot, port;
  bool statusOK=true;
  // int prevPort=-1;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc;

  //Loop on every pin and find the 50% fail density (as close as possible)
  int prevPorttxAtx=-1, porttxAtx=0;
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    bool status=true;
    chNum= (*pinIter).GetBoardChannel();
    int maxIdx =_port2PortHiSearch;

    int simArr1[maxIdx];
    getSimVals(simArr1, maxIdx, (chNum)); // get a sim value per Channel

    slot = (*pinIter).GetBoardSlot();
    port=chNum/12;

    porttxAtx=port*2;
    //TODO:
    if (checkifchAtx (chNum))
      porttxAtx+=1;

    if ((chNum == 68) || (chNum == 69))
      porttxAtx = 14;
    else if ((chNum == 80) || (chNum == 81))
      porttxAtx = 15;

    Core::Resource rsrc((*pinIter).GetTesterBusResourceItem());

    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    reg.setResource(hwc.getResource());
      calPerPin[chNum].val = locateEdgeLinear(slot, port, chNum, reg, hwc, iPins, _port2PortLoSearch , _port2PortHiSearch,
                                        T0offsetRegAddr, RX_T0_OFFSET_PE_VAL_OFFSET, 0 /*write protect*/,
                                              status, testId, simArr1,isTx);
      snprintf(dlogMsg, sizeof(dlogMsg), "fail cnt edge found. %s", T0offsetRegName.c_str());
      status&= DCV::GenericDlog::DLog((testId+100), dlogMsg,  calPerPin[chNum].val,
                                     _port2PortMin , _port2PortMax, U_INT, "", slot, chNum);

      calPerPin[chNum].isPass=status; // keep track of the pass/fail per pin
     //      initialize to the first value
      // if it is passing find the smallest one.
      if (calPerPin[chNum].isPass){ // only if pass
        if (prevPorttxAtx !=porttxAtx){
         calPerPort[porttxAtx].val = calPerPin[chNum].val;
          calPerPort[porttxAtx].isPass = calPerPin[chNum].isPass;
          prevPorttxAtx=porttxAtx;
          //std::cout <<  "prevPorttxAtx=porttxAtx =" <<porttxAtx<<" Slot ="<< slot<<" chan = "<<chNum <<endl;
        }

        if (calPerPort[porttxAtx].val > calPerPin[chNum].val){ // check if we have a smaller value and save it.
          calPerPort[porttxAtx].val = calPerPin[chNum].val;
          calPerPort[porttxAtx].isPass = calPerPin[chNum].isPass;
          //std::cout <<  "calPerPort[porttxAtx].val = "<<  calPerPort[porttxAtx].val <<" calPerPin[chNum].val =" <<calPerPin[chNum].val<<" porttxAtx ="<<porttxAtx <<endl;
        }
      }
  }

  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);
}// doport2Port()

LTXC::DCVAPI::DiagStatus MPT_TimingChar::doCheckRx(utl_IPinML& iPins, int testId, CalPerPin calPerPin[], CalPerPort calPerPort[], int t0OffsetCalVals[], int Txt0OffsetCalVals[], bool isTx)
{
  char dlogMsg[128];

  unsigned int ClkDivOsRegAddr=TX_CLK_DIV_OS;
  string ClkDivOsRegName = "TX_CLK_DIV_OS";
  unsigned int T0offsetRegAddr=RX_T0_OFFSET_PE;
  string T0offsetRegName = "RX_T0_OFFSET_PE";

  if (!isTx){
    ClkDivOsRegAddr=RX_CLK_DIV_OS;
    ClkDivOsRegName = "RX_CLK_DIV_OS";
    T0offsetRegAddr=TX_T0_OFFSET_PE;
    T0offsetRegName = "TX_T0_OFFSET_PE";
  }

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());

  int prevPorttxAtx=-1,porttxAtx=0;
  int MaxLinearSearch=_ClkDivOsHiSearch/_ClkDivOsStepSize;
  int const MaxPortTxAtx=   (MAX_PORT_PER_BOARD_MP1*2)+2;
  int detectedCountArr[MaxLinearSearch];
  int detectedCountArrAllpins[MaxPortTxAtx][MaxLinearSearch];
  int detectedCountArrNumOfPinsUsed[MaxPortTxAtx];

  for (int elem=0; elem<MaxLinearSearch; elem++){
    detectedCountArr[elem]=0;
    for (int ch=0; ch<MaxPortTxAtx; ch++){
      detectedCountArrAllpins[ch][elem] = 0;
    }
  }
  for (int ch=0; ch<MaxPortTxAtx; ch++){
    detectedCountArrNumOfPinsUsed[ch] = 0;
  }

  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    Core::Resource rsrc((*pinIter).GetTesterBusResourceItem());
    int chNum= (*pinIter).GetBoardChannel();
    int slot = (*pinIter).GetBoardSlot();
    int  port=chNum/12;
    bool status=true;

     porttxAtx=port*2;
    //TODO:
    if (checkifchAtx (chNum))
      porttxAtx+=1;

    int maxIdx =_ClkDivOsHiSearch;

    int simArr1[maxIdx];
    getSimVals(simArr1, maxIdx, (chNum)); // get a sim value per Channel

    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    //There are a special pins that are different on ports 5 and 6
    if (chNum==69 )
      porttxAtx=14;
    else if (chNum==81 )
      porttxAtx=15;

    int readT0_Val =t0OffsetCalVals[porttxAtx];

    /*
      if ((chNum==10)){
      cout <<"  RX_T0_OFFSET_PE  "<<readT0_Val;
      for (int i=0; i<14; i++)
        cout <<" "<<i<<" =   "<<t0OffsetCalVals[i];

      cout <<endl;
    }
    */

    calPerPin[chNum].val = locateEdgeLinearTxRx(slot, port, chNum, reg, hwc, _ClkDivOsLoSearch, _ClkDivOsHiSearch,
                                                ClkDivOsRegAddr, TX_CLK_DIV_OS_VAL_OFFSET, 0 /*write protect*/,T0offsetRegAddr,
                                                status, testId, readT0_Val, detectedCountArr, MaxLinearSearch, simArr1);


    for (int elem=0; elem<MaxLinearSearch; elem++){
      detectedCountArrAllpins[porttxAtx][elem]+= detectedCountArr[elem];
    }
    detectedCountArrNumOfPinsUsed[porttxAtx]+=1;


      if((debugPrint()& 0x2)==0x2) {
        snprintf(dlogMsg, sizeof(dlogMsg), "check %s", ClkDivOsRegName.c_str());
        status&= DCV::GenericDlog::DLog((testId+100), dlogMsg,  calPerPin[chNum].val,
                                     _port2PortMin , _port2PortMax, U_INT, "", slot, chNum);
      }

      calPerPin[chNum].isPass=status; // keep track of the pass/fail per pin

  }
  prevPorttxAtx=-1;
  int numOfChCombined=0;
  string portSection;
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    //  for (PortRsrcIter portItr(rsrcs); !portItr.atEnd(); ++portItr) {
   Core::Resource rsrc((*pinIter).GetTesterBusResourceItem());
    int chNum= (*pinIter).GetBoardChannel();
    int  port=chNum/12;
    ++numOfChCombined;
    porttxAtx=port*2;
    //TODO:
    if  (checkifchAtx (chNum)){
      porttxAtx+=1;
      portSection="_B";
    }
    else
      portSection="_A";

    //if it is an TX there are a special pins that are different on ports 5 and 6
    if (isTx){
      if (chNum==69 ){
        porttxAtx=14;
        portSection="_C";
      }
      if (chNum==81 ){
        porttxAtx=15;
        portSection="_C";
      }
    }

    if (prevPorttxAtx !=porttxAtx){
      bool latestZeroRpt = false, earliestAllFailRpt=false; // only report once
       bool latestAllFail = false;

      cout<<"Common port "<<port<<portSection<<" Shmoo = ";
      for (int elem=0; elem<MaxLinearSearch; elem++){
        if ((detectedCountArrAllpins[porttxAtx][elem]>0) && !latestZeroRpt){
          cout<<"["<<setw(2)<<elem<<"]";
          latestZeroRpt=true;
        }
        if ((detectedCountArrAllpins[porttxAtx][elem]==(detectedCountArrNumOfPinsUsed[porttxAtx]*_pFailCnt)) && (!earliestAllFailRpt)){
          cout<<"{"<<setw(2)<<elem<<"}";
          earliestAllFailRpt=true;
        }
        if (((detectedCountArrAllpins[porttxAtx][elem]<(detectedCountArrNumOfPinsUsed[porttxAtx]*_pFailCnt)) && (!latestAllFail))&&(earliestAllFailRpt)){
          cout<<"("<<setw(2)<<elem<<")";
          latestAllFail=true;
        }
        cout<<setw(4);
        if (detectedCountArrAllpins[porttxAtx][elem]==0)
          cout<<"-";
        else
          cout<<detectedCountArrAllpins[porttxAtx][elem];
      }
      cout<<endl;
      prevPorttxAtx=porttxAtx;
      numOfChCombined=0;
    }
  }

    return (DCVAPI::DIAGSTATUS_FAIL);
}// doCheckRx()

// routine to align tx to rx.
LTXC::DCVAPI::DiagStatus MPT_TimingChar::port2Port(utl_IPinML& iPins, int t0OffsetCalVals[] ,int testId, bool isTx)
{
  char dlogMsg[128];
  CalPerPin calPerPin[MAX_CHANNELS_PER_BOARD_MP1];
  int const MaxPortTxAtx=   (MAX_PORT_PER_BOARD_MP1*2)+2;
  CalPerPort calPerPort[MaxPortTxAtx];

  for (int i=0; i<MaxPortTxAtx; i++){
    calPerPort[i].val = 0x0;
    calPerPort[i].isPass = false;
  }
  if (isTx)
    snprintf(dlogMsg, sizeof(dlogMsg), "Align Tx to Rx using RX_T0_OFFSET_PE");
  else
    snprintf(dlogMsg, sizeof(dlogMsg), "Align Tx to Rx using TX_T0_OFFSET_PE");


  DCV::GenericDlog::DLogSubtitle(dlogMsg);
  bool statusOK=true;


  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  //  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
  Core::Resource firstRsrc =rsrcs.getFirstResourceItem();
  //int slot = firstRsrc.getSlotId();
  // initialize the arrays:
  for (int i=0; i<MAX_CHANNELS_PER_BOARD_MP1; i++){
    calPerPin[i].val = 0;
    calPerPin[i].isPass = false;
  }

  for (int i=0; i<MAX_PORT_PER_BOARD_MP1; i++){
    calPerPin[i].val = 0;
    calPerPin[i].isPass = false;
  }
  if(debugPrint())
    DCV::GenericDlog::DLog(0, "Before seqSetup and loader->load", 1,
                                    0, 2, U_INT, "", 13, 0);

  int addoffset = 800;

  //Do  pin2pin alignments
 //Load the patterns on all the MPT boards.
  std::string fileName;
  switch(_FreqSel)
  {
  case 0:
      fileName = GetPatternFilePath("/mpt","TimingChar533.pat");
      addoffset = 768;  //937.5pS
      printf("Running 533MHz pattern\n");
      break;
  case 1:
      fileName = GetPatternFilePath("mpt","TimingChar640.pat");
      addoffset = 640;  //781.25pS
      printf("Running 640MHz pattern\n");
      break;
  case 2:
      fileName = GetPatternFilePath("mpt","TimingChar800.pat");
      addoffset = 512;  //625pS
      printf("Running 800MHz pattern\n");
      break;
  case 3:
      fileName = GetPatternFilePath("mpt","TimingChar1066.pat");
      addoffset = 384;  //468.75pS
      printf("Running 1066MHz pattern\n");
      break;
  case 4:
      fileName = GetPatternFilePath("mpt","TimingChar582.pat");
      addoffset = 704;  //859.375pS
      printf("Running 582MHz pattern\n");
      break;
  case 5:
      fileName = GetPatternFilePath("mpt","TimingChar711.pat");
      addoffset = 576;  //703.125pS
      printf("Running 711MHz pattern\n");
      break;
  case 6:
      fileName = GetPatternFilePath("mpt","TimingChar914.pat");
      addoffset = 448;  //546.875pS
      printf("Running 914MHz pattern\n");
      break;
  default:
      fileName = GetPatternFilePath("mpt","TimingChar.pat");
  }

  if (!isTx)
    addoffset *= -1;

  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  SeqSetup(rsrcs);

  if(debugPrint())
    DCV::GenericDlog::DLog(0, "Before loader->load", 1,
                                    0, 2, U_INT, "", 13, 0);
  loader->load(fileName.c_str(), hwc, true);
  setupHwForTest(rsrcs, isTx);

  if(debugPrint())
     DCV::GenericDlog::DLog(0, "After loader->load and SetupHwForTest", 1,
                                    0, 2, U_INT, "", 13, 0);

    //step1 and 2
  doport2Port(iPins, testId,  calPerPin, calPerPort, isTx); // do it by moving the port2Port dly


  for (int i=0; i<MaxPortTxAtx; i++){
    t0OffsetCalVals[i]= calPerPort[i].val + addoffset;
    calPerPort[i].val = t0OffsetCalVals[i];
  }

  loader->abort(hwc);
  loader->unload(hwc);

  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);

}// port2Port()

// routine to calibrate pin to pin Skew.
LTXC::DCVAPI::DiagStatus MPT_TimingChar::checkRx(utl_IPinML& iPins, int t0OffsetCalVals[],  int testId, bool isTx)
{
  char dlogMsg[128];
  CalPerPin calPerPin[MAX_CHANNELS_PER_BOARD_MP1];
  int const MaxPortTxAtx=   (MAX_PORT_PER_BOARD_MP1*2)+2;
  CalPerPort calPerPort[MaxPortTxAtx];

  int Txt0OffsetCalVals[MaxPortTxAtx];
  for (int i=0; i<MaxPortTxAtx; i++)
    Txt0OffsetCalVals[i] = 0;

  //unsigned int clkDivOsRegAddr=TX_CLK_DIV_OS;
  string clkDivOsRegName = "TX_CLK_DIV_OS";
  unsigned int T0offsetRegAddr=RX_T0_OFFSET_PE;
  string T0offsetRegName = "RX_T0_OFFSET_PE";

  if (!isTx){
    //clkDivOsRegAddr=RX_CLK_DIV_OS;
    clkDivOsRegName = "RX_CLK_DIV_OS";
    T0offsetRegAddr=TX_T0_OFFSET_PE;
    T0offsetRegName = "TX_T0_OFFSET_PE";
  }


  snprintf(dlogMsg, sizeof(dlogMsg), "Check %s",clkDivOsRegName.c_str() );
  DCV::GenericDlog::DLogSubtitle(dlogMsg);
  bool statusOK=true;

  //  DCV::GenericDlog::DLog(testId, "starting checkRx", 0,
  //                   0, 1, U_INT, "", 13, 0);


  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
  Core::Resource firstRsrc =rsrcs.getFirstResourceItem();
  //int slot = firstRsrc.getSlotId();
  // initialize the arrays:
  for (int i=0; i<MAX_CHANNELS_PER_BOARD_MP1; i++){
    calPerPin[i].val = 0;
    calPerPin[i].isPass = false;
  }

  for (int i=0; i<MaxPortTxAtx; i++){
    calPerPort[i].val = 0x800;
    calPerPort[i].isPass = false;
  }

  int addoffset = 800;

  //Do TX pin2pin alignments
 //Load the patterns on all the MPT boards.
  std::string fileName;
  switch(_FreqSel)
  {
  case 0:
      fileName = GetPatternFilePath("mpt","TimingCharTgl533.pat");
      printf("Running 533MHz toggle pattern\n");
      addoffset = 768;  //937.5pS
      break;
  case 1:
      fileName = GetPatternFilePath("mpt","TimingCharTgl640.pat");
      printf("Running 640MHz toggle pattern\n");
      addoffset = 640;  //781.25pS
      break;
  case 2:
      fileName = GetPatternFilePath("mpt","TimingCharTgl800.pat");
      printf("Running 800MHz toggle pattern\n");
      addoffset = 512;  //625pS
      break;
  case 3:
      fileName = GetPatternFilePath("mpt","TimingCharTgl1066.pat");
      printf("Running 1066MHz toggle pattern\n");
      addoffset = 384;  //468.75pS
      break;
  case 4:
      fileName = GetPatternFilePath("mpt","TimingCharTgl582.pat");
      printf("Running 582MHz toggle pattern\n");
      addoffset = 704;  //859.375pS
      break;
  case 5:
      fileName = GetPatternFilePath("mpt","TimingCharTgl711.pat");
      printf("Running 711MHz toggle pattern\n");
      addoffset = 576;  //703.125pS
      break;
  case 6:
      fileName = GetPatternFilePath("mpt","TimingCharTgl914.pat");
      printf("Running 914MHz toggle pattern\n");
      addoffset = 448;  //546.875pS
      break;
  default:
      fileName = GetPatternFilePath("mpt","TimingCharTgl.pat");
  }
  if (!isTx)
    addoffset *= -1;

  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  SeqSetup(rsrcs);
  loader->load(fileName.c_str(), hwc, true);

  setupHwForTest(rsrcs,isTx);

  Core::Register &reg(hwc.getRegister());

  // loop on TX pins only
  int port=0;
  for (PortRsrcIter portItr(rsrcs); !portItr.atEnd(); ++portItr) {
    port=portItr.getInstrRelativeId();
    int slot    = portItr.getSlotId();
    Core::RsrcItemIter rItr(*portItr);
    int chan  = rItr.getInstrRelativeId();
    if (checkifchAtx(chan))
      continue;
    reg.setResource(*rItr);
    int porttxAtx=(port*2);
    int calVal= t0OffsetCalVals[porttxAtx];
    reg.write(T0offsetRegAddr, calVal);
    reg.setResource(*rItr);
    Txt0OffsetCalVals[porttxAtx]= reg.read(TX_T0_OFFSET_PE);

    // std::cout<<" Slot ="<< slot<<" Port ="<< port<<" Writing "<<T0offsetRegName<<" to HW (+800). "<<calVal <<endl;
    snprintf(dlogMsg, sizeof(dlogMsg), "Found the smallest pins and Wrote %s  to HW (%d)", T0offsetRegName.c_str(), addoffset);
    statusOK&= DCV::GenericDlog::DLog((testId+100), dlogMsg,  calVal,
                                      _port2PortMin ,( _port2PortMax +800), U_INT, "", slot, chan);
  }

  // loop on all ATX resources
  Core::Resource allClocksRsrcs("MP1_CLOCK"); //"10,22..82, 11,23..83"
  allClocksRsrcs &=rsrcs;
  for (PortRsrcIter portItr(allClocksRsrcs); !portItr.atEnd(); ++portItr) {
    ///  for (PortRsrcIter portItr(rsrcs); !portItr.atEnd(); ++portItr) {
    port=portItr.getInstrRelativeId();
    int slot    = portItr.getSlotId();
    Core::RsrcItemIter rItr(*portItr);
    int chan  = rItr.getInstrRelativeId();
    reg.setResource(*rItr);
    int porttxAtx=(port*2) +1;
    int calVal= t0OffsetCalVals[porttxAtx] ;
    reg.write(T0offsetRegAddr, calVal);
    reg.setResource(*rItr);
    Txt0OffsetCalVals[porttxAtx]= reg.read(TX_T0_OFFSET_PE);
    // std::cout<<" Slot ="<< slot<<" Port ="<< port<<" Writing RX_T0_OFFSET_PE to HW (+800). "<<calVal <<endl;
    snprintf(dlogMsg, sizeof(dlogMsg), "Found the smallest ATX pins and Wrote %s to HW (%d)", T0offsetRegName.c_str(), addoffset);
    statusOK&= DCV::GenericDlog::DLog((testId+100), dlogMsg,  calVal,
                                      _port2PortMin ,( _port2PortMax +800), U_INT, "", slot, chan);
  }

  for (Core::RsrcItemIter rItr(rsrcs); !rItr.atEnd(); ++rItr) {

    int chan = rItr.getInstrRelativeId();
    int slot =  rItr.getSlotId();

    reg.setResource(*rItr);
    int calVal= t0OffsetCalVals[14] ;
    if (chan==69)
      calVal= t0OffsetCalVals[14] ;
    else if (chan==81)
      calVal= t0OffsetCalVals[15] ;
    else
      continue;

    reg.write(T0offsetRegAddr, calVal);

//    snprintf(dlogMsg, sizeof(dlogMsg), "Found the smallest 69/81 pins and Wrote %s to HW (+800)", T0offsetRegName.c_str());
    snprintf(dlogMsg, sizeof(dlogMsg), "Found the smallest 69/81 pins and Wrote %s to HW (%d)", T0offsetRegName.c_str(), addoffset);
    statusOK&= DCV::GenericDlog::DLog((testId+100), dlogMsg,  calVal,
                                      _port2PortMin ,( _port2PortMax +800), U_INT, "", slot, chan);
  }

  //step1 and 2
  doCheckRx(iPins, testId,  calPerPin, calPerPort, t0OffsetCalVals, Txt0OffsetCalVals, isTx); // do it by moving the Rx and Tx dly

  loader->abort(hwc);
  loader->unload(hwc);

  if (statusOK)
    return (DCVAPI::DIAGSTATUS_PASS);
  else
    return (DCVAPI::DIAGSTATUS_FAIL);
}// check Rx()



DCVAPI::DiagStatus MPT_TimingChar::Execute(const utl_IPinML& iPins)
{
  using namespace UTL;

 PinML Modified_pinMl; //AllPins except pins 9,11,21,23,33,35,45,47,57,59,71,83
 //  We need to iterate over the IPinML to build a PinML
  for (utl_IPinMLIter pinIter (iPins.Begin()); !pinIter.End(); pinIter++){
    int chNum= (*pinIter).GetBoardChannel();
    PinM tempPinM(utl_PinMCast((*pinIter).GetPgid()));
    if (tempPinM.ValidPin()) {
      int modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
      int port =chNum/12;
      if ( modChan != 11){
        if (port<5) {
          if ( modChan != 9)
            Modified_pinMl += tempPinM;
        }//if (port<5)
        else
          Modified_pinMl += tempPinM; // ch 9 does exist on port 5 and 6
      }
    }
  }

  utl_IPinML  iPinsModified=UTL_GetInternalPinML(Modified_pinMl); //0,1,2,4,6,8,10,12,..

  GenericDlog::useRegistry(MPT_vrf_Registry);

  initTest(iPinsModified);

  if (_TestRx)
    GenericDlog::DLogTestTitle("TimingChar: Rx BitCell");
  else if (_TestTx)
    GenericDlog::DLogTestTitle("TimingChar: Tx BitCell");

  PinML  pins_Ml = UTL_GetPinMLFromPgid(iPinsModified.GetPgid());

  DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_PATTERN);

  DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_OFF);
  DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_HIGH);//sets the driver to the logic high level (Vih).

  DIGITAL.Connect(pins_Ml, DIGITAL_DCL_TO_DUT);


  Core::Resource rsrc(iPinsModified.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

  Core::Register &reg(hwc.getRegister());  //Used for register access
  //int slot =0;
  //Loop on all slots - setup clock divider
  for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
      //
      //Do basic setup of hardware
      //
      //slot = slotItr.getSlotId();

      Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
      reg.setResource(hwc.getResource());  //Set reg to current resource
			// Removed on advice of Mike Davis.  TODO:  confirm with Mike Bruno.
      //reg.write(CLKDIV_CTL, CLKDIV_CTL_VAR200_SYNC);  //Sync Tref
      //Setup loopback path
      reg.write(PE_CH_DA_PATH_CTL,
                PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE |
                PE_CH_DA_PATH_CTL_SEL_FD_DA_WE         | 0  |
                PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE        | 0
                );
      reg.write(PE_CH_EN_PATH_CTL,
                PE_CH_EN_PATH_CTL_SEL_FD_EN_WE         | 0  |
                PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE        | 0
                );

      // Compare A path ctl
      reg.write(PE_CH_CMP_PATH_CTL,
                PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE       | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG  |
                PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE       |
                PE_CH_CMP_PATH_CTL_SEL_CA_WE            | 0  |
                PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE        | 0  |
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

  int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;

  // Loop on slots selected and calibrate the following:
  //Port2Port TX and ATX, Pin2Pin, Enable and FEA

  PinGroupFilter filtGrpBy1(iPinsModified, 1 );
  SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
  for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ){
    // int slot = (*slotItr).first;
    utl_IPinML thisSlotIPinMl =((*slotItr).second);
    int const MaxPortTxAtx=   (MAX_PORT_PER_BOARD_MP1*2) +2;
    int t0OffsetCalVals[MaxPortTxAtx ];
    for (int i=0; i<MaxPortTxAtx; i++)
      t0OffsetCalVals[i] = 0;

    // this will align Tx to Rx (using the internal loopBack)

    if (_TestTx){
      calStatus |=   port2Port(thisSlotIPinMl, t0OffsetCalVals, 0, true); // testId  is from 0~10,000
      calStatus |=   checkRx(thisSlotIPinMl, t0OffsetCalVals, 0, true); // testId  is from 0~10,000
    }
    else if (_TestRx){
      calStatus |=   port2Port(thisSlotIPinMl, t0OffsetCalVals, 0, false); // testId  is from 0~10,000
      calStatus |=   checkRx(thisSlotIPinMl, t0OffsetCalVals, 0, false); // testId  is from 0~10,000
    }

  }


  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
  loader->abort(hwc);

  DIGITAL.SetDriveMode(pins_Ml, DIGITAL_DRV_MODE_OFF);
  DIGITAL.SetLoadMode(pins_Ml, DIGITAL_LD_MODE_VTT);
  DIGITAL.SetDriveState(pins_Ml, DIGITAL_DRV_STATE_OFF);
  DIGITAL.Disconnect(pins_Ml, DIGITAL_DCL_TO_DUT);


  if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
      ((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
    return (DCVAPI::DIAGSTATUS_FAIL);
  else
    return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_TimingChar::Execute

