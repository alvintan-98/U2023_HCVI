//*******************************************************************
//
// Revision Information:
// $Revision:$
// $Date:$
// $Author: $
//
//*******************************************************************
//
//	$Workfile: DPIN96PlanetATE.cpp$
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	Feb. 09, 2004
//
// Author: Karen Shi
//
// Description: Plant ATE chip implementatin On DPIN96 type instruments.
//              
// 02/09/03 KS  Created
// 
//**********************************************************************

#include "DPIN96PlanetATE.h"
#include "dmd_addr.h"
#include "CDPIN96Nvm.h"

#include "DPIN96_BI.h"

#include "instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"                  // for Core::ThreadInfo
#include "XDB/DMD/derived/registers/DPIN96.h"                   // register definitions for DPIN96.

#include <cassert>

//#define D96_PATE_DEBUG

#ifdef DIAMOND_LINUX
	#include <unistd.h>
#endif

#ifdef CSC_BENCHMARK_EN
#include "CSCTracer.h"
#endif

using namespace std;
using namespace CSC::DMD;
using namespace LTXC;

//CR 82504
const int CSCDPIN96PlanetATE::kePeData_BITS	=	16;
const int CSCDPIN96PlanetATE::keGroupNo_BITS	=	12;
const int CSCDPIN96PlanetATE::keAllData_BITS	=	32;
const int CSCDPIN96PlanetATE::ke_LPE_BaseAddr	=	0x10000; 

// Following constant values will be moved to DPIN96 namespace later.
const unsigned int InstrContrlPagingBits = 0x4; //       00100B
                                                //       \ /\/
                                                // ChipType ChipID
//const csc::UINT32 IC_CH_REG_Addr = 0x0001;      // IC_CH_REG address
//const csc::UINT32 Pate_BaseAddrOnBrd = 0x100000;  // Planet ATE base address
//const csc::UINT32 IC_SRDS_BSY_Addr = 0x0023;      // IC SerDes Busy address
//const csc::UINT32 GlobalSerDesBusy = 0x1;  // Global SerDes Busy. OR of Bits [5:1]


// voltage range value.
//double vRngVal[] = {
//    pate::VRange_VR0_Val,
//    pate::VRange_VR1_Val,
//    pate::VRange_VR2_Val,
//    pate::VRange_IR_Val
//};

// default constructor
//##ModelId=4047E4CF0151
CSCDPIN96PlanetATE::CSCDPIN96PlanetATE() :
    m_pInstInfo(0),
    m_dmdBus(Core::RegisterBus::getNullBus())
{
    m_nvm               = 0;
    m_iPateBaseAddr = 0;
    m_iIODiagSigMapOffset = 0;
    m_iVPMBrdEvenOffset = 0;
    m_iVPMBrdOddOffset = 0;
    m_iVPMBrdAllOffset = 0;
    m_uiBIFifoDepth     = dpin96::BI_FF_BUF_DPTH;
    m_applyCalWithRange = true;
    m_slot              = 0;

    m_resID  = ResourceMapUtil::getResourceId ( csc::keInstrumentType_DPin96, m_slot );

    for (unsigned int chan=0; chan < dpin96::IC_VPM_IO_CHAN_NUM; chan++) {
       m_previousFVrange[chan]            = pate::VRangeSelect_Unknown;
       m_previousDriverRange[chan]        = pate::VRangeSelect_Unknown;
       m_previousComparatorRange[chan]    = pate::VRangeSelect_Unknown;
       m_previousPMUComparatorRange[chan] = pate::VRangeSelect_Unknown;
	   m_previousIrange[chan]             = pate::IRangeSelect_Unknown; //CR 118639
    }
    m_uiPePpmuVrCache = 0;           // CSC00083079

}

// Constructor to setup device driver and pate base address
CSCDPIN96PlanetATE::CSCDPIN96PlanetATE(Core::InstrumentInfo const * instInfo, 
				       csc::UINT32 slot,
				       csc::UINT32 pateBaseAddr, CSCSDPIN96Nvm *pNvm) :
    m_pInstInfo(instInfo),
    m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
    m_nvm               = pNvm;
    m_iPateBaseAddr     = pateBaseAddr;
    m_iIODiagSigMapOffset = 0;
    m_iVPMBrdEvenOffset = 0;
    m_iVPMBrdOddOffset = 0;
    m_iVPMBrdAllOffset = 0;
    m_uiBIFifoDepth    =  dpin96::BI_FF_BUF_DPTH;
    m_applyCalWithRange = true;
    m_slot              = slot;

    m_resID  = ResourceMapUtil::getResourceId ( csc::keInstrumentType_DPin96, m_slot );

    for (unsigned int chan=0; chan < dpin96::IC_VPM_IO_CHAN_NUM; chan++) {
       m_previousFVrange[chan]            = pate::VRangeSelect_Unknown;
       m_previousDriverRange[chan]        = pate::VRangeSelect_Unknown;
       m_previousComparatorRange[chan]    = pate::VRangeSelect_Unknown;
       m_previousPMUComparatorRange[chan] = pate::VRangeSelect_Unknown;
	   m_previousIrange[chan]             = pate::IRangeSelect_Unknown; //CR 118639
    }
    m_uiPePpmuVrCache = 0;

}

//##ModelId=4047E4CF016F
CSCDPIN96PlanetATE::CSCDPIN96PlanetATE(const CSCDPIN96PlanetATE &resource ) :
    m_dmdBus(resource.m_dmdBus)
{
    m_nvm           = resource.m_nvm;
    m_pInstInfo = resource.m_pInstInfo;
    m_iPateBaseAddr = resource.m_iPateBaseAddr;
    m_iIODiagSigMapOffset = resource.m_iIODiagSigMapOffset;
    m_iVPMBrdEvenOffset   = resource.m_iVPMBrdEvenOffset;
    m_iVPMBrdOddOffset    = resource.m_iVPMBrdOddOffset;
    m_iVPMBrdAllOffset    = resource.m_iVPMBrdAllOffset;
    m_uiBIFifoDepth       = resource.m_uiBIFifoDepth;
    m_applyCalWithRange   = resource.m_applyCalWithRange ;
    m_slot                = resource.m_slot;
    m_resID               = resource.m_resID;

    for (unsigned int chan=0; chan < dpin96::IC_VPM_IO_CHAN_NUM; chan++) {
       m_previousFVrange[chan]            = resource.m_previousFVrange[chan];
       m_previousDriverRange[chan]        = resource.m_previousDriverRange[chan];
       m_previousComparatorRange[chan]    = resource.m_previousComparatorRange[chan];
       m_previousPMUComparatorRange[chan] = resource.m_previousPMUComparatorRange[chan];
	   m_previousIrange[chan]             = resource.m_previousIrange[chan];
    }
    m_uiPePpmuVrCache     = resource.m_uiPePpmuVrCache;
}

// destructor
//##ModelId=4047E4CF0179
CSCDPIN96PlanetATE::~CSCDPIN96PlanetATE()
{
    m_iPateBaseAddr = 0;
    m_iIODiagSigMapOffset = 0;
    m_iVPMBrdEvenOffset   = 0;
    m_iVPMBrdOddOffset    = 0;
    m_iVPMBrdAllOffset    = 0;
    m_uiBIFifoDepth       = 0;
    m_nvm                 = 0;
    
}

//##ModelId=4047E4CF01A1
unsigned int CSCDPIN96PlanetATE::pateBusy()
{
    std::cout << "CSCDPIN96PlanetATE::pateBusy() : should not have been called - no need to check FIFO_STATUS!!!!!!" << std::endl;
    return 0;

}


// 09/15/03 EG replaced 'ret = (csc::UINT16 )nStep' with 'ret = (csc::UINT16 )(nStep + 0.5)'
//             this removes the offset error (up to 1 LSB) due to rounding down during (csc::UINT16) casting
//             Example: VR1, dcVlotage = 240uV, resolution = 122uV, nStep = dcVoltage / resolution
//             (old)  ret = (csc::UINT16 ) nStep      = 1, i.e. 122uV (error=240-122=118uV)
//             (new)  ret = (csc::UINT16 )(nStep+0.5) = 2, i.e. 244uV (error=240-244=-4uV)
//##ModelId=4047E4CF01BF
csc::UINT16 CSCDPIN96PlanetATE::convertVoltToHex( pate::VRangeSelect range, double voltage)
{
	double nStep = 0;
	//double  resolution = 0;
	csc::UINT16 ret = 0;

	switch(range) {
		case pate::VRangeSelect_VR0:
			//voltage -0.5 to +3.5 volt
			//Hex code 0x0000 to 0xffff
			voltage += 0.5;
			nStep = voltage / VR_RES_VR0;
			ret   = (csc::UINT16 )(nStep + 0.5);
			break;
		case pate::VRangeSelect_VR1:
			//voltage -1.0 to +7.0 volt
			//Hex code 0x0000 to 0xffff
			voltage += 1.0;
			nStep = voltage / VR_RES_VR1;
			ret = (csc::UINT16 )(nStep + 0.5);
			break;
		case pate::VRangeSelect_VR2:
			//voltage -2.0 to 14.0 volt
			//Hex code 0x0000 to 0xffff
			voltage += 2.0;
			nStep = voltage / VR_RES_VR2;
			ret = (csc::UINT16 )(nStep + 0.5);
			break;
		case pate::VRangeSelect_IR:
			//voltage -1.0 to 1.0
			//Hex code 0x0000 to 0xffff
			voltage += 1.0;
			nStep = voltage / VR_RES_IR;
			ret = (csc::UINT16 )(nStep + 0.5);
			break;
	        case pate::NUM_VR:
	        case pate::VRangeSelect_Unknown:
	                break;
	}
	return ret;
}


// Write data to the board.
//##ModelId=4047E4D0013E
bool CSCDPIN96PlanetATE::writeToHW(csc::UINT32 pciAddr, csc::UINT32 data)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, dpin96::Page_IC_0);
    reg.write(pciAddr, data);
    return true;
}

//##ModelId=4047E4CF02BA
bool CSCDPIN96PlanetATE::writeClampHi(csc::UINT32 grpNo, double voltValue, double range)
{
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 hexData = 0;
	csc::UINT32 pateAddr = 0x0;
    bool status = true;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

	hexData = convertVoltToHex( rngEnum, voltValue);
    // Load to channel 0
    pateAddr = A_PE_LVL_V_CL_HI; // pate::LevelV_CL_Hi_0;
	
    // Test point: grpNo here must be started from 4096 to 8191
    //status = loadPateDataByUserGrp(grpNo, pateAddr, hexData);
    status = loadPateData(grpNo, pateAddr, hexData);
    if(status != true) {
        return false;
    }
    
	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::VForceClampRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 // CR#128138
    //    return false;
    //}

    return true;
}


// read voltage high clamp setting from HW
//##ModelId=4047E4CF02F5
bool CSCDPIN96PlanetATE::readClampHi(csc::UINT32 pinNum, double &clampValue)
{  
	csc::UINT32 pateAddr = 0x0;
	//csc::UINT32 pateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on DC Level Select, FV
    status = getVRangeEnumFromHW(pinNum, pate::VForceClampRanges, rngSelect);
    if(status == false) {
        return false;
    }

    hexValue = 0;

    // On DPIN96, always use even channel register address for read back
    // although it could be even or odd channel number.
    pateAddr = A_PE_LVL_V_CL_HI; // pate::LevelV_CL_Hi_0;

    // read back data from Planet ATE
	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts hex code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    clampValue = value;
    return true;
}


//##ModelId=4047E4CF03A0
bool CSCDPIN96PlanetATE::writeClampLo(csc::UINT32 grpNo, double voltValue, double range)
{
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 hexData = 0;
	csc::UINT32 pateAddr = 0x0;
    bool status = true;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

	hexData = convertVoltToHex( rngEnum, voltValue);
    // Load to channel 0
    pateAddr = A_PE_LVL_V_CL_LO; // pate::LevelV_CL_Lo_0;
	
    // Test point: grpNo here must be started from 4096 to 8191 
    //status = loadPateDataByUserGrp(grpNo, pateAddr, hexData);
    status = loadPateData(grpNo, pateAddr, hexData);
    if(status != true) {
        return false;
    }
    
	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::VForceClampRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;
}


//##ModelId=4047E4CF03C8
bool CSCDPIN96PlanetATE::readClampLo(csc::UINT32 pinNum, double &clampValue)
{    
	csc::UINT32 pateAddr = 0x0;
	//csc::UINT32 pateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::VForceClampRanges, rngSelect);
    if(status == false) {
        return false;
    }

    hexValue = 0;

    pateAddr = A_PE_LVL_V_CL_LO; // pate::LevelV_CL_Lo_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts hex code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    clampValue = value;

    return true;
}

//##ModelId=4047E4CF03DD
bool CSCDPIN96PlanetATE::writeVForce(csc::UINT32 grpNo, double voltValue, double range)
{
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 hexData = 0;
	csc::UINT32 pateAddr = 0x0;
    bool status = true;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

#ifdef D96_PATE_DEBUG
    std::cout << "-- Reg: A_PE_LVL_V_FV = " << voltValue << "V, A_PE_PPMU_VR = " << range << "V" << std::endl;
#endif

	hexData = convertVoltToHex( rngEnum, voltValue);
    // Load to channel 0
    pateAddr = A_PE_LVL_V_FV; // pate::LevelV_FV_0;
	
    // Test point: grpNo here must be started from 4096 to 8191
    status = loadPateData(grpNo, pateAddr, hexData);
    if(status != true) {
        return false;
    }
    
	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::VForceClampRanges, rngEnum);
    if(status != true) {
        cerr << "Failure to set VRange bitfield in CSCDPIN96PlanetATE::writeVForce" << endl;
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;
}


//##ModelId=4047E4D00026
bool CSCDPIN96PlanetATE::readVForce(csc::UINT32 pinNum, double &voltValue)
{
    csc::UINT32 pateAddr = 0x0;
    //csc::UINT32 pateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::VForceClampRanges, rngSelect);
    if(status == false) {
        return false;
    }

    hexValue = 0;

    pateAddr = A_PE_LVL_V_FV; // pate::LevelV_FV_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts hex code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    voltValue = value;

	return true;
}


//##ModelId=4047E4D0006C
bool CSCDPIN96PlanetATE::writeIForce(csc::UINT32 grpNo, double currentValue, double range)
{
    bool status = true;
    pate::IRangeSelect iRange = pate::IRangeSelect_Unknown;
    double voltvalue = 0.0;
    pate::VRangeSelect vRange = pate::VRangeSelect_IR; // fixed vrange for current.
    csc::UINT16 levelHexValue = 0x0;
	csc::UINT32 pateAddr = 0x0;  

    // validate current range
    status = validateIRange(range, iRange);
    if(status != true) {
        return false;
    }
#ifdef D96_PATE_DEBUG
    std::cout << "-- Reg: A_PE_LVL_V_FI = " << currentValue << "A, A_PE_PPMU_IR = " << range << "A" << std::endl;
#endif
    // Converts current limit value to corresponding voltage value of 2V range.
	// volt = (voltrange * current_value) / (2 * Irange)
	//      -IRange|---------------- I --------------| +IRange
	//                               ||
	//                               \/
	//        -1.0v|---------------- V --------------| +1.0v
    voltvalue = (pate::VRange_IR_Val * currentValue) / (2 * range);
    
	// Converts to DAC value
    levelHexValue = convertVoltToHex(vRange, voltvalue);

    pateAddr = A_PE_LVL_V_FI; // pate::LevelV_FI_0;

    // Test point: grpNo here must be started from 4096 to 8191
	status = loadPateData(grpNo, pateAddr, levelHexValue);
    if(status != true) {
        return false;
    }

	// Load current range to Planet ATE
    status = setIRangeBitField(grpNo, iRange);
    if(status != true) {
        return false;
    }
    
    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;
}


//##ModelId=4047E4D00095
bool CSCDPIN96PlanetATE::readIForce(csc::UINT32 pinNum, double &currentValue)
{
 
    csc::UINT32 pateAddr = 0x0;
    //csc::UINT32 pateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect vRange = pate::VRangeSelect_IR; //For current measurement, voltage range is fixed to 2.0 v
    double voltValue = 0.0;
	double iRValue = 0.0;

    hexValue = 0;

    pateAddr = A_PE_LVL_V_FI; // pate::LevelV_FI_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts hex code to voltage value
    // For current measurement, voltage range is fixed to 2.0 v
    voltValue = 0.0;
	//vRange = pate::VRangeSelect_IR;
    status = convertVHexToValue(vRange, hexValue, voltValue);
    if(status == false) {
        return false;
    }
    
    // Get current range setting on HW
	iRValue = 0;
    status = getIRangeValFromHW(pinNum, iRValue);
    if(status == false) {
        return false;
    }
 
	// Converts current limit value to corresponding voltage value of 2V range.
	// volt = (voltrange * limit) / (2 * Irange)
	//      -IRange|---------------- I --------------| +IRange
	//                               ||
	//                               \/
	//        -1.0v|---------------- V --------------| +1.0v
    currentValue =  (voltValue * 2 * iRValue) / pate::VRange_IR_Val;

    return true;
}


//##ModelId=4047E4D000B3
bool CSCDPIN96PlanetATE::writeVihh( csc::UINT32 grpNo, double vihh, double range )
{
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 hexData = 0;
	csc::UINT32 pateAddr = 0x0;
    bool status = true;

    // check valid range.
    // Voltage ranges: 4.0v(VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

	hexData = convertVoltToHex(rngEnum, vihh);
    // Load to channel 0
    pateAddr = A_PE_LVL_VTT; // pate::LevelVTT_0;
	
    // Test point: grpNo here must be started from 4096 to 8191
    status = loadPateData(grpNo, pateAddr, hexData);
    if(status != true) {
        return false;
    }
    
	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::DrVRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

	return true;
}

