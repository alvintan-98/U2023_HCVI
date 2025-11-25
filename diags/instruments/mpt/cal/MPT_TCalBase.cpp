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
// Author: Michael P. Bruno
// Module: MPT_TCalBase.cpp
// Created: December 17, 2012
// Description:
//             Base class defintion for MP1 instrument calibration
//
// History:
//            2012/12/17  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "MPT_TCalBase.h"

#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs

// These header files include various API's useful for diagnostics.

#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/resource/SlotRsrcIter.h"


#include "phx_mp1/MP1Globals.h"


#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access

using namespace LTXC;  //for Core

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace
{
    double const POW_LSB = (80000.0 / 16384.0);
    unsigned int const DDS_INST_PCR0 = (0x06 << DDS_INST_INST_OFFSET); // DDS Profile Control  Register 0
};

MPT_TCalBase::MPT_TCalBase()
{
   simMode = UTL::UTL_SYSTEMDIAG::IsSimulationMode();

   m_trefSrc = mptTrefSrc50;
   //Initialize register info map
   pvernRegs[mptVernDriveFD].vernReg  = PE_CH_DA_DLY;
   pvernRegs[mptVernDriveFD].vernMask = PE_CH_DA_DLY_D_FD;
   pvernRegs[mptVernDriveFD].vernWE   = PE_CH_DA_DLY_D_FD_WE;
   pvernRegs[mptVernDriveFD].vernShft = PE_CH_DA_DLY_D_FD_OFFSET;
   pvernRegs[mptVernDriveFD].LSB      = 2.5e-12;
   pvernRegs[mptVernDriveFD].testID   = 0;
   pvernRegs[mptVernDriveFD].vernName = "DA_FD";

   pvernRegs[mptVernDriveFEA].vernReg  = PE_CH_DA_DLY;
   pvernRegs[mptVernDriveFEA].vernMask = PE_CH_DA_DLY_D_FEA;
   pvernRegs[mptVernDriveFEA].vernWE   = PE_CH_DA_DLY_D_FEA_WE;
   pvernRegs[mptVernDriveFEA].vernShft = PE_CH_DA_DLY_D_FEA_OFFSET;
   pvernRegs[mptVernDriveFEA].LSB      = 10.0e-12;
   pvernRegs[mptVernDriveFEA].testID   = 10000;
   pvernRegs[mptVernDriveFEA].vernName = "DA_FEA";

   pvernRegs[mptVernEnableFD].vernReg  = PE_CH_EN_DLY;
   pvernRegs[mptVernEnableFD].vernMask = PE_CH_EN_DLY_EN_FD;
   pvernRegs[mptVernEnableFD].vernWE   = PE_CH_EN_DLY_EN_FD_WE;
   pvernRegs[mptVernEnableFD].vernShft = PE_CH_EN_DLY_EN_FD_OFFSET;
   pvernRegs[mptVernEnableFD].LSB      = 2.5e-12;
   pvernRegs[mptVernEnableFD].testID   = 20000;
   pvernRegs[mptVernEnableFD].vernName = "EN_FD";

   pvernRegs[mptVernEnableFEA].vernReg  = PE_CH_EN_DLY;
   pvernRegs[mptVernEnableFEA].vernMask = PE_CH_EN_DLY_EN_FEA;
   pvernRegs[mptVernEnableFEA].vernWE   = PE_CH_EN_DLY_EN_FEA_WE;
   pvernRegs[mptVernEnableFEA].vernShft = PE_CH_EN_DLY_EN_FEA_OFFSET;
   pvernRegs[mptVernEnableFEA].LSB      = 10.0e-12;
   pvernRegs[mptVernEnableFEA].testID   = 30000;
   pvernRegs[mptVernEnableFEA].vernName = "EN_FEA";

   pvernRegs[mptVernCompA_FD].vernReg  = PE_CH_CMP_DLY;
   pvernRegs[mptVernCompA_FD].vernMask = PE_CH_CMP_DLY_CA_FD;
   pvernRegs[mptVernCompA_FD].vernWE   = PE_CH_CMP_DLY_CA_FD_WE;
   pvernRegs[mptVernCompA_FD].vernShft = PE_CH_CMP_DLY_CA_FD_OFFSET;
   pvernRegs[mptVernCompA_FD].LSB      = 2.5e-12;
   pvernRegs[mptVernCompA_FD].testID   = 40000;
   pvernRegs[mptVernCompA_FD].vernName = "CPA_FD";

   pvernRegs[mptVernCompA_FEA].vernReg  = PE_CH_CMP_DLY;
   pvernRegs[mptVernCompA_FEA].vernMask = PE_CH_CMP_DLY_CA_FEA;
   pvernRegs[mptVernCompA_FEA].vernWE   = PE_CH_CMP_DLY_CA_FEA_WE;
   pvernRegs[mptVernCompA_FEA].vernShft = PE_CH_CMP_DLY_CA_FEA_OFFSET;
   pvernRegs[mptVernCompA_FEA].LSB      = 10.0e-12;
   pvernRegs[mptVernCompA_FEA].testID   = 50000;
   pvernRegs[mptVernCompA_FEA].vernName = "CPA_FEA";

};


// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
unsigned int MPT_TCalBase::debugPrint()
{
   // static causes local variable to be "set on first call".
   // After first call, change this variable in the debugger
   if (debugEnable)
   {
//      printf("DEBUG_BITS = 0x%X\n", DEBUG_BITS);
      return(DEBUG_BITS);
   }
   return(0);
}


//
//MPT_TCalBase::setMpatFailCntWind
//Set up the fail counter window for the MPAT FPGA
//
void MPT_TCalBase::setMpatFailCntWind(LTXC::Core::Register &reg, int windVal)
{
    signed int wrVal = PE_CAL_FAIL_CNT_BASE_CNT_WE | ((windVal << PE_CAL_FAIL_CNT_BASE_CNT_OFFSET) & PE_CAL_FAIL_CNT_BASE_CNT);
    reg.write(PE_CAL_FAIL_CNT, wrVal);
}


void MPT_TCalBase::setMpatFailCntPins(LTXC::Core::Register &reg, int measPins)
{
    signed int wrVal = (measPins & PE_CAL_CTL_CH_EN) | PE_CAL_CTL_CH_EN_WE;
    reg.write(PE_CAL_CTL, wrVal);
}

//
//MPT_TCalBase::startMpatFailCnt
//Enable / disable fail counter window for the MPAT FPGA for
//the current resource.
//
void MPT_TCalBase::startMpatFailCnt(LTXC::Core::Register &reg)
{
    reg.write(PE_CAL_FAIL_CNT, PE_CAL_FAIL_CNT_CNT_EN);
}


bool MPT_TCalBase::mpatFailCntDone(LTXC::Core::Register &reg)
{
   if (simMode)
   { return(true); }
   else
   {
       int tempVal = reg.read(PE_CAL_FAIL_CNT) & PE_CAL_FAIL_CNT_CNT_EN;
       if (tempVal != 0)
	   printf(">>>>>ERROR<<<<< - MPT_TCalBase::mpatFailCntDone - fail counting NOT done!\n");

       return(tempVal == 0);
   }
}

//
//MPT_TCalBase::readMpatFailCnt
//Read the fail counter in the MPAT FPGA for current resource.
//
signed int MPT_TCalBase::readMpatFailCnt(LTXC::Core::Register &reg, signed int simCnt)
{

   if (simMode)
   { return (simCnt); }
   else
   {
       signed int tempVal = (reg.read(PE_CAL_FAIL_CNT) & PE_CAL_FAIL_CNT_FAIL_CNT) >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET;
       return(tempVal);
   }
}

signed int MPT_TCalBase::getMpatFailCnts(LTXC::Core::Register &reg, signed int &numZeros, signed int &numOnes, int numSamp, signed int simCnt)
{
    signed int failCnt = 0;
    signed int failCntTot = 0;
    signed int prevCnt = -1;

    numZeros = 0;
    numOnes = 0;

    for (int sampNum = 0; sampNum < numSamp; sampNum++)
    {
	startMpatFailCnt(reg);
	Cosmos::MicroSecDelay::wait(500);

	if (!mpatFailCntDone(reg))
	    ;  //__FIX_ME__  Need fail condition

	failCnt = readMpatFailCnt(reg, simCnt);
	failCntTot += failCnt;

	if ((prevCnt == MPAT_FAIL_MAX) && (failCnt != prevCnt) && (prevCnt != -1))
	{
	    printf("DEBUG - MPT_TCalBase::getMpatFailCnts sample #%d = 0x%X, prevCnt = 0x%X\n", sampNum, failCnt, prevCnt);
	    prevCnt = failCnt;
	}

	if (failCnt > MPAT_HALF_FAIL)
	    numOnes++;
	else if (failCnt < MPAT_HALF_FAIL)
	    numZeros++;
    }
    return (signed int) failCntTot / numSamp;
}

