//
// Copyright (c) 2002 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage DSPHS board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "StdAfx.h"
//include "OemTester.h"
#include "GOemTester.h"
#include "DspHsBoard.h"

#define DIGHS_BOARD_VERSION 1

StiDspHsShadow::StiDspHsShadow ()
{
    UINT pin;

    m_hs = NULL;
    m_altHs.m_key = DSPHS_HS_KEY;
    // Initialize hardware status stucture in m_altHs.
    
    m_testState = NULL;
    
    m_altHs.dspHsStatus.clockFreq = 0.0;
    m_altHs.dspHsStatus.clockSelect = DSPHS_CLKSEL_MAX;
    m_altHs.dspHsStatus.ddsDivider = 0;
    m_altHs.dspHsStatus.adcDivider = 0;
    m_altHs.dspHsStatus.usrDividerReg = 0;
    m_altHs.dspHsStatus.usrClkFreq = 0.0;
    m_altHs.dspHsStatus.usrClkSelect = DSPHS_CLKSEL_MAX;
    m_altHs.dspHsStatus.boardRev = 0;
    
    for (pin = 0 ; pin < DSPHS_PINS ; pin++)
    {
        m_altHs.channelStatus[pin].range = DSPHS_RANGE_MAX;
        m_altHs.channelStatus[pin].filter = DSPHS_FILTER_MAX;
        m_altHs.channelStatus[pin].trigger = DSPHS_TRIGGER_MAX;
              
        //m_altHs.SetConnection( pin, DSPHS_CONN_MAX );
        m_altHs.channelStatus[pin].Ana1Switch = FALSE;
        m_altHs.channelStatus[pin].DutAPosSwitch = FALSE;
        m_altHs.channelStatus[pin].DutBPosSwitch = FALSE;
        m_altHs.channelStatus[pin].DutBNegSwitch = FALSE;
        m_altHs.channelStatus[pin].DutANegSwitch = FALSE;
        m_altHs.channelStatus[pin].Ana3Switch = FALSE;
        m_altHs.channelStatus[pin].AdcSwitchPos = FALSE;
        m_altHs.channelStatus[pin].AdcSwitchNeg = FALSE;
        m_altHs.channelStatus[pin].CoaxSwitch = FALSE;

        m_altHs.channelStatus[pin].reference = DSPHS_OFFSET_REF_MAX;
        m_altHs.channelStatus[pin].dutARefSwitch = FALSE;
        m_altHs.channelStatus[pin].dutBRefSwitch = FALSE;
        m_altHs.channelStatus[pin].gndRefSwitch = FALSE;
        
        m_altHs.channelStatus[pin].markerEnabled = FALSE;
        m_altHs.channelStatus[pin].tmuConnected = FALSE;
        m_altHs.channelStatus[pin].startAddress = 0;
        m_altHs.channelStatus[pin].numPoints = 0;
        //m_altHs.channelStatus[pin].offset = 0.0;
        //m_altHs.channelStatus[pin].fullScale = 0.0;
        m_altHs.channelStatus[pin].master = FALSE;
        m_altHs.channelStatus[pin].line = SYNCBUS_LINE_DISABLED;
        m_altHs.channelStatus[pin].pinNumber = 0;
        m_altHs.channelStatus[pin].clockFreq = m_altHs.dspHsStatus.clockFreq;
        m_altHs.channelStatus[pin].clockSelect = m_altHs.dspHsStatus.clockSelect;
        m_altHs.SetMuxes( pin, m_altHs.dspHsStatus.clockSelect );
   }
    
}

StiDspHsShadow::StiDspHsShadow (const StiDspHsShadow& source)
{
    *this = source;
}