//##ModelId=4047E4D000D0
bool CSCDPIN96PlanetATE::readVihh(csc::UINT32 pinNum, double &vihh)
{
    csc::UINT32 pateAddr = 0x0;
    //csc::UINT32 pateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::DrVRanges, rngSelect);
    if(status == false) {
        return false;
    }

    hexValue = 0;

    pateAddr = A_PE_LVL_VTT; // pate::LevelVTT_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts hex code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    vihh = value;

    return true;
}
void
CSCDPIN96PlanetATE::setAllDriversToSafeMode (double      vihh,
					     double      range)
{
    setDriverToSafeMode ( m_iVPMBrdAllOffset, vihh, range );
}

//-------------------------------------------------------------
// This routine will set the drivers associated with grpNo
// to safe mode.
// This is done by
// 1) setting vtt
// 2) setting the drive mode to vtt. This is done by
//   2.1) setting the driver to hiz mode under cpu control ie En     = 0
//   2.2) setting the driver mode to a 1                      Dr-Mode =1 
// 3) setting the drives into fast hiz mode this is done by
//    Setting the driver mode to a 1 puts the driver into fase hi Z mode
//
//
void
CSCDPIN96PlanetATE::setDriverToSafeMode ( csc::UINT32 grpNo,
					  double      vihh,
					  double      range)
{
    writeVihh( grpNo, vihh, range );

    forceDriveModeToVtt ( grpNo );
}
//-------------------------------------------------------------
// This routine forces the driver into VTT mode under cpu control.
// This is done by first forcing the driver mode to hiz
// and then forcing the driver mode bit to a 0
//
void
CSCDPIN96PlanetATE::forceDriveModeToVtt ( csc::UINT32 grpNo )
{
    // force enable to 0
    driverDisable(grpNo);

    // force the driver mode to allow vtt
    setDriveModeVIHH( grpNo );
}

//-------------------------------------------------------------
// This routine sets the driver mode to 1 which will allow
// the driver to go to vihh if drive enable is set to 0;
//
// set drive mode to VIHH level. (3-level mode).
//##ModelId=4047E4D000E5
bool CSCDPIN96PlanetATE::setDriveModeVIHH(csc::UINT32 grpNo)
{
    return loadPateData(grpNo, A_PE_DRV_CNTL, pate::Sel_Dr_Mode_Vihh);
}

//-------------------------------------------------------------
// This routine sets the driver mode to 0 which will allow
// the driver to go to HiZ if drive enable is set to 0;
//
// Set to normal 2 level HiZ mode.
//##ModelId=4047E4D000F8
bool CSCDPIN96PlanetATE::setDriveModeHiZ(csc::UINT32 grpNo)
{
    // set Drive Control register, bit 6(Dr-Mode) to '0'.
    // pate::Pate_Driver_Cntrl_0;
  return  loadPateData(grpNo, A_PE_DRV_CNTL, pate::Sel_Dr_Mode_HiZ);

}

//##ModelId=4047E4D00102
bool CSCDPIN96PlanetATE::getDriveMode(csc::UINT32 pinNum, CSCDriveMode &drMode)
{
    csc::UINT32 pateAddr = 0;
	csc::UINT16 pateData = 0;	
    bool status = true;

    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;          
    pateData = 0;

    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    if(status == false) {
        return false;
    }    

    // bit 6 is Dr-Mode bit on Driver Control register
    if(pateData & pate::Dr_Mode_Bit) {
        // Dr-mode = 1, VIHH 
        drMode = DRIVE_VIHH;
    }
    else {
        drMode = DRIVE_HIZ;
    }

    return true;
}


// This routine will force the driver into none hiz under CPU controll.
// This is done by selecting the register enable bit to drive the
// enable signal and settng the register bit that controls the enable 
// to a 1.
//
// CR226772: driver enable/disable will only set up on driver enable side.
//##ModelId=4047E4D00116
bool CSCDPIN96PlanetATE::driverEnable(csc::UINT32 grpNo)
{
    // Set CPU Drive enable bit to 1
    if ( loadPateData(grpNo, A_PE_CPU_FORCE, pate::PATE_CPU_DRV_0_ENABLE) == false ) {
        return false; 
    }

    // Set the mux that controls the selection
    // between the run time signal and the cpu static bit to select
    // the cpu bit
    return loadPateData(grpNo, A_PE_DRV_CNTL, pate::Sel_RT_En0_Off);
}

//-------------------------------------------------------------------
// This routine will force the driver into hiz under CPU control.
// This is done by 
//  1) settng the register bit that controls the enable to a 0.
//  2) setting the register bit to drive the enable signal 
//     from the cpu register
//  3) set the driver mode to low.  The driver goes to HIZ.
//     
//
//##ModelId=4047E4D00121
bool CSCDPIN96PlanetATE::driverDisable(csc::UINT32 grpNo)
{
    // Set CPU Drive disable on CPU Force register
    if ( loadPateData(grpNo, A_PE_CPU_FORCE, pate::PATE_CPU_DRV_0_DISABLE) == false ) {
      return false; 
    }

    if ( loadPateData(grpNo, A_PE_DRV_CNTL, pate::Sel_RT_En0_Off ) == false )
	 return false;

    if ( setDriveModeHiZ ( grpNo ) == false )
	return false;

    return true;
}

/*
* This routine unwindes the channels in the group and remmembers
* them as having gone into RFVMmode. It remmembers the current
* range it is in if the channel was not in rfvm mode previously
*/
void CSCDPIN96PlanetATE::pinsEnteredRFVMode ( csc:: UINT32 grpNo )
{
    VectorOfChannels vecOfChnls;

    getActiveChannels( vecOfChnls, grpNo );

    VectorOfChannels::const_iterator itor = vecOfChnls.begin ( );

    for ( ; itor != vecOfChnls.end ( ) ; ++itor ) {

	// if the channel was not in RFVM mode add it to the list
	// of channels in RFVM mode
	csc::Channel chnl = *itor;
	if ( m_pinsInRfvmMode.find ( chnl ) == m_pinsInRfvmMode.end ( ) ) {
	    m_pinsInRfvmMode[ chnl ] = m_previousIrange[ chnl ];
	}

    }

}

/*
* This routine unwindes the channels in the group and checks 
* if the any of the channels were in rfvm mode. If a channel
* was in rfvm mode it itakes it out of that mode and if the
* current range was changed for the channel while the channel was
* in rfvm mode it will load the calibration for the apporpirate 
* current range
*/
void CSCDPIN96PlanetATE::pinsEnteredNoneRFVMode ( csc:: UINT32 grpNo )
{
    // see if any channel was in RFVM mode
    if ( m_pinsInRfvmMode.size ( ) == 0 ) return;

    VectorOfChannels vecOfChnls;

    getActiveChannels( vecOfChnls, grpNo );

    VectorOfChannels::iterator itor = vecOfChnls.begin ( );

    for ( ; itor != vecOfChnls.end ( ) ; ++itor ) {

	csc::Channel chnl = *itor;

	// check if the channel was in RFVM mode
	if ( m_pinsInRfvmMode.find ( chnl ) != m_pinsInRfvmMode.end ( ) ) {

	    pate::IRangeSelect latestIrange = m_pinsInRfvmMode[ chnl ];

	    // remove the channel from the list of channels in RFVM mode
	    m_pinsInRfvmMode.erase ( chnl );

	    // if the user wanted to change the current range when the pin was
	    // in rfvm and it was different from what it was before it went into
	    // RFVM mode load the calibration for the new range
	    if ( latestIrange != m_previousIrange[ chnl ] ) {
		setPPmuImeas( chnl, latestIrange, m_nvm);
	    }

	}
    }

}

bool CSCDPIN96PlanetATE::setVFIMode ( csc:: UINT32 grpNo )
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    using namespace DMD_DPIN96::DMD; // Using direct mapped registers (NO PAGE).
    reg.write(DPIN96_IC::IC_CH_REG, grpNo);  // First select group we are talking to:


    // set FI/FV*0 to FV, Loop0=1, Sel-MU0=0, MI/MV*0 to MI, Sel-MV0=0 
    // on PPMU configuration addr.

    csc::UINT32 pateData = pate::FI_FV_Sel_FV | pate::Tight_Loop_Off | pate::Sel_MU_Off 
	| pate::MI_MV_Sel_MI | pate::Sel_MV_Off; 
    reg.write(DPIN96_IC::PE_PPMU_CFG, pateData);

     // Open En-Ext-Force0 relay, Sel_Ext_DAC =0 on Ext Force/Sense addr.
    // 5/11/03 Open En-Ext-Force relay should be done on Pate init/ reset?
    //
    pateData = pate::Sel_Ext_DAC_Off | pate::En_Ext_Force_Off; 
    reg.write(DPIN96_IC::PE_PPMU_EXT_F_S, pateData);

    // Sel-MU-Diag to zero
    pateData = pate::Sel_MU_Diag_Off; 
    reg.write(DPIN96_IC::PE_PPMU_DIAG, pateData);

    pinsEnteredNoneRFVMode ( grpNo );

    return true;
}

bool CSCDPIN96PlanetATE::setIFVMode ( csc:: UINT32 grpNo )
{
    // set "Force Current, Measure Voltage" mode  
    // set FI/FV*0 to FI, Loop0=1, Sel-MU0=0, MI/MV*0 to MV
    // on PPMU configuration addr.
    csc::UINT32 pateData = pate::FI_FV_Sel_FI | pate::Tight_Loop_Off 
	| pate::Sel_MU_Off | pate::MI_MV_Sel_MV | pate::Sel_MV_Off; 

    csc::UINT32 pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;

    // Test point: grpNo here must be started from 4096 to 8191
    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;
	   
    // Open En-Ext-Force1 relay, Sel_Ext_DAC =0 on Ext Force/Sense addr.
    // 5/11/03 Open En-Ext-Force relay should be done on Pate init/ reset?
    //
    pateData = pate::Sel_Ext_DAC_Off | pate::En_Ext_Force_Off; 
    pateAddr = A_PE_PPMU_EXT_F_S; // pate::PPMUExtForceSense_Chann0;	

    // Test point: grpNo here must be started from 4096 to 8191
    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;

    // Sel-MU-Diag to zero
    pateData = pate::Sel_MU_Diag_Off; 
    pateAddr = A_PE_PPMU_DIAG; // pate::PPMUDiag_Chann0;	

    // Test point: grpNo here must be started from 4096 to 8191
    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;

    pinsEnteredNoneRFVMode ( grpNo );
    return true;
}

bool CSCDPIN96PlanetATE::setIFIMode ( csc:: UINT32 grpNo )
{
    // set "Force Current, Measure Current" mode  
    csc::UINT32 pateData = pate::FI_FV_Sel_FI | pate::Tight_Loop_Off 
	| pate::Sel_MU_Off | pate::MI_MV_Sel_MI | pate::Sel_MV_Off; 

    csc::UINT32 pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;

    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;
	   
    pateData = pate::Sel_Ext_DAC_Off | pate::En_Ext_Force_Off; 
    pateAddr = A_PE_PPMU_EXT_F_S; // pate::PPMUExtForceSense_Chann0;	

    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;

    // Sel-MU-Diag to zero
    pateData = pate::Sel_MU_Diag_Off; 
    pateAddr = A_PE_PPMU_DIAG; // pate::PPMUDiag_Chann0;	

    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;

    pinsEnteredNoneRFVMode ( grpNo );

    return true;
}


bool CSCDPIN96PlanetATE::setVFVMode ( csc:: UINT32 grpNo )
{
    // set "Force Voltage, Measure Voltage" mode  
    csc::UINT32 pateData = pate::FI_FV_Sel_FV | pate::Tight_Loop_Off 
	| pate::Sel_MU_Off | pate::MI_MV_Sel_MV | pate::Sel_MV_Off; 

    csc::UINT32 pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;

    if ( !loadPateData(grpNo, pateAddr, pateData) ) return false;
	   
    pateData = pate::Sel_Ext_DAC_Off | pate::En_Ext_Force_Off; 
    pateAddr = A_PE_PPMU_EXT_F_S; // pate::PPMUExtForceSense_Chann0;	

    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;

    // Sel-MU-Diag to zero
    pateData = pate::Sel_MU_Diag_Off; 
    pateAddr = A_PE_PPMU_DIAG; // pate::PPMUDiag_Chann0;	

    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;

    pinsEnteredNoneRFVMode ( grpNo );

    return true;
}


bool CSCDPIN96PlanetATE::setRFIMode ( csc:: UINT32 grpNo )
{
    // set "Force Resistive, Measure Current" mode  
    csc::UINT32 pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;
    csc::UINT32 pateData = pate::FI_FV_Sel_FV | pate::Tight_Loop_On 
	| pate::Sel_MU_Off | pate::MI_MV_Sel_MI | pate::Sel_MV_Off; 

    if ( !loadPateData(grpNo, pateAddr, pateData) ) return false;
	   
    pateAddr = A_PE_PPMU_EXT_F_S; // pate::PPMUExtForceSense_Chann0;	
    pateData = pate::Sel_Ext_DAC_Off | pate::En_Ext_Force_Off; 

    if ( !loadPateData(grpNo, pateAddr, pateData) ) return false;

    // Sel-MU-Diag to zero
    pateAddr = A_PE_PPMU_DIAG; // pate::PPMUDiag_Chann0;	
    pateData = pate::Sel_MU_Diag_Off; 

    if ( !loadPateData(grpNo, pateAddr, pateData) ) return false;

    pinsEnteredNoneRFVMode ( grpNo );

    return true;
}


bool CSCDPIN96PlanetATE::setRFVMode ( csc:: UINT32 grpNo )
{
    // set "Force Resistive, Measure Voltage" mode  
    csc::UINT32 pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;
    csc::UINT32 pateData = pate::FI_FV_Sel_FV | pate::Tight_Loop_On 
	| pate::Sel_MU_Off | pate::MI_MV_Sel_MV | pate::Sel_MV_Off; 

    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;
	   
    pateAddr = A_PE_PPMU_EXT_F_S; // pate::PPMUExtForceSense_Chann0;	
    pateData = pate::Sel_Ext_DAC_Off | pate::En_Ext_Force_Off; 

    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;

    // Sel-MU-Diag to zero
    pateAddr = A_PE_PPMU_DIAG; // pate::PPMUDiag_Chann0;	
    pateData = pate::Sel_MU_Diag_Off; 

    if (!loadPateData(grpNo, pateAddr, pateData) ) return false;

    pinsEnteredRFVMode ( grpNo );

    return true;
}


//##ModelId=4047E4D001CA
bool CSCDPIN96PlanetATE::setForceMode(csc:: UINT32 grpNo, const CSCForceMode fMode)
{
   bool status = true;

   // set "Force Voltage, Measure Current" mode
   switch ( fMode ) {
   case VFIM:
       status = setVFIMode ( grpNo );
#ifdef D96_PATE_DEBUG
       std::cout << "-- Reg: A_PE_PPMU_CFG = " << "VFIM" << std::endl;
#endif
       break;
   case IFVM:
       status = setIFVMode ( grpNo );
#ifdef D96_PATE_DEBUG
       std::cout << "-- Reg: A_PE_PPMU_CFG = " << "IFVM" << std::endl;
#endif
       break;
   case IFIM:
       status = setIFIMode ( grpNo );
#ifdef D96_PATE_DEBUG
       std::cout << "-- Reg: A_PE_PPMU_CFG = " << "IFIM" << std::endl;
#endif
       break;
   case VFVM:
       status = setVFVMode ( grpNo );
#ifdef D96_PATE_DEBUG
       std::cout << "-- Reg: A_PE_PPMU_CFG = " << "VFVM" << std::endl;
#endif
       break;
   case RFIM:
       status = setRFIMode ( grpNo );
#ifdef D96_PATE_DEBUG
       std::cout << "-- Reg: A_PE_PPMU_CFG = " << "RFIM" << std::endl;
#endif
       break;
   case RFVM:
       status = setRFVMode ( grpNo );
#ifdef D96_PATE_DEBUG
       std::cout << "-- Reg: A_PE_PPMU_CFG = " << "RFVM" << std::endl;
#endif
       break;
   default:
       status = false;
   }

   return status;
}


//##ModelId=4047E4D001DE
bool CSCDPIN96PlanetATE::getForceMode(csc::UINT32 pinNum, CSCForceMode& fMode)
{
 
	bool status = true;
    csc::UINT16 pateData = 0;
    csc::UINT32 pateAddr = 0;
	int data = 0;

    pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;

    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    if(status == false) {
        return false;
    }
    // Close this one out because we need more bit combine together to check the mode 
    /*
    data = pateData & 0x1;      // check bit 0   
    if(data) {                  // bit 0 = 1 
        // Force current mode
       fMode = IFVM; 
    }
    else {
        // Force voltage mode
        fMode = VFIM;
    }
    */
	        
    data = pateData & 0x15;
    switch(data){
            case 0x00:
                //Force Resistive, Measure Voltage
                fMode = RFVM;
                break;
            case 0x04:
                //Force Resistive, Measure Current
                fMode = RFIM;
                break;
            case 0x10:
                //Force Voltage, Measure Voltage
                fMode = VFVM;
                break;
            case 0x11:
               //Force Current, Measure Voltage
                fMode = IFVM;
                break;
            case 0x14:
               //Force Voltage, Measure Current
                fMode = VFIM;
                break;
			case 0x15:
               //Force Current, Measure Current
                fMode = IFIM;
                break;
            default:
                fMode = UNKNOWN_FORCEMODE;
       }

	return true;

}
    
 
//##ModelId=4047E4D003DE
bool CSCDPIN96PlanetATE::validateVRange(double rangeval, pate::VRangeSelect &rngSelect) 
{
  //bool status = true;
    //int VRtype = pate::VRangeSelect_Unknown;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    if(((pate::VRange_VR0_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::VRange_VR0_Val + pate::Data_Tolerence))) {
        // VR0 4.0 v range
        rngSelect = pate::VRangeSelect_VR0;
    }
    else if(((pate::VRange_VR1_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::VRange_VR1_Val + pate::Data_Tolerence))) {
        // VR0 8.0 v range
        rngSelect = pate::VRangeSelect_VR1;
    }
    else if(((pate::VRange_VR2_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::VRange_VR2_Val + pate::Data_Tolerence))) {
        // VR0 16.0 v range
        rngSelect = pate::VRangeSelect_VR2;
    }
    else if(((pate::VRange_IR_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::VRange_IR_Val + pate::Data_Tolerence))) {
        // IR 2.0 v range
        rngSelect = pate::VRangeSelect_IR;
    }
    else {
        // Invalid range
        rngSelect = pate::VRangeSelect_Unknown;
        return false;
    }

    //rangetype = VRtype;
    return true;
}
 