void MPT_TCalBase::writePinVern(LTXC::Core::Register &reg, mptPinVerns vernType, double wrVal)
{
   double lsb = pvernRegs[vernType].LSB;
   signed int intVal = (signed int) (wrVal / lsb);

   writePinVernInt(reg, vernType, intVal);
}

void MPT_TCalBase::writePinVernInt(LTXC::Core::Register &reg, mptPinVerns vernType, signed int wrVal)
{
   if (vernType < NUM_MPT_PIN_VERNS)
   {
      signed int regAddr = pvernRegs[vernType].vernReg;
      signed int datMask = pvernRegs[vernType].vernMask;
      signed int regDat = ((wrVal<< pvernRegs[vernType].vernShft) & datMask) | pvernRegs[vernType].vernWE;

      reg.write(regAddr, regDat);
   }
}

void MPT_TCalBase::writeTrefVern(LTXC::Core::Register &reg, mptTrefVerns vernType, signed int wrVal)
{
    signed int regAddr, regDat;
    switch (vernType)
    {
    case mptVernTRefInt50:   //TREF from CLKREF50
    case mptVernTRefInt100:  //TREF from CLKReF100
	regAddr = TGEN_CTL;
	if (vernType == mptVernTRefInt50)
	{ regDat = ((wrVal << TGEN_CTL_T0_SYNC_SEL_OFFSET) & TGEN_CTL_T0_SYNC_SEL) |  TGEN_CTL_T0_SYNC_SEL_WE; }
	else
	{ regDat = ((wrVal << TGEN_CTL_TREF_C100_SEL_OFFSET) & TGEN_CTL_TREF_C100_SEL) |  TGEN_CTL_TREF_C100_SEL_WE; }
	break;
    case mptVernTRefExt50:
    case mptVernTRefExt100:
	//5pS LSB
	regAddr = TREF_CLK_DLY;
	regDat = ((wrVal << TREF_CLK_DLY_VAL_OFFSET) & TREF_CLK_DLY_VAL);
	break;
    default:
	return;

    }

    reg.write(regAddr, regDat);
}

//Set levels for all passed in pins
void MPT_TCalBase::setupLevels(const utl_IPinML& inPins, mptCalType calType)
{
   UTL::FloatM vihLev = 3.0;
   UTL::FloatM vilLev = 0.0;
   UTL::FloatM vcompLev = 1.5;
   UTL::FloatM vttLev = 1.5;
   switch (calType)
   {
      case mptDataCal:
         vihLev = 3.0;
         vilLev = 0.0;
         vttLev = vcompLev = (vihLev - vilLev) / 2;
         break;
      case mptEnableCal:  //ON_RISE (VTT -> VIH)  or OFF_FALL (VIH -> VTT)
         vihLev = 3.0;
         vilLev = -500e-3;  //-600mV currently low limit for VIL
         vttLev = 0.0;
         vcompLev = (vihLev - vttLev) / 2;
         break;
      case mptEnableCal2:  //ON_FALL (VTT -> VIL) or OFF_RISE (VIL -> VTT)
         vihLev = 2.0;
         vilLev = 0.0;
         vttLev = 3.0;
         vcompLev = (vttLev - vilLev) / 2;
         break;
   }

   PinML levPins = UTL_GetPinMLFromPgid(inPins.GetPgid());
   DIGITAL.SetVih(levPins, vihLev);
   DIGITAL.SetVil(levPins, vilLev);
   DIGITAL.SetVoh(levPins, vcompLev);
   DIGITAL.SetVref(levPins, vttLev);

}  //MPT_TCalBase::setupLevels

