//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_port_module.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "raven_port_module.h" // First include to assure can compile standalone
#include "raven_debug.h"
#include "raven.h"

#include "registers/RAVENBrick.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace UTL;
using namespace LTXC;
using namespace RAVEN;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_PORT_MODULE::RAVEN_PORT_MODULE(LTXC::Xseries::RF_BrickModule &cfg, RF_BRICK brick, RF_MODULE module):
    RAVEN_MODULE(cfg, brick, module), 
	SrcMode(RF_PORT_SRC_MODE_ISOLATED),
	RcvFilter(RF_PORT_FILTER_BYPASS),
	RcvMode(RF_PORT_RCV_MODE_ISOLATED),
    SrcNoiseOn(false)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::RAVEN_PORT_MODULE(brick=%d, module=%d, index=%d, slot=%d)\n", 
                    GetBrick(), GetModule(), GetBrick(), GetModule(), getModuleId(), getInstrInfo().getSlotId());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MODULE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetSrcIn()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets source input mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetSrcIn(const RF_PORT_SRC_MODE mode, const double srcDSA)
{
	// debug
    if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetSrcIn(mode=%d)\n", GetBrick(), GetModule(), mode);

    // sets source input mode and turns off noise source
    SetSrcMode(mode);
    
    //SetSrcNoise(false); //noise and input switch on the same register, do all in setSecMode?
    
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    //ignore dsa setting if it's set to -1, otherwise go through
    //(setDSA does not support values under 0, but we want the error to come through unless the user passed in -1)
    if (srcDSA < -1.1 || srcDSA > -0.9)
        SetDSA(ATTEN_ATEN3_LE, srcDSA);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetSrcOut()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets port for sourcing
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetSrcOut(RF_PORT port, const double dsaOut)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetSrcOut()\n", GetBrick(), GetModule());

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    if (port == RF_PORT_1)
    {
        WriteReg16(SWITCH_B, SWITCH_B_GRP_WE);
    }
    else if (port == RF_PORT_2)
    {
        WriteReg16(SWITCH_B, SWITCH_B_SW11 | SWITCH_B_GRP_WE);
    }
    else
        RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetSrcOut()\nInvalid Port Passed in %d", GetBrick(), GetModule(), port);
    
	// if port is scalar, clear it
	//if (RcvMode == RF_PORT_RCV_MODE_SCALAR)
	//	RcvMode = RF_PORT_RCV_MODE_ISOLATED;
	
	// sets the output path
	SetPortMode(RF_PORT_RCV_MODE_SOURCE, port, dsaOut);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetRcvIn()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port for receiving
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetRcvIn(const RF_PORT_RCV_MODE mode, RF_PORT port, const double dutDSA, const double vectorDSA, RF_PORT_GAIN portGain)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetRcvIn(mode=%d)\n", GetBrick(), GetModule(), mode);

	// if scalar, clear source, set up scalar gain path
	//if (mode == RF_PORT_RCV_MODE_SCALAR ) 
	//	SetSrcIn(RF_PORT_SRC_MODE_ISOLATED, 0.0);	// fixed - was passing in port num instead of DSA value to SetSrcIn(const RF_PORT_SRC_MODE mode, const double srcDSA) 

	// sets the input path
	SetPortMode(mode, port, dutDSA, portGain);
	SetPortVector(mode, port, vectorDSA);
	
    //bypass gain on Rcv gain block when high power measure
   // if (mode == RF_PORT_RCV_MODE_REFLECTED_TERM)
  //  SetRcvGain(port, RF_GAIN_OFF);
    //sets the rcv gain block
	//else
	//SetRcvRF(port, rcvGain);
	
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	//sw38
	unsigned short bitsSW38[2] =
    {
        SWITCH_E_SW38 | SWITCH_E_SW38_WE,
        SWITCH_E_SW38_WE
    };
    
    if (port == RF_PORT_1 || port == RF_PORT_2)
        WriteReg16(SWITCH_E, bitsSW38[port - RF_PORT_1]);

	// save receive mode
	RcvMode = mode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetRcvIF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the dsa
// selects the filter
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetRcvIF(const double dsa, const RF_PORT_FILTER filter)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetRcvIF(dsa=%f, filter=%d)\n", GetBrick(), GetModule(), dsa, filter);

	// sets the IF path
	SetRcvDSAIF(dsa);
	SetRcvFilter(filter);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetRcvDSAIF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U84 (DSA_7)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetRcvDSAIF(const double dsa)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetRcvDSAIF(dsa=%f)\n", GetBrick(), GetModule(), dsa);

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	// programs the IF DSA in dB
	if (dsa < -1.1 || dsa > -0.9) //if user passed in -1, ignore request
        SetDSA(ATTEN_ATEN2_LE, dsa);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::reset(Core::HWContext &hwc, bool full)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::Reset(full=%c)\n", GetBrick(), GetModule(), full ? 'T' : 'F');

	// intialize base module
	RAVEN_MODULE::reset(hwc, full);

	// config driver handles powerup.

	// terminate ports
	ResetPort(RF_PORT_ALL);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::ResetPort(RF_PORT port)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::ResetPort()\n", GetBrick(), GetModule());

    if (port == RF_PORT_ALL)
    {
        SetPortMode(RF_PORT_RCV_MODE_ISOLATED, RF_PORT_1, 31.5, RF_PORT_GAIN_TERMINATED);
        SetPortVector(RF_PORT_RCV_MODE_ISOLATED, RF_PORT_1, 31.5);
        
        SetPortMode(RF_PORT_RCV_MODE_ISOLATED, RF_PORT_2, 31.5, RF_PORT_GAIN_TERMINATED);
        SetPortVector(RF_PORT_RCV_MODE_ISOLATED, RF_PORT_2, 31.5);
        
        	// reset source input
        //SrcPort = false;
        SetSrcIn(RF_PORT_SRC_MODE_ISOLATED, 31.5);
        
        //set LNA#2 to terminated
        SetRcvRF(RF_PORT_GAIN_TERMINATED);

        // reset receive if
        SetRcvIF(31.75, RF_PORT_FILTER_ISOLATED);
        
    }
	else
	{// terminate port
        SetPortMode(RF_PORT_RCV_MODE_ISOLATED, port, 31.5, RF_PORT_GAIN_TERMINATED);
        SetPortVector(RF_PORT_RCV_MODE_ISOLATED, port, 31.5);
	}

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetSrcMode()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetSrcMode(const RF_PORT_SRC_MODE mode)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetSrcMode(mode=%d)\n", GetBrick(), GetModule(), mode);

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	// define input mode bits
	unsigned short bits[] = 
	{ 
    SWITCH_A_SWA_1_WE | SWITCH_A_SW10 | SWITCH_A_SWA_0_WE,                  // RF_PORT_SRC_MODE_ISOLATED (DETECTOR)
    SWITCH_A_SW01 | SWITCH_A_SWA_1_WE | SWITCH_A_SW10 | SWITCH_A_SWA_0_WE,  // RF_PORT_SRC_MODE_A (DUT)
    SWITCH_A_SWA_0_WE                                                       // RF_PORT_SRC_MODE_B (NOISE)
  };

	// program input mode
	WriteReg16(SWITCH_A, bits[mode]);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// save to cache
	SrcMode = mode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetSrcNoise()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls CR1 (ENR)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetSrcNoise(const bool noise)
{
  // debug
  if (RAVENDebugActive) 
    RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetSrcNoise(noise=%d)\n", GetBrick(), GetModule(), noise);

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	// turn noise source on or off
	WriteReg16(SWITCH_A, SWITCH_A_NOISE_ON_WE | (noise ? SWITCH_A_NOISE_ON: 0));
	
	SetSrcIn(RF_PORT_SRC_MODE_B, 31.5);

	// post delay (5ms) only if in source noise mode
	if (noise)
		RAVENDM->QueueSystemDelay(5e-3);

	// save to cache
	SrcNoiseOn = noise;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetRcvRF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetRcvRF(RF_PORT_GAIN gain)
{
    
    if (RAVENDebugActive)
    RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetRcvRF(gain=%d)\n", GetBrick(), GetModule(), gain);
    
    SetRcvRFGain(gain);

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetRcvFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U17 and U69
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetRcvFilter(const RF_PORT_FILTER filter)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetRcvFilter(filter=%d)\n", GetBrick(), GetModule(), filter);
	
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	unsigned short bits[] =
    {
      SWITCH_H_SW14_V1 | SWITCH_H_SW14_V2 | SWITCH_H_SW13_V2, // ISOLATED
      SWITCH_H_SW14_V2 | SWITCH_H_SW13_V1 | SWITCH_H_SW13_V2, // HP 180MHz
      SWITCH_H_SW14_V1,                                       // BYPASS
      SWITCH_H_SW13_V1                                        // LP 45MHz
    };
    
    WriteReg16(SWITCH_H, SWITCH_H_SWH_0_WE | bits[filter]);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);

	// save to cache
	RcvFilter = filter;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetPortMode()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U31 and U37
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetPortMode(const RF_PORT_RCV_MODE mode, RF_PORT port, const double dutDSA, RF_PORT_GAIN scalarGain)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetPortMode(mode=%d)\n", GetBrick(), GetModule(), mode);

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    //receive mode enum
	// program port mode switches
	unsigned short bitsp1[] = 
	{
    SWITCH_B_SW04      |SWITCH_B_SW04_WE ,      // RF_PORT_RCV_MODE_ISOLATED
    SWITCH_B_SW04_WE,                           // RF_PORT_RCV_MODE_SCALAR
    SWITCH_B_SW04      | SWITCH_B_SW04_WE,      // RF_PORT_RCV_MODE_INCIDENT
    SWITCH_B_SW04_WE,                           // RF_PORT_RCV_MODE_REFLECTED_TERM
    SWITCH_B_SW04      | SWITCH_B_SW04_WE,       // RF_PORT_RCV_MODE_SOURCE 
    SWITCH_B_SW04      | SWITCH_B_SW04_WE       // RF_PORT_RCV_MODE_REFLECTED_SRC
	};
	unsigned short bitsp2[] = 
	{
    SWITCH_B_SW08_WE ,                          // RF_PORT_RCV_MODE_ISOLATED
    SWITCH_B_SW08 | SWITCH_B_SW08_WE,           // RF_PORT_RCV_MODE_SCALAR
    SWITCH_B_SW08_WE,                           // RF_PORT_RCV_MODE_INCIDENT
    SWITCH_B_SW08 | SWITCH_B_SW08_WE,           // RF_PORT_RCV_MODE_REFLECTED_TERM
    SWITCH_B_SW08_WE,                           // RF_PORT_RCV_MODE_SOURCE
    SWITCH_B_SW08_WE                           // RF_PORT_RCV_MODE_REFLECTED_SRC
	};
	
	if (port == RF_PORT_1)
	{
        WriteReg16(SWITCH_B, bitsp1[mode]);
        
        if (dutDSA < -1.1 || dutDSA > -0.9)
        SetDSA(ATTEN_ATEN4_LE, dutDSA);
	}
	else if (port == RF_PORT_2)
	{
        WriteReg16(SWITCH_B, bitsp2[mode]);
        
       if (dutDSA < -1.1 || dutDSA > -0.9)
        SetDSA(ATTEN_ATEN6_LE, dutDSA);
    }
    else
        RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetPortMode(mode=%d)\nInvalid Port Passed in: %d", GetBrick(), GetModule(), mode, port);

    //program scalar gain block only when we're setting scalar measure
    if (mode == RF_PORT_RCV_MODE_SCALAR)
        SetPortGain(port, scalarGain);
    else // need to set the scalar gain block for scalar only otherwise terminate
        SetPortGain(port, RF_PORT_GAIN_TERMINATED);
        
    if (mode == RF_PORT_RCV_MODE_INCIDENT || mode == RF_PORT_RCV_MODE_REFLECTED_SRC)
    {
        //reset other leg of port module that is not being used
        //incident and reflected source require the source and measure
        //to be used on the same port module so we can terminate the unused piece to improve isolation
        if (port == RF_PORT_1)
        ResetPort(RF_PORT_2);
        else if (port == RF_PORT_2)
        ResetPort(RF_PORT_1);
    
    }
    
	// post delay
    RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetPortVector()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// controls U32 and U39
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetPortVector(const RF_PORT_RCV_MODE mode, RF_PORT port, const double dsa)
{
	// debug
    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetPortVector(mode=%d, dsa=%f)\n", GetBrick(), GetModule(), mode, dsa);

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	// program input mode
    unsigned short bits[2][6] = 
    {
    //port 1
	  { 
    SWITCH_E_SW05_WE,                                                   // RF_PORT_RCV_MODE_ISOLATED
    SWITCH_E_SW05_WE,                                                   // RF_PORT_RCV_MODE_SCALAR
    SWITCH_E_SW03_WE | SWITCH_E_SW05 | SWITCH_E_SW05_WE,                // RF_PORT_RCV_MODE_INCIDENT
    SWITCH_E_SW03 | SWITCH_E_SW03_WE | SWITCH_E_SW05 | SWITCH_E_SW05_WE,// RF_PORT_RCV_MODE_REFLECTED_TERM 
    SWITCH_E_SW03 | SWITCH_E_SW03_WE | SWITCH_E_SW05 | SWITCH_E_SW05_WE, // RF_PORT_RCV_MODE_SOURCE 
    SWITCH_E_SW03 | SWITCH_E_SW03_WE | SWITCH_E_SW05 | SWITCH_E_SW05_WE // RF_PORT_RCV_MODE_REFLECTED_SRC
      },
  
    //port 2
	  { 
    SWITCH_E_SW07 | SWITCH_E_SW07_WE,                                   // RF_PORT_RCV_MODE_ISOLATED
    SWITCH_E_SW07 | SWITCH_E_SW07_WE,                                   // RF_PORT_RCV_MODE_SCALAR
    SWITCH_E_SW06 | SWITCH_E_SW06_WE | SWITCH_E_SW07_WE,                // RF_PORT_RCV_MODE_INCIDENT
    SWITCH_E_SW06_WE | SWITCH_E_SW07_WE,                                // RF_PORT_RCV_MODE_REFLECTED_TERM 
    SWITCH_E_SW06_WE | SWITCH_E_SW07_WE,                                // RF_PORT_RCV_MODE_SOURCE 
    SWITCH_E_SW06_WE | SWITCH_E_SW07_WE                                // RF_PORT_RCV_MODE_REFLECTED_SRC 
      }
    };
  
    
    WriteReg16(SWITCH_E, bits[port - RF_PORT_1][mode]);
    
    SetPortVectorDSA(port, dsa);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetPortInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetPortInputDSA(const double dsa)
{
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    //if passed in DSA is -1, ignore the command
    if (dsa < -1.1 || dsa > -0.9)
        SetDSA(ATTEN_ATEN3_LE, dsa);
        
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetPortVectorDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetPortVectorDSA(RF_PORT port, const double dsa)
{
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    //if passed in DSA is -1, ignore the command
    if (dsa < -1.1 || dsa > -0.9)
    {
        if (port == RF_PORT_1)
            SetDSA(ATTEN_ATEN5_LE, dsa);
        else
            SetDSA(ATTEN_ATEN7_LE, dsa);  
    }

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetPortOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetPortOutputDSA(RF_PORT port, const double dsa)
{
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    //if passed in DSA is -1, ignore the command
    if (dsa < -1.1 || dsa > -0.9)
    {
        if (port == RF_PORT_1)
            SetDSA(ATTEN_ATEN4_LE, dsa);
        else
            SetDSA(ATTEN_ATEN6_LE, dsa); 
    } 

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetPortGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Select gain of Scalar gain block
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetPortGain (RF_PORT port, RF_PORT_GAIN gain)
{
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    unsigned short bits[2][3] =
    {
    //port 1
        {
            SWITCH_C_SW20,                 //TERMINATED
            SWITCH_C_SW20 | SWITCH_C_SW21, //GAIN_OFF (BYPASS)
            SWITCH_C_SW22                  //GAIN ON
        },
        
    //port 2
        {
            SWITCH_C_SW24 | SWITCH_C_SW25, //TERMINATED
            SWITCH_C_SW25,                 //GAIN_OFF (BYPASS)
            SWITCH_C_SW23 | SWITCH_C_SW24  //GAIN ON
        }
    
    };

    if (port == RF_PORT_1)
        WriteReg16(SWITCH_C, bits[port - RF_PORT_1][gain] | SWITCH_C_SWC_3_WE);
    else if (port == RF_PORT_2)
        WriteReg16(SWITCH_C, bits[port - RF_PORT_1][gain] | SWITCH_C_SWC_2_WE);
    else
        RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::SetScalarGain(gain=%d)\nInvalid Port Passed in: %d", GetBrick(), GetModule(), gain, port);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::SetRcvRFGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Select gain of receive gain block (on the way to the mixer, sw26->sw28
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::SetRcvRFGain (RF_PORT_GAIN gain)
{
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    unsigned short bits[3] =
    {
        SWITCH_C_SW26 | SWITCH_C_SW27, //TERMINATED
        SWITCH_C_SW26,                 //GAIN_OFF (BYPASS)
        SWITCH_C_SW28 | SWITCH_C_SW27  //GAIN ON
    };
    
    WriteReg16(SWITCH_C, bits[gain] | SWITCH_C_SWC_1_WE);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCV SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::ReadMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RAVEN_PORT_MODULE::ReadMonitor(const RF_PORT_MONITOR monitor)
  {
    // debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::ReadMonitor(monitor=%d)\n", GetBrick(), GetModule(), monitor);

    double result(getConfigMod().readMonitor(Core::HWContext::getCurrentThreadHWContext(), monitor));

	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "  Result= %f\n", result);

    // return value
    return result;
  }

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::FlipSwitch()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::FlipSwitch(const RF_PORT_SWITCH switch_)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_MODULE, "RAVEN_PORT_MODULE[%d%d]::FlipSwitches(switch=%d)\n", GetBrick(), GetModule(), switch_);

    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
	// switches
	struct switchInfo
	{
		unsigned short address;
		unsigned short bit;
		unsigned short we_bit;
	};
    
    std::map<RF_PORT_SWITCH, switchInfo> switchMap
    {
    
    //port 1 near dut
    {RF_PORT_U7,  {SWITCH_C, SWITCH_C_SW20, SWITCH_C_SWC_3_WE}},
    {RF_PORT_U16, {SWITCH_C, SWITCH_C_SW21, SWITCH_C_SWC_3_WE}},
    {RF_PORT_U19, {SWITCH_C, SWITCH_C_SW22, SWITCH_C_SWC_3_WE}}, 
    {RF_PORT_U31, {SWITCH_B, SWITCH_B_SW04, SWITCH_B_SW04_WE}},
    {RF_PORT_U32, {SWITCH_E, SWITCH_E_SW03, SWITCH_E_SW03_WE}},
    {RF_PORT_U39, {SWITCH_E, SWITCH_E_SW05, SWITCH_E_SW05_WE}},
     
     //port2 near dut
    {RF_PORT_U12, {SWITCH_E, SWITCH_E_SW06, SWITCH_E_SW06_WE}},
    {RF_PORT_U13, {SWITCH_E, SWITCH_E_SW07, SWITCH_E_SW07_WE}}, 
    {RF_PORT_U14, {SWITCH_B, SWITCH_B_SW08, SWITCH_B_SW08_WE}},
    {RF_PORT_U21, {SWITCH_C, SWITCH_C_SW23, SWITCH_C_SWC_2_WE}},
    {RF_PORT_U22, {SWITCH_C, SWITCH_C_SW24, SWITCH_C_SWC_2_WE}},
    {RF_PORT_U23, {SWITCH_C, SWITCH_C_SW25, SWITCH_C_SWC_2_WE}},
    
    //near src mux
    {RF_PORT_U1,  {SWITCH_A, SWITCH_A_SW01, SWITCH_A_SWA_1_WE}},
    {RF_PORT_U9,  {SWITCH_B, SWITCH_B_SW11, SWITCH_B_GRP_WE}}, 
    {RF_PORT_U10, {SWITCH_A, SWITCH_A_SW10, SWITCH_A_SWA_0_WE}},
    
    //to if path
    {RF_PORT_U11, {SWITCH_E, SWITCH_E_SW38, SWITCH_E_SW38_WE}},
    {RF_PORT_U24, {SWITCH_C, SWITCH_C_SW26, SWITCH_C_SWC_1_WE}},
    {RF_PORT_U25, {SWITCH_C, SWITCH_C_SW27, SWITCH_C_SWC_1_WE}},
    {RF_PORT_U26, {SWITCH_C, SWITCH_C_SW28, SWITCH_C_SWC_1_WE}} 
    
    };
    
	// read register
	unsigned short value = ReadReg16(switchMap[switch_].address, 0x00);

	// flip bit
	if (value & switchMap[switch_].bit)
        value &= (~switchMap[switch_].bit);
	else
		value |= switchMap[switch_].bit;

	// write register (forcing write enable bit)
	WriteReg16(switchMap[switch_].address, value | switchMap[switch_].we_bit);

	// post delay
	RAVENDM->QueueSystemDelay(RAVEN_DELAY_NON_GENERATOR_EVENT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_PORT_MODULE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_PORT_MODULE::dump(Core::HWContext &hwc, std::ostream &ost, const std::string &offs)
{
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
  /*// registers
	unsigned int atten = ReadReg16(ATTEN, 0x00);
    unsigned int detena = ReadReg16(DET_ENA, 0);
    unsigned int pwrena = ReadReg16(PWR_ENA, 0);
    unsigned int digipot0 = ReadReg16(DIGIPOT0, 0x00);
    unsigned int digipot1 = ReadReg16(DIGIPOT1, 0x00);*/
  
    unsigned int atten = ReadReg16(ATTEN, 0x00);
    unsigned int switchA = ReadReg16(SWITCH_A, 0x00);
    unsigned int switchB = ReadReg16(SWITCH_B, 0x00);
    unsigned int switchC = ReadReg16(SWITCH_C, 0x00);
    unsigned int switchE = ReadReg16(SWITCH_E, 0x00);

	// header
    ost<<offs<<"  Brick "<<GetBrick()<<": Port Module "<<GetModule()
       <<"Switches:\nNear Port 1: [SW5: "<<(switchE & SWITCH_E_SW05? 1 : 0)
       <<" | SW20: "<<(switchC & SWITCH_C_SW20? 1 : 0)
       <<" | SW21: "<<(switchC & SWITCH_C_SW21? 1 : 0)
       <<" | SW22: "<<(switchC & SWITCH_C_SW22? 1 : 0)
       <<" | SW4: "<<(switchB & SWITCH_B_SW04? 1 : 0)
       <<" | SW3: "<<(switchE & SWITCH_E_SW03? 1 : 0)
       <<"]\n"<<offs
       <<"Near Port 2: [SW7: "<<(switchE & SWITCH_E_SW07? 1 : 0)
       <<" | SW23: "<<(switchC & SWITCH_C_SW23? 1 : 0)
       <<" | SW24: "<<(switchC & SWITCH_C_SW24? 1 : 0)
       <<" | SW25: "<<(switchC & SWITCH_C_SW25? 1 : 0)
       <<" | SW8: "<<(switchB & SWITCH_B_SW08? 1 : 0)
       <<" | SW6: "<<(switchE & SWITCH_E_SW06? 1 : 0)
       <<"]\n"<<offs
       <<"Near Src Path: [SW11: "<<(switchB & SWITCH_B_SW11? 1 : 0)
       <<" | SW10: "<<(switchA & SWITCH_A_SW10? 1 : 0)
       <<" | SW01: "<<(switchA & SWITCH_A_SW01? 1 : 0)
       <<"]\n"<<offs
       <<"IF Path: [SW28: "<<(switchC & SWITCH_C_SW28? 1 : 0)
       <<" | SW27: "<<(switchC & SWITCH_C_SW27? 1 : 0)
       <<" | SW26: "<<(switchC & SWITCH_C_SW26? 1 : 0)
       <<" | SW38: "<<(switchE & SWITCH_E_SW38? 1 : 0)
       <<"]\n";

    int attenVal = ReadReg16(ATTEN, 0x00);
    // read data on the dsa register, whatever latest write
    double latest_dsa = (attenVal & ATTEN_ATEN_DAT) / 4.0;
    
    //find out which dsa was written by looking at which bit was on
    int dsaReg = attenVal >> 8; //remove first 8 bits (7 data + 1 reserve)
    int i = 0;
    for (; (dsaReg >> i) > 0; i++);
    int dsaSlot = i;
                               
    ost<<offs<<"DSAs: [Near Src: "<<GetDSA(3)
       <<" | P1 DUT: "<<GetDSA(4)
       <<" | P1 Vector: "<<GetDSA(5)
       <<" ]\n [P2 DUT: "<<GetDSA(6)
       <<" | P2 Vector: "<<GetDSA(7)
       <<" | IF: "<<GetDSA(2)
       <<"]\n[Latest DSA Write: "<<latest_dsa
       <<" on DSA #"<<dsaSlot<<"]\n";
    
    unsigned int switchF = ReadReg16(SWITCH_H, 0x00) & (SWITCH_H_SW13_V2 | SWITCH_H_SW13_V1 | SWITCH_H_SW14_V2 | SWITCH_H_SW14_V1);
    const char* in = "LBHx";
    char fin = in[switchF & 0x3];
    const char* out= "BLxH";
    char fout = out[(switchF & 0xC) >> 2];
    ost<<offs<<" ["<<latest_dsa<<"-"<<(fin == fout ? fin : '?')
       <<std::endl;
}