//##ModelId=4047E4D10013
bool CSCDPIN96PlanetATE::validateIRange(double rangeval, pate::IRangeSelect &range) 
{
  //bool status = true;
	pate::IRangeSelect rngSelect = pate::IRangeSelect_Unknown;

    // check valid range.
    // Current ranges: 2uA, 8uA, 32uA, 128uA, 512uA, 2mA, 8mA, 32mA 
	if(((pate::IRange_IR0_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::IRange_IR0_Val + pate::Data_Tolerence))) {
        // IR0 2.0uA range
        rngSelect = pate::IRangeSelect_IR0;
    }
	else if(((pate::IRange_IR1_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::IRange_IR1_Val + pate::Data_Tolerence))) {
        // IR1 8.0uA range
        rngSelect = pate::IRangeSelect_IR1;
    }
	else if(((pate::IRange_IR2_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::IRange_IR2_Val + pate::Data_Tolerence))) {
        // IR2 32.0uA range
        rngSelect = pate::IRangeSelect_IR2;
    }
	else if(((pate::IRange_IR3_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::IRange_IR3_Val + pate::Data_Tolerence))) {
        // IR3 128.0uA range
        rngSelect = pate::IRangeSelect_IR3;
    }
    else if(((pate::IRange_IR4_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::IRange_IR4_Val + pate::Data_Tolerence))) {
        // IR4 512.0uA range
        rngSelect = pate::IRangeSelect_IR4;
    }
    else if(((pate::IRange_IR5_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::IRange_IR5_Val + pate::Data_Tolerence))) {
        // IR5 2.0mA range
        rngSelect = pate::IRangeSelect_IR5;
    }
    else if(((pate::IRange_IR6_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::IRange_IR6_Val + pate::Data_Tolerence))) {
        // IR6 8.0mA range
        rngSelect = pate::IRangeSelect_IR6;
    }
    else if(((pate::IRange_IR7_Val - pate::Data_Tolerence) <= rangeval ) && (rangeval <= (pate::IRange_IR7_Val + pate::Data_Tolerence))) {
        // IR7 32.0mA range
        rngSelect = pate::IRangeSelect_IR7;
    }
    else {
        // Invalid range
        range = pate::IRangeSelect_Unknown;
        return false;
    }

    range = rngSelect;
    return true;
}

//##ModelId=4047E4D001F2
bool CSCDPIN96PlanetATE::setVHighLimitLevel(csc::UINT32 grpNo, const double range, const double level)
{
    bool status = true;
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 levelHexValue = 0;
    csc::UINT32 pateAddr = 0x0;
    //csc::UINT32 rangeSelect = 0x0;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

    // Converts to DAC value
    levelHexValue = convertVoltToHex(rngEnum, level);
    pateAddr = A_PE_LVL_CVA_PPMU; // pate::LevelCVA_PPMU_0;

	// Load data to Planet ATE
    // Test point: grpNo here must be started from 4096 to 8191
	status = loadPateData(grpNo, pateAddr, levelHexValue);
    if(status != true) {
        return false;
    }

	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::PPmuLimitVRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;

}
        

//##ModelId=4047E4D00224
bool CSCDPIN96PlanetATE::setVLowLimitLevel(csc:: UINT32 grpNo, const double range, const double level)
{
    bool status = true;
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 levelHexValue = 0;
	csc::UINT32 pateAddr = 0;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

    // Converts to DAC value
    levelHexValue = convertVoltToHex(rngEnum, level);
    pateAddr = A_PE_LVL_CVB_PPMU; // pate::LevelCVB_PPMU_0;

    // Test point: grpNo here must be started from 4096 to 8191
	status = loadPateData(grpNo, pateAddr, levelHexValue);
    if(status != true) {
        return false;
    }

	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::PPmuLimitVRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;

}
        

//##ModelId=4047E4D00256
bool CSCDPIN96PlanetATE::setIHighLimit (csc:: UINT32 grpNo, const double range, const double limit, CSCSDPIN96Nvm *nvm)
{
    bool status = true;
    pate::IRangeSelect iRange = pate::IRangeSelect_Unknown;
    double voltvalue = 0.0;
    pate::VRangeSelect vRange = pate::VRangeSelect_IR; // fixed vrange for current.
    csc::UINT16 levelHexValue = 0;
	csc::UINT32 pateAddr = 0x0;  

    // validate current range
    status = validateIRange(range, iRange);
    if(status != true) {
        return false;
    }

    // Converts current limit value to corresponding voltage value of 2V range.
	// volt = (voltrange * limit) / (2 * Irange)
	//      -IRange|---------------- I --------------| +IRange
	//                               ||
	//                               \/
	//        -1.0v|---------------- V --------------| +1.0v
    voltvalue = (pate::VRange_IR_Val * limit) / (2 * range);
    
	// Converts to DAC value
    levelHexValue = convertVoltToHex(vRange, voltvalue);

    pateAddr = A_PE_LVL_CVA_PPMU; // pate::LevelCVA_PPMU_0;

    // Test point: grpNo here must be started from 4096 to 8191
	status = loadPateData(grpNo, pateAddr, levelHexValue);
    if(status != true) {
        return false;
    }
    
	// Load voltage range to Planet ATE
    status = setVRangeBitField(grpNo, pate::PPmuLimitVRanges, pate::VRangeSelect_IR);
    if(status != true) {
        return false;
    }
    
	// Load current range to Planet ATE
    status = setIRangeBitField(grpNo, iRange);
    if(status != true) {
        return false;
    }

	// Load PPMU Comp MI gain & offset corrections
    status = setPPmuImeasGrp(grpNo, iRange, nvm);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;

}
    
    
//##ModelId=4047E4D00293
bool CSCDPIN96PlanetATE::setILowLimit (csc:: UINT32 grpNo, const double range, const double limit, CSCSDPIN96Nvm *nvm)
{
    bool status = true;
    pate::IRangeSelect iRange = pate::IRangeSelect_Unknown;
    double voltvalue = 0.0;
    pate::VRangeSelect vRange = pate::VRangeSelect_IR; // fixed vrange for current.
    csc::UINT16 levelHexValue = 0;
	csc::UINT32 pateAddr = 0x0;

    // validate current range
    status = validateIRange(range, iRange);
    if(status != true) {
        return false;
    }

    // Converts current limit value to corresponding voltage value of 2V range.
	// volt = (voltrange * limit) / (2 * Irange)
	//      -IRange|---------------- I --------------| +IRange
	//                               ||
	//                               \/
	//        -1.0v|---------------- V --------------| +1.0v
    voltvalue = (pate::VRange_IR_Val * limit) / (2 * range);
    
	// Converts to DAC value
    levelHexValue = convertVoltToHex(vRange, voltvalue);

    pateAddr = A_PE_LVL_CVB_PPMU; // pate::LevelCVB_PPMU_0;

    // Test point: grpNo here must be started from 4096 to 8191
	status = loadPateData(grpNo, pateAddr, levelHexValue);
    if(status != true) {
        return false;
    }

	// Load voltage range to Planet ATE
    status = setVRangeBitField(grpNo, pate::PPmuLimitVRanges, pate::VRangeSelect_IR);
    if(status != true) {
        return false;
    }
    

	// Load current range to Planet ATE
    status = setIRangeBitField(grpNo, iRange);
    if(status != true) {
        return false;
    }

	// Load PPMU Comp MI gain & offset corrections
    status = setPPmuImeasGrp(grpNo, iRange, nvm);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;

}
    

//##ModelId=4047E4D002C5
bool CSCDPIN96PlanetATE::enableVClamp (csc::UINT32 grpNo)	
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
	csc::UINT32 pateAddr = 0x0;

    // Set Cl_En_0 to '1'
    pateData = pate::Cl_En_On;
    pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;

    // Test point: grpNo here must be started from 4096 to 8191
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

	return true;

}
 
//##ModelId=4047E4D002CF
bool CSCDPIN96PlanetATE::disableVClamp (csc:: UINT32 grpNo)
{
    bool status = true;
     csc::UINT16 pateData = 0x0;
     csc::UINT32 pateAddr = 0x0;

     // Set Cl_En_0 to '0'
     pateData = pate::Cl_En_Off;
     pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;

     // Test point: grpNo here must be started from 4096 to 8191
     status = loadPateData(grpNo, pateAddr, pateData);
     if(status != true) {
         return false;
     }

     return true;
}
 

//##ModelId=4047E4D002D9
bool CSCDPIN96PlanetATE::connectPPmu (csc:: UINT32 grpNo)
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
	csc::UINT32 pateAddr = 0x0;

    // Close SV0 relay
    pateData = pate::CPU_SV_0_On;
    pateAddr = A_PE_CPU_FORCE; // pate::PateCPUForce;
    // Test point: grpNo here must be started from 4096 to 8191
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

    pateData = pate::Sel_RT_SV_Off;
    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;  // addr 0x42 on pate
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

    // Setup on Comparator side
    // Sel-MU-A/Sel-MU-B to '1', Sel-CPU-C0 to '0', Sel-Chan0-Mux to '0'
    pateData = pate::Sel_MU_A_On | pate::Sel_MU_B_On | pate::Sel_CPU_C_Off | pate::Sel_Chan_Mux_Off;
    pateAddr = A_PE_COMP_CFG; // pate::CompConfig_Chann0;
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }
    
    return true;

}
    

//##ModelId=4047E4D002ED
bool CSCDPIN96PlanetATE::disconnectPPmu (csc:: UINT32 grpNo)
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
	csc::UINT32 pateAddr = 0x0;

    // Open SV0 relay 
    pateData = pate::CPU_SV_0_Off;
    pateAddr = A_PE_CPU_FORCE; // pate::PateCPUForce;
    // Test point: grpNo here must be started from 4096 to 8191
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

    pateData = pate::Sel_RT_SV_Off;
    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;  // addr 0x42 on pate
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

    // Setup on Comparator side
    // Sel-MU-A/Sel-MU-B to '0' to set to RT mode. /* Sel-Chan0-Mux to '0'*/
    pateData = pate::Sel_MU_A_B_Off; /* | pate::Sel_Chan_Mux_off;*/
    pateAddr = A_PE_COMP_CFG; // pate::CompConfig_Chann0;
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

	return true;

}
    
bool CSCDPIN96PlanetATE::connectPPmuByPattern (csc:: UINT32 grpNo)
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
    csc::UINT32 pateAddr = 0x0;

    // Simply don't change state of SV relay

    // Ensures that SV control is done by Hi-Z (RT_SV_En) signal, instead of SV_n, which is not connected on DPIN96.
    // Refer to page 15 'Driver Detailed Diagram' of Venus chip manual
    // Move this function as part of init code, sice this must be fixed to choose 
    pateData = pate::Sel_RT_SV_On; // Value must be 0x30, but don't have right constant defined in CPateRegDef.h for this use, so borrowing Sel_RT_SV_On for now.
    pateAddr = A_PE_DRV_CFG; // pate::Pate_Driver_Config_0;  // addr 0x41 on pate
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

    // Let Hi-Z (RT_SV_En) to take control of SV switch.
    pateData = pate::Sel_RT_SV_On;
    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;  // addr 0x42 on pate
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

    // Essentially do the same thing as 'disconnect()' for comparator side.
    // Setup on Comparator side
    // Sel-MU-A/Sel-MU-B to '0' to set to RT mode. /* Sel-Chan0-Mux to '0'*/
    pateData = pate::Sel_MU_A_B_Off; /* | pate::Sel_Chan_Mux_off;*/
    pateAddr = A_PE_COMP_CFG; // pate::CompConfig_Chann0;
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

    return true;
}
    

//##ModelId=4047E4D00333
bool CSCDPIN96PlanetATE::turnOn (csc:: UINT32 grpNo, bool clearTightLoop)
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
	csc::UINT32 pateAddr = 0x0;

    // Enable Pin PMU. PPMU-En0 to '1' 
    // Clear TightLoop if clearTightLoop true; otherwise, set TightLoop.
    pateData = pate::PPMU_En_On | (clearTightLoop ? pate::Tight_Loop_Off : pate::Tight_Loop_On);
    pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

	return true;

}

//##ModelId=4047E4D0033D
bool CSCDPIN96PlanetATE::turnOff (csc:: UINT32 grpNo, bool setTightLoop)
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
	csc::UINT32 pateAddr = 0x0;

    // Enable Pin PMU. PPMU-En0 to '0'
    // Set TightLoop if setTightLoop is true; otherwise, clear TightLoop
    pateData = pate::PPMU_En_Off | (setTightLoop ? pate::Tight_Loop_On : pate::Tight_Loop_Off);
    pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;
    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false;
    }

	return true;
}
  

// Check pass/fail status of each channel on the list. Store failed channel number
// on failChanList.
//##ModelId=4047E4D00365
bool CSCDPIN96PlanetATE::getPPmuFailChanList(vector<csc::UINT32>* pChanList, 
                                             vector<csc::UINT32>& failChanList)
{
    bool status = true;
    csc::UINT32 pinNum = 0;
    csc::UINT32 pateAddr = 0;
    csc::UINT16 pateData = 0;

    if(!failChanList.empty()){
        failChanList.clear();
    }

    pateAddr = A_PE_COMP_DIAG; // pate::CompDiag_Chann0;             

    for (unsigned int i = 0; i < pChanList->size(); ++i) {
        pinNum = (*pChanList)[i];
        pateData = 0;

        status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
        if(status == false) {
            return false;
        }

        // Check bit 14, 15. 
        // PASS means bit(15) = 1, bit(14) = 0 by Venus Doc  
        pateData = pateData & 0xC000;
        if(pateData != pate::PPmu_CmpBits) {
            // indicates one or both bit 14, 15 are set. 
            failChanList.push_back(pinNum);
        }
    }

    return true;
}

// Check the status of give channel list. Any pin fails, stop search
// and returns failStatus to caller.
//##ModelId=4047E4D00379
bool CSCDPIN96PlanetATE::getPPmuChanListFailStatus(vector<csc::UINT32>* pChanList, 
                               CSCControlFlags& failStatus)
{
    bool status = true;
    csc::UINT32 pinNum = 0;
    csc::UINT32 pateAddr = 0;
    csc::UINT16 pateData = 0;

    pateAddr = A_PE_COMP_DIAG; // pate::CompDiag_Chann0;             

    failStatus = PASS;
    for (unsigned int i = 0; i < pChanList->size(); ++i) {
        pinNum = (*pChanList)[i];
        pateData = 0;

        status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
        if(status == false) {
            return false;
        }

        // Check bit 14, 15. 
        pateData = pateData & 0xC000;
        if(pateData != pate::PPmu_CmpBits) {
            // If any pin is failed, stop search and return. 
            failStatus = FAIL;
            break;
        }
    }

    return true;
}

// Read back data from the board
//##ModelId=4047E4D00152
bool CSCDPIN96PlanetATE::readFromHW(csc::UINT32 pciAddr, csc::UINT32 &data)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, dpin96::Page_IC_0);
    data = reg.read(pciAddr);
    return true;
}


//##ModelId=4047E4D1009F
bool CSCDPIN96PlanetATE::getVRangeEnumFromHW(csc::UINT32 pinNum, 
                                             pate::VRangeType rngType, 
                                             pate::VRangeSelect &rngSelect)
{
	bool status = true;
	csc::UINT16 pateData  = 0;
    csc::UINT32 tempData  = 0;
    //csc::UINT32 rangeBits = 0; 
    csc::UINT32 pateAddr  = 0;
    int rngIndex = 0;
    
    pate::VRangeSelect vRngEnum[] = {
        pate::VRangeSelect_VR0,
        pate::VRangeSelect_VR1,
        pate::VRangeSelect_VR2,
        pate::VRangeSelect_IR
    };

    if(Core::TesterBusIf().isSimMode())
    {
        // CSC00083079
        pateData = getPePpmuVrCache();
    }
    else
    {
        pateAddr = A_PE_PPMU_VR; // pate::PPMUDCLevelRanges_Chann0;

        status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);

        if(status == false) {
            return false;
        }
    }

    // mask the lower 16 bits
    tempData = pateData & 0xFFFF;

    switch(rngType) {
        case pate::DrVRanges:
            //rngIndex = pateData & pate::DCVRang_Drive_Bits;     // bits<1:0>
            // cko purify complain 16 bit data and 32bit data
            rngIndex = tempData & pate::DCVRang_Drive_Bits;
            break;

        case pate::CmpVRanges:
            //rngIndex = (pateData & pate::DCVRang_Comp_Bits) >> 3;     // bits<4:3>
            rngIndex = (tempData & pate::DCVRang_Comp_Bits) >> 3;  
            break;

        case pate::VForceClampRanges:
            //rngIndex = (pateData & pate::DCVRang_FV_Bits) >> 6;     // bits<7:6>            
            rngIndex = (tempData & pate::DCVRang_FV_Bits) >> 6;  
            break;

        case pate::PPmuLimitVRanges:
            //rngIndex = (pateData & pate::DCVRang_PPmu_Bits) >> 9;     // bits<10:9>
            rngIndex = (tempData & pate::DCVRang_PPmu_Bits) >> 9;  
            break;

        default:
            return false;                 // unknown votlage range type
            break;
    }

    rngSelect = vRngEnum[rngIndex];

	return true;
}