StiDspHsShadow& StiDspHsShadow::operator = (const StiDspHsShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiDspHsShadow::~StiDspHsShadow ()
{
}

void DspHsHardwareStatus::SetConnectSwitches( UINT pin, DIGHS_CONN_TYPE  connection )
{
    switch ( connection ) 
    {
        case DSPHS_CONN_DUT_SE_P_A:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = TRUE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_DUT_SE_N_A:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = TRUE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_DUT_DIFF_A:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = TRUE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = TRUE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_DUT_SE_P_B:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = TRUE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_DUT_SE_N_B:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = TRUE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_DUT_DIFF_B:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = TRUE;
            channelStatus[pin].DutBNegSwitch = TRUE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_ABUS_SE_P:
            channelStatus[pin].Ana1Switch   = TRUE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
           break;

        case DSPHS_CONN_ABUS_SE_N:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = TRUE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_ABUS_DIFF:
            channelStatus[pin].Ana1Switch   = TRUE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = TRUE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_DUT_SE_P_A_ABUS_1:
            channelStatus[pin].Ana1Switch   = TRUE;
            channelStatus[pin].DutAPosSwitch = TRUE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = FALSE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;
            
        case DSPHS_CONN_DUT_SE_N_A_ABUS_3:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = TRUE;
            channelStatus[pin].Ana3Switch   = TRUE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = FALSE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_DUT_DIFF_A_ABUS_1_3:
            channelStatus[pin].Ana1Switch   = TRUE;
            channelStatus[pin].DutAPosSwitch = TRUE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = TRUE;
            channelStatus[pin].Ana3Switch   = TRUE;
            channelStatus[pin].AdcSwitchPos = FALSE;
            channelStatus[pin].AdcSwitchNeg = FALSE;
            channelStatus[pin].CoaxSwitch   = FALSE;
           break;

        case DSPHS_CONN_DUT_SE_P_B_ABUS_1:
            channelStatus[pin].Ana1Switch   = TRUE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = TRUE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = FALSE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
           break;

        case DSPHS_CONN_DUT_SE_N_B_ABUS_3:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = TRUE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = TRUE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = FALSE;
            channelStatus[pin].CoaxSwitch   = FALSE;
           break;

        case DSPHS_CONN_DUT_DIFF_B_ABUS_1_3:
            channelStatus[pin].Ana1Switch   = TRUE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = TRUE;
            channelStatus[pin].DutBNegSwitch = TRUE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = TRUE;
            channelStatus[pin].AdcSwitchPos = FALSE;
            channelStatus[pin].AdcSwitchNeg = FALSE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;

        case DSPHS_CONN_COAX:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = TRUE;
            break;
            
        case DSPHS_CONN_MAX:
            //tbd            
            break;

        case DSPHS_CONN_CF_SE_P:
        case DSPHS_CONN_CF_SE_N:
        case DSPHS_CONN_CF_DIFF:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = TRUE;
            channelStatus[pin].AdcSwitchNeg = TRUE;
            channelStatus[pin].CoaxSwitch   = FALSE;
        break;
        
        case DSPHS_CONN_NONE:
            channelStatus[pin].Ana1Switch   = FALSE;
            channelStatus[pin].DutAPosSwitch = FALSE;
            channelStatus[pin].DutBPosSwitch = FALSE;
            channelStatus[pin].DutBNegSwitch = FALSE;
            channelStatus[pin].DutANegSwitch = FALSE;
            channelStatus[pin].Ana3Switch   = FALSE;
            channelStatus[pin].AdcSwitchPos = FALSE;
            channelStatus[pin].AdcSwitchNeg = FALSE;
            channelStatus[pin].CoaxSwitch   = FALSE;
            break;
  
  }
  
}

void DspHsHardwareStatus::SetMuxes( UINT pin, DSPHS_CLKSEL clockSelect )
{
    switch ( clockSelect )
    {
    case DIGHS_CLKSEL_EXT_SYS: // External System Clock (coax)
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_NONE;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_EXT_COAX;
    break;
        
    case DIGHS_CLKSEL_EXT_DUT: // External DUT Clock (direct to ADC sample clock)
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_NONE;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_EXT_DUT;
    break;
        
    case DIGHS_CLKSEL_REF_DUT: // DUT clock reference
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_DUT;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_DDS: // DDS clock reference
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_DDS;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_SYNC_1: // SyncBus Line 1, reference
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_SYNC_1;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_SYNC_2:
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_SYNC_2;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_SYNC_3:
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_SYNC_3;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_SYNC_4:
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_SYNC_4;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_SYNC_5:
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_SYNC_5;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_SYNC_6:
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_SYNC_6;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_SYNC_7:
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_SYNC_7;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_REF_SYNC_8:
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_SYNC_8;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF; 
    break;
    
    case DIGHS_CLKSEL_FIXED_100M:  // Fixed 100MHz High Purity, direct to ADC sample clock)
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_NONE;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_FIXED_100M;
    break;

    case DIGHS_CLKSEL_FIXED_80M:  // Fixed 80MHz ....
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_NONE;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_FIXED_80M;
    break;

    case DIGHS_CLKSEL_FIXED_66M: // Fixed 66.666MHz ...
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_NONE;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_FIXED_66M;
    break;
    
    case DIGHS_CLKSEL_NONE:  // No Clock Selected
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_NONE;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF_NONE; 
    break;
        
    default:
        channelStatus[pin].referenceMux =  DIGHS_REF_MUX_REF_NONE;
        channelStatus[pin].directMux =     DIGHS_DIRECT_MUX_REF_NONE;
    break;
    }
}


void DspHsHardwareStatus::SetReferenceSwitches( UINT pin, DSPHS_OFFSET_REF  reference )
{

	switch ( reference )
	{
	    case DSPHS_OFFSET_REF_DUT_A:
	        channelStatus[pin].dutARefSwitch = TRUE;
	        channelStatus[pin].dutBRefSwitch = FALSE;
	        channelStatus[pin].gndRefSwitch = FALSE;
	    break;
	    
	    case DSPHS_OFFSET_REF_DUT_B:
	        channelStatus[pin].dutARefSwitch = FALSE;
	        channelStatus[pin].dutBRefSwitch = TRUE;
	        channelStatus[pin].gndRefSwitch = FALSE;
	    break;

	    case DSPHS_OFFSET_REF_GND:
	        channelStatus[pin].dutARefSwitch = FALSE;
	        channelStatus[pin].dutBRefSwitch = FALSE;
	        channelStatus[pin].gndRefSwitch = TRUE;
	    break;

	    case DSPHS_OFFSET_REF_NONE:
	    case DSPHS_OFFSET_REF_MAX:
	        channelStatus[pin].dutARefSwitch = FALSE;
	        channelStatus[pin].dutBRefSwitch = FALSE;
	        channelStatus[pin].gndRefSwitch = FALSE;
	    break;
	    
	    default:
	    break;
	    
	}
} 

DspHsHardwareStatus* StiDspHsShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

BOOL StiDspHsShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == DSPHS_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiDspHsShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (DspHsHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

void StiDspHsShadow::SetRunning  (UINT pin, DSP_RUN_STATE running)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].running = running;  
}

DSP_RUN_STATE StiDspHsShadow::GetRunning (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].running);
}

void StiDspHsShadow::SetRange  (UINT pin, DSPHS_RANGE range)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].range = range;  
}

DSPHS_RANGE StiDspHsShadow::GetRange (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].range);
}

void StiDspHsShadow::SetConnection  (UINT pin, DSPHS_CONN_TYPE connection)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].connection = connection;
    hs->SetConnectSwitches( pin, hs->channelStatus[pin].connection );
}

DSPHS_CONN_TYPE StiDspHsShadow::GetConnection (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].connection);
}

void StiDspHsShadow::SetReference(UINT pin, DSPHS_OFFSET_REF reference)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if(m_hs)
		hs = m_hs;

	hs->channelStatus[pin].reference = reference;
	hs->SetReferenceSwitches( pin, hs->channelStatus[pin].reference );
}

DSPHS_OFFSET_REF StiDspHsShadow::GetReference(UINT pin)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->channelStatus[pin].reference);
}

void StiDspHsShadow::SetFilter  (UINT pin, DSPHS_FILTER filter)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].filter = filter;
}

DSPHS_FILTER StiDspHsShadow::GetFilter  (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].filter);
}


void StiDspHsShadow::SetTmuConnectState  (UINT pin, BOOL connected)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].tmuConnected = connected;
}

BOOL StiDspHsShadow::GetTmuConnectState  (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].tmuConnected);
}

void StiDspHsShadow::SetStartAddress  (UINT pin, unsigned int startAddress)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].startAddress = startAddress;
}

unsigned int StiDspHsShadow::GetStartAddress  (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].startAddress);
}

void StiDspHsShadow::SetNumPoints  (UINT pin, unsigned int numPoints )
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].numPoints = numPoints;
}

unsigned int StiDspHsShadow::GetNumPoints  (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].numPoints);
}

void StiDspHsShadow::SetMaster  (UINT pin, BOOL master )
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].master = master;
}