//Pin being calibrated set up to pulse (true) or static level (false - default)
//This version of the function takes a pin group and iterates over slots calling
//the setup function with a Register object
void MPT_TCalBase::setupCalPin(utl_IPinML &inPins, mptCalType calType, bool pulse, int state)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Resource thisSlotRsrc;

    //Populate groupRsrc from iPins
    const Core::Resource groupRsrc(inPins.GetFilteredTesterBusResource());

    //loop on all slots and write initial RO setup to all slots
    for(Core::SlotRsrcIter slotItr(groupRsrc);!slotItr.atEnd();++slotItr)
    {
       Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
       thisSlotRsrc = hwc.getResource();
       reg.setResource(thisSlotRsrc);
       m_slot = slotItr.getSlotId();

       //Write a whole slots' worth of pins
       setupCalPin(reg, calType, pulse, state);
    }
}

//
//Pin being calibrated set up to pulse (true) or static level (false)
//This function takes an individual register object for register access.
//
//If 'pulse' is TRUE the following is done:
//  For drive or compare cal the EN line is set constant ON and the DA
//  is set to pay attention to the pattern input.
//
//  For enable cal the DA line is set to the 'state' level and the EN
//  is set to pay attention to the pattern input.
//  For state of '1' you get transitions btween VTT and VIH.  For state
//  of '0' you get transitions between VTT and VIL
//
//If 'pulse' is FALSE then the following is done:
//  For drive or compare cal the DA line is set to the 'state' level,
//  i.e. state '1' drives to VIH and state '0' drives to VIL.
//
//  For enable cal the EN line is set to the 'state' level where '0' = OFF
//  and '1' = ON.
//
//
void MPT_TCalBase::setupCalPin(LTXC::Core::Register &reg, mptCalType calType, bool pulse, int state)
{
   unsigned int wrDA, wrEN, wrCMP;
   if (pulse)
   {
      //Set pin to pulse state
      switch(calType)
      {
         case mptDataCal:
         case mptCompCal:
            //Set DA to look at pattern data
            wrDA =
               PE_CH_DA_PATH_CTL_HIZ_MD | PE_CH_DA_PATH_CTL_HIZ_MD_WE | //Select VTT
               PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE |                    //Select DA 1:1 SRC
               PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE |                      //Select DA FB path (not used)
               PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE |                      //Set ASYNC path to DIAG
               PE_CH_DA_PATH_CTL_SEL_PAT_DA | PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE | //Select SYNC path
               PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE |                        //Select SP_DA input
               PE_CH_DA_PATH_CTL_SP_D_WE;                               //Set SP_DA to 0, i.e. drive LOW

            //Set EN to static ON
            wrEN =
               PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE |        //Select ASYNC path
               PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE |       //Select SP_EN input
               PE_CH_EN_PATH_CTL_SP_EN | PE_CH_EN_PATH_CTL_SP_EN_WE;
            break;
         case mptEnableCal:
         case mptEnableCal2:
            //Set EN to look at pattern data
            wrEN =
               PE_CH_EN_PATH_CTL_SEL_SYNC_EN | PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE |
               PE_CH_EN_PATH_CTL_SEL_PAT_EN | PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE;

            //Set DA to look drive static level based on 'state' input.
            //Use SP_D bit to set state
            wrDA = PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
               PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE |
               PE_CH_DA_PATH_CTL_SP_D_WE;
            if (state == 1)
            {
               //static drive data of '1'
               //i.e. transition is VTT -> VIH (ON) or VIH -> VTT (OFF)
               wrDA |= PE_CH_DA_PATH_CTL_SP_D;
            }
            //else static drive data of '0'
            //i.e. transition is VTT -> VIL (ON) or VIL -> VTT (OFF)
            break;
      }
   }
   else
   {
      //Set pin to drive static state
      switch(calType)
      {
         case mptDataCal:
         case mptCompCal:
            //Select DA to look at DIAG DA
            //Use SP_D bit to set state
            wrDA = PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
               PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE |
               PE_CH_DA_PATH_CTL_SP_D_WE;

            if (state == 1)
            {
               //static drive data of '1', i.e. drive to VIH
               wrDA |= PE_CH_DA_PATH_CTL_SP_D;
            }
            //else static drive data of '0', i.e. drive to VIL
            //is default by writing PE_CH_DA_PATH_CTL_SP_D_WE only
            break;
         case mptEnableCal:
         case mptEnableCal2:
            //Set EN to look at DIAG EN
            //Use SP_EN bit to set state
            wrEN =
               PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE |        //Select ASYNC path
               PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE |       //Select SP_EN input
               PE_CH_EN_PATH_CTL_SP_EN_WE;              //Set SP_EN to 0, i.e. OFF/VTT as selected by PE_CH_DA_PATH_CTL_HIZ_MD

            if (state == 1)
            {
               //static enable of 'ON'
               wrEN |= PE_CH_EN_PATH_CTL_SP_EN;

               //Set output to drive VIL
               wrDA = PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
               PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE |
               PE_CH_DA_PATH_CTL_SP_D_WE;
            }
            //else drive 'OFF', i.e. to VTT
            break;
      }
   }

   if (calType == mptCompCal)
   {
      //Set CMP to look at normal compare input.
      wrCMP = PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE | PE_CH_CMP_PATH_CTL_SEL_CA_SRC |
         PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE;
   }
   else
   {
      //Set CMP to look at diag input.
      wrCMP = PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE;
   }

   //Update hardware
   reg.write(PE_CH_DA_PATH_CTL, wrDA);
   reg.write(PE_CH_EN_PATH_CTL, wrEN);
   reg.write(PE_CH_CMP_PATH_CTL, wrCMP);
}