//##ModelId=4047E4D001AC
bool CSCDPIN96PlanetATE::getVRangeValFromHW(csc::UINT32 pinNum, 
                                            pate::VRangeType rngType, 
                                            double &rngValue) 
{

	bool status = true;
	csc::UINT16 pateData = 0;
	csc::UINT32 rngIndex = 0;
    csc::UINT32 pateAddr = 0;
    csc::UINT32 tempData = 0;
    //double rangevalue = 0.0;
    
    double vRngVal[] = {
        pate::VRange_VR0_Val,
        pate::VRange_VR1_Val,
        pate::VRange_VR2_Val,
        pate::VRange_IR_Val
    };

    if(Core::TesterBusIf().isSimMode())
    {
        // CSC00083079
        pateData = getPePpmuVrCache();
    }
    else
    {
        pateAddr = A_PE_PPMU_VR; // pate::PPMUDCLevelRanges_Chann0;

        status  = getPateDataFromHWByPin(pinNum, pateAddr, pateData);

        if(status == false) {
            return false;
        }
   }

    tempData= pateData & 0xffff;

    switch(rngType) {
        case pate::DrVRanges:
            rngIndex = tempData & pate::DCVRang_Drive_Bits;     // bits<1:0>
            break;

        case pate::CmpVRanges:
            rngIndex = (tempData & pate::DCVRang_Comp_Bits) >> 3;     // bits<4:3>
            break;

        case pate::VForceClampRanges:
            rngIndex = (tempData & pate::DCVRang_FV_Bits) >> 6;     // bits<7:6>
            break;

        case pate::PPmuLimitVRanges:
            rngIndex = (tempData & pate::DCVRang_PPmu_Bits) >> 9;     // bits<10:9>
            break;

        default:
            return false;                 // unknown votlage range type
            break;
    }

    rngValue =  vRngVal[rngIndex];

	return true;
}


// Read back data from Planet ATE of given pin number
//##ModelId=4047E4D10045
bool CSCDPIN96PlanetATE::getPateDataFromHWByPin(csc::UINT32 pinNum, 
                                                csc::UINT32 pateOffset, 
                                                csc::UINT16 &hexCode)
{
    bool status = true;
	csc::UINT32 pciData = 0;
    csc::UINT32 pciAddr = 0;

    // Test point: pinNum must be from 0 to 95.  
    // Write group number to IC_CH_REG (addr 0x0001)
    // To read back data, the grpNo to use is on reserved Diagno area where 
    // grpNo to pin number is one-to-one map. Diagno area are at first 3k, but not
    // start from 0. The offset is set during loading the job.
    pciAddr = A_IC_CH_REG; // dpin96::IC_CH_REG;
    pciData = pinNum + m_iIODiagSigMapOffset;
     
    // Make sure Planet ATE is ready.
    status = writeToHW(pciAddr, pciData);
    if(status != true) {
        return false;
    }  

    // Read back data from Planet ATE chip
    pciAddr = pateOffset;
    pciData = 0;

    // Make sure Planet ATE is ready.
    status = readFromHW(pciAddr, pciData);
    if(status != true) {
        return false;
    }  

    hexCode = pciData & 0xFFFF;

	return true;
}


// Convert voltage hex code to voltage value upon the range
//##ModelId=4047E4D10081
bool CSCDPIN96PlanetATE::convertVHexToValue(pate::VRangeSelect rngType, 
                                            csc::UINT16 hexValue, 
                                            double &value)
{
  //bool status = true;
    double tempvalue = 0.0;

    switch (rngType) {
        case pate::VRangeSelect_VR0:
            //voltage -0.5 to +3.5 volt
            //hex code 0x0000 to 0xFFFF
            tempvalue = hexValue * VR_RES_VR0;
            tempvalue = tempvalue - 0.5;
            break;

       case pate::VRangeSelect_VR1:
            //voltage -1.0 to +7.0 volt
            //hex code 0x0000 to 0xFFFF
		    tempvalue = hexValue * VR_RES_VR1;
            tempvalue = tempvalue - 1.0;
            break;

        case pate::VRangeSelect_VR2:
            //voltage -2.0 to +14.0 volt
            //hex code 0x0000 to 0xFFFF
            tempvalue = hexValue * VR_RES_VR2;
            tempvalue = tempvalue - 2.0;           
            break;

        case pate::VRangeSelect_IR:
            //voltage -1.0 to +1.0 volt
            //hex code 0x0000 to 0xFFFF
            tempvalue = hexValue * VR_RES_IR;
            tempvalue = tempvalue - 1.0;
            break;

        default:
            return false;                            
            break;

    }

    value = tempvalue;
    return true;

}


// Get current range setting from planet ATE HW
//##ModelId=4047E4D00397
bool CSCDPIN96PlanetATE::getIRangeValFromHW(csc::UINT32 pinNum, double &rngValue) 
{
  bool status = true;
  csc::UINT16 pateData = 0;
  csc::UINT32 rangeBits = 0;
  csc::UINT32 pateAddr = 0;
  //csc::UINT32 tempData = 0;
  double rangevalue = 0.0;

    // Get current range setting on HW                                             
    pateAddr = A_PE_PPMU_IR; // pate::PPMUIRanges_Chann0;

    status   = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    //tempData = static_cast < csc::UINT32 > (pateData & 0xffff);
    if(status == false) {
        return false;
    }

    rangeBits = pateData & pate::DCIRange_Bits;     // bit 0 to 7
    switch(rangeBits) {
        case pate::DCIRange_IR0_Bit:
            rangevalue = pate::IRange_IR0_Val;
            break;

        case pate::DCIRange_IR1_Bit:
            rangevalue = pate::IRange_IR1_Val;
            break;
 
		case pate::DCIRange_IR2_Bit: 
            rangevalue = pate::IRange_IR2_Val;
            break;
 
		case pate::DCIRange_IR3_Bit:
            rangevalue = pate::IRange_IR3_Val;
            break;

        case pate::DCIRange_IR4_Bit:
            rangevalue = pate::IRange_IR4_Val;
            break;

        case pate::DCIRange_IR5_Bit:
            rangevalue = pate::IRange_IR5_Val;
            break;
 
		case pate::DCIRange_IR6_Bit: 
            rangevalue = pate::IRange_IR6_Val;
            break;
 
		case pate::DCIRange_IR7_Bit:
            rangevalue = pate::IRange_IR7_Val;
            break;

        default:
            return false;                 // unknown votlage range
            break;
    }

    rngValue = rangevalue;

	return true;
}


// For use by calibration software:  indicates whether to apply, or re-apply,
// cal values when changing range.         BJW, 2007-01-12
// This flag applies for any of these four range-related cal value groups:
//    Driver levels, Comparator Thresholds, PMU comparator thresholds, or
//    voltage clamps.
// Force Current cal values are handled elsewhere. 
void CSCDPIN96PlanetATE::setApplyCalWithRangeChange(bool state, bool setToMidrange)
{
   if ( state == true && setToMidrange == true ) {

       pate::VRangeSelect vRngSelect = pate::VRangeSelect_VR1;
       pate::IRangeSelect iRangeSelect = pate::IRangeSelect_IR3;

       for ( csc::UINT32 pinNum = 0 ; pinNum < dpin96::IC_VPM_IO_CHAN_NUM ; ++pinNum ) {

	   // set A_PE_V_FI gain ie A_PE_GN_V_FI
	   csc::UINT16 gainValue = m_nvm->getPpmuFIGainCor(  pinNum, iRangeSelect);
	   writeIForceGainCor( pinNum, gainValue);

	   // set A_PE_V_FI offset ie A_PE_OFS_V_FI
	   csc::UINT16 offsetValue = m_nvm->getPpmuFIOffsetCor( pinNum, iRangeSelect);
	   writeIForceOffsetCor( pinNum, offsetValue );

	   // set A_PE_V_FI gain and offset 
	   // ie. A_PE_GN_V_FV and A_PE_OFS_V_FV 
	   applyPMUFVCalPerChannel( pinNum, vRngSelect );

	   // set A_PE_CVA_PPMU A_PE_CVA_PPMU gain and offset 
	   // ie A_PE_GN_CVA_PPMU  A_PE_GN_CVB_PPMU
	   //    A_PE_OFS_CVA_PPMU A_PE_OFS_CVB_PPMU
	   applyPMUComparatorCalPerChannel( pinNum, vRngSelect);

       }
   }

   m_applyCalWithRange = state;
}

bool CSCDPIN96PlanetATE::getApplyCalWithRangeChange(void)
{
   return(m_applyCalWithRange);
}


bool CSCDPIN96PlanetATE::applyPMUComparatorCalPerGroup(csc::UINT32 grpNo, 
						       csc::UINT32 rngSelect)
{
   bool status = true;

//   if (grpNo >= dpin96::IC_VPM_IO_CHAN_NUM) {

       VectorOfChannels vecOfChnls;
       getActiveChannels ( vecOfChnls, grpNo );

       VectorOfChannels::iterator itor = vecOfChnls.begin ( );

       for ( ; itor != vecOfChnls.end ( ); ++itor ) {
            // Call apply cal for a single selected channel.
	   if ( applyPMUComparatorCalPerChannel( *itor, rngSelect) == false ) {
               cerr << "Failure applying PMU FV cal recursively  for chan " << *itor << endl;
               status = false;
	   }
       }
//  }

   return( status );
}


bool CSCDPIN96PlanetATE::applyPMUFVCalPerGroup(csc::UINT32 grpNo, 
                                      csc::UINT32 rngSelect)
{
   bool status = true;

   if (grpNo >= dpin96::IC_VPM_IO_CHAN_NUM) {
      // if channel # (grpNo) > 95, then we must "unwind" the group number,
      // and iterate over each channel, one at a time.  Read the IC_CH_ACTIVE
      // register from hardware to do this.
       VectorOfChannels vecOfChnls;
       getActiveChannels ( vecOfChnls, grpNo );

       VectorOfChannels::iterator itor = vecOfChnls.begin ( );

       for ( ; itor != vecOfChnls.end ( ); ++itor ) {
	   if ( applyPMUFVCalPerChannel( *itor, rngSelect) == false ) {
               cerr << "Failure applying PMU FV cal recursively  for chan " << *itor << endl;
               status = false;
	   }
       }
   }

   return( status );
}


bool CSCDPIN96PlanetATE::applyPMUComparatorCalPerChannel(csc::UINT32 chan, 
                                      csc::UINT32 rngSelect)
{
   bool status = true;

   // Channel # is per board; i.e. 0<= chan <= 95.  Group number is global for
   // all DPIN96 boards, and 0<= gpNo <= 8191.
   unsigned int grpNo = chan + m_iIODiagSigMapOffset;

   if ((getApplyCalWithRangeChange() == true) &&
       (m_previousPMUComparatorRange[chan] != rngSelect)) {
      // Now, load cal values for the selected range into the
      // hardware DAC's.
      unsigned int CVA_gain, CVB_gain;
      unsigned int CVA_offset, CVB_offset;
      switch (rngSelect)  {
      case pate::Set_Ppmu_VRange_VR1 :   // 8V range
         // CVA == VOH, CVB == VOL
         CVA_gain   = m_nvm->getLevelGainCor(chan, pate::Level_CVA_PPMU);
         CVB_gain   = m_nvm->getLevelGainCor(chan, pate::Level_CVB_PPMU);
         CVA_offset = m_nvm->getLevelOffsetCor(chan, pate::Level_CVA_PPMU);
         CVB_offset = m_nvm->getLevelOffsetCor(chan, pate::Level_CVB_PPMU);
         break;
      default:
         // We don't currently calibrate anything except VR1.
         CVA_gain   = DEFAULT_GAIN_COR;
         CVB_gain   = DEFAULT_GAIN_COR;
         CVA_offset = DEFAULT_OFFSET_COR;
         CVB_offset = DEFAULT_OFFSET_COR;
         break;
      }

      status = loadPateData(grpNo, A_PE_GN_CVA_PPMU, CVA_gain);
      if (status != true) {
         cerr << "Failure loading A_PE_GN_CVA_PPMU for grpNo " << grpNo << endl;
         return false;
      }
      status = loadPateData(grpNo, A_PE_GN_CVB_PPMU, CVB_gain);
      if (status != true) {
         cerr << "Failure loading A_PE_GN_CVB_PPMU for grpNo " << grpNo << endl;
         return false;
      }
      status = loadPateData(grpNo, A_PE_OFS_CVA_PPMU, CVA_offset);
      if (status != true) {
         cerr << "Failure loading A_PE_OFS_CVA_PPMU for grpNo " << grpNo << endl;
         return false;
      }
      status = loadPateData(grpNo, A_PE_OFS_CVB_PPMU, CVB_offset);
      if (status != true) {
         cerr << "Failure loading A_PE_OFS_CVB_PPMU for grpNo " << grpNo << endl;
         return false;
      }

      // Don't update the previous value cache until all writes to hardware
      // have succeeded.
      m_previousPMUComparatorRange[chan] = rngSelect;
   }

   return(true);

}


bool CSCDPIN96PlanetATE::applyPMUFVCalPerChannel(csc::UINT32 chan, 
                                      csc::UINT32 rngSelect)
{
   bool status = true;

   // Channel # is per board; i.e. 0<= chan <= 95.  Group number is global for
   // all DPIN96 boards, and 0<= gpNo <= 8191.
   unsigned int grpNo = chan + m_iIODiagSigMapOffset;


   assert ( chan < dpin96::IC_VPM_IO_CHAN_NUM );
   if ( chan >= dpin96::IC_VPM_IO_CHAN_NUM ) return false;

   if ((getApplyCalWithRangeChange() == true) &&
       (m_previousFVrange[chan] != rngSelect)) {
      // Now, load cal values for the selected range into the
      // hardware DAC's.
      unsigned int gain;
      unsigned int offset;
      switch (rngSelect)  {
      case pate::Set_FV_VRange_VR2:   // 16V range
         gain   = m_nvm->getLevelFV16GainCor(chan);
         offset = m_nvm->getLevelFV16OffsetCor(chan);
         break;
      case pate::Set_FV_VRange_VR1:   // 8V range
      default:
         gain   = m_nvm->getLevelGainCor(chan, pate::Level_V_VForce);
         offset = m_nvm->getLevelOffsetCor(chan, pate::Level_V_VForce);
         break;
      }
      m_previousFVrange[chan] = rngSelect;
      status = loadPateData(grpNo, A_PE_GN_V_FV, gain);
      if (status != true) {
         cerr << "Failure loading PE_GN_V_FV for grpNo " << grpNo << endl;
         return false;
      }
      status = loadPateData(grpNo, A_PE_OFS_V_FV, offset);
      if (status != true) {
         cerr << "Failure loading PE_OFS_V_FV for grpNo " << grpNo << endl;
         return false;
      }
   }

   return(true);

}

//##ModelId=4047E4D100C7
bool CSCDPIN96PlanetATE::setVRangeBitField(csc::UINT32 grpNo, 
                                           pate::VRangeType rngType, 
                                           pate::VRangeSelect rngSelect)
{
	bool status = true;
	csc::UINT32 pateAddr = 0x0;
	csc::UINT32 rangeSelect = 0x0;

    unsigned int drVranges [] = {
        pate::Set_Dr_VRange_VR0,
        pate::Set_Dr_VRange_VR1,
        pate::Set_Dr_VRange_VR2/*,
        pate::Set_Dr_VRange_IR*/
    };
    
    unsigned int cmpVranges [] = {
        pate::Set_Cmp_VRange_VR0,
        pate::Set_Cmp_VRange_VR1,
        pate::Set_Cmp_VRange_VR2/*,
        pate::Set_Cmp_VRange_IR*/
    };
         
    unsigned int fvVranges [] = {
        pate::Set_FV_VRange_VR0,
        pate::Set_FV_VRange_VR1,
        pate::Set_FV_VRange_VR2/*,
        pate::Set_FV_VRange_IR,*/
    };

    unsigned int ppmuVranges [] = {
        pate::Set_Ppmu_VRange_VR0,
        pate::Set_Ppmu_VRange_VR1,
        pate::Set_Ppmu_VRange_VR2,
        pate::Set_Ppmu_VRange_IR
    };


	// Load range to Planet ATE
	pateAddr = A_PE_PPMU_VR; // pate::PPMUDCLevelRanges_Chann0;
	
    switch(rngType) {
            // Driver range for DVH, DVL, VTT
	    case pate::DrVRanges:
            rangeSelect = drVranges[rngSelect];
		    break;

            // Hi-speed comparator range:  CVA, CVB  (VOH, VOL)
	    case pate::CmpVRanges:
            rangeSelect = cmpVranges[rngSelect];
		    break;

            // PMU FV and Voltage Clamps
	    case pate::VForceClampRanges:
               rangeSelect = fvVranges[rngSelect];
               if (getApplyCalWithRangeChange() == true) {
                  status = applyPMUFVCalPerGroup(grpNo, rangeSelect);
                  if (status != true) {
                     cerr << "Failure applying PMU FV cal data for group " << grpNo << endl;
                     return false;
                  }
               }
               break;

            // PMU comparators (CVA-PPMU, CVB-PPMU)
        case pate::PPmuLimitVRanges:
			rangeSelect = ppmuVranges[rngSelect];
           if (getApplyCalWithRangeChange() == true) {
              status = applyPMUComparatorCalPerGroup(grpNo, rangeSelect);
              if (status != true) {
                 cerr << "Failure applying PMU Comparator cal data for group " << grpNo << endl;
                 return false;
              }
           }
		    break;

        default: 
               cerr << "Unknown Range select value in setVRangeBitField" << endl;
               return false;
               break;
	}

    if(Core::TesterBusIf().isSimMode())
    {
        // CSC00083079
        setPePpmuVrCache(rangeSelect);
    }
    else
    {
        status = loadPateData(grpNo, pateAddr, rangeSelect);
        if(status != true) {
            cerr << "Failure loading PATE range select reg for group " << grpNo << endl;

            return false;
        }
    }
	return true;
}