BOOL StiDspHsShadow::GetMaster (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].master);
}

void StiDspHsShadow::SetLine  (UINT pin, SYNCBUS_LINE line )
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->channelStatus[pin].line = line;
}

SYNCBUS_LINE StiDspHsShadow::GetLine (UINT pin)
{
    DspHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    return (hs->channelStatus[pin].line);
}

void StiDspHsShadow::SetClockFreq (double freq)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;
	hs->dspHsStatus.clockFreq = freq;
	
	// GDT hack - keep channelStatus copies in sync 
	for ( int i=0; i<DSPHS_PINS; ++i )
	    hs->channelStatus[i].clockFreq = hs->dspHsStatus.clockFreq;
}

double StiDspHsShadow::GetClockFreq(void)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->dspHsStatus.clockFreq);
}

void StiDspHsShadow::SetSelectedClock (DSPHS_CLKSEL clkSel)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->dspHsStatus.clockSelect = clkSel;

	// GDT hack - keep channelStatus copies in sync & set referenceMux according to clockSelect
	for ( int pin=0; pin<DSPHS_PINS; ++pin ) 
	{
	    hs->channelStatus[pin].clockSelect = hs->dspHsStatus.clockSelect;
	    hs->SetMuxes( pin, hs->dspHsStatus.clockSelect );
	}
}

DSPHS_CLKSEL StiDspHsShadow::GetSelectedClock(void)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->dspHsStatus.clockSelect);
}

void StiDspHsShadow::SetDirectMux (UINT pin, DSPHS_DIRECT_MUX directMux)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->channelStatus[pin].directMux = directMux;
}

DSPHS_DIRECT_MUX StiDspHsShadow::GetDirectMux(UINT pin)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->channelStatus[pin].directMux);
}

void StiDspHsShadow::SetReferenceMux (UINT pin, DSPHS_REF_MUX referenceMux)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->channelStatus[pin].referenceMux = referenceMux;
}

DSPHS_REF_MUX StiDspHsShadow::GetReferenceMux(UINT pin)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->channelStatus[pin].referenceMux);
}

void StiDspHsShadow::SetMarkerState(UINT pin, BOOL enabled)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->channelStatus[pin].markerEnabled = enabled;
}

BOOL StiDspHsShadow::GetMarkerState(UINT pin)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->channelStatus[pin].markerEnabled);
}


void StiDspHsShadow::SetTrigger(UINT pin, DSPHS_TRIGGER trigger)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->channelStatus[pin].trigger = trigger;
}

DSPHS_TRIGGER StiDspHsShadow::GetTrigger(UINT pin)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->channelStatus[pin].trigger);
}

void StiDspHsShadow::SetUsrClkFreq(double freq)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->dspHsStatus.usrClkFreq = freq;
}

double	StiDspHsShadow::GetUsrClkFreq(void)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->dspHsStatus.usrClkFreq);
}

void StiDspHsShadow::SetUsrClkSel(DSPHS_CLKSEL sel)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->dspHsStatus.usrClkSelect = sel;
}

DSPHS_CLKSEL StiDspHsShadow::GetUsrClkSel(void)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->dspHsStatus.usrClkSelect);
}

void StiDspHsShadow::SetUsrDivReg(STEPREG reg)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->dspHsStatus.usrDividerReg = reg;
}

STEPREG	StiDspHsShadow::GetUsrDivReg(void)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->dspHsStatus.usrDividerReg);
}

void StiDspHsShadow::SetUsrDdsPllDiv(STEPREG value)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->dspHsStatus.ddsDivider = value;
}

STEPREG	StiDspHsShadow::GetUsrDdsPllDiv(void)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->dspHsStatus.ddsDivider);
}

void StiDspHsShadow::SetUsrAdcPllDiv(STEPREG value)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->dspHsStatus.adcDivider = value;
}

STEPREG	StiDspHsShadow::GetUsrAdcPllDiv(void)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->dspHsStatus.adcDivider);
}


void StiDspHsShadow::SetBoardRev(UINT rev)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->dspHsStatus.boardRev = rev;
}

UINT StiDspHsShadow::GetBoardRev(void)
{
	DspHsHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return (hs->dspHsStatus.boardRev);
}

void StiDspHsShadow::SetPinNumber (UINT pin, int pinNumber)
{
	DspHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    hs->channelStatus[pin].pinNumber = pinNumber;
//    ViChannelState* chs = GetChannelPtr(pin);
//    chs->pinNumber = pinNumber;
}

int StiDspHsShadow::GetPinNumber (UINT pin)
{
	DspHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    return hs->channelStatus[pin].pinNumber;
//    return GetChannel(pin).pinNumber;
}

void StiDspHsShadow::SetTimeOut ( UINT pin, double timeOut )
{
	DspHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    hs->channelStatus[pin].timeOut = timeOut;
}

double StiDspHsShadow::GetTimeOut (UINT pin)
{
	DspHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    return hs->channelStatus[pin].timeOut;
}


void StiDspHsShadow::SetTestState (UINT pin, DspHsChannelState* testState)
{
    m_testState = testState;
    testPin = pin;
}





//---------------------------------------------------------------------------

StiDigHsCalibration::StiDigHsCalibration ()
{
	for (int i=0;i<DSPHS_PINS;i++)
		for (int j=0;j<DSPHS_POLES;j++)
			for (int k=0;k<DSPHS_RANGES;k++)
				for (int m=0;m<DSPHS_FILTERS;m++)
				{
					SetMeasureGain     (i,j,k,m,1.0f);
					SetMeasureOffset   (i,j,k,m,0.0f);
				}
}

StiDigHsCalibration::StiDigHsCalibration (const StiDigHsCalibration& source)
{
    *this = source;
}

StiDigHsCalibration& StiDigHsCalibration::operator = (const StiDigHsCalibration& source)
{
	for (int i=0;i<DSPHS_PINS;i++)
		for (int j=0;j<DSPHS_POLES;j++)
			for (int k=0;k<DSPHS_RANGES;k++)
				for (int m=0;m<DSPHS_FILTERS;m++)
				{
					SetMeasureGain     (i,j,k,m,source.GetMeasureGain    (i,j,k,m));
					SetMeasureOffset   (i,j,k,m,source.GetMeasureOffset  (i,j,k,m));
				}
    return *this;
}

StiDigHsCalibration::~StiDigHsCalibration ()
{
}

