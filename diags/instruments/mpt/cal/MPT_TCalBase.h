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
// Module: MPT_VernAccess.h
// Created: December 17, 2012
// Description:
//             Base class defintion for MPT instrument vernier access
//
// History:
//            2012/12/17  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "Unison.h"
#include <utl_PinML.h>

#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Register


class MPT_TCalBase :  public LTXC::DCVAPI::DcvTaskBase
{

#define MPAT_FAIL_MAX  0x400  //1024 fails MAX per port
#define MPAT_HALF_FAIL (MPAT_FAIL_MAX / 2)

public:
    struct vernInfo
    {
	signed int vernReg;   //vernier data register
	signed int vernMask;  //vernier data field mask
	signed int vernWE;    //write enable for data
	int vernShft;   //bit shift for vernier data field
	double LSB;     //Vernier LSB
	signed int testID;    //test ID for vernier cal
	std::string vernName;
    };

    struct MPT_pinGroupInfo
    {
	std::map<int, signed int> clkDly;       //Current TX/RX CLK DELAY values per group
	std::map<int, signed int> clkDlyTref;   //TREF delay value for clock vernier cal
	std::map<int, signed int> clkDlyDds;    //DDS delay value for clock vernier cal
	std::map<int, signed int> initFailCnt;  //Initial fail count values per group
	std::map<int, signed int> failCnt;      //Current fail count values per group
	std::map<int, bool> dlogDone;     //Has this pin been datalogged?
	utl_IPinML pinSet;
    };

    typedef enum
    {
	mptVernDriveFD,
	mptVernDriveFEA,
	mptVernEnableFD,
	mptVernEnableFEA,
	mptVernCompA_FD,
	mptVernCompA_FEA,
//	mptVernCompB_FD,
//	mptVernCompB_FEA,
	NUM_MPT_PIN_VERNS
    } mptPinVerns;

    typedef enum
    {
	mptVernTRefInt50,   //
	mptVernTRefInt100,  //
	mptVernTRefExt50,   //
	mptVernTRefExt100   //
    } mptTrefVerns;

    typedef std::map <mptPinVerns, vernInfo> pvernRegInfo;

    enum
    {
	mptFinger_FailCnt,
	mptMPAT_FailCnt
    } readSrcs;

    typedef enum
    {
	mptDataCal,
	mptEnableCal,   //ON_RISE / OFF_FALL
	mptEnableCal2,  //ON_FALL / OFF_RISE
	mptCompCal
    } mptCalType;

    typedef enum
    {
	mptAll0sPat = 0,
	mptALl1sPat,
	mptClockPat,
	mptLFSRPat
    } mptCalPat;

    typedef enum
    {
	mptDA_HI,
	mptDA_LO,
	mptEN_ON_HI,
	mptEN_ON_LO,
	mptEN_OFF_HI,
	mptEN_OFF_LO
    } mptCalPreset;

    typedef enum
    {
	mptTrefSrc50 = 0,
	mptTrefSrc100
    } mptTrefSource;

    typedef enum
    {
	pat_0101 = 0,
	pat_1010 = 1,
	pat_OnLo = 2,
	pat_OnHi = 3,
	pat_OffLo = 4,
	pat_OffHi = 5,
   } patData;

//================================
//Definitions for rate clock divider/delay LMK03020 and LMK01020
//
    enum
    {
	CLK_DIV_SEL_NONE = 0,  //don't select either delay or divider
	CLK_DIV_DLY_SHFT = 4,  //Shift value for delay setting
	CLK_DIV_DIV_SHFT = 8,  //Shift value for divider setting

	CLK_DIV_CLK_EN = 0x10000,   //Enable clock output
	CLK_DIV_SEL_DIV = 0x20000,  //Enable divider
	CLK_DIV_SEL_DLY = 0x40000,  //Enable delay
	CLK_DIV_SEL_BOTH = 0x60000  //Enable both divider and delay
    } clkDivDefs;

    typedef enum
    {
	clk200VarSel,
	clk200FixSel
    } clk200Type;

    typedef enum
    {
	//Selects which register in the LMK01020 to write to
	RATE_CLK_RXCK_SEL = 0,
	RATE_CLK_TXCK1_SEL = 1,  //TXCK and ALTXCK for 'right side' ports 2, 3, 5 & 6
	RATE_CLK_TXCK2_SEL = 2,  //TXCK and ALTXCK for 'left side' ports 0, 1, & 4
	//The registers 3 through 0x7 are put here for information ONLY.  It is
	//recommended that they NOT be used by DCV
	RATE_CLK_NC1_SEL = 3,
	RATE_CLK_NC2_SEL = 4,
	RATE_CLK_DDS_SEL = 5,
	RATE_CLK_FPGA_SEL = 6,
	RATE_CLK_MOON_SEL = 7
    } rateClkCtlSel;