//##ModelId=4047E4D100E5
bool CSCDPIN96PlanetATE::setIRangeBitField(csc::UINT32 grpNo, pate::IRangeSelect range)
{
	bool status = true;
	csc::UINT32 pateAddr = 0x0;
	csc::UINT32 rangeSelect = 0x0;

	// Load range to Planet ATE
	pateAddr = A_PE_PPMU_IR; // pate::PPMUIRanges_Chann0;
	switch(range) {
	    case pate::IRangeSelect_IR0:
            rangeSelect = pate::Set_IRange_IR0;
		    break;

	    case pate::IRangeSelect_IR1:
            rangeSelect = pate::Set_IRange_IR1;
		    break;

	    case pate::IRangeSelect_IR2:
			rangeSelect = pate::Set_IRange_IR2;
		    break;

        case pate::IRangeSelect_IR3:
			rangeSelect = pate::Set_IRange_IR3;
		    break;

        case pate::IRangeSelect_IR4:
			rangeSelect = pate::Set_IRange_IR4;
		    break;

        case pate::IRangeSelect_IR5:
			rangeSelect = pate::Set_IRange_IR5;
		    break;

        case pate::IRangeSelect_IR6:
			rangeSelect = pate::Set_IRange_IR6;
		    break;

        case pate::IRangeSelect_IR7:
			rangeSelect = pate::Set_IRange_IR7;
		    break;

        default: 
			return false;
			break;
	}
#ifdef D96_PATE_DEBUG
        std::cout << "-- Reg: A_PE_PPMU_IR rangeSelect = " << std::hex << rangeSelect << std::endl;
#endif

    // Test point: grpNo here must be started from 4096 to 8191
	status = loadPateData(grpNo, pateAddr, rangeSelect);
    if(status != true) {
        return false;
    }

    return true;
}


//##ModelId=4047E4D00166
bool CSCDPIN96PlanetATE::setForceHi (csc::UINT32 grpNo)
{
    csc::UINT16 pateData = 0x0;
    csc::UINT32 pateAddr = 0x0;
    //csc::Channel chanNum = 0;

  pateAddr =  A_PE_DRV_DIN_T;
  pateData =  0x3f6;  
  if( loadPateData( grpNo, pateAddr, pateData ) == false ) {
    return false;
  }
  
  // CR27541: set to enable the drvier on this function.   
    // Set CPU_D0 to '1' to force data high, set CPU_En to '1' on Central register.
    pateData = pate::PATE_CPU_DRV_0_HI | pate::PATE_CPU_DRV_0_ENABLE;
  pateData = pateData & M_PE_CPU_FORCE;
    pateAddr = A_PE_CPU_FORCE; // pate::PateCPUForce;

  
  if( loadPateData(grpNo, pateAddr, pateData) == false ) {
      return false;
  }

    // Set Sel_RT_D0 to '0' on driver side, Set Sel_RT_En0 on enable side to '0' 
  // Set Hold-D0 to  '0' and  Hold-En0 to '0' 
  // expected result 0x280A
  pateData = pate::Sel_RT_D0_Off | pate::Sel_RT_En0_Off |
    pate::Sel_Hold_En_Off | pate::Sel_Hold_D_Off;
  pateData = pateData & M_PE_DRV_CNTL;
  
  pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;
  

  if( loadPateData(grpNo, pateAddr, pateData) == false ) {
        return false;
    }

  return true;
}

//##ModelId=4047E4D00170
bool CSCDPIN96PlanetATE::setForceLo (csc::UINT32 grpNo)
{
  csc::UINT16 pateData = 0x0;
  csc::UINT32 pateAddr = 0x0;
  
  pateAddr =  A_PE_DRV_DIN_T;
  pateData =  0x3f6;  // driver terminator
  if( loadPateData( grpNo, pateAddr, pateData ) == false ) {
    return false;
  }


  // CR27541: set to enable the drvier on this function.
    // Set CPU_D0 to '0' to force data low, set CPU_En to '1' on Central register.
    pateData = pate::PATE_CPU_DRV_0_LO | pate::PATE_CPU_DRV_0_ENABLE;
  pateData = pateData & M_PE_CPU_FORCE;
  pateAddr = A_PE_CPU_FORCE; // pate::PateCPUForce;
  if( loadPateData(grpNo, pateAddr, pateData)== false ){
    return false;
  }

    // Set Sel_RT_D0 to '0' on driver side, set Sel_RT_En to '0' to set to CPU mode
  pateData = pate::Sel_RT_D0_Off | pate::Sel_RT_En0_Off |
             pate::Sel_Hold_En_Off | pate::Sel_Hold_D_Off;
  pateData = pateData & M_PE_DRV_CNTL;

  pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;
  if( loadPateData(grpNo, pateAddr, pateData) == false ) {
    return false;
  }

  return true;
}


// This API to complement setForceLo/Hi/Pattern.  When in drive mode VIHH (VTT), 
// this is the only way to statically force VIHH.
bool CSCDPIN96PlanetATE::setForceOff (csc::UINT32 grpNo)
{

	return driverDisable(grpNo);
}


// 6/1/04 KS
// CR26772: This API set both driver data/enable side to RT mode 
//##ModelId=4047E4D00184
bool CSCDPIN96PlanetATE::setForcePattern (csc::UINT32 grpNo)
{
  bool status = true;
  csc::UINT16 pateData = 0x0;
  csc::UINT32 pateAddr = 0x0;
  

  pateAddr =  A_PE_DRV_DIN_T;
  pateData =  0x3f6;  // driver terminator
  if( loadPateData( grpNo, pateAddr, pateData ) == false ) {
    return false;
  }

  // Set both Driver Data/ Enable side to RT mode.
  // No Hold Mode
  // expected result 0x280F
  pateData = pate::Sel_RT_D0_On | pate::Sel_RT_En0_On |
    pate::Sel_Hold_En_Off | pate::Sel_Hold_D_Off;
  pateData = pateData & M_PE_DRV_CNTL;  
  pateAddr = A_PE_DRV_CNTL; //pate::Pate_Driver_Cntrl_0;

  status = loadPateData(grpNo, pateAddr, pateData);
  if(status != true) {
    return false;
  }
  
  return true;
}

bool CSCDPIN96PlanetATE::setForceHold( csc::UINT32 grpNo ) 
{
  csc::UINT16 pateData = 0x0;
  csc::UINT32 pateAddr = 0x0;
  
  // RT mode and Hold On
  // expected result 0x3C0F
  pateAddr = A_PE_DRV_CNTL;
  pateData = pate::Sel_Hold_En_On | pate::Sel_Hold_D_On | 
    pate::Sel_RT_En0_On |     pate::Sel_RT_D0_On;
  pateData = pateData & M_PE_DRV_CNTL;

  if( loadPateData(grpNo, pateAddr, pateData) == false ) {
    return false;
  }

  // switch the mux at Sel_DBP and Sel_En_BP
  pateAddr =  A_PE_DRV_DIN_T;
  pateData =  0x280;  // driver terminator
  if( loadPateData( grpNo, pateAddr, pateData ) == false ) {
    return false;
  }  

  return true;
}



//##ModelId=4047E4D0018E
bool CSCDPIN96PlanetATE::getForce (csc::UINT32 pinNum, CSCVForceMode& state)
{
    //bool isDataPattern = false;
    //csc::UINT32 evenPinNum = 0;
    csc::UINT16 pateData = 0;
    csc::UINT32 pateAddr = 0;
    csc::UINT32 cpu_DBit = 0;
    csc::UINT32 rt_DBit = 0;
    csc::UINT32 rt_EnBit = 0;

    csc::UINT32 hold_DBit  = 0;
    csc::UINT32 hold_EnBit = 0;
    //csc::UINT32 cpu_En0Bit= 0;

    // To determine voltage force type:
    //                             Driver Control register          CPU Force on Central register
    // Force High:                      CPU_Dx = '1'                 Sel_RT_Dx = '0'
    // Force Low:                       CPU_Dx = '0'                 Sel_RT_Dx = '0'
    // Data Pattern:                                                 Sel_RT_Dx = '1'    
    pateAddr = A_PE_CPU_FORCE; // pate::PateCPUForce;

    if( getPateDataFromHWByPin(pinNum, pateAddr, pateData) == false ){
        return false;
    }

    cpu_DBit = pateData & 0x1; // bit 0, PE_CPU_D
    //cpu_En0Bit=pateData & 0x4; // bit 2, CPU_En0
    
    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;
    pateData = 0;
    if( getPateDataFromHWByPin(pinNum, pateAddr, pateData) == false ) {
        return false;
    }

    rt_DBit = pateData & 0x1; // bit 0, Sel_RT_D 
    rt_EnBit = pateData & 0x4; // bit 2, Sel_RT_En

    hold_DBit  = pateData & 0x0400;  // bit 10 Hold_D
    hold_EnBit = pateData & 0x1000;  // bit 12 Hold_D_En


    //PDIN96 FORCE_OFF is same as disable driver
    CSC::DMD::CSCDriverStatus drstatus;
    if (getDriverStatus(pinNum, drstatus) && drstatus==DRIVER_DISABLE){
        state=FORCE_OFF;
    }

    else if(cpu_DBit && (rt_DBit == 0) && (hold_DBit==0) && 
       (hold_EnBit==0)) {
        //isForceHi = true;
        //isForceLo = false;
        state = FORCE_HI;
    }     
    else if((cpu_DBit == 0) && (rt_DBit== 0) && (hold_DBit==0) && 
	    (hold_EnBit==0)){
        //isForceHi = false;
        //isForceLo = true;
        state = FORCE_LO;
    }
    else if(rt_DBit && rt_EnBit && (hold_DBit==0) && 
	    (hold_EnBit==0)) {
        //isDataPattern = true;
        state = FORCE_PATTERN;
    }
    else if((rt_DBit) && (rt_EnBit) && (hold_DBit) && 
	    (hold_EnBit)) {
      state = FORCE_HOLD;
    }
    else {
        state = UNKNOWN_VFORCEMODE;
    }

    /*
    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;
    pateData = 0;
    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    if(status == false) {
        return false;
    }

    data = pateData & 0x5; // bit 0, Sel_RT_D; bit 2, Sel_RT_En  
    

    if(rt_DBit && rt_EnBit) {
        isDataPattern = true;
    }
    //else {
    //    isDataPattern = false;
    //}

    if(isDataPattern == true){
        state = FORCE_PATTERN; 
    }
    else {
        if(isForceHi == true){
            state = FORCE_HI;
        }
        if(isForceLo == true){
            state = FORCE_LO;
        }
    }
    */

    return true;
}
       
//##ModelId=4047E4CF01D3
bool CSCDPIN96PlanetATE::writeVih(csc::UINT32 grpNo, double vih, double range)
{
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 hexValue = 0;
	csc::UINT32 pateAddr = 0;
    bool status = true;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

	hexValue = convertVoltToHex( rngEnum, vih);
    // Load to channel 0
    pateAddr = A_PE_LVL_DVH; // pate::Pate_DVH_0;
	
    status = loadPateData(grpNo, pateAddr, hexValue);
    if(status != true) {
        return false;
    }
    
	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::DrVRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;
}

//##ModelId=4047E4CF01F2
bool CSCDPIN96PlanetATE::readVih(csc::UINT32 pinNum, double &vih)
{
    csc::UINT32 pateAddr = 0x0;
	//csc::UINT32 pateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::DrVRanges, rngSelect);
    if(status == false) {
        return false;
    }

    // Get vih hex code from HW
    hexValue = 0;

    pateAddr = A_PE_LVL_DVH; // pate::Pate_DVH_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts dac code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    vih = value;

    return true;
}
   
//##ModelId=4047E4CF020F
bool CSCDPIN96PlanetATE::writeVil(csc::UINT32 grpNo, double vil, double range)
{
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 hexValue = 0;
	csc::UINT32 pateAddr = 0;
    bool status = true;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

	hexValue = convertVoltToHex( rngEnum, vil);
    // Load to channel 0
    pateAddr = A_PE_LVL_DVL; // pate::Pate_DVL_0;
	
//#ifdef CSC_BENCHMARK_EN
//	wrtVilTracer.specify( "M:" );
//	wrtVilTracer.TimeStart( "TRACER_WRITE_VIL_LOG", "IGNORE" );
//#endif
    status = loadPateData(grpNo, pateAddr, hexValue);
//#ifdef CSC_BENCHMARK_EN
//	wrtVilTracer.TimeEnd( "TRACER_WRITE_VIL_LOG", "WRITE_VIL_BENCHMARK" );
//#endif
    if(status != true) {
        return false;
    }
    
	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::DrVRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;
}

//##ModelId=4047E4CF022D
bool CSCDPIN96PlanetATE::readVil(csc::UINT32 pinNum, double &vil)
{
    csc::UINT32 pateAddr = 0x0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::DrVRanges, rngSelect);
    if(status == false) {
        return false;
    }

    // Get vih hex value
    hexValue = 0;

    pateAddr = A_PE_LVL_DVL; // pate::Pate_DVL_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts dac code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    vil = value;

    return true;
}

     
//##ModelId=4047E4CF0242
bool CSCDPIN96PlanetATE::writeVoh(csc::UINT32 grpNo, double voh, double range)
{
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 hexValue = 0;
	csc::UINT32 pateAddr = 0;
    bool status = true;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

	hexValue = convertVoltToHex( rngEnum, voh);
    // Load to channel 0
    pateAddr = A_PE_LVL_CVA; // pate::Pate_CVA_0;
	
    // Test point: grpNo here must be started from 4096 to 8191
    status = loadPateData(grpNo, pateAddr, hexValue);
    if(status != true) {
        return false;
    }
    
	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::CmpVRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;
}

     

//##ModelId=4047E4CF0269
bool CSCDPIN96PlanetATE::readVoh(csc::UINT32 pinNum, double &voh)
{
    //unsigned int PateNum = 0;  
	csc::UINT32 pateAddr = 0x0;
	//csc::UINT32 pateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::CmpVRanges, rngSelect);
    if(status == false) {
        return false;
    }

    // Get vih hex value
    hexValue = 0;

    pateAddr = A_PE_LVL_CVA; // pate::Pate_CVA_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts dac code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    voh = value;

    return true;
}

//##ModelId=4047E4CF027D
bool CSCDPIN96PlanetATE::writeVol(csc::UINT32 grpNo, double vol, double range)
{
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    csc::UINT16 hexValue = 0;
	csc::UINT32 pateAddr = 0;
    bool status = true;

    // check valid range.
    // Voltage ranges: 4.0v (VR0), 8.0(VR1), 16.0(VR2)
    status = validateVRange(range, rngEnum);
    if(status != true) {
        return false;
    }

	hexValue = convertVoltToHex( rngEnum, vol);
    // Load to channel 0
    pateAddr = A_PE_LVL_CVB; // pate::Pate_CVB_0;
	
    status = loadPateData(grpNo, pateAddr, hexValue);
    if(status != true) {
        return false;
    }
    
	// Load range to Planet ATE
    status = setVRangeBitField(grpNo, pate::CmpVRanges, rngEnum);
    if(status != true) {
        return false;
    }

    //if(!wait_serdes_busy() ) { // CR# CSC00126886 CR#128138
    //    return false;
    //}

    return true;
}

     
//##ModelId=4047E4CF02A5
bool CSCDPIN96PlanetATE::readVol(csc::UINT32 pinNum, double &vol)
{
    //unsigned int PateNum = 0;  
	csc::UINT32 pateAddr = 0x0;
	//csc::UINT32 PateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::CmpVRanges, rngSelect);
    if(status == false) {
        return false;
    }

    // Get vih hex value
    hexValue = 0;

    pateAddr = A_PE_LVL_CVB; // pate::Pate_CVB_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts dac code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    vol = value;

    return true;
}

//##ModelId=4047E4D002B1
bool CSCDPIN96PlanetATE::getILowLimit (csc::UINT32 pinNum, double &limit)
{
    csc::UINT32 pateAddr = 0x0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    //pate::IRangeSelect iRange = pate::IRangeSelect_Unknown;
    double voltValue = 0.0;
    //double currentValue = 0.0;
	double iRngValue = 0.0;

    // Get Voltage high limit hex value
    hexValue = 0;

    pateAddr = A_PE_LVL_CVB_PPMU; // pate::LevelCVB_PPMU_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts hex code to voltage value
    // For current measurement, voltage range is fixed to 2.0 v
    voltValue = 0.0;
	status = convertVHexToValue(pate::VRangeSelect_IR, hexValue, voltValue);
    if(status == false) {
        return false;
    }

    // Get current range setting on HW
	iRngValue = 0.0;
    status = getIRangeValFromHW(pinNum, iRngValue);
    if(status == false) {
        return false;
    }
 
	// Converts current limit value to corresponding voltage value of 2V range.
	// volt = (voltrange * limit) / (2 * Irange)
	//      -IRange|---------------- I --------------| +IRange
	//                               ||
	//                               \/
	//        -1.0v|---------------- V --------------| +1.0v
    limit =  (voltValue * 2 * iRngValue) / pate::VRange_IR_Val;

    return true;
}


//##ModelId=4047E4D00275
bool CSCDPIN96PlanetATE::getIHighLimit (csc::UINT32 pinNum, double &limit)
{
    csc::UINT32 pateAddr = 0x0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    double voltValue = 0.0;
    //double currentValue = 0.0;
	double iRngValue = 0.0;
    //pate::VRangeSelect vRange = pate::VRangeSelect_Unknown;
    //pate::IRangeSelect iRange = pate::IRangeSelect_Unknown;
    
    
    // Get Voltage high limit hex value
    hexValue = 0;

    pateAddr = A_PE_LVL_CVA_PPMU; // pate::LevelCVA_PPMU_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts dac code to voltage value
    // For current measurement, voltage range is fixed to 2.0 v
    voltValue = 0.0;
	//vRange = pate::VRangeSelect_IR;
    status = convertVHexToValue(pate::VRangeSelect_IR, hexValue, voltValue);
    if(status == false) {
        return false;
    }
    
    // Get current range setting on HW
	iRngValue = 0.0;
    status = getIRangeValFromHW(pinNum, iRngValue);
    if(status == false) {
        return false;
    }
 
	// Converts current limit value to corresponding voltage value of 2V range.
	// volt = (voltrange * limit) / (2 * Irange)
	//      -IRange|---------------- I --------------| +IRange
	//                               ||
	//                               \/
	//        -1.0v|---------------- V --------------| +1.0v
    limit =  (voltValue * 2 * iRngValue) / pate::VRange_IR_Val;

    return true;
}