//IMPLEMENT_SERIAL (StiDspHsCalibration, CObject, 0x0001)
void StiDigHsCalibration::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DIGHS_BOARD_VERSION;
		for (int i=0;i<DSPHS_PINS;i++)
			for (int j=0;j<DSPHS_POLES;j++)
				for (int k=0;k<DSPHS_RANGES;k++)
					for (int m=0;m<DSPHS_FILTERS;m++)
					{
						ar << GetMeasureGain    (i,j,k,m);
						ar << GetMeasureOffset  (i,j,k,m);
					}
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIGHS_BOARD_VERSION)
            MakeFileError ("DIGHS Board Calibration", OEMTESTER_VERSION + DIGHS_BOARD_VERSION, version); 

		for (int i=0;i<DSPHS_PINS;i++)
			for (int j=0;j<DSPHS_POLES;j++)
				for (int k=0;k<DSPHS_RANGES;k++)
					for (int m=0;m<DSPHS_FILTERS;m++)
					{
						ar >> m_gain[i][j][k][m]  ;
						ar >> m_offset[i][j][k][m];
					}
	}
}

void StiDigHsCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int i, j, k, m;

	outFile.WriteString(
		"Pin\tPole\tRange\tFilter\t\tGain\t\tOffset\n");
    for (i = 0 ; i < DSPHS_PINS; i++)
	{
	  for (j = 0 ; j < DSPHS_POLES; j++)
	  {
		for (k = 0 ; k < DSPHS_RANGES; k++)
		{
			for (m = 0;m < DSPHS_FILTERS; m++)
			{
			  sprintf (tmp, "%d\t%d\t%d\t%d\t\t%.4f\t\t%.4f\n",i+1,j+1,k+1,m+1,
						GetMeasureGain    (i, j, k, m),
						GetMeasureOffset  (i, j, k, m));


			  outFile.WriteString(tmp);
			}
			outFile.WriteString("\n");
		}
	  }
	}
}

int StiDigHsCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/
	char tmp[512];
	int ri=0;
	float rGain=0,rOffset=0;
	int i, j, k, m;


	inFile.ReadString(tmp, 512);     // Skip column heading.
	
    for (i = 0 ; i < DSPHS_PINS; i++)
	{
	  for (j = 0 ; j < DSPHS_POLES; j++)
      {
		for (k = 0 ; k < DSPHS_RANGES; k++)
		{
			for (m = 0 ; m < DSPHS_FILTERS; m++)
			{
				inFile.ReadString(tmp, 512);
				if (sscanf(tmp,
					"%d %*d %*d %*d %f %f",
					&ri,&rGain,&rOffset)!=3)
				  return 1;

                if ((i+1)!=ri) return 1;
				SetMeasureGain    (i, j, k, m, rGain);
				SetMeasureOffset  (i, j, k, m, rOffset);
			}
		}
		inFile.ReadString(tmp, 512);
	  }
	}
	return 0;
}

//---------------------------------------------------------------------------

StiDspHsBoard::StiDspHsBoard ()
{
//---------------------------------------------------------------------------
// Categorize registers for shadowing.
//---------------------------------------------------------------------------
}

StiDspHsBoard::StiDspHsBoard (const StiDspHsBoard& source)
{
    *this = source;
}

StiDspHsBoard& StiDspHsBoard::operator = (const StiDspHsBoard& source)
{
    m_shadow = source.m_shadow;
    return *this;
}

StiDspHsBoard::~StiDspHsBoard ()
{
}

void StiDspHsBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}


//---------------------------------------------------------------------------
// HS Digitizer board


StiDigHsBoard::StiDigHsBoard ()
{
    for ( int chan = 1; chan <= DIGHS_NUM_CHANNELS; ++chan )
    {
    	ShadowRange(chan-1, DIGHS_RANGE_MAX_V);
    	ShadowConnection(chan-1, DIGHS_CONN_NONE);
    	ShadowFilter(chan-1, DIGHS_FILTER_NONE);
    	ShadowTmuConnection(chan-1, FALSE);
    	ShadowStartAddress( chan-1, 0L );
    	ShadowNumPoints( chan-1, 0L );
    	ShadowMaster( chan-1, FALSE );
    	ShadowLine(chan-1, SYNCBUS_LINE_DISABLED);
    	ShadowMarkerState(chan-1, FALSE);
    	ShadowTrigger(chan-1, DIGHS_TRIGGER_CPU);
    	ShadowReference(chan-1, DIGHS_OFFSET_REF_NONE);
    	ShadowPinNumber(chan-1, 0);
    	ShadowTimeOut(chan-1, 0.0);
    	ShadowDirectMux( chan-1, DIGHS_DIRECT_MUX_REF_NONE );
    	ShadowReferenceMux( chan-1, DIGHS_REF_MUX_REF_NONE );
    }

	ShadowClockSelect(DIGHS_CLKSEL_NONE);
	ShadowUsrClkSel(DSPHS_CLKSEL_MAX);
	ShadowUsrClkFreq(1.0);
	ShadowClockFreq(1.0);
	ShadowUsrDivReg(0x00);
	ShadowUsrDdsPllDiv(0x00);
	ShadowUsrAdcPllDiv(0x00);
	ShadowBoardRev(0);

	m_overRangeWarnFlag[0] = FALSE;
	m_overRangeWarnFlag[1] = FALSE;
	
	m_overRangeFlag[0] = FALSE;
	m_overRangeFlag[1] = FALSE;
	
	m_timeOutFlag[0] = FALSE;
	m_timeOutFlag[1] = FALSE;
}

StiDigHsBoard::StiDigHsBoard (const StiDigHsBoard& source)
{
    *this = source;
}

StiDigHsBoard& StiDigHsBoard::operator = (const StiDigHsBoard& source)
{
//	int i;

    m_calibration = source.m_calibration;

//    for (i = 0 ; i < DSPHS_PINS ; i++)
    {
//		m_measureType[i] = source.m_measureType[i];
// 		m_measureBin[i] = source.m_measureBin[i];
 	}
    return *this;
}

StiDigHsBoard::~StiDigHsBoard ()
{
}


BOOL StiDigHsBoard::GetOverRangeFlag(UINT pin)
{
  BOOL state;

  state = m_overRangeFlag[pin];
  m_overRangeFlag[pin] = FALSE;
  return state;
}