// ================================================================

void MPT_TCalBase::selectCalPat(utl_IPinML &inPins, mptCalPat calPat)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Resource thisSlotRsrc;
    const Core::Resource groupRsrc(inPins.GetFilteredTesterBusResource());

    //loop on all slots and write initial RO setup to all slots
    for(Core::SlotRsrcIter slotItr(groupRsrc);!slotItr.atEnd();++slotItr)
    {
       Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents
       thisSlotRsrc = hwc.getResource();
       reg.setResource(thisSlotRsrc);
       m_slot = slotItr.getSlotId();

       //Write a whole slots' worth of pins
       selectCalPat(reg, calPat);
    }
}

void MPT_TCalBase::selectCalPat(LTXC::Core::Register &reg, mptCalPat calPat)
{
    reg.write(PE_TX_FRC, calPat & PE_TX_FRC_DAT);
}

// ================================================================

void MPT_TCalBase::setClkRateReg(LTXC::Core::Register &reg, rateClkCtlSel whichClk, int divVal, int dlyVal)
{
    if (whichClk > RATE_CLK_NC2_SEL)
    {
	printf("ERROR - Attempt to program SYSTEM Rate Clock!\n");
	return;
    }

    int wrDat = +whichClk | CLK_DIV_CLK_EN;

    //NOTE: The devide value is as follows when programmed into
    //the register:
    //0x100 = div 2
    //0x200 = div 4
    //0x400 = div 8
    //etc.
    //Therefore, we need to bit shift the requested divisor by one
    //to convert it to the correct register value
    if (divVal > 0)
	wrDat |=  CLK_DIV_SEL_DIV | ((divVal >> 1) << CLK_DIV_DIV_SHFT);

    //NOTE: The divide is programmed in number of 150pS steps
    if (dlyVal > 0)
	wrDat |= CLK_DIV_SEL_DLY |  (dlyVal << CLK_DIV_DLY_SHFT);

    reg.write(RATE_CLKDIV, wrDat);
}

// ================================================================

//setClk200Reg - Used for updating the divider and/or delay on the chosen clock
void MPT_TCalBase::setClk200Reg(LTXC::Core::Register &reg, clk200Type clkType, clk200CtlSel whichClk, int divVal, int dlyVal)
{
    if ((whichClk == CLK_200_RESET_SEL) || (whichClk > CLK_200_CK3_SEL))
    {
	printf("ERROR - Attempt to program illegal Clock200!\n");
	return;
    }
    int wrDat = +whichClk | CLK_DIV_CLK_EN;

    //NOTE: The devide value is as follows when programmed into
    //the register:
    //0x100 = div 2
    //0x200 = div 4
    //0x400 = div 8
    //etc.
    //Therefore, we need to bit shift the requested divisor by one
    //to convert it to the correct register value
    if (divVal > 0)
	wrDat |=  CLK_DIV_SEL_DIV | ((divVal >> 1) << CLK_DIV_DIV_SHFT);

    //NOTE: The divide is programmed in number of 150pS steps
    if (dlyVal > 0)
	wrDat |= CLK_DIV_SEL_DLY |  (dlyVal << CLK_DIV_DLY_SHFT);

    if (clkType == clk200VarSel)
	reg.write(VAR200_CLKDIV, wrDat);
    else
	reg.write(FIX200_CLKDIV, wrDat);
}
// ================================================================