//##ModelId=4047E4D00242
bool CSCDPIN96PlanetATE::getVLowLimit (csc::UINT32 pinNum, double &limit)
{
    //unsigned int PateNum = 0;  
	csc::UINT32 pateAddr = 0x0;
	//csc::UINT32 PateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::PPmuLimitVRanges, rngSelect);
    if(status == false) {
        return false;
    }

    // Get Voltage high limit hex value
    hexValue = 0;

    pateAddr = A_PE_LVL_CVB_PPMU; // pate::LevelCVB_PPMU_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts dac code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    limit = value;

    return true;
}


//##ModelId=4047E4D00210
bool CSCDPIN96PlanetATE::getVHighLimit (csc::UINT32 pinNum, double &limit)
{
    //unsigned int PateNum = 0;  
	csc::UINT32 pateAddr = 0x0;
	//csc::UINT32 pateData = 0;
	csc::UINT16 hexValue = 0;
    bool status = true;
    pate::VRangeSelect rngSelect = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Get Voltage range setting on HW
    status = getVRangeEnumFromHW(pinNum, pate::PPmuLimitVRanges, rngSelect);
    if(status == false) {
        return false;
    }

    // Get Voltage high limit hex value
    hexValue = 0;

    pateAddr = A_PE_LVL_CVA_PPMU; // pate::LevelCVA_PPMU_0;

	status = getPateDataFromHWByPin(pinNum, pateAddr, hexValue);
    if(status == false) {
        return false;
    }    

    // Converts dac code to voltage value
    value = 0.0;
    status = convertVHexToValue(rngSelect, hexValue, value);
    if(status == false) {
        return false;
    }

    limit = value;

    return true;
}


//##ModelId=4047E4D003AB
bool CSCDPIN96PlanetATE::connectADC(csc::UINT32 pinNum)
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
    csc::UINT32 pateAddr = 0x0;
    //csc::UINT32 grpNoOnDiagnos = 0;

    // Central Registers: Moniter(Addr 0x70), set bit 2(Sel_Mon) upon the channel number.
    //                                           (chan0 or chan1); 
    //                    Monitor (addr 0x70), bit 0(Mon_OE) = 1
    if(pinNum % 2) {               // Odd channel
        pateData = pate::Sel_Mon_Chan_1;
    }
    else {
        pateData = pate::Sel_Mon_Chan_0;
    }

    pateData = pateData | pate::Mon_OE_Enable;

    pateAddr = A_PE_CENT_MNTR; // pate::PateMonitor;
    //grpNoOnDiagnos = m_iDiagnoOffsetOnVPMAPRAM + pinNum;
    status = loadPateDataByPin(pinNum, pateAddr, pateData);
    if(status != true) {
        return false;
    }

    return true;
}

//##ModelId=4047E4D003B6
bool CSCDPIN96PlanetATE::disconnectADC(csc::UINT32 pinNum)
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
    csc::UINT32 pateAddr = 0x0;
    //csc::UINT32 grpNoOnDiagnos = 0; // group num on VPMAP reserved segment.

    // Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 0
    pateData = pate::Mon_OE_Disable;
    pateAddr = A_PE_CENT_MNTR; // pate::PateMonitor;
    //grpNoOnDiagnos = m_iDiagnoOffsetOnVPMAPRAM + pinNum;
    status = loadPateDataByPin(pinNum, pateAddr, pateData);
    if(status != true) {
        return false;
    }
	
    return true;
}

//##ModelId=4058D1CA0129
bool CSCDPIN96PlanetATE::loadPateDataByPin(csc::UINT32 pinNum, csc::UINT32 pateOffset, csc::UINT32 pateData)
{
	 csc::UINT32 vpmIndex = 0;
	 bool status = true;

     vpmIndex = m_iIODiagSigMapOffset + pinNum;
           
     status = loadPateData(vpmIndex, pateOffset, pateData);
     if(status != true) {
         return false;
     }  
    
     return true;
}


bool CSCDPIN96PlanetATE::loadPateDataByBrdEven(csc::UINT32 pateOffset, csc::UINT32 pateData)
{
    bool status = true;

    status = loadPateData(m_iVPMBrdEvenOffset, pateOffset, pateData);

    if(status != true) {
        return false;
    }  
    
    return true;
}

//##ModelId=4061E4A500FD
bool CSCDPIN96PlanetATE::getPPmuConnectStatus (csc::UINT32 pinNum, CSCConnectStatus &conStatus)
{
    csc::UINT32 pateAddr = 0;
    csc::UINT16 pateData = 0;
    bool status = true;
    csc::UINT16 data = 0;

    // Check if PE_DRV_CNTL is Sel_RT_SV_Off or Sel_RT_SV_On first.
    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0; // addr 0x42 on pate
    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    if(status == false) {
        return false;
    }
    data = pateData & pate::PE_CPU_SV_Bit; // bit 4 on PE_DRV_CNTL register // Value must be 0x10, but don't have right constant defined in CPateRegDef.h for this use, so borrowing PE_CPU_SV_Bit for now.

    if(data) { // If the bit4 is set, then it's in realtime SV mode
        conStatus = CONNECT_PATTERN;
    }
    else { // Other wise need furthur investigation to see if CPU force or not.

      // On Central Register. (PE_CPU_FORCE register on bit chart)
      pateAddr = A_PE_CPU_FORCE; // pate::PateCPUForce;
      
      status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
      if(status == false) {
        return false;
      }
    
      data = pateData & pate::PE_CPU_SV_Bit; // bit 4 on PE_CPU_FORCE register (Sierra bit chart
    
      if(!data) {
        conStatus = DISCONNECT;    
      }
      else {
        conStatus = CONNECT;   
      }
    }

    return true;
}


//##ModelId=4061E4A500C1
bool CSCDPIN96PlanetATE::getDriverStatus (csc::UINT32 pinNum, CSCDriverStatus &drStatus)
{
    csc::UINT32 pateAddr = 0;
	csc::UINT16 pateData = 0;
	csc::UINT32 cpu_EnBit = 0;
    csc::UINT32 rt_EnBit = 0; 
    bool status = true;

    // Read back data on CPU Force register
    pateAddr = A_PE_CPU_FORCE; // pate::PateCPUForce;
    pateData = 0; //pate::PATE_CPU_DRV_0_ENABLE | pate::PATE_CPU_DRV_0_LO;

    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    if(status == false) {
        return false;
    }

    cpu_EnBit = pateData & pate::PE_CPU_EN_BIT; // bit 2, CPU_En

    // Read data from Driver control register
    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;
    pateData = 0;
    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    if(status == false) {
        return false;
    }

    rt_EnBit = pateData & 0x4; // bit 2, Sel_RT_En

    if(cpu_EnBit && (rt_EnBit == 0)) {
        drStatus = DRIVER_ENABLE;
    }
    else if((cpu_EnBit == 0) && (rt_EnBit == 0)) {
        drStatus = DRIVER_DISABLE;
    }
    else if(rt_EnBit) {
        drStatus = DRIVER_PATTERN;
    }
    else {
        drStatus = UNKNOWN_DRIVERSTATUS;
    }

    return true;
}

//##ModelId=4061E4A500DF
bool CSCDPIN96PlanetATE::getVClampStatus (csc::UINT32 pinNum, CSCVClampStatus &vcStatus)
{
    csc::UINT32 pateAddr = 0;
	csc::UINT16 pateData = 0;
	bool status = true;
	//csc::UINT32 data = 0;

    // Read back data on PPMU Configuration reg, bit Cl_En
    pateData = 0;
    pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;

    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    if(status == false) {
        return false;
    }

    // Check bit 10 (PE_CL_EN)
    if(pateData & pate::Cl_En_Bit) {
        // if Cl_En bit is set, then voltage clamp is enabled.
        vcStatus = VCLAMP_ENABLE;
    }
    else {
        vcStatus = VCLAMP_DISABLE;
    }

    return true;
}


//##ModelId=4061E4A50111
bool CSCDPIN96PlanetATE::getPPmuStatus (csc::UINT32 pinNum, CSCPinPMUStatus& ppmuStatus)
{
    csc::UINT32 pateAddr = 0;
	csc::UINT16 pateData = 0;
	bool status = true;
    
    // Read back data on PPMU Configuration reg, bit PPMU_En
    pateData = 0;
    pateAddr = A_PE_PPMU_CFG; // pate::PPMUConfig_Chann0;

    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData);
    if(status == false) {
        return false;
    }

    // Check bit 12 (PE_PPMU_EN)
    if(pateData & pate::PPMU_En_Bit) {
        // if PPMU_En bit is set, then PPMU is on.
        ppmuStatus = PINPMU_ON;
    }
    else {
        ppmuStatus = PINPMU_OFF;
    }

    return true;
}

//##ModelId=4064B274017B
bool CSCDPIN96PlanetATE::loadPateDataByBrdOdd(csc::UINT32 pateOffset, csc::UINT32 pateData)
{
    bool status = true;

    status = loadPateData(m_iVPMBrdOddOffset, pateOffset, pateData);

    if(status != true) {
        return false;
    }  
    
    return true;
}

//##ModelId=4064B2740199
bool CSCDPIN96PlanetATE::loadPateDataByBrdAll(csc::UINT32 pateOffset, csc::UINT32 pateData)
{
    bool status = true;

    status = loadPateData(m_iVPMBrdAllOffset, pateOffset, pateData);

    if(status != true) {
        return false;
    }  
    
    return true;
}


// Write data to Planet ATE. 
// "vpmIndex" is the VPM address of DPIN96 Instrument Controller
// Test point: Do we have to set vpm of both Omnis to the same address????
//##ModelId=4064B27401F4
bool CSCDPIN96PlanetATE::loadPateData(csc::UINT32 vpmIndex, csc::UINT32 pateOffset, csc::UINT32 pateData)
{
	 csc::UINT32 pciAddr = 0;
	 csc::UINT32 pciData = 0;
	 bool status = true;

     // Write vpm index to IC_CH_REG (addr 0x0001)
     pciAddr = A_IC_CH_REG; // dpin96::IC_CH_REG;
     pciData = vpmIndex; 
    
     status = writeToHW(pciAddr, pciData);
     if(status != true) {
         return false;
     }  
    
     // Write data to Planet ATE chip 
     pciAddr = pateOffset;
     pciData = pateData;

     status = writeToHW(pciAddr, pciData);
     if(status != true) {
         return false;
     }  

     return true;
}

//##ModelId=4064B27401C1
void CSCDPIN96PlanetATE::setVPMBrdOffset(csc::UINT32 diagOffset, 
                                         csc::UINT32 brdEven, 
                                         csc::UINT32 brdOdd, 
                                         csc::UINT32 brdAll)
{
    m_iIODiagSigMapOffset = diagOffset; 
    
    m_iVPMBrdEvenOffset = brdEven;  

    m_iVPMBrdOddOffset = brdOdd;  

    m_iVPMBrdAllOffset = brdAll;  

}

// EG: DC cal API funcs

using namespace pate;

//-------------------------------------------------------------------
static const unsigned OffsetAddrLevelType[] = {
    A_PE_OFS_DVH, A_PE_OFS_DVL, A_PE_OFS_VTT, 
    A_PE_OFS_CVA, A_PE_OFS_CVB, A_PE_OFS_CVA_PPMU, A_PE_OFS_CVB_PPMU, 
    A_PE_OFS_V_FV, A_PE_OFS_V_FI, A_PE_OFS_V_CL_HI, A_PE_OFS_V_CL_LO
};

//-------------------------------------------------------------------
static const unsigned GainAddrLevelType[] = {
    A_PE_GN_DVH, A_PE_GN_DVL, A_PE_GN_VTT, 
    A_PE_GN_CVA, A_PE_GN_CVB, A_PE_GN_CVA_PPMU, A_PE_GN_CVB_PPMU, 
    A_PE_GN_V_FV, A_PE_GN_V_FI, A_PE_GN_V_CL_HI, A_PE_GN_V_CL_LO
};

//-------------------------------------------------------------------
//##ModelId=408428EC012B
bool CSCDPIN96PlanetATE::setOffset (csc::UINT32 grpID, 
							   const pate::Level_Type levelType, 
							   const csc::UINT16 offset)
{
    // DPIN96 Pate access function is different from DPIN128.
    // For DPIN96, user needs to set the grpID/index to IC_CH_REG first,
    // then write the data.

    bool status = loadPateData ( grpID, OffsetAddrLevelType[levelType], offset );

    return status;
}


//-------------------------------------------------------------------
//##ModelId=408428EC01FD
bool CSCDPIN96PlanetATE::setGain (csc::UINT32 grpID, 
				  const pate::Level_Type levelType,
				  const csc::UINT16 gain)
{
    // CR 26400 need use symbolic register definition from
    // $DMD/include/rtlib/dmd_addr.h file

    if( m_pInstInfo) {
	//bool status = writeToHW(  addr , gain  );
	// DPIN96 Pate access function is different from DPIN128.
	// For DPIN96, user needs to set the grpID/index to IC_CH_REG first,
	// then write the data.
	bool status = loadPateData( grpID, GainAddrLevelType[levelType], gain);
        return status;
    }

    return true;
}


//-------------------------------------------------------------------
//##ModelId=408428EC0027
bool CSCDPIN96PlanetATE::setCalBusFS(csc::UINT32 grpID, const bool state)
{
	if( m_pInstInfo ) {
        loadPateData(grpID, A_PE_PPMU_EXT_F_S, 
                     (state ? En_Ext_Force_On  | En_Ext_Sense_On     
                            : En_Ext_Force_Off | En_Ext_Sense_Off) ); 

        loadPateData(grpID, A_PE_CPU_FORCE, 
                     (state ? CPU_SV_0_On       // CPU_SV_0(or/and 1) = On
                            : CPU_SV_0_Off) );  // CPU_SV_0(or/and 1) = Off
        loadPateData(grpID, A_PE_DRV_CNTL,Sel_RT_SV_Off);   // Sel_RT_SV_0 = Off
    }                               

    return true;
}

//-------------------------------------------------------------------
//##ModelId=411BF25B0067
bool CSCDPIN96PlanetATE::setCalBusFS_ex(csc::UINT32 grpID, const pate::ExtFS_state state)
{
	if( m_pInstInfo ) {
        switch(state) {
            case ForceOffSenseOff:
                loadPateData(grpID, A_PE_PPMU_EXT_F_S, En_Ext_Force_Off  | En_Ext_Sense_Off);
                loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_Off);   // CPU_SV_0 = Off
                break;
            case ForceOnSenseOff:
                loadPateData(grpID, A_PE_PPMU_EXT_F_S, En_Ext_Force_On  | En_Ext_Sense_Off);
                loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_Off);   // CPU_SV_0 = On
                break;
            case ForceOffSenseOn:
                loadPateData(grpID, A_PE_PPMU_EXT_F_S, En_Ext_Force_Off  | En_Ext_Sense_On);
                loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_On);   // CPU_SV_0 = Off
                break;
            case ForceOnSenseOn:
                loadPateData(grpID, A_PE_PPMU_EXT_F_S, En_Ext_Force_On  | En_Ext_Sense_On);
                loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_On);   // CPU_SV_0 = On
                break;
        } // end switch                              
        loadPateData(grpID, A_PE_DRV_CNTL,Sel_RT_SV_Off);   // Sel_RT_SV_0 = Off
    } // end if
    return true;
}
     

//-------------------------------------------------------------------
//##ModelId=408428EC006D
bool CSCDPIN96PlanetATE::setCalBusMon(csc::UINT32 grpID, const bool state)
{
    loadPateData(grpID, A_PE_CENT_MNTR, state ? 
                 Mon_OE_Enable | (grpID%2 ? Sel_Mon_Chan_1 : Sel_Mon_Chan_0) 
                 : Mon_OE_Disable );   
	return true;
}