    typedef enum
    {
	//Selects which register in the LMK03002 to write to
	CLK_200_CK0_SEL = 4,           //Main 200MHz clock out for both VAR200 and FIX200
	CLK_200_CK1_SEL = 5,           //DDS 400MHz clock1 on FIX200 ONLY
	CLK_200_CK2_SEL = 6,           //DDS 400MHz clock2 on FIX200 ONLY
	CLK_200_CK3_SEL = 7,           //Not currently used on either VAR200 or FIX200
	//The registers 0 and 8 through 0xF are put here for information ONLY.  It is
	//recommended that they NOT be used by DCV
	CLK_200_RESET_SEL = 0,         //DANGER - resets whole device!  DO NOT USE!
	CLK_200_R8_SEL = 8,            //??
	CLK_200_VBOOST_SEL = 9,        //VBost bit 16, normally OFF
	CLK_200_PD_DIV4_SEL = 0xB,     //Phase detector div4 bit 15
	CLK_200_OSCF_VCOF_SEL = 0xD,   //OSC freq, VCO filter
	CLK_200_PLL_MUX_R_SEL = 0xE,   //PLL MUX, PLL R
	CLK_200_VCODIV_PLLN_SEL = 0xF  //VCO Div, PLL N
    } clk200CtlSel;

//
//END - Definitions for rate clock divider/delay LMK03020
//================================

    MPT_TCalBase();
    virtual ~MPT_TCalBase() {};

    //   virtual void InitParams(const utl_IPinML&); }
    //   virtual void TaskSetup(const utl_IPinML&);
    //   virtual void TaskCleanup(const utl_IPinML&);
    //   virtual void UpdateCharParams(const utl_IPinML&);
//   struct vernInfo
//   struct MPT_pinGroupInfo
//   struct MPT_pinGroupInfoComp
//   struct MPT_pinDlyInfo
//   struct MPT_pinDlyComp
    //For the MPAT 'fail' counter functions the 'fail's being counted are really
    //how many '1's are seen by the MPAT in the given window.
    void setMpatFailCntWind(LTXC::Core::Register &reg, int windVal);
    void setMpatFailCntPins(LTXC::Core::Register &reg, int measPins);
    void startMpatFailCnt(LTXC::Core::Register &reg);
    bool mpatFailCntDone(LTXC::Core::Register &reg);
    signed int readMpatFailCnt(LTXC::Core::Register &reg, signed int simCnt = 0);
    //getMpatFailCnts
    //  This function uses several of the above functions.
    //  It will give the caller how many samples saw < HALF_FAIL (zeroCnt) and how
    //  many samples saw > HALF_FAIL (oneCnt)
    signed int getMpatFailCnts(LTXC::Core::Register &reg, signed int &zeroCnt, signed int &oneCnt, int numSamp = 1, signed int simCnt = 0);

    void writePinVernInt(LTXC::Core::Register &reg, mptPinVerns vernType, signed int wrVal);
    void writePinVern(LTXC::Core::Register &reg, mptPinVerns vernType, double wrVal);

    void writeTrefVern(LTXC::Core::Register &reg, mptTrefVerns vernType, signed int wrVal);

    void setupLevels(const utl_IPinML& drivePins, mptCalType calType);

    void setupCalPin(LTXC::Core::Register &reg, mptCalType calType, bool pulse, int state);
    void setupCalPin(utl_IPinML &inPins, mptCalType calType, bool pulse, int state);

    void selectCalPat(LTXC::Core::Register &reg, mptCalPat calPat);
    void selectCalPat(utl_IPinML &inPins, mptCalPat calPat);

    //setClkRateReg - Used for updating the divider and/or delay on the chosen clock
    void setClkRateReg(LTXC::Core::Register &reg, rateClkCtlSel whichClk, int divVal, int dlyVal);

    //setClk200Reg - Used for updating the diveder and/or delay on the chosen clock
    void setClk200Reg(LTXC::Core::Register &reg, clk200Type clkType, clk200CtlSel whichClk, int divVal, int dlyVal);

    void selectTRefSource(LTXC::Core::Register &reg, mptTrefSource trefSrc);

    void initPortPinGroups(const utl_IPinML& iPins, bool clockVernCal = false);

    void setDdsPhaseOffset(LTXC::Core::Register &reg, int phaseOff);

    void startAuxMemPat(LTXC::Core::Register &reg);
    void stopAuxMemPat(LTXC::Core::Register &reg);

  protected:
   bool simMode;
   int m_slot, m_chan, m_trefSrc;

   pvernRegInfo pvernRegs;

   unsigned int debugPrint();
   bool debugEnable;
   unsigned int DEBUG_BITS;

   PinML fpgaPortsTX_PinMl;
   PinML fpgaPortsATX_PinMl;
   PinML fpgaPortsRX_PinMl;
   utl_IPinML fpgaPortsTX_Pins;
   utl_IPinML fpgaPortsATX_Pins;
   utl_IPinML fpgaPortsRX_Pins;

   PinML allMptPins_PinMl;
   utl_IPinML allMptPins;
};