void MPT_TCalBase::selectTRefSource(LTXC::Core::Register &reg, mptTrefSource trefSrc)
{
    switch(trefSrc)
    {
    case mptTrefSrc100:
	//Source TREF from 100MHz clock
	reg.write(TGEN_CTL, (1 << TGEN_CTL_TREF_SEL_OFFSET) | TGEN_CTL_TREF_SEL_WE);

	//Select FIX200 clock (from clk100)
	reg.write(TREF_CTL, TREF_CTL_SEL_WE | (1 << TREF_CTL_SEL_OFFSET));

	//Set 100MHz MOON counter to 1
	reg.write(TGEN_MOON_CAL_CNT, 1 << TGEN_MOON_CAL_CNT_CVAL_OFFSET);
	break;
    default:
	//Source TREF from clkRef50
	reg.write(TGEN_CTL, TGEN_CTL_TREF_SEL_WE);

	//Select VAR200 clock (from clkRef50)
	reg.write(TREF_CTL, TREF_CTL_SEL_WE | TREF_CTL_XDLY_WE);

	//Set MOON counter for refClk50 to 1, i.e. 50MHz out
	reg.write(TGEN_MOON_REF50_CNT, TGEN_MOON_REF50_CNT_CVAL_WE | (1 << TGEN_MOON_REF50_CNT_CVAL_OFFSET));
	unsigned dat = (1 << TGEN_MOON_TREF_CNT_CVAL_OFFSET);
	reg.write(TGEN_MOON_TREF_CNT, dat);
    }
}

// ================================================================