//----------------------------------------------------------------------------------------
// prepare all ch for particular level_type setup
//----------------------------------------------------------------------------------------
//##ModelId=408428EC00BD
bool CSCDPIN96PlanetATE::doLevelTypeSetup(const pate::Level_Type level_type)
{
	if( !m_pInstInfo ) return false;
    csc::UINT32 grpID = dpin96::SIG_SysAll; // RT_VP_ALL_CH
    switch(level_type) {
    case pate::Level_VIH:
        // Disable Clamps, /*Disable PPMU*/
        loadPateData(grpID, A_PE_PPMU_CFG, Cl_En_Off/* | PPMU_En_Off*/ );
        // disconnect PPMU from DOUT by SV0=0 {CPU_SV0=0 & Sel_RT_SV0=0}
        loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_Off );  // CPU_SV0 = 0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_SV_Off  | Sel_Dr_Mode_HiZ); // Sel_RT_SV0=0, Dr_mode=0
        // Setup for Cal VIH (set Drv to drive VIH)
        // CPU_D0 = 1/*VIH*/ & Sel_RT_D0=0 & CPU_En0=1 & Sel_RT_En0=0 
        loadPateData(grpID, A_PE_CPU_FORCE, PATE_CPU_DRV_0_HI | PATE_CPU_DRV_0_ENABLE );  // CPU_D0 = 1/*VIH*/ & CPU_En0=1
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_D0_Off | Sel_RT_En0_Off ); // Sel_RT_D0=0 & Sel_RT_En0=0 
        break;

    case pate::Level_VIL:
        // Disable Clamps, /*Disable PPMU*/
        loadPateData(grpID, A_PE_PPMU_CFG, Cl_En_Off/* | PPMU_En_Off*/ );
        // disconnect PPMU from DOUT by SV0=0 {CPU_SV0=0 & Sel_RT_SV0=0}
        loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_Off );  // CPU_SV0 = 0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_SV_Off | Sel_Dr_Mode_HiZ ); // Sel_RT_SV0=0, Dr_mode=0
        // Setup for Cal VIL (set Drv to drive VIL)
        // CPU_D0 = 0/*VIL*/ & CPU_En0=1
        loadPateData(grpID, A_PE_CPU_FORCE, PATE_CPU_DRV_0_LO | PATE_CPU_DRV_0_ENABLE );  // CPU_D0 = 0/*VIL*/ & CPU_En0=1
        // Sel_RT_D0=0 & Sel_RT_En0=0 
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_D0_Off | Sel_RT_En0_Off ); // Sel_RT_D0=0 & Sel_RT_En0=0 
        // 2) Setup for Cal VOH (set Cmp to recieve VOH)
        // Sel_Chan0_Mux = 0 & Sel_MU_A0 = SelMU_B0 = 0 
        loadPateData(grpID, A_PE_PPMU_CFG, Sel_MU_A_B_Off | Sel_Chan_Mux_Off );
        break;

    case pate::Level_VOH:
    case pate::Level_VOL:
        // disconnect PPMU from DOUT by SV0=0 {CPU_SV0=0 & Sel_RT_SV0=0}
        loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_Off );  // CPU_SV0 = 0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_SV_Off | Sel_Dr_Mode_HiZ); // Sel_RT_SV0=0, Dr_Mode=0
        // Setup for Cal VOH: 1) Setup for Cal VIH (The ref level) & 2) Setup for Cal VOH
        // 1) Setup for Cal VIH (set Drv to drive VIH)
        // CPU_D0 = 1/*VIH*/ & Sel_RT_D0=0 & CPU_En0=1 & Sel_RT_En0=0 
        loadPateData(grpID, A_PE_CPU_FORCE, PATE_CPU_DRV_0_HI | PATE_CPU_DRV_0_DISABLE );  // CPU_D0 = 1/*VIH*/ & CPU_En0=1
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_D0_Off | Sel_RT_En0_Off ); // Sel_RT_D0=0 & Sel_RT_En0=0 
        // 2) Setup for Cal VOH (set Cmp to recieve VOH)
        // Sel_Chan0_Mux = 0 & Sel_MU_A0 = SelMU_B0 = 0 
        loadPateData(grpID, A_PE_COMP_CFG, Sel_MU_A_B_Off | Sel_Chan_Mux_Off );
        // Disable Clamps, /*Disable PPMU*/
        loadPateData(grpID, A_PE_PPMU_CFG, Cl_En_Off/* | PPMU_En_Off*/ );
        break;

    case pate::Level_VOH_PPMU:
    case pate::Level_VOL_PPMU:
        // disconnect PPMU from DOUT by SV0=0 {CPU_SV0=0 & Sel_RT_SV0=0}
        loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_Off );  // CPU_SV0 = 0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_SV_Off | Sel_Dr_Mode_HiZ); // Sel_RT_SV0=0, Dr_Mode=0
        // Setup for Cal VOH_PPMU: 1) Setup for Cal VIH (The ref level) & 2) Setup for Cal VOH_PPMU
        // 1) Setup for Disable DRV
        // CPU_D0 = 1/*VIH*/ & Sel_RT_D0=0 & CPU_En0=0/*Disable*/ & Sel_RT_En0=0 
        loadPateData(grpID, A_PE_CPU_FORCE, PATE_CPU_DRV_0_HI | PATE_CPU_DRV_0_DISABLE );  // CPU_D0 = 1/*VIH*/ & CPU_En0=0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_D0_Off | Sel_RT_En0_Off ); // Sel_RT_D0=0 & Sel_RT_En0=0 
        // Path for ExtSense to V_mu0
        loadPateData(grpID, A_PE_PPMU_EXT_F_S, Sel_Ext_Sense_On);  // En_Ext_Sense_0=On
        // MU/MV = 0/*MV*/
        // Sel_MU0_Diag=0
        // Sel_MU0=0

        // 2) Setup for Cal VOH_PPMU (set Cmp to recieve VOH_PPMU)
        // MI/MV = 0/*MV*/, Sel_MU0_Diag = 0, Sel_MU0 = 0, Sel_CPU_C0 = 0, Sel_MV0=0
        // Disable Clamps, (Disable PPMU)
        loadPateData(grpID, A_PE_PPMU_CFG, MI_MV_Sel_MV | Sel_MU_Off | Cl_En_Off | Sel_MV_Off);
        loadPateData(grpID, A_PE_PPMU_DIAG, Sel_MU_Diag_Off );
        loadPateData(grpID, A_PE_COMP_CFG, Sel_CPU_C_Off );
        // Sel_Chan0_Mux = 0 & Sel_MU_A0 = SelMU_B0 = 0 
        loadPateData(grpID, A_PE_COMP_CFG, Sel_MU_A_On | Sel_MU_B_On | Sel_Chan_Mux_Off );
        break;

    case pate::Level_V_ClampLo:
    case pate::Level_V_ClampHi:
        // CPU_En0=0 & Sel_RT_En0=0 => disable the driver
        loadPateData(grpID, A_PE_CPU_FORCE, PATE_CPU_DRV_0_DISABLE );  //  CPU_En0=0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_En0_Off | Sel_Dr_Mode_HiZ ); // Sel_RT_En0=0, Dr_Mode=0 
        // 1) Enable Clamps, Enable PPMU, FI/FV*0=1, Loop=1 
        loadPateData(grpID, A_PE_PPMU_CFG, Cl_En_On | PPMU_En_On | FI_FV_Sel_FI | Tight_Loop_Off);
        // Sel_Ext_DAC0=0
        loadPateData(grpID, A_PE_PPMU_EXT_F_S, Sel_Ext_DAC_Off );
        // node SV0=1 {CPU_SV0=1 & Sel_RT_SV0=0} - connect PPMU to DOUT
        loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_On );  // CPU_SV0 = 1
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_SV_Off ); // Sel_RT_SV0=0
        // 2) Setup for Cal VOH (set Cmp to recieve DOUT)
        // Sel_MU_A0 = SelMU_B0 = 0 & Sel_Chan0_Mux = 0
        loadPateData(grpID, A_PE_COMP_CFG, Sel_MU_A_B_Off | Sel_Chan_Mux_Off );
        break;

    case pate::Level_V_VForce:
        // CPU_En0=0 & Sel_RT_En0=0 => disable the driver
        loadPateData(grpID, A_PE_CPU_FORCE, PATE_CPU_DRV_0_DISABLE );  //  CPU_En0=0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_En0_Off | Sel_Dr_Mode_HiZ); // Sel_RT_En0=0, Dr_Mode=0 
        // 1) Disable Clamps, Enable PPMU, FI/FV*0=0/*FV*/, Loop=1/*Off*/ 
        loadPateData(grpID, A_PE_PPMU_CFG, Cl_En_Off | PPMU_En_On | FI_FV_Sel_FV | Tight_Loop_Off);
        // Sel_Ext_DAC0=0 and set Ext_Sense as a feedback (Sel_Ext_Sense0=1, Sel_MV0=1)
        loadPateData(grpID, A_PE_PPMU_EXT_F_S, Sel_Ext_DAC_Off | Sel_Ext_Sense_On );
        // node SV0=1 {CPU_SV0=1 & Sel_RT_SV0=0} - connect PPMU to DOUT
        loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_On );  // CPU_SV0 = 1
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_SV_Off ); // Sel_RT_SV0=0
        // 2) Setup for Cal VOH (set Cmp to recieve DOUT)
        // Sel_MU_A0 = SelMU_B0 = 0 & Sel_Chan0_Mux = 0
        loadPateData(grpID, A_PE_COMP_CFG, Sel_MU_A_B_Off | Sel_Chan_Mux_Off | Sel_MV_On );
        break;

    case pate::Level_V_IForce:
        // CPU_En0=0 & Sel_RT_En0=0 => disable the driver
        loadPateData(grpID, A_PE_CPU_FORCE, PATE_CPU_DRV_0_DISABLE );  //  CPU_En0=0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_En0_Off | Sel_Dr_Mode_HiZ); // Sel_RT_En0=0, Dr_Mode=0 
        // 1) Disable Clamps, Enable PPMU, FI/FV*0=1/*FI*/, Loop=1/*Off*/ 
        loadPateData(grpID, A_PE_PPMU_CFG, Cl_En_Off | PPMU_En_On | FI_FV_Sel_FI | Tight_Loop_Off);
        // Sel_Ext_DAC0=0
        loadPateData(grpID, A_PE_PPMU_EXT_F_S, Sel_Ext_DAC_Off );
        // node SV0=1 {CPU_SV0=1 & Sel_RT_SV0=0} - connect PPMU to DOUT
        loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_On );  // CPU_SV0 = 1
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_SV_Off ); // Sel_RT_SV0=0
        // 2) Setup for Cal VOH (set Cmp to recieve DOUT)
        // Sel_MU_A0 = SelMU_B0 = 0 & Sel_Chan0_Mux = 0
        loadPateData(grpID, A_PE_COMP_CFG, Sel_MU_A_B_Off | Sel_Chan_Mux_Off );
        break;

    case pate::Level_VTT:
        // Disable Clamps, /*Disable PPMU*/
        loadPateData(grpID, A_PE_PPMU_CFG, Cl_En_Off/* | PPMU_En_Off*/ );
        // disconnect PPMU from DOUT by SV0=0 {CPU_SV0=0 & Sel_RT_SV0=0}; Dr_Mode=1 (VTT)
        loadPateData(grpID, A_PE_CPU_FORCE, CPU_SV_0_Off );  // CPU_SV0 = 0
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_SV_Off | Sel_Dr_Mode_Vihh ); // Sel_RT_SV0=0, Dr_Mode=1
        // Setup for Cal VTT (set Drv to drive VTT)
        // CPU_En0=0 & Dr_Mode=1 force VTT
        loadPateData(grpID, A_PE_CPU_FORCE, PATE_CPU_DRV_0_DISABLE );  // CPU_En0=0
        // Sel_RT_En0=0 
        loadPateData(grpID, A_PE_DRV_CNTL, Sel_RT_En0_Off ); // Sel_RT_En0=0 
        // 2) Setup for Cal VOH (set Cmp to recieve VTT)
        // Sel_Chan0_Mux = 0 & Sel_MU_A0 = SelMU_B0 = 0 
        loadPateData(grpID, A_PE_COMP_CFG, Sel_MU_A_B_Off | Sel_Chan_Mux_Off );
        break;

    default:                        
        break;
    }
    return true;
}
  

//##ModelId=40E0648D01CC
bool CSCDPIN96PlanetATE::forceOverrideDriver(csc::UINT32 grpNo)
{
    bool status = true;
    csc::UINT32 pateData = 0;
    csc::UINT32 pateAddr = 0;

    // Set CPU Drive enabled on CPU Force register
    pateAddr = A_PE_CPU_FORCE; // pate::PateCPUForce;
    pateData = pate::PATE_CPU_DRV_0_ENABLE | pate::PATE_CPU_DRV_0_LO;

    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false; 
    }

    // Set Pate to CPU mode
    pateData = pate::PATE_CPU_MODE;
    pateAddr = A_PE_DRV_CNTL; // pate::Pate_Driver_Cntrl_0;

    status = loadPateData(grpNo, pateAddr, pateData);
    if(status != true) {
        return false; 
    }

    return true;
}


// "pinNum" includes pin from 0 to 95, and VPM_BrdAllEvens, VPM_BrdAllOdds, and VPM_BrdAllPins
//##ModelId=4148DCD30029
bool CSCDPIN96PlanetATE::setIRangeByPin(csc::UINT32 pinNum, pate::IRangeSelect range)
{
	bool status = true;
	csc::UINT32 pateAddr = 0x0;
	csc::UINT32 rangeSelect = 0x0;

	// Load range to Planet ATE
	pateAddr = A_PE_PPMU_IR; // pate::PPMUIRanges_Chann0;
	switch(range) {
	    case pate::IRangeSelect_IR0:
            rangeSelect = pate::Set_IRange_IR0;
		    break;

	    case pate::IRangeSelect_IR1:
            rangeSelect = pate::Set_IRange_IR1;
		    break;

	    case pate::IRangeSelect_IR2:
			rangeSelect = pate::Set_IRange_IR2;
		    break;

        case pate::IRangeSelect_IR3:
			rangeSelect = pate::Set_IRange_IR3;
		    break;

        case pate::IRangeSelect_IR4:
			rangeSelect = pate::Set_IRange_IR4;
		    break;

        case pate::IRangeSelect_IR5:
			rangeSelect = pate::Set_IRange_IR5;
		    break;

        case pate::IRangeSelect_IR6:
			rangeSelect = pate::Set_IRange_IR6;
		    break;

        case pate::IRangeSelect_IR7:
			rangeSelect = pate::Set_IRange_IR7;
		    break;

        default: 
			return false;
			break;
	}

#ifdef D96_PATE_DEBUG
        std::cout << "-- Reg: A_PE_PPMU_IR by pin rangeSelect = " << std::hex << rangeSelect << std::endl;
#endif

    if((pinNum >= 0) && (pinNum < dpin96::IC_VPM_IO_CHAN_NUM)) {
        status = loadPateDataByPin(pinNum, pateAddr, rangeSelect);
        if(status != true) {
            return false;
        }
    }
    else if(pinNum == dpin96::VPM_BrdAllEvens) {
        status = loadPateDataByBrdEven(pateAddr, rangeSelect);
        if(status != true) {
            return false;
        }    
    }
    else if(pinNum == dpin96::VPM_BrdAllOdds) {
        status = loadPateDataByBrdOdd(pateAddr, rangeSelect);
        if(status != true) {
            return false;
        }
    }
    else if(pinNum == dpin96::VPM_BrdAllPins) {
        status = loadPateDataByBrdAll(pateAddr, rangeSelect);
        if(status != true) {
            return false;
        }
    }
    else {             // invalid pin number
        return false;
    }

	return true;
}


//##ModelId=4148DCD300C5
bool CSCDPIN96PlanetATE::writeIForceGainCor(csc::UINT32 pinNum, csc::UINT16 gainCorValue)
{
    bool status = true;
    csc::UINT32 pateAddr = A_PE_GN_V_FI; 

    status = loadPateDataByPin(pinNum, pateAddr, (csc::UINT32)gainCorValue);
    if(status != true) {
        return false;
    }

    return true;
}

//##ModelId=4148DCD300F4
bool CSCDPIN96PlanetATE::writeIForceOffsetCor(csc::UINT32 pinNum, csc::UINT16 offsetCorValue)
{
    bool status = true;
    csc::UINT32 pateAddr = A_PE_OFS_V_FI; 

    status = loadPateDataByPin(pinNum, pateAddr, (csc::UINT32)offsetCorValue);
    if(status != true) {
        return false;
    }

    return true;
}

//##ModelId=417037A603D0
bool CSCDPIN96PlanetATE::getADCConnectStatus(csc::UINT32 pinNum, CSCConnectStatus &connStatus)
{
    bool status = true;
    csc::UINT16 pateData = 0x0;
    csc::UINT32 pateAddr = 0x0;
        
    // Read Central Registers: Moniter(Addr 0x70), bit 2(Sel_Mon) and bit 0(Mon_OE).
    pateAddr = A_PE_CENT_MNTR;
    status = getPateDataFromHWByPin(pinNum, pateAddr, pateData); 
    if(status != true) {
        return false;
    }

    // If Monitor_OE is not set, means disconnect.
    if(!(pateData & pate::Mon_OE_Bit)) {
        connStatus = DISCONNECT;
        return true;
    }

    if ((pinNum % 2) && (pateData & pate::Sel_Mon_Bit)) {
        // given pin is connected to Monitor (channel_1 of pate)
        connStatus = CONNECT;    
    }
    else if ((!(pinNum % 2)) && (!(pateData & pate::Sel_Mon_Bit))) {
        // given pin is connected to Monitor (channel_0 of pate)
        connStatus = CONNECT;        
    }
    else {
        connStatus = DISCONNECT;
    }
   
    return true;
}