void StiDigHsBoard::SetOverRangeFlag(UINT pin, BOOL state)
{
  m_overRangeFlag[pin] = state;
}


BOOL StiDigHsBoard::GetTimeOutFlag(UINT pin)
{
  BOOL state;

  state = m_timeOutFlag[pin];
  m_timeOutFlag[pin] = FALSE;
  return state;
}


void StiDigHsBoard::SetTimeOutFlag(UINT pin, BOOL state)
{
  m_timeOutFlag[pin] = state;
}


void StiDigHsBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiDigHsBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiDigHsBoard, CObject, 0x0001)
void StiDigHsBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DIGHS_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIGHS_BOARD_VERSION)
            MakeFileError ("DSPHS Board", OEMTESTER_VERSION + DIGHS_BOARD_VERSION, version); 
	}
    m_calibration.Serialize (ar);
}

void StiDigHsBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiDigHsBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiDigHsBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

// Register Shadow Support
//
//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0xFFFE00C0, 0xFFFFFFFF, 0xFFFFFFC0, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFC000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFC0000FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiDigHsBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        return t_notLegalMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0xFFFF08CF, 0xFFFFFFFF, 0xFFFFFFC0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFCFC18C1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFCFC18FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiDigHsBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_noShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register code W
static UINT t_mustShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiDigHsBoard::IsRegisterMustShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_mustShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  S   = STATUS       = NO SHADOW
//  R/W = READ & WRITE = SHADOW
//  M   = MEMORY       = NO SHADOW (NOT RESETABLE)
//  W   = WRITE ONLY   = MUST SHADOW
//  N   = NOT USED     = ERROR IF ACCESSED