void MPT_TCalBase::initPortPinGroups(const utl_IPinML& iPins, bool clockVernCal)
{
    // ========== Begin pin group creation ==========

    //The following instrument channels correspond to data phasers that
    //need to be calibrated:
    //   TX      =  0, 12, 24, 36, 48, 60, 69, 72, 81
    //   TX Port =  0,  1,  2,  3,  4,  5,  6,  7,  8
    //
    //   ATX      =  10, 22, 34, 46, 58, 70, 82
    //   ATX Port =   0,  1,  2,  3,  4,  5,  6,
    //
    //   RX      =  0, 10, 12, 22, 24, 34, 36, 46, 48, 58, 60, 68, 72, 80
    //   RX Port =  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13
    //
    //Iterate over the IPinML to build a sub-groups
    std::set<int> chSlotSet;
    int chNum, slot;

    allMptPins_PinMl = NULL;
    fpgaPortsTX_PinMl = NULL;
    fpgaPortsRX_PinMl = NULL;

    for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
    {
	//Populate rsrc from iPins
	Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
	slot = rsrc.getSlotId();
	chNum = rsrc.getInstrRelativeId();

	//Shift slot to upper 16 bits so our set contains slot | channel in UPPER | LOWER 16 bits
	int slotGrpNum = (slot << 16) | (chNum);

	if (chSlotSet.find(slotGrpNum) == chSlotSet.end())
	{
	    // we don't want to add the channel if it has been added before
	    PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
	    if (tempPinM.ValidPin())
	    {
		allMptPins_PinMl += tempPinM;

		if (clockVernCal)
		{
		    if ((chNum % MAX_CHANNELS_PER_PORT_MP1) == 0)
		    {
			fpgaPortsTX_PinMl += tempPinM;
			fpgaPortsRX_PinMl += tempPinM;
		    }
		    if ((chNum % MAX_CHANNELS_PER_PORT_MP1) == 10)
		    { fpgaPortsATX_PinMl += tempPinM; }
		}
		else
		{
		    if ((chNum % MAX_CHANNELS_PER_PORT_MP1) == 0)
		    {
			fpgaPortsTX_PinMl += tempPinM;
			fpgaPortsRX_PinMl += tempPinM;
		    }
		    if ((chNum % MAX_CHANNELS_PER_PORT_MP1) == 10)
		    {
			fpgaPortsTX_PinMl += tempPinM;
			if (chNum < 60)
			{ fpgaPortsRX_PinMl += tempPinM; }
		    }
		    if ((chNum == 69) || (chNum == 81))
		    {
			//Special case for TX/RX on ports 5 & 6 in bit cell cal
			fpgaPortsTX_PinMl += tempPinM;
			fpgaPortsRX_PinMl += tempPinM;
		    }
		    if ((chNum == 70) || (chNum == 82))
		    {
			//Special case for RX on ports 5 & 6 in bit cell cal
			fpgaPortsRX_PinMl += tempPinM;
		    }
		}
	    }
	}
    }  //end pin group setup loop

    allMptPins = UTL_GetInternalPinML(allMptPins_PinMl);
    fpgaPortsTX_Pins = UTL_GetInternalPinML(fpgaPortsTX_PinMl);
    if (clockVernCal)
    { fpgaPortsATX_Pins = UTL_GetInternalPinML(fpgaPortsATX_PinMl); }
    fpgaPortsRX_Pins = UTL_GetInternalPinML(fpgaPortsRX_PinMl);

    if (debugPrint())
    {
	for (utl_IPinMLIter tempIter (allMptPins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
	    slot = rsrc.getSlotId();
	    chNum = rsrc.getInstrRelativeId();
	    printf("MPT_TCalBase::initPortPinGroups -- added allPins slot %d, pin %d\n", slot, chNum);
	}

	for (utl_IPinMLIter tempIter (fpgaPortsTX_Pins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
	    slot = rsrc.getSlotId();
	    chNum = rsrc.getInstrRelativeId();
	    printf("MPT_TCalBase::initPortPinGroups -- added TX pin slot %d, pin %d\n", slot, chNum);
	}

	for (utl_IPinMLIter tempIter (fpgaPortsATX_Pins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
	    slot = rsrc.getSlotId();
	    chNum = rsrc.getInstrRelativeId();
	    printf("MPT_TCalBase::initPortPinGroups -- added ATX pin slot %d, pin %d\n", slot, chNum);
	}

	for (utl_IPinMLIter tempIter (fpgaPortsRX_Pins.Begin()); !tempIter.End(); ++tempIter)
	{
	    //Populate rsrc from iPins
	    Core::Resource rsrc(tempIter->GetTesterBusResourceItem());
	    slot = rsrc.getSlotId();
	    chNum = rsrc.getInstrRelativeId();
	    printf("MPT_TCalBase::initPortPinGroups -- added RX pin slot %d, pin %d\n", slot, chNum);
	}
    }
}  //MPT_TCalBase::initPinGroups

// ================================================================

void MPT_TCalBase::setDdsPhaseOffset(LTXC::Core::Register &reg, int phaseOff)
{
    //
    // initiate a two-cycle read from DDS PCR0
    reg.write(DDS_INST, (1 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_PCR0);
    //unsigned int dds_data_L = reg.read(DDS_DATA_L);
    unsigned int dds_data_U = reg.read(DDS_DATA_U) & 0xFFFF;  //only save FTW portion of upper word

    // The phase offset word is in bits 48:62 of DDS PCR0.  Restore the lower
    // bits of PCR0, which contain the frequency.
    dds_data_U = ((phaseOff & 0x3FFF) << 16) | dds_data_U;

    //reg.write(DDS_DATA_L,  dds_data_L);
    reg.write(DDS_DATA_U,  dds_data_U);
    reg.write(DDS_INST, (0 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_PCR0);
    unsigned int const dly = 500; // This is the settling delay, not the clock phase delay.
    Cosmos::MicroSecDelay::wait(dly);
}  //MPT_TCalBase::setDdsPhaseOffset


void MPT_TCalBase::startAuxMemPat(LTXC::Core::Register &reg)
{
    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE | VGEN_CSR_AUX_MEM);
}

void MPT_TCalBase::stopAuxMemPat(LTXC::Core::Register &reg)
{
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT | VGEN_CSR_AUX_MEM_WE);
}

// ================================================================