//##ModelId=42015DEE03C8
bool CSCDPIN96PlanetATE::setDriverFastHiZMode(csc::UINT32 grpNo)
{
  return loadPateData(grpNo, A_PE_DRV_CFG, pate::Sel_Fast_HiZ_En0_On);
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
using namespace csc;

bool CSCDPIN96PlanetATE::setRegBit(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiBit, csc::UINT16 uiValue)
{
   //(1 << (uiBit + 1)) -> write enable bit
   return loadPateDataByPin(pinNum, pateAddr, (1 << (uiBit + 1)) | (uiValue << uiBit));
}

bool CSCDPIN96PlanetATE::setRegBit(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiBit, csc::UINT16 uiValue, csc::UINT08 uiWrEn)
{
   csc::UINT16 pateData = 0;

   if(!getPateDataFromHWByPin(pinNum, pateAddr, pateData))
      return false;
   
   return loadPateDataByPin(pinNum, pateAddr, (1 << uiWrEn)  | (pateData & ~(1 << uiBit)) | (uiValue << uiBit));
}

bool CSCDPIN96PlanetATE::getRegBit(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiBit, csc::UINT16& uiValue)
{
   if(!getPateDataFromHWByPin(pinNum, pateAddr, uiValue))
      return false;
   
   uiValue = (uiValue >> uiBit) & 1;
   return true;
}


bool CSCDPIN96PlanetATE::setRegBits(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiMsb, csc::UINT08 uiLsb, csc::UINT16 uiValue)
{
   //(1 << (uiMsb + 1)) -> write enable bit
   return loadPateDataByPin(pinNum, pateAddr, (1 << (uiMsb+1)) | (uiValue << uiLsb));
}

bool CSCDPIN96PlanetATE::getRegBits(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiMsb, csc::UINT08 uiLsb, csc::UINT16& uiValue)
{
   if(!getPateDataFromHWByPin(pinNum, pateAddr, uiValue))
      return false;
   
   uiValue = (uiValue >> uiLsb) & (0xFFFFU >> (15 - uiMsb + uiLsb));
   return true;
}

/////////////////////// Driver ///////////////////////////////////////////////////

// PE_DRV_DIN_T

bool CSCDPIN96PlanetATE::setDriverDZ(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_DRV_DIN_T, D1, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverDZ(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_DRV_DIN_T, D1, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverEZ(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_DRV_DIN_T, D4, D3, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverEZ(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_DRV_DIN_T, D4, D3, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelDBp(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_DIN_T, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelDBp(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_DIN_T, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelEnBp(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_DIN_T, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelEnBp(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_DIN_T, D8, uiValue);
}


//////////////////////////////////////////////////////////////////////////

// PE_DRV_CFG

bool CSCDPIN96PlanetATE::setDriverSelD(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D0, uiValue, D3);
}

bool CSCDPIN96PlanetATE::getDriverSelD(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D1, uiValue, D3);
}

bool CSCDPIN96PlanetATE::getDriverSelEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D1, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelDOr(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D2, uiValue, D3);
}

bool CSCDPIN96PlanetATE::getDriverSelDOr(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D2, uiValue);
}


bool CSCDPIN96PlanetATE::setDriverSelSvEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D4, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelSvEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D4, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverFastHiZEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverFastHiZEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverHiZOverride(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverHiZOverride(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D8, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelEnOR(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D10, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelEnOR(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D10, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverDXor(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D13, uiValue, D15);
}

bool CSCDPIN96PlanetATE::getDriverDXor(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D13, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverCpuXor(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CFG, D14, uiValue, D15);
}

bool CSCDPIN96PlanetATE::getDriverCpuXor(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CFG, D14, uiValue);
}

//////////////////////////////////////////////////////////////////////////

// PE_DRV_CNTL

bool CSCDPIN96PlanetATE::setDriverSelRtD(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CNTL, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelRtD(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CNTL, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelRtEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CNTL, D2, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelRtEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CNTL, D2, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelRtSv(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CNTL, D4, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelRtSv(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CNTL, D4, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverDrMode(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CNTL, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverDrMode(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CNTL, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverHoldD(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CNTL, D10, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverHoldD(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CNTL, D10, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverHoldEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CNTL, D12, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverHoldEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CNTL, D12, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverHoldSv(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_DRV_CNTL, D14, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverHoldSv(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_DRV_CNTL, D14, uiValue);
}

//////////////////////////////////////////////////////////////////////////

// PE_D_DSK

bool CSCDPIN96PlanetATE::setDriverDFd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_D_DSK, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverDFd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_D_DSK, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelDFd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_D_DSK, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelDFd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_D_DSK, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverDCd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_D_DSK, D12, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverDCd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_D_DSK, D12, D8, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelDCd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_D_DSK, D14, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelDCd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_D_DSK, D14, uiValue);
}


//////////////////////////////////////////////////////////////////////////

// A_PE_D_FEAD

bool CSCDPIN96PlanetATE::setDriverDFfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_D_FEAD, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverDFfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_D_FEAD, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelEnFfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_D_FEAD, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelEnFfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_D_FEAD, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverDCfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_D_FEAD, D11, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverDCfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_D_FEAD, D11, D8, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelEnCfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_D_FEAD, D14, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelEnCfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_D_FEAD, D14, uiValue);
}

//////////////////////////////////////////////////////////////////////////

// PE_EN_DSK

bool CSCDPIN96PlanetATE::setDriverEnFd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_EN_DSK, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverEnFd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_EN_DSK, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelEnFd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_EN_DSK, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelEnFd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_EN_DSK, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverEnCd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_EN_DSK, D12, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverEnCd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_EN_DSK, D12, D8, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelEnCd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_EN_DSK, D14, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelEnCd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_EN_DSK, D14, uiValue);
}


//////////////////////////////////////////////////////////////////////////

// PE_EN_FEAD

bool CSCDPIN96PlanetATE::setDriverEnFfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_EN_FEAD, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverEnFfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_EN_FEAD, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelDFfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_EN_FEAD, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelDFfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_EN_FEAD, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverEnCfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_EN_FEAD, D11, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverEnCfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_EN_FEAD, D11, D8, uiValue);
}

bool CSCDPIN96PlanetATE::setDriverSelDCfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_EN_FEAD, D14, uiValue);
}

bool CSCDPIN96PlanetATE::getDriverSelDCfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_EN_FEAD, D14, uiValue);
}



//////////////////////////////////////////////////////////////////////////

// PE_COMP_CFG

bool CSCDPIN96PlanetATE::setComparatorSelMuA(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_CFG, D0, uiValue, D2);
}

bool CSCDPIN96PlanetATE::getComparatorSelMuA(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_CFG, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelMuB(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_CFG, D1, uiValue, D2);
}

bool CSCDPIN96PlanetATE::getComparatorSelMuB(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_CFG, D1, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelChMux(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_CFG, D4, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelChMux(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_CFG, D4, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCpuC(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_CFG, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCpuC(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_CFG, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorCpuCA(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_CFG, D8, uiValue, D10);
}

bool CSCDPIN96PlanetATE::getComparatorCpuCA(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_CFG, D8, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorCpuCB(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_CFG, D9, uiValue, D10);
}

bool CSCDPIN96PlanetATE::getComparatorCpuCB(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_CFG, D9, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCBp(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_CFG, D11, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCBp(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_CFG, D11, uiValue);
}

//////////////////////////////////////////////////////////////////////////

// PE_COMP_A_DSK

bool CSCDPIN96PlanetATE::setComparatorCaFd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_COMP_A_DSK, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorCaFd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_COMP_A_DSK, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCaFd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_A_DSK, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCaFd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_A_DSK, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorCaCd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_COMP_A_DSK, D12, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorCaCd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_COMP_A_DSK, D12, D8, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCaCd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_A_DSK, D14, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCaCd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_A_DSK, D14, uiValue);
}


//////////////////////////////////////////////////////////////////////////

// PE_COMP_A_FEAD

bool CSCDPIN96PlanetATE::setComparatorCaFfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_COMP_A_FEAD, D4, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorCaFfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_COMP_A_FEAD, D4, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCaFfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_A_FEAD, D7, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCaFfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_A_FEAD, D7, uiValue);
}

//////////////////////////////////////////////////////////////////////////

// PE_COMP_B_DSK

bool CSCDPIN96PlanetATE::setComparatorCbFd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_COMP_B_DSK, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorCbFd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_COMP_B_DSK, D3, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCbFd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_B_DSK, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCbFd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_B_DSK, D6, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorCbCd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_COMP_B_DSK, D12, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorCbCd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_COMP_B_DSK, D12, D8, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCbCd(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_B_DSK, D14, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCbCd(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_B_DSK, D14, uiValue);
}


//////////////////////////////////////////////////////////////////////////

// PE_COMP_B_FEAD

bool CSCDPIN96PlanetATE::setComparatorCbFfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_COMP_B_FEAD, D4, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorCbFfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_COMP_B_FEAD, D4, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCbFfea(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_B_FEAD, D7, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCbFfea(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_B_FEAD, D7, uiValue);
}


//////////////////////////////////////////////////////////////////////////

// PE_COMP_DIAG

bool CSCDPIN96PlanetATE::setComparatorRingEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_DIAG, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorRingEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorSelCDiag(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_DIAG, D1, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorSelCDiag(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D1, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorEnSv(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_DIAG, D2, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorEnSv(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D2, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorEdgePar(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_DIAG, D3, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorEdgePar(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D3, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorEnDiag(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_DIAG, D4, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorEnDiag(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D4, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorDDiag(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_DIAG, D5, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorDDiag(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D5, uiValue);
}

bool CSCDPIN96PlanetATE::setComparatorCpuPulse(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_COMP_DIAG, D7, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorRtCa(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D12, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorRtCb(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D13, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorPpmuCa(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D14, uiValue);
}

bool CSCDPIN96PlanetATE::getComparatorPpmuCb(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_COMP_DIAG, D15, uiValue);
}

//////////////////////////// PPMU //////////////////////////////////////////////

//PE_PPMU_CFG		D0-D1	/	PE_FI_FV
bool CSCDPIN96PlanetATE::setPpmuFiFv(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_CFG, D0, uiValue);
}
bool CSCDPIN96PlanetATE::getPpmuFiFv(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_CFG, D0, uiValue);
}

//PE_PPMU_CFG		D2-D3	/	PE_MI_MV
bool CSCDPIN96PlanetATE::setPpmuMiMv(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_CFG, D2, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuMiMv(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_CFG, D2, uiValue);
}

//PE_PPMU_CFG		D4-D5	/	PE_PPMU_LOOP
bool CSCDPIN96PlanetATE::setPpmuLoop(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_CFG, D4, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuLoop(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_CFG, D4, uiValue);
}

//PE_PPMU_CFG		D6-D7	/	PE_PPMU_SEL_MU
bool CSCDPIN96PlanetATE::setPpmuSelMu(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_CFG, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuSelMu(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_CFG, D6, uiValue);
}

//PE_PPMU_CFG		D8-D9	/	PE_PPMU_SEL_MV
bool CSCDPIN96PlanetATE::setPpmuSelMv(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_CFG, D8, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuSelMv(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_CFG, D8, uiValue);
}

//PE_PPMU_CFG		D10-D11	/	PE_CL_EN
bool CSCDPIN96PlanetATE::setPpmuClEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_CFG, D10, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuClEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_CFG, D10, uiValue);
}

//PE_PPMU_CFG		D12-D13	/	PE_PPMU_EN
bool CSCDPIN96PlanetATE::setPpmuPpmuEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_CFG, D12, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuPpmuEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_CFG, D12, uiValue);
}

bool CSCDPIN96PlanetATE::setPpmuIR(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_PPMU_IR, D7, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuIR(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_PPMU_IR, D7, D0, uiValue);
}



// PE_PPMU_EXT_F_S

bool CSCDPIN96PlanetATE::setPpmuEnExtForce(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_EXT_F_S, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuEnExtForce(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_EXT_F_S, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setPpmuEnExtSense(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_EXT_F_S, D2, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuEnExtSense(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_EXT_F_S, D2, uiValue);
}

bool CSCDPIN96PlanetATE::setPpmuSelExtSense(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_EXT_F_S, D4, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuSelExtSense(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_EXT_F_S, D4, uiValue);
}

bool CSCDPIN96PlanetATE::setPpmuSelExtDac(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_EXT_F_S, D6, uiValue);
}

bool CSCDPIN96PlanetATE::getPpmuSelExtDac(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_EXT_F_S, D6, uiValue);
}

//PE_PPMU_DIAG		D0-D3,D4	/	MU_DIAG
bool CSCDPIN96PlanetATE::setPpmuMuDiag(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBits(pinNum, A_PE_PPMU_DIAG, D3, D0, uiValue);
}
bool CSCDPIN96PlanetATE::getPpmuMuDiag(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBits(pinNum, A_PE_PPMU_DIAG, D3, D0, uiValue);
}

//PE_PPMU_DIAG		D6-D7	/	SEL_MU_DIAG
bool CSCDPIN96PlanetATE::setPpmuSelMuDiag(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_PPMU_DIAG, D6, uiValue);
}
bool CSCDPIN96PlanetATE::getPpmuSelMuDiag(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_PPMU_DIAG, D6, uiValue);
}

///////////////////////////// Central /////////////////////////////////////////////

//PE_CENT_MNTR		D0-D1	/	PE_MON_OE
bool CSCDPIN96PlanetATE::setCentralMonOE(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_CENT_MNTR, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getCentralMonOE(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_CENT_MNTR, D0, uiValue);
}

//PE_CENT_MNTR		D2-D3	/	PE_SEL_MON
bool CSCDPIN96PlanetATE::setCentralSelMon(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_CENT_MNTR, D2, uiValue);
}

bool CSCDPIN96PlanetATE::getCentralSelMon(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_CENT_MNTR, D2, uiValue);
}

// PE_CPU_FORCE
bool CSCDPIN96PlanetATE::setCentralCpuD(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_CPU_FORCE, D0, uiValue);
}

bool CSCDPIN96PlanetATE::getCentralCpuD(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_CPU_FORCE, D0, uiValue);
}

bool CSCDPIN96PlanetATE::setCentralCpuEn(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_CPU_FORCE, D2, uiValue);
}

bool CSCDPIN96PlanetATE::getCentralCpuEn(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_CPU_FORCE, D2, uiValue);
}

bool CSCDPIN96PlanetATE::setCentralCpuSv(csc::UINT32 pinNum, csc::UINT16 uiValue)
{
   return setRegBit(pinNum, A_PE_CPU_FORCE, D4, uiValue);
}

bool CSCDPIN96PlanetATE::getCentralCpuSv(csc::UINT32 pinNum, csc::UINT16& uiValue)
{
   return getRegBit(pinNum, A_PE_CPU_FORCE, D4, uiValue);
}

// CSC00083079
void CSCDPIN96PlanetATE::setPePpmuVrCache(csc::UINT32 uiData)
{
    enum EPpmuVrWrEn
    {
        eDrvWrEn    = 0x004,
        eCompWrEn   = 0x020,
        eFvWrEn     = 0x100,
        ePpmuWrEn   = 0x800
    };
    
    if(uiData & eDrvWrEn)
        m_uiPePpmuVrCache = (m_uiPePpmuVrCache & ~DCVRang_Drive_Bits)  | (uiData & DCVRang_Drive_Bits);

    if(uiData & eCompWrEn)
        m_uiPePpmuVrCache = (m_uiPePpmuVrCache & ~DCVRang_Comp_Bits) | (uiData & DCVRang_Comp_Bits);

    if(uiData & eFvWrEn)
        m_uiPePpmuVrCache = (m_uiPePpmuVrCache & ~DCVRang_FV_Bits)   | (uiData & DCVRang_FV_Bits);

    if(uiData & ePpmuWrEn)
        m_uiPePpmuVrCache = (m_uiPePpmuVrCache & ~DCVRang_PPmu_Bits) | (uiData & DCVRang_PPmu_Bits);

}


//////////////////////////////////////////////////////////////////////////

#define MAX_OFFSET_VALUE   +0.108 // +5.4% of FS=2
#define MIN_OFFSET_VALUE   -0.108 // -5.4% of FS=2

#define MAX_GAIN_VALUE      1.125
#define MIN_GAIN_VALUE      0.875

#define MAX_CODE            0xFFFF

bool CSCDPIN96PlanetATE::setPPmuImeas(csc::UINT32 pinNum, pate::IRangeSelect Irange, CSCSDPIN96Nvm *nvm)
{
    bool result = true;

    assert ( pinNum < dpin96::IC_VPM_IO_CHAN_NUM );
    if ( pinNum >= dpin96::IC_VPM_IO_CHAN_NUM ) return false;

    // it the pin is RFVM mode just remmember the new range and return
    // the calibration is not needed in rfvm mode
    if ( m_pinsInRfvmMode.find ( pinNum ) != m_pinsInRfvmMode.end ( ) ) {
	m_pinsInRfvmMode[ pinNum ] = Irange;
	return true;
    }

    if ( m_previousIrange[pinNum] == Irange || getApplyCalWithRangeChange ( ) == false ) return true;

    double gainVoh,   gainVol;
    double offsetVoh, offsetVol;
    double gainStep = (MAX_GAIN_VALUE - MIN_GAIN_VALUE)/MAX_CODE;
    double offsetStep = (MAX_OFFSET_VALUE - (MIN_OFFSET_VALUE))/MAX_CODE;
    csc::UINT32 grpID = m_iIODiagSigMapOffset + pinNum;

    nvm->getPpmuMIGainCompCor(pinNum, Irange, gainVoh, gainVol);
    unsigned int dacGainVoh = static_cast<int>(( gainVoh - MIN_GAIN_VALUE ) / gainStep);
    unsigned int dacGainVol = static_cast<int>(( gainVol - MIN_GAIN_VALUE ) / gainStep);
    
    result &= setGain(grpID, Level_VOH_PPMU, dacGainVoh);
    result &= setGain(grpID, Level_VOL_PPMU, dacGainVol);
    
    nvm->getPpmuMIOffsetCompCor(pinNum, Irange, offsetVoh, offsetVol);
    unsigned int dacOffsetVoh = static_cast<int>((offsetVoh - (MIN_OFFSET_VALUE)) / offsetStep);
    unsigned int dacOffsetVol = static_cast<int>((offsetVol - (MIN_OFFSET_VALUE)) / offsetStep);
    
    result &= setOffset(grpID, Level_VOH_PPMU, dacOffsetVoh);
    result &= setOffset(grpID, Level_VOL_PPMU, dacOffsetVol);
   
    m_previousIrange[pinNum] = Irange;

    return result;
}

bool CSCDPIN96PlanetATE::setPPmuImeasGrp(csc::UINT32 grpID, pate::IRangeSelect Irange, CSCSDPIN96Nvm *nvm)
{
    bool status = true;
    csc::UINT32 previousChannelReg;

    // Save the previous (caller's) state of IC_CH_REG
    readFromHW(A_IC_CH_REG, previousChannelReg);
    // Set IC_CH_REG to the current 'grpID'
    writeToHW(A_IC_CH_REG, grpID);

    VectorOfChannels vecOfChnls;
    getActiveChannels ( vecOfChnls, grpID );

    VectorOfChannels::iterator itor = vecOfChnls.begin ( );

    for ( ; itor != vecOfChnls.end ( ); ++itor ) {
	if ( (status = setPPmuImeas( *itor, Irange, nvm)) == false ) {
	    break;
	}
    }

    // Restore the previous (caller's) state of IC_CH_REG
    writeToHW(A_IC_CH_REG, previousChannelReg);
    return(status);
}

void CSCDPIN96PlanetATE::getActiveChannels( VectorOfChannels& vecOfChnls,
					    csc::UINT32       grpID )
{
    vecOfChnls.reserve ( 100 );
    
    if ( m_resID != 0 ) {
	ResourceMapUtil::getChannelsOfGroupOnAnInstrument ( grpID, m_resID, vecOfChnls );
    } 

    if ( vecOfChnls.size ( ) == 0 ) {

	csc::UINT32 active[3];   // 32 bits * 3 words needed to map 96 channels
	readFromHW(A_IC_CH_ACTIVE,   active[0]);
	readFromHW(A_IC_CH_ACTIVE+4, active[1]);
	readFromHW(A_IC_CH_ACTIVE+8, active[2]);

	for (unsigned int i = 0; i < S_IC_CH_ACTIVE; i++) {

	    for(int ch = 0; ch < 32; ch++) {
		if( active[ i ] & 1) {
		    vecOfChnls.push_back( i * 32 + ch );
		}
		active[i] >>= 1; 
	    }
	}
    }
}