static STEPREG t_resetRegisters[REGISTER_SIZE] = 
{
	0x00E2,  // 0x0000	S	BD_ID
	0x0400,  // 0x0001	S	BD_PROM
	0x0000,  // 0x0002	S	BD_IRQEN
	0x0000,  // 0x0003	S	BD_IRQ

	0x0000,  // 0x0004	R/W BD_BCNT_H	
	0x0000,  // 0x0005	R/W BD_BCNT_L
	0x0000,  // 0x0006	N
	0x0000,  // 0x0007	N

	0x0001,  // 0x0008	R/W	CTRL
	0x0000,  // 0x0009	R/W	SYN_DIR
	0x0012,  // 0x000A	R/W	CLKGEN_CTRL
	0x0100,  // 0x000B	S	DDS_REF_PLL

	0x0065,  // 0x000C	R/W	DDS_INST
	0xFFFF,  // 0x000D	R/W	DDS_DATA1
	0xFFFF,  // 0x000E	R/W	DDS_DATA2
	0x00C3,  // 0x000F	R/W	PLL_DIV
	
	0x0100,  // 0x0010	S	ADC_CLK_PLL
	0x0000,  // 0x0011	N
	0x0000,  // 0x0012	N
	0x0000,  // 0x0013	N
		
	0x0000,  // 0x0014	N
	0x0000,  // 0x0015	N
	0x0000,  // 0x0016	N
	0x0000,  // 0x0017	N
	
	0x0000,  // 0x0018	N
	0x0000,  // 0x0019	N
	0x0000,  // 0x001A	N
	0x0000,  // 0x001B	N
	
	0x0000,  // 0x001C	N
	0x0000,  // 0x001D	N
	0x0000,  // 0x001E	N
	0x0000,  // 0x001F	N
	
	0x0000,  // 0x0020	N
	0x0000,  // 0x0021	N
	0x0000,  // 0x0022	N
	0x0000,  // 0x0023	N
	
	0x0000,  // 0x0024	N
	0x0000,  // 0x0025	N
	0x0000,  // 0x0026	N
	0x0000,  // 0x0027	N
	
	0x0000,  // 0x0028	N
	0x0000,  // 0x0029	N
	0x0000,  // 0x002A	N
	0x0000,  // 0x002B	N
	
	0x0000,  // 0x002C	N
	0x0000,  // 0x002D	N
	0x0000,  // 0x002E	N
	0x0000,  // 0x002F	N
	
	0x0000,  // 0x0030	N
	0x0000,  // 0x0031	N
	0x0000,  // 0x0032	N
	0x0000,  // 0x0033	N
	
	0x0000,  // 0x0034	N
	0x0000,  // 0x0035	N
	0x0000,  // 0x0036	N
	0x0000,  // 0x0037	N
	
	0x0000,  // 0x0038	N
	0x0000,  // 0x0039	N
	0x0000,  // 0x003A	N
	0x0000,  // 0x003B	N
	
	0x0000,  // 0x003C	N
	0x0000,  // 0x003D	N
	0x0000,  // 0x003E	N
	0x0000,  // 0x003F	N
	
	0x3FFF,  // 0x0040	R/W	DUT_RLY
	0xFFFF,  // 0x0041	R/W	ACBUS_RLY
	0xFFFF,  // 0x0042	R/W	CH1_RLY1
	0x031B,  // 0x0043	R/W	CH1_RLY2
	
	0xFFFF,  // 0x0044	R/W	CH2_RLY1
	0x031B,  // 0x0045	R/W	CH2_RLY2
	0x031B,  // 0x0046	N
	0x031B,  // 0x0047	N
	
	0x031B,  // 0x0048	N
	0x031B,  // 0x0049	N
	0x031B,  // 0x004A	N
	0x031B,  // 0x004B	N
	
	0x031B,  // 0x004C	N
	0x031B,  // 0x004D	N
	0x031B,  // 0x004E	N
	0x031B,  // 0x004F	N
	
	0x031B,  // 0x0050	N
	0x031B,  // 0x0051	N
	0x031B,  // 0x0052	N
	0x031B,  // 0x0053	N
	
	0x031B,  // 0x0054	N
	0x031B,  // 0x0055	N
	0x031B,  // 0x0056	N
	0x031B,  // 0x0057	N
	
	0x031B,  // 0x0058	N
	0x031B,  // 0x0059	N
	0x031B,  // 0x005A	N
	0x031B,  // 0x005B	N
	
	0x031B,  // 0x005C	N
	0x031B,  // 0x005D	N
	0x031B,  // 0x005E	N
	0x031B,  // 0x005F	N
	
	0x031B,  // 0x0060	N
	0x031B,  // 0x0061	N
	0x031B,  // 0x0062	N
	0x031B,  // 0x0063	N
	
	0x031B,  // 0x0064	N
	0x031B,  // 0x0065	N
	0x031B,  // 0x0066	N
	0x031B,  // 0x0067	N
	
	0x031B,  // 0x0068	N
	0x031B,  // 0x0069	N
	0x031B,  // 0x006A	N
	0x031B,  // 0x006B	N
	
	0x031B,  // 0x006C	N
	0x031B,  // 0x006D	N
	0x031B,  // 0x006E	N
	0x031B,  // 0x006F	N
	
	0x031B,  // 0x0070	N
	0x031B,  // 0x0071	N
	0x031B,  // 0x0072	N
	0x031B,  // 0x0073	N
	
	0x031B,  // 0x0074	N
	0x031B,  // 0x0075	N
	0x031B,  // 0x0076	N
	0x031B,  // 0x0077	N
	
	0x031B,  // 0x0078	N
	0x031B,  // 0x0079	N
	0x031B,  // 0x007A	N
	0x031B,  // 0x007B	N
	
	0x031B,  // 0x007C	N
	0x031B,  // 0x007D	N
	0x031B,  // 0x007E	N
	0x031B,  // 0x007F	N
	
	0x0000,  // 0x0080	S	HSS_VER
	0x0000,  // 0x0081	N
	0x0000,  // 0x0082	N
	0x0000,  // 0x0083	N
	
	0x0000,  // 0x0084	N
	0x0000,  // 0x0085	N
	0x0000,  // 0x0086	N
	0x0000,  // 0x0087	N
	
	0x0000,  // 0x0088	N
	0x0000,  // 0x0089	N
	0x0000,  // 0x008A	N
	0x0000,  // 0x008B	N
	
	0x0000,  // 0x008C	N
	0x0000,  // 0x008D	N
	0x0000,  // 0x008E	N
	0x0000,  // 0x008F	N
	
	0x0000,  // 0x0090	N
	0x0000,  // 0x0091	N
	0x0000,  // 0x0092	N
	0x0000,  // 0x0093	N
	
	0x0000,  // 0x0094	N
	0x0000,  // 0x0095	N
	0x0000,  // 0x0096	N
	0x0000,  // 0x0097	N
	
	0x0000,  // 0x0098	N
	0x0000,  // 0x0099	N
	0x0000,  // 0x009A	N
	0x0000,  // 0x009B	N
	
	0x0000,  // 0x009C	N
	0x0000,  // 0x009D	N
	0x0000,  // 0x009E	N
	0x0000,  // 0x009F	N
	
	0x0000,  // 0x00A0	N
	0x0000,  // 0x00A1	N
	0x0000,  // 0x00A2	N
	0x0000,  // 0x00A3	N
	
	0x0000,  // 0x00A4	N
	0x0000,  // 0x00A5	N
	0x0000,  // 0x00A6	N
	0x0000,  // 0x00A7	N
	
	0x0000,  // 0x00A8	N
	0x0000,  // 0x00A9	N
	0x0000,  // 0x00AA	N
	0x0000,  // 0x00AB	N
	
	0x0000,  // 0x00AC	N
	0x0000,  // 0x00AD	N
	0x0000,  // 0x00AE	N
	0x0000,  // 0x00AF	N
	
	0x0000,  // 0x00B0	N
	0x0000,  // 0x00B1	N
	0x0000,  // 0x00B2	N
	0x0000,  // 0x00B3	N
	
	0x0000,  // 0x00B4	N
	0x0000,  // 0x00B5	N
	0x0000,  // 0x00B6	N
	0x0000,  // 0x00B7	N
	
	0x0000,  // 0x00B8	N
	0x0000,  // 0x00B9	N
	0x0000,  // 0x00BA	N
	0x0000,  // 0x00BB	N
	
	0x0000,  // 0x00BC	N
	0x0000,  // 0x00BD	N
	0x0000,  // 0x00BE	N
	0x0000,  // 0x00BF	N
	
	0x0000,  // 0x00C0	N
	0x0000,  // 0x00C1	N
	0x0000,  // 0x00C2	N
	0x0000,  // 0x00C3	N
	
	0x0000,  // 0x00C4	N
	0x0000,  // 0x00C5	N
	0x0000,  // 0x00C6	N
	0x0000,  // 0x00C7	N
	
	0x0000,  // 0x00C8	N
	0x0000,  // 0x00C9	N
	0x0000,  // 0x00CA	N
	0x0000,  // 0x00CB	N
	
	0x0000,  // 0x00CC	N
	0x0000,  // 0x00CD	N
	0x0000,  // 0x00CE	N
	0x0000,  // 0x00CF	N
	
	0x0000,  // 0x00D0	N
	0x0000,  // 0x00D1	N
	0x0000,  // 0x00D2	N
	0x0000,  // 0x00D3	N
	
	0x0000,  // 0x00D4	N
	0x0000,  // 0x00D5	N
	0x0000,  // 0x00D6	N
	0x0000,  // 0x00D7	N
	
	0x0000,  // 0x00D8	N
	0x0000,  // 0x00D9	N
	0x0000,  // 0x00DA	N
	0x0000,  // 0x00DB	N
	
	0x0000,  // 0x00DC	N
	0x0000,  // 0x00DD	N
	0x0000,  // 0x00DE	N
	0x0000,  // 0x00DF	N
	
	0x0000,  // 0x00E0	N
	0x0000,  // 0x00E1	N
	0x0000,  // 0x00E2	N
	0x0000,  // 0x00E3	N
	
	0x0000,  // 0x00E4	N
	0x0000,  // 0x00E5	N
	0x0000,  // 0x00E6	N
	0x0000,  // 0x00E7	N
	
	0x0000,  // 0x00E8	N
	0x0000,  // 0x00E9	N
	0x0000,  // 0x00EA	N
	0x0000,  // 0x00EB	N
	
	0x0000,  // 0x00EC	N
	0x0000,  // 0x00ED	N
	0x0000,  // 0x00EE	N
	0x0000,  // 0x00EF	N
	
	0x0000,  // 0x00F0	N
	0x0000,  // 0x00F1	N
	0x0000,  // 0x00F2	N
	0x0000,  // 0x00F3	N
	
	0x0000,  // 0x00F4	N
	0x0000,  // 0x00F5	N
	0x0000,  // 0x00F6	N
	0x0000,  // 0x00F7	N
	
	0x0000,  // 0x00F8	N
	0x0000,  // 0x00F9	N
	0x0000,  // 0x00FA	N
	0x0000,  // 0x00FB	N
	
	0x0000,  // 0x00FC	N
	0x0000,  // 0x00FD	N
	0x0000,  // 0x00FE	N
	0x0000,  // 0x00FF	N
	
	0x0005,  // 0x0100	S	WFMC_VER
	0x0000,  // 0x0101	R/W	SYN_CTRL
	0x0000,  // 0x0102	R/W	SYN_DRV_SEL
	0x0000,  // 0x0103	R/W	SYN_CLK_SEL
	
	0x0000,  // 0x0104	R/W	WFMC_HSS
	0x0000,  // 0x0105	R/W	DMDDATA_DIAG
	0x0000,  // 0x0106	S	DMCTRL_DIAG
	0x0100,  // 0x0107	S	WFMC_DCM
	
	0x0000,  // 0x0108	R/W	1_DMA_CTRL
	0x0000,  // 0x0109	R/W	1_DMA_ADDR_L
	0x0000,  // 0x010A	R/W	1_DMA_ADDR_H
	0x0000,  // 0x010B	M	1_DMA_DATA_L
	
	0x0000,  // 0x010C	M	1_DMA_DATA_H
	0x0000,  // 0x010D	R/W	1_WF_CTRL
	0x0000,  // 0x010E	R/W	1_ADDR_L
	0x0000,  // 0x010F	R/W	1_ADDR_H
	
	0x0000,  // 0x0110	R/W	1_LEN_L
	0x0000,  // 0x0111	R/W	1_LEN_H
	0x0000,  // 0x0112	M	1_LIST_CTRL
	0x0000,  // 0x0113	M	1_LIST_ADDR_L
	
	0x0000,  // 0x0114	M	1_LIST_ADDR_H
	0x0000,  // 0x0115	M	1_LIST_LEN_L
	0x0000,  // 0x0116	M	1_LIST_LEN_H
	0x0004,  // 0x0117	S	1_STATUS
	
	0x0000,  // 0x0118	R/W 1_DMA_BCNT_L
	0x0000,  // 0x0119	R/W 1_DMA_BCNT_H
	0x0000,  // 0x011A	N
	0x0000,  // 0x011B	N
	
	0x0000,  // 0x011C	N
	0x0000,  // 0x011D	N
	0x0000,  // 0x011E	N
	0x0000,  // 0x011F	N
	
	0x0000,  // 0x0120	N
	0x0000,  // 0x0121	N
	0x0000,  // 0x0122	N
	0x0000,  // 0x0123	N
	
	0x0000,  // 0x0124	N
	0x0000,  // 0x0125	N
	0x0000,  // 0x0126	N
	0x0000,  // 0x0127	N
	
	0x0000,  // 0x0128	N
	0x0000,  // 0x0129	N
	0x0000,  // 0x012A	N
	0x0000,  // 0x012B	N
	
	0x0000,  // 0x012C	N
	0x0000,  // 0x012D	N
	0x0000,  // 0x012E	N
	0x0000,  // 0x012F	N
	
	0x0000,  // 0x0130	N
	0x0000,  // 0x0131	N
	0x0000,  // 0x0132	N
	0x0000,  // 0x0133	N
	
	0x0000,  // 0x0134	N
	0x0000,  // 0x0135	N
	0x0000,  // 0x0136	N
	0x0000,  // 0x0137	N
	
	0x0000,  // 0x0138	N
	0x0000,  // 0x0139	N
	0x0000,  // 0x013A	N
	0x0000,  // 0x013B	N
	
	0x0000,  // 0x013C	N
	0x0000,  // 0x013D	N
	0x0000,  // 0x013E	N
	0x0000,  // 0x013F	N
	
	0x0000,  // 0x0140	N
	0x0000,  // 0x0141	N
	0x0000,  // 0x0142	N
	0x0000,  // 0x0143	N
	
	0x0000,  // 0x0144	N
	0x0000,  // 0x0145	N
	0x0000,  // 0x0146	N
	0x0000,  // 0x0147	N
	
	0x0000,  // 0x0148	N
	0x0000,  // 0x0149	N
	0x0000,  // 0x014A	N
	0x0000,  // 0x014B	N
	
	0x0000,  // 0x014C	N
	0x0000,  // 0x014D	N
	0x0000,  // 0x014E	N
	0x0000,  // 0x014F	N
	
	0x0000,  // 0x0150	N
	0x0000,  // 0x0151	N
	0x0000,  // 0x0152	N
	0x0000,  // 0x0153	N
	
	0x0000,  // 0x0154	N
	0x0000,  // 0x0155	N
	0x0000,  // 0x0156	N
	0x0000,  // 0x0157	N
	
	0x0000,  // 0x0158	N
	0x0000,  // 0x0159	N
	0x0000,  // 0x015A	N
	0x0000,  // 0x015B	N
	
	0x0000,  // 0x015C	N
	0x0000,  // 0x015D	N
	0x0000,  // 0x015E	N
	0x0000,  // 0x015F	N
	
	0x0000,  // 0x0160	N
	0x0000,  // 0x0161	N
	0x0000,  // 0x0162	N
	0x0000,  // 0x0163	N
	
	0x0000,  // 0x0164	N
	0x0000,  // 0x0165	N
	0x0000,  // 0x0166	N
	0x0000,  // 0x0167	N
	
	0x0000,  // 0x0168	N
	0x0000,  // 0x0169	N
	0x0000,  // 0x016A	N
	0x0000,  // 0x016B	N
	
	0x0000,  // 0x016C	N
	0x0000,  // 0x016D	N
	0x0000,  // 0x016E	N
	0x0000,  // 0x016F	N
	
	0x0000,  // 0x0170	N
	0x0000,  // 0x0171	N
	0x0000,  // 0x0172	N
	0x0000,  // 0x0173	N
	
	0x0000,  // 0x0174	N
	0x0000,  // 0x0175	N
	0x0000,  // 0x0176	N
	0x0000,  // 0x0177	N
	
	0x0000,  // 0x0178	N
	0x0000,  // 0x0179	N
	0x0000,  // 0x017A	N
	0x0000,  // 0x017B	N
	
	0x0000,  // 0x017C	N
	0x0000,  // 0x017D	N
	0x0000,  // 0x017E	N
	0x0000,  // 0x017F	N
	
	0x0000,  // 0x0180	N
	0x0000,  // 0x0181	N
	0x0000,  // 0x0182	N
	0x0000,  // 0x0183	N
	
	0x0000,  // 0x0184	N
	0x0000,  // 0x0185	N
	0x0000,  // 0x0186	N
	0x0000,  // 0x0187	N
	
	0x0000,  // 0x0188	R/W	2_DMA_CTRL
	0x0000,  // 0x0189	R/W	2_DMA_ADDR_L
	0x0000,  // 0x018A	R/W	2_DMA_ADDR_H
	0x0000,  // 0x018B	M	2_DMA_DATA_L
	
	0x0000,  // 0x018C	M	2_DMA_DATA_H
	0x0000,  // 0x018D	R/W	2_WF_CTRL
	0x0000,  // 0x018E	R/W	2_ADDR_L
	0x0000,  // 0x018F	R/W	2_ADDR_H
	
	0x0000,  // 0x0190	R/W	2_LEN_L
	0x0000,  // 0x0191	R/W	2_LEN_H
	0x0000,  // 0x0192	M	2_LIST_CTRL
	0x0000,  // 0x0193	M	2_LIST_ADDR_L
	
	0x0000,  // 0x0194	M	2_LIST_ADDR_H/W
	0x0000,  // 0x0195	M	2_LIST_LEN_L/W
	0x0000,  // 0x0196	M	2_LIST_LEN_H/W
	0x0004,  // 0x0197	S	2_STATUS
	
	0x0000,  // 0x0198	R/W 2_DMA_BCNT_L
	0x0000,  // 0x0199	R/W 2_DMA_BCNT_H
	0x0000,  // 0x019A	N
	0x0000,  // 0x019B	N
	
	0x0000,  // 0x019C	N
	0x0000,  // 0x019D	N
	0x0000,  // 0x019E	N
	0x0000,  // 0x019F	N
	
	0x0000,  // 0x01A0	N
	0x0000,  // 0x01A1	N
	0x0000,  // 0x01A2	N
	0x0000,  // 0x01A3	N
	
	0x0000,  // 0x01A4	N
	0x0000,  // 0x01A5	N
	0x0000,  // 0x01A6	N
	0x0000,  // 0x01A7	N
	
	0x0000,  // 0x01A8	N
	0x0000,  // 0x01A9	N
	0x0000,  // 0x01AA	N
	0x0000,  // 0x01AB	N
	
	0x0000,  // 0x01AC	N
	0x0000,  // 0x01AD	N
	0x0000,  // 0x01AE	N
	0x0000,  // 0x01AF	N
	
	0x0000,  // 0x01B0	N
	0x0000,  // 0x01B1	N
	0x0000,  // 0x01B2	N
	0x0000,  // 0x01B3	N
	
	0x0000,  // 0x01B4	N
	0x0000,  // 0x01B5	N
	0x0000,  // 0x01B6	N
	0x0000,  // 0x01B7	N
	
	0x0000,  // 0x01B8	N
	0x0000,  // 0x01B9	N
	0x0000,  // 0x01BA	N
	0x0000,  // 0x01BB	N
	
	0x0000,  // 0x01BC	N
	0x0000,  // 0x01BD	N
	0x0000,  // 0x01BE	N
	0x0000,  // 0x01BF	N
	
	0x0000,  // 0x01C0	N
	0x0000,  // 0x01C1	N
	0x0000,  // 0x01C2	N
	0x0000,  // 0x01C3	N
	
	0x0000,  // 0x01C4	N
	0x0000,  // 0x01C5	N
	0x0000,  // 0x01C6	N
	0x0000,  // 0x01C7	N
	
	0x0000,  // 0x01C8	N
	0x0000,  // 0x01C9	N
	0x0000,  // 0x01CA	N
	0x0000,  // 0x01CB	N
	
	0x0000,  // 0x01CC	N
	0x0000,  // 0x01CD	N
	0x0000,  // 0x01CE	N
	0x0000,  // 0x01CF	N
	
	0x0000,  // 0x01D0	N
	0x0000,  // 0x01D1	N
	0x0000,  // 0x01D2	N
	0x0000,  // 0x01D3	N
	
	0x0000,  // 0x01D4	N
	0x0000,  // 0x01D5	N
	0x0000,  // 0x01D6	N
	0x0000,  // 0x01D7	N
	
	0x0000,  // 0x01D8	N
	0x0000,  // 0x01D9	N
	0x0000,  // 0x01DA	N
	0x0000,  // 0x01DB	N
	
	0x0000,  // 0x01DC	N
	0x0000,  // 0x01DD	N
	0x0000,  // 0x01DE	N
	0x0000,  // 0x01DF	N
	
	0x0000,  // 0x01E0	N
	0x0000,  // 0x01E1	N
	0x0000,  // 0x01E2	N
	0x0000,  // 0x01E3	N
	
	0x0000,  // 0x01E4	N
	0x0000,  // 0x01E5	N
	0x0000,  // 0x01E6	N
	0x0000,  // 0x01E7	N
	
	0x0000,  // 0x01E8	N
	0x0000,  // 0x01E9	N
	0x0000,  // 0x01EA	N
	0x0000,  // 0x01EB	N
	
	0x0000,  // 0x01EC	N
	0x0000,  // 0x01ED	N
	0x0000,  // 0x01EE	N
	0x0000,  // 0x01EF	N
	
	0x0000,  // 0x01F0	N
	0x0000,  // 0x01F1	N
	0x0000,  // 0x01F2	N
	0x0000,  // 0x01F3	N
	
	0x0000,  // 0x01F4	N
	0x0000,  // 0x01F5	N
	0x0000,  // 0x01F6	N
	0x0000,  // 0x01F7	N
	
	0x0000,  // 0x01F8	N
	0x0000,  // 0x01F9	N
	0x0000,  // 0x01FA	N
	0x0000,  // 0x01FB	N
	
	0x0000,  // 0x01FC	N
	0x0000,  // 0x01FD	N
	0x0000,  // 0x01FE	N
	0x0000,  // 0x01FF	N
};


void StiDigHsBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}

//---------------------------------------------------------------------------------------------------------------------
// SetTestState
//---------------------------------------------------------------------------------------------------------------------
void StiDspHsBoard::SetTestState (UINT pin, DspHsChannelState* testState )
{
    m_shadow.SetTestState( pin,  testState );
}




