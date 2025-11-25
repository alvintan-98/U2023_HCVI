//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2014-06-301 bjoss
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "hmm_module.h"
#include "hmm_hardware.h"
#include "hmm_props.h"
#include "hmm_driver.h"
#include "hmm_brick.h"
#include "hmm_constants.h"
#include "derived/registers/HMM_BRICK.h"
#include <math.h>
#include <ios>
#include <iostream>
#include <iomanip>
#include <fstream>
#include "dev/UTLFocusFrequencySupport.h"
#include "dev/UTLDelayManager.h"
#include <stdio.h>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "UTLErrorHandler.hxx"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_BrickModule.h"


#include "UnisonPlugin.h"

#define DEBUG_MODE  false
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// evtc or utlrt?
extern int ev_i_am_utlrt;

using namespace std;
using namespace UTL;
using namespace mmWave_HMM;
using namespace LTXC;

namespace
{
	const unsigned short INVALID(0xDEAD);
	unsigned short _revision(0);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::HMM_MODULE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
HMM_MODULE::HMM_MODULE(Xseries::RF_BrickModule &bMod) : RFSystem::MsbModule(bMod, bMod.getModNum()), DigiPot{0}, DSA{0.0}
{
	using namespace Xseries_HMM::MOD_ONLY::PORT;
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
	// debug
	if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::HMM_MODULE(brick="<<getModuleId()<<", module="<<getConfigMod().getModNum()<<", index="<<getModuleId()<<std::endl;
  Terminated[0]=false;
  Terminated[1]=false;
  Filter[0] = RF_HMM_IF_FILTER_GND;
  Filter[1] = RF_HMM_IF_FILTER_GND;

    	_revision = ReadReg16(REV_RST, 0) & 0x00FF;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MODULE SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the entire module
// . initializes base module (common to all rf32 modules)
// . enables power
// . reads RF/IF cal factors from file (if power up)
// . initializes digipot cal factors from flash if programmed or to default values if not
// . sets all dsas to max attenuation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::Reset(const bool full)
{
	using namespace Xseries_HMM::MOD_ONLY;
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
    // debug
    if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::Reset(full="<<(full?'T':'F')<<")"<<std::endl;
    
	_revision = ReadReg16(PORT::REV_RST, 0) & 0x00FF;
    
    // enable power and read cal factors (only during load)
    if (!ev_i_am_utlrt || full)
    {
        // Enable HMM Power
        WriteReg16(PORT::PWR_ENA, 0xFF);
        
		if (!ReadCalFactors())
		{
			hmm_dbg<<"Invalid HMM module calibration (brick="<<getModuleId()<<" module="<<getConfigMod().getModNum()<<")"<<std::endl;
			return;
		}

		bool initialize[2] = { true, true };
		InitializeDigiPots(initialize);
    }

    ResetPort(RF_PORT_ALL);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::EnableHarmonicMeasure()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets up IF DSA and IF Filter based on IF Filter
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::EnableHarmonicMeasure(const double IFdsa, const RF_HMM_IF_FILTER IFfilt, const RF_PORT port)
{
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
  // debug
  if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::EnableHarmonicMeasure(port="<<port<<", IFdsa="<<IFdsa<<", IFfilt="<<IFfilt<<")"<<std::endl;

  // set IF dsa(s)
  SetIFDSA(IFdsa, port);

  // select IF filter
  SetIFFilter(IFfilt, port);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::SetDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::SetDSA(const unsigned short bits, const double dsa)
{
	using namespace Xseries_HMM::MOD_ONLY::PORT;
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
  // debug
	if (hmm_drv.IsDebugActive()) {
		std::streamsize oldWidth(hmm_dbg.width());
		hmm_dbg.width(4);
		hmm_dbg<<moduleName()<<"::SetDSA(bits="<<std::hex<<bits<<"dsa="<<std::dec<<dsa<<")";
		hmm_dbg.width(oldWidth);
	}

	// check dsa value
	if (dsa < 0.0 || dsa > 31.75)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA value", UTL_VOID, NO_SITES, "Brick", IntS(getModuleId()), "Module", IntS(getConfigMod().getModNum()), "DSA", IntS(bits), "Value", FloatS(dsa), __FILE__, __LINE__);
		return;
	}

	// program DSA(s)
	WriteReg16(ATTEN , bits | (unsigned short)(dsa * 4.0));

	// post delay
	UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(1e-3);  // 1ms

	// save to local cache
	for (short index = 1 ; index <= HMM_MODULE_DSAS ; index++)
    	if (bits & (HMM_BIT_DSA(index)))
			DSA[index-1] = (double)((unsigned short)(dsa * 4.0)) / 4.0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::SetIFDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the output dsa of one or all ports to a single code
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::SetIFDSA(const double IFdsa, const RF_PORT port)
{
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
  // debug
  if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::SetIFDSA(IFdsa="<<std::dec<<IFdsa<<", port="<<port<<")"<<std::endl;

  // program IF dsa(s)
  SetDSA(port != RF_PORT_ALL ? port == RF_PORT_1 ? (HMM_BIT_DSA(1)) : (HMM_BIT_DSA(2)) : (HMM_BIT_DSA(1)) | (HMM_BIT_DSA(2)), IFdsa);

  if (IFdsa < 31.7)	//I really want to know if IFdsa is 31.75, but since this is a double I'm concerned about performing an exact comparison
  {
	  if(port != RF_PORT_ALL)
	  {
		  port == RF_PORT_1 ? Terminated[0] = false : Terminated[1] = false;
	  }
	  else
	  {
		  Terminated[0] = false;
		  Terminated[1] = false;
	  }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::SetIFFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the IF Filter of one or all ports to a single code based on IF Filter enum
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::SetIFFilter(const RF_HMM_IF_FILTER IFFilt, const RF_PORT port)
{
	using namespace Xseries_HMM::MOD_ONLY::PORT;
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
    // debug
    if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::SetIFFilter(IFFilt="<<IFFilt<<", port="<<port<<")"<<std::endl;
    
    unsigned filtValue =0;
    switch(IFFilt)
    {
        case RF_HMM_IF_FILTER_GND:
            filtValue=0xE;
            break;
        case RF_HMM_IF_FILTER_50MHz:
            filtValue=0x1;
            break;
        case RF_HMM_IF_FILTER_200MHz:
            filtValue=0xB;
            break;
        case RF_HMM_IF_FILTER_BYPASS:
            filtValue=0x4;
            break;

        default:
            if (hmm_drv.IsDebugActive()) hmm_dbg<<"HMM_MODULE Invalid Filter Value"<<std::endl;
            return;
            break;
    }
    
    if(RF_PORT_1 == port || RF_PORT_ALL == port)
    {
        WriteReg16(FILT_SEL, filtValue | 0x10);
        Filter[0] = IFFilt;
		if (RF_HMM_IF_FILTER_GND != IFFilt)
		{
			Terminated[0]=false;
		}
    }
    
    if(RF_PORT_2 == port || RF_PORT_ALL == port)
    {
        WriteReg16(FILT_SEL, (filtValue<<5) | 0x200);
        Filter[1] = IFFilt;
		if (RF_HMM_IF_FILTER_GND != IFFilt)
		{
			Terminated[1]=false;
		}
    }

    // post delay
	UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay (1e-3);  // 1ms
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::GetIFFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Gets the IF Filter of a selected port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_HMM_IF_FILTER HMM_MODULE::GetIFFilter(const RF_PORT port) 
{
	if (port == RF_PORT_1)
	{
		return Filter[0];
	}
	else
	{
		return Filter[1];
	}
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// terminates one or all ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::ResetPort(const RF_PORT port)
{
  // terminate port(s)
  bool terminate[2] = { false, false };
  if (port != RF_PORT_ALL)
    terminate[port-1] = true;
  else
    terminate[0] = terminate[1] = true;
  ResetPort(terminate);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE CONTROL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// terminates one or more ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::ResetPort(const bool port[])
{
    HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
    std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
    // debug
    if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::ResetPort(port=["<<port[0]<<","<<port[1]<<"])"<<std::endl;

    // terminate port
    if(port[0] && !Terminated[0])
    {
        if (hmm_drv.IsDebugActive()) hmm_dbg<<"Port 0 is not terminated - resetting now"<<std::endl;
        SetIFDSA(HMM_DSA_MAX_ATTENUATION, RF_PORT_1);
		SetIFFilter(RF_HMM_IF_FILTER_GND, RF_PORT_1);
		Terminated[0] = true;	//cache terminated state
    }
    
    if(port[1] && !Terminated[1])
    {
        if (hmm_drv.IsDebugActive()) hmm_dbg<<"Port 1 is not terminated - resetting now"<<std::endl;
        SetIFDSA(HMM_DSA_MAX_ATTENUATION, RF_PORT_2);
		SetIFFilter(RF_HMM_IF_FILTER_GND, RF_PORT_2);
		Terminated[1] = true;	//cache terminated state
	}
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::InitializeDigiPots()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Initializes the Digi-Pots for one or more ports
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::InitializeDigiPots(const bool port[])
{
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());

	// debug
	if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::InitializeDigiPots(port=["<<port[0]<<","<<port[1]<<"])"<<std::endl;

	unsigned short lo_code;
	if(port[0])
	{
		ReadFlash(0x0, 1, &lo_code);
		lo_code = HMM_LO_AMP_DIG_POT_RESET_CODE;

		if (hmm_drv.IsDebugActive(RF_DEBUG_INFO)) hmm_dbg<<"Initilializing Chan 0 digiPot to 0x"<<std::hex<<lo_code<<std::dec<<std::endl;
		SetDigitalPotentiometer(1, 1, lo_code);
		SetDigitalPotentiometer(1, 2, HMM_LO_AMP_DIG_POT_RESET_CODE);
	}

	if(port[1])
	{
        ReadFlash(0x100, 1, &lo_code);
		lo_code = HMM_LO_AMP_DIG_POT_RESET_CODE;

		if (hmm_drv.IsDebugActive(RF_DEBUG_INFO)) hmm_dbg<<"Initilializing Chan 1 digiPot to 0x"<<std::hex<<lo_code<<std::dec<<std::endl;
		SetDigitalPotentiometer(2, 1, lo_code);
		SetDigitalPotentiometer(2, 2, HMM_LO_AMP_DIG_POT_RESET_CODE);
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::SetDigitalPotentiometer()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::SetDigitalPotentiometer(const unsigned potentiometer, const unsigned short channel, const unsigned char value)
{
	using namespace Xseries_HMM::MOD_ONLY::PORT;
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
  // debug
  if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::SetDigitalPotentiometer(potentiometer="<<potentiometer<<", channel="<<channel<<", value="<<value<<")"<<std::endl;

  // program digital potentiometer
  WriteReg16(potentiometer == 1 ? DIGIPOT0 : DIGIPOT1, (channel == 1 ? 0 : BIT(9)) | value);


  // post delay
  UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay (1e-3);   // 1 ms

	// cache it
	DigiPot[potentiometer-1][channel-1] = value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CAL SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::ReadCalFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool HMM_MODULE::ReadCalFactors()
{
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
    bool ok = true;
    // debug
    if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::ReadCalFactors()"<<std::endl;


    //Initialize the HMM CalObject pointer.
    HMM_HARDWARE::get().getCalObject();

    // return ok
    return ok;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCV SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::CalibrateLO()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::CalibrateHmmLO(const RF_PORT port)
{
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
    int portIndx, port_count;
    if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName(port)<<"::CalibrateHmmLO"<<std::endl;
    
    if(RF_PORT_ALL == port)
    {
        portIndx=0;
        port_count = 2;
    }
    else
    {
        portIndx=port-RF_PORT_1;
        port_count = 1;
    }

    while(port_count--)
    {
        // debug
        if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<moduleName(port)<<"::CalibrateHmmLO"<<std::endl;

		// read current cal factor from flash
		unsigned short data[1];
        bool readFlash = ReadFlash(0==portIndx ? 0x000 : 0x100, 1, data);
		if (readFlash)
		{
            if (hmm_drv.IsDebugActive(RF_DEBUG_INFO)) hmm_dbg<<"Read calfactor 0x"<<std::hex<<data[0]<<std::dec<<" from flash"<<std::endl;
		}
		else
		{
            if (hmm_drv.IsDebugActive(RF_DEBUG_INFO)) hmm_dbg<<"Error reading calfactor from flash"<<std::endl;
        }
	
	SetDigitalPotentiometer(portIndx+1, 1, HMM_LO_AMP_DIG_POT_RESET_CODE);
        SetDigitalPotentiometer(portIndx+1, 2, HMM_LO_AMP_DIG_POT_RESET_CODE);

        // set  target as 90mA;
        const float target = 95e-3;

        // set tolerance as 2mA
        const double tolerance = 2e-3;

        // adjust Vg
        short current_control = HMM_LO_AMP_DIG_POT_RESET_CODE;
        unsigned short Vg = current_control;
        int limit = 60;
		int limitCount =0;
        while (limit > 0)
        {
            // read current
            double current = ReadMonitor((RF_HMM_MONITOR)(RF_HMM_LO_MON_CH1+portIndx));

			// limit Absolute current
			if (current > 0.110)
			{
                SetDigitalPotentiometer(portIndx+1, 1, HMM_LO_AMP_DIG_POT_RESET_CODE);
                SetDigitalPotentiometer(portIndx+1, 2, HMM_LO_AMP_DIG_POT_RESET_CODE);
				break;
			}

            // calculate error
            double error = fabs(current - target);

            // if within tolerance we are done
            if (error < tolerance)
                break;

            // if above target
            if (current > target)
            {
                // if error up to twice the tolerance
                if (error < (tolerance * 2.0))
                {
                    current_control += 1;
                    limit--;
                }

                // if error is up to 10x the tolerance
                else if (error < (tolerance * 10.0))
                {
                    current_control += 2;
                    limit--;
                }

                // if error above 10x the tolerance
                else
                    current_control += 5;
            }
            // if below target
            else
            {
                // if error up to twice the tolerance
                if (error < (tolerance * 2.0))
                {
                    current_control -= 1;
                    limit--;
                }
                // if error is up to 10x the tolerance
                else if (error < (tolerance * 10.0))
                {
                    current_control -= 2;
                    limit--;
                }

                // if error above 10x the tolerance
                else
                    current_control -= 5;

            }

            // limit current control
            current_control = (current_control < 0 ? 0 : (current_control > 0xFF ? 0xFF : current_control));
			if (current_control ==0 || current_control == 0xFF)
			{
				limitCount++;
				if (limitCount>2)
				{
					break;
				}
			}
			else
				limitCount =0;

            // debug
            if (hmm_drv.IsDebugActive(RF_DEBUG_INFO)) {
                std::streamsize oldWidth(hmm_dbg.width());
                hmm_dbg<<"i="<<(current * 1e3)<<"mA code=0X";
                hmm_dbg.width(2);
                hmm_dbg<<std::hex<<current_control<<std::dec;
                hmm_dbg.width(oldWidth);
                hmm_dbg<<" limit="<<limit<<" error="<<(error * 1e3)<<"mA"<<std::endl;
            }

            Vg = current_control;
            SetDigitalPotentiometer(portIndx+1, 1, Vg);

            // wait 1s
            if (!using_sim) Cosmos::MicroSecDelay::wait(1000000);
        }

        // save cal factor
        if (limit)
        {
            if (EraseFlash(0==portIndx ? 0x000 : 0x100))
            {
                // write cal factor
				unsigned short cf = (BIT(15) | HMM_LO_AMP_DIG_POT_RESET_CODE);
				if (hmm_drv.IsDebugActive(RF_DEBUG_INFO)) hmm_dbg<<"Saving cal factor 0x"<<std::hex<<cf<<std::dec<<std::endl;

                if (!WriteFlash(0==portIndx ? 0x000 : 0x100, 1, &cf))
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to write to flash memory", UTL_VOID, NO_SITES, "Brick", IntS(getModuleId()), "Module", IntS(getConfigMod().getModNum()), __FILE__, __LINE__);
            }
            else
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to erase flash memory", UTL_VOID, NO_SITES, "Brick", IntS(getModuleId()), "Module", IntS(getConfigMod().getModNum()), __FILE__, __LINE__);
        }
		portIndx++;
    } //end while port_count
}

//-------------------------------
// HMM_MODULE - MonitorIds:
namespace {
    class MonitorTCodes {
        Cosmos::TokenCodeSet hmmMonitorTSet;
        Cosmos::TokenCode _monCode00;
        Cosmos::TokenCode _monCode01;
        //Cosmos::TokenCode _monCode02;
        Cosmos::TokenCode _monCode03;
        Cosmos::TokenCode _monCode04;
        Cosmos::TokenCode _monCode05;
        Cosmos::TokenCode _monCode06;
        Cosmos::TokenCode _monCode07;
        Cosmos::TokenCode _monCode08;
        Cosmos::TokenCode _monCode09;
        Cosmos::TokenCode _monCode10;
        Cosmos::TokenCode _monCode11;
        Cosmos::TokenCode _monCode12;
        Cosmos::TokenCode _monCode13;
        //Cosmos::TokenCode _monCode14;
        Cosmos::TokenCode _monCode15;
        MonitorTCodes():
            _monCode00("I_MeasPA1",  RF_HMM_7_0V_CH1_PWR, hmmMonitorTSet, "Adc -In0"),
            _monCode01("I_MeasPA2",  RF_HMM_7_0V_CH2_PWR, hmmMonitorTSet, "Adc -In1"),
            //_monCode02("Spare1X",    RF_HMM_UNUSED,       hmmMonitorTSet, "Adc -In2"),
            _monCode03("Det_Lo1",    RF_HMM_RF_VOUT_CH1,  hmmMonitorTSet, "Adc -In3"),
            _monCode04("Det_Lo2",    RF_HMM_RF_VOUT_CH2,  hmmMonitorTSet, "Adc -In4"),
            _monCode05("I_LoPA1",    RF_HMM_LO_MON_CH1,   hmmMonitorTSet, "Adc -In5"),
            _monCode06("I_LoPA2",    RF_HMM_LO_MON_CH2,   hmmMonitorTSet, "Adc -In6"),
            _monCode07("V2p7_C2",    RF_HMM_2_7V_CH2_PWR, hmmMonitorTSet, "AMux- S1"),
            _monCode08("V5p0_Brd",   RF_HMM_5_0V_PWR,     hmmMonitorTSet, "AMux- S2"),
            _monCode09("V3p0_C1",    RF_HMM_3_0V_CH1_PWR, hmmMonitorTSet, "AMux- S3"),
            _monCode10("V3p3_C1",    RF_HMM_3_3V_CH1_PWR, hmmMonitorTSet, "AMux- S4"),
            _monCode11("Temp_C1",    RF_HMM_CH1_TEMP,     hmmMonitorTSet, "AMux- S5"),
            _monCode12("Temp_C2",    RF_HMM_CH2_TEMP,     hmmMonitorTSet, "AMux- S6"),
            _monCode13("Temp_Lna",   RF_HMM_LNA_TEMP,     hmmMonitorTSet, "AMux- S7"),
            //_monCode14("Spare2X",    RF_HMM_MONITOR_NUM,  hmmMonitorTSet, "AMux- S8"),
            _monCode15("Temp_Adc",   RF_HMM_MONITOR_NUM+1,hmmMonitorTSet, "Adc-Temp") {
        }
        ~MonitorTCodes() {
        }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorTCodes *self(new MonitorTCodes);
            return self->hmmMonitorTSet;
        }
    };
}
const Cosmos::TokenCodeSet &HMM_MODULE::getMonitorIds() const 
{
    return MonitorTCodes::get();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::ReadMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the reading (in volts, amps or celcius) of one the monitors
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double HMM_MODULE::ReadMonitor(const RF_HMM_MONITOR monitor, const double wait)
{
    using namespace Xseries_HMM::MOD_ONLY::PORT;
    HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
    std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
    // debug
    if (hmm_drv.IsDebugActive()) hmm_dbg<<moduleName()<<"::ReadMonitor(monitor="<<monitor<<")"<<std::endl;

    /************** monitor table *****************************
        RF_HMM_7_0V_CH1_PWR     - ADC chan 0
        RF_HMM_7_0V_CH2_PWR     - ADC chan 1
        RF_HMM_UNUSED           - ADC chan 2
        RF_HMM_RF_VOUT_CH1      - ADC chan 3
        RF_HMM_RF_VOUT_CH2      - ADC chan 4
        RF_HMM_LO_MON_CH1       - ADC chan 5
        RF_HMM_LO_MON_CH2       - ADC chan 6
        RF_HMM_2_7V_CH2_PWR     - ADC chan 7, Analog Mux chan1
        RF_HMM_5_0V_PWR         - ADC chan 7, Analog Mux chan2,
        RF_HMM_3_0V_CH1_PWR     - ADC chan 7, Analog Mux chan3,
        RF_HMM_3_3V_CH1_PWR     - ADC chan 7, Analog Mux chan4,
        RF_HMM_CH1_TEMP         - ADC chan 7, Analog Mux chan5,
        RF_HMM_CH2_TEMP         - ADC chan 7, Analog Mux chan6,
        RF_HMM_LNA_TEMP         - ADC chan 7, Analog Mux chan7,
    ***********************************************************/

    constexpr struct MONITOR
    {
        int              adcChan;
        int              muxChan;
        double          factor;
        double          offset;
        unsigned short detector;
        double          simData;
    }

    data[RF_HMM_MONITOR_NUM] = 
    {
        { 0, 0,   0.5,    0.0,      0,  0.7   }, //  RF_HMM_7_0V_CH1_PWR 
        { 1, 0,   0.5,    0.0,      0,  0.7   }, //  RF_HMM_7_0V_CH2_PWR 
        { 2, 0,   1.0,    0.0,      0,  0.0   }, //  RF_HMM_UNUSED 
        { 3, 0,   1.0,    0.0, BIT(0),  2.0   }, //  RF_HMM_RF_VOUT_CH1 - this is the Chan 1 LO Detector Output
        { 4, 0,   1.0,    0.0, BIT(4),  2.1   }, //  RF_HMM_RF_VOUT_CH2 - this is the Chan 2 LO Detector Output
        { 5, 0,   0.05,    0.0,      0, 1.81   }, //  RF_HMM_LO_MON_CH1  - this is the Chan 1 LO AMP Power Monitor circuit   
        { 6, 0,   0.05,    0.0,      0, 1.79   }, //  RF_HMM_LO_MON_CH2  - this is the Chan 2 LO AMP Power Monitor circuit
        { 7, 1,   1.0,    0.0,      0,  2.699 }, //  RF_HMM_2_7V_CH2_PWR     
        { 7, 2,   2.0,    0.0,      0,  2.511 }, //  RF_HMM_5_0V_PWR     
        { 7, 3,   1.0,    0.0,      0,  2.988 }, //  RF_HMM_3_0V_CH1_PWR     
        { 7, 4,   1.0,    0.0,      0,  3.321 }, //  RF_HMM_3_3V_CH1_PWR     
        { 7, 5, 500.0, -275.0, BIT(0),  0.615 }, //  RF_HMM_CH1_TEMP   - this is the Chan 1 LO Detector Temperature Output  
        { 7, 6, 500.0, -275.0, BIT(4),  0.614 }, //  RF_HMM_CH2_TEMP   - this is the Chan 2 LO Detector Temperature Output  
        { 7, 7, 100.0,  -50.0,      0,  0.85 }, //  RF_HMM_LNA_TEMP     
    };

    // select analog mux chan if applicable, otherwise disable mux output 
    unsigned short mux_b = (data[monitor].muxChan ? (data[monitor].muxChan-1) << 5 : BIT(8));
    WriteReg16(ANA_MUX, BIT(9) | mux_b); 

    // enable detectors if applicable
    if (data[monitor].detector)
    {
        WriteReg16(DET_ENA, BIT(5) | data[monitor].detector);
        if (!using_sim) Cosmos::MicroSecDelay::wait(wait * 1e6);
    }

    // make measurement
    double result;
    if (!using_sim)
        result = ReadADC((unsigned short)data[monitor].adcChan);
    else
        result = data[monitor].simData;

    // disable detectors if applicable
    if (data[monitor].detector)
    	WriteReg16(DET_ENA, BIT(5));

    // convert readings to final values
    result = result * data[monitor].factor + data[monitor].offset;

    // debug
    if (hmm_drv.IsDebugActive(RF_DEBUG_INFO)) hmm_dbg<<"RESULT="<<result<<std::endl;

    // return value
    return result;
}


void HMM_MODULE::WriteReg16(const unsigned short address, const unsigned short value)
{
	Xseries::RF_BrickModule &brickModule(getConfigMod());

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(brickModule.getRegisterBus());
    unsigned int regAddr(address);
	regAddr += brickModule.getRegOffset();
	reg.write(regAddr, value);
}

unsigned short HMM_MODULE::ReadReg16(const unsigned short address, const unsigned short sim_value)
{
	if (using_sim) return sim_value;

	Xseries::RF_BrickModule &brickModule(getConfigMod());

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(brickModule.getRegisterBus());
	unsigned int regAddr(address);
	regAddr += brickModule.getRegOffset();
	
	return reg.read(regAddr); // Base RegBus object from xseries_config does proper # of reads.
}

// return ADC reading
double HMM_MODULE::ReadADC(const unsigned short input)
{
    using namespace Xseries_HMM::MOD_ONLY::PORT;
    HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
    std::ostream &hmm_dbg(hmm_drv.GetDebugLog());

    // debug
    if (hmm_drv.IsDebugActive(HMM_DEBUG_HARDWARE)) hmm_dbg<<moduleName()<<"::ReadADC(input="<<input<<")"<<std::endl;
  
    // select monitor
    WriteReg16(ADC_CSR, HMM_REG_BIT_ADC_SETUP | (input << 7));
  
    // wait 10ms
    if (!using_sim) Cosmos::MicroSecDelay::wait(10000);
  
    // make measurement
    WriteReg16(ADC_DATA, 0);
  
    // read back result
    constexpr unsigned short mask = (BIT(15) | BIT(14));
    unsigned short value;
    for (unsigned short i = 0 ; i < 20 ; i++)
    {
        value = ReadReg16(ADC_DATA, 0xC000);
        if ((value & mask) == mask)
        {
            value &= (~mask);
            break;
        }
        else
            value = 0x0000;
    }
  
    // convert to V
    double voltage = (double)value * 4.096 / ((1 << 14) - 1); 
    
    // debug
    if (hmm_drv.IsDebugActive(RF_DEBUG_HARDWARE)) hmm_dbg<<"  VOLTAGE="<<voltage<<std::endl;
  
    // return result
    return voltage;
}

bool HMM_MODULE::FlashReady()
{
  using namespace Xseries_HMM::MOD_ONLY::PORT;
  // check until ready or timeout
  unsigned int tries = 100000;
  while ((ReadReg16(UFM_CSR, 0) & BIT(15)) && (--tries));

  // flash is ready if tries not 0
  return (tries > 0);
}

// read from flash
bool HMM_MODULE::ReadFlash(unsigned short address, unsigned short values, unsigned short data[], unsigned short sim_value)
{
	using namespace Xseries_HMM::MOD_ONLY::PORT;
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
	  // debug
  if (hmm_drv.IsDebugActive(RF_DEBUG_HARDWARE)) hmm_dbg<<moduleName()<<"::ReadFlash(address="<<address<<", values="<<values<<")"<<std::endl;

  // clear data
  for (unsigned short index = 0 ; index < values ; index++)
    data[index] = 0xDEAD;

  // turn on the clock
  WriteReg16(REV_RST, SET(13));

  // wait 1ms
  if (!using_sim) Cosmos::MicroSecDelay(1000);

  // loop for all values
  unsigned short index;
  for (index = 0 ; index < values ; index++)
  {
    // check if flash is ready
    if (!FlashReady())
      break;

    // issue command to read (with address)
    WriteReg16(UFM_CSR, BIT(13) | BIT(9) | (address + index));

    // check if flash is ready
    if (!FlashReady())
      break;

	unsigned short tries(5000), value(0);
	do
	{
		value = ReadReg16(UFM_CSR, BIT(14));
		if (value & BIT(14))
			break;
	} while (--tries);
	if (tries == 0)
		break;
	

    // read data if not timeout
    data[index] = ReadReg16(UFM_RD, sim_value);
  }

  // wait 1ms
  if (!using_sim) Cosmos::MicroSecDelay(1000);

  // turn off the clock
  WriteReg16(REV_RST, CLEAR(13));

  // return status
  return (index == values);
}

bool HMM_MODULE::EraseFlash(const unsigned short address)
{
	using namespace Xseries_HMM::MOD_ONLY::PORT;
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
	// debug
	if (hmm_drv.IsDebugActive(HMM_DEBUG_HARDWARE))
	{
		std::streamsize oldWidth(hmm_dbg.width());
		hmm_dbg.width(4);
		hmm_dbg<<std::hex;
		hmm_dbg<<moduleName()<<"::EraseFlash(ADDRESS="<<address<<")"<<std::endl;
		hmm_dbg<<std::dec;
		hmm_dbg.width(oldWidth);
	}

  // turn on the clock
  WriteReg16(REV_RST, SET(13));

  // wait 1ms
  if (!using_sim) 
		Cosmos::MicroSecDelay(1000);

  // erase flash
  bool ok = false;
  if (FlashReady())
  {
		// issue command to erase
		WriteReg16(UFM_CSR, BIT(11) | BIT(9) | (address & 0x1FF));

		// wait 500ms
		if (!using_sim) 
			Cosmos::MicroSecDelay(500000);

		// check if flash is ready
		if (FlashReady())
			ok = true;
  }

  // wait 1ms
  if (!using_sim) 
		Cosmos::MicroSecDelay(1000);

  // turn off the clock
  WriteReg16(REV_RST, CLEAR(13));

  // return status
  return ok;
}

bool HMM_MODULE::WriteFlash(unsigned short address, unsigned short values, unsigned short data[])
{
	using namespace Xseries_HMM::MOD_ONLY::PORT;
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
	// debug
	if (hmm_drv.IsDebugActive(HMM_DEBUG_HARDWARE)) hmm_dbg<<moduleName()<<"::WriteFlash(address="<<address<<", values="<<values<<")"<<std::endl;

	// turn on the clock
	WriteReg16(REV_RST, SET(13));

	// wait 1ms
	if (!using_sim) Cosmos::MicroSecDelay(1000);

	// loop for all values
	unsigned short index;

	for (index = 0 ; index < values ; index++)
	{
		// check if flash is ready
		if (!FlashReady())
			break;

		// store data to be written
		WriteReg16(UFM_WR, data[index]);

		// check if flash is ready
		if (!FlashReady())
			break;

		// write address
		WriteReg16(UFM_CSR, BIT(12) | BIT(9) | (address + index));

		// check if flash is ready
		if (!FlashReady())
			break;

		// issue command to read
		WriteReg16(UFM_CSR, BIT(13));

		// check if flash is ready
		if (!FlashReady())
			break;

		// check if data ready
		unsigned short tries = 5000;
		while (!(ReadReg16(UFM_CSR, BIT(14)) & BIT(14)) && (--tries));
		
		if (tries == 0)
			break;

		// check data
		unsigned short check = ReadReg16(UFM_RD, data[index]);
		if (check != data[index])
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Write", IntS(data[index]), "Read", IntS(check), "Index", IntS(index), __FILE__, __LINE__);
			break;
    	}
	}

	// wait 1ms
	if (!using_sim) Cosmos::MicroSecDelay(1000);

	// turn off the clock
	WriteReg16(REV_RST, CLEAR(13));

	// return status
	return (index == values);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::ReadVersion()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const std::string HMM_MODULE::ReadVersion() const
{
	Core::TesterBusIf testerBusIf;
	testerBusIf.busDetect();
	const int slotId(getInstrInfo().getSlotId());
	Core::Instrument::InstrModList const &modules((Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId))->getModules());
    if (getModuleId() < modules.size()) return modules[getModuleId()]->getId().variationId();
    return "";
}

int HMM_MODULE::readRevision(Core::HWContext& hwc)
{
	return _revision;
}

double HMM_MODULE::GetDSA(const unsigned short index)
{
	return DSA[index-1];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_MODULE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_MODULE::Dump()
{
    dump(Core::HWContext::getCurrentThreadHWContext(), std::cout, "");
}

void HMM_MODULE::dump(Core::HWContext& hwc, std::ostream& stream, const std::string &offs)
{
    // header
    stream<<offs<<"  B"<<getModuleId()<<":M"<<getConfigMod().getModNum();

    // digi pots
    stream<<" digi-pots["<<std::hex<<std::setfill('0')
          <<std::setw(2)<<DigiPot[0][0]<<"-"
          <<std::setw(2)<<DigiPot[0][1]<<" "
          <<std::setw(2)<<DigiPot[1][0]<<"-"
          <<std::setw(2)<<DigiPot[1][1]<<"]"
          <<std::dec<<std::setfill(' ');

    // dsas
    //int currPrec(stream.precision());
    stream<<" DSA["//<<std::setprecision(4)
          <<std::setw(5)<<GetDSA(1)<<" "
          <<std::setw(5)<<GetDSA(2)<<"]"
        ;//<<std::setprecision(currPrec); // Restore prior precision.

    // filters
    stream<<" filters["<<std::hex<<std::setfill('0')
          <<std::setw(2)<<Filter[0]<<"-"
          <<std::setw(2)<<Filter[1]<<"]"
          <<std::dec<<std::setfill(' ');

    stream<<std::endl;
}

const std::string HMM_MODULE::moduleName(RF_PORT port) const
{
	static const std::string base("HMM_MODULE[");
	std::stringstream moduleNameStream;

	moduleNameStream << base;
	moduleNameStream << getModuleId();
	moduleNameStream << '.';
	moduleNameStream << getConfigMod().getModNum();
	if (port != RF_PORT_NONE)
	{
		moduleNameStream << '.';
		moduleNameStream << port;
	}
	moduleNameStream << "]";

	return moduleNameStream.str();
}

const std::string HMM_MODULE::moduleName() const
{
	return moduleName(RF_PORT_NONE);
}

///////////////////////////// HMM CalObject Methods //////////////////////////////////////////////////
UTL_HMM_CAL_OBJECT::UTL_HMM_CAL_OBJECT(const unsigned short num_ports, const std::string& name): UTL_CAL_OBJECT(name, HMM_CALIBRATION_COEFFICIENT_NUM, HMM_COEFFICIENTS_BASE)
{
	myNumPorts=num_ports;

	// Initialize this cal objects attribute vectors.
	{
		// HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN
		myCalFactorDescriptors[HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN-HMM_COEFFICIENTS_BASE].name = "HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN";
		myCalFactorDescriptors[HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN-HMM_COEFFICIENTS_BASE].numValues=1;
		myCalFactorDescriptors[HMM_FUNDAMENTAL_MEASURE_RF_PATH_GAIN-HMM_COEFFICIENTS_BASE].numOfKeys = 1;
		
		// HMM_HARMONIC_MEASURE_RF_PATH_GAIN
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_RF_PATH_GAIN-HMM_COEFFICIENTS_BASE].name = "HMM_HARMONIC_MEASURE_RF_PATH_GAIN";
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_RF_PATH_GAIN-HMM_COEFFICIENTS_BASE].numValues=1;
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_RF_PATH_GAIN-HMM_COEFFICIENTS_BASE].numOfKeys = 1;
		
		// HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN-HMM_COEFFICIENTS_BASE].name = "HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN";
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN-HMM_COEFFICIENTS_BASE].numValues=1;
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN-HMM_COEFFICIENTS_BASE].numOfKeys = 3;
		
		// HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN - HMM_COEFFICIENTS_BASE].name = "HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN";
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN - HMM_COEFFICIENTS_BASE].numValues=1;	
		myCalFactorDescriptors[HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN - HMM_COEFFICIENTS_BASE].numOfKeys = 3;
	}

	myCalDataObject = new UTL_HMM_CAL_DATA(HMM_CALIBRATION_COEFFICIENT_NUM, this);

}

UTL_HMM_CAL_OBJECT::~UTL_HMM_CAL_OBJECT()
{
	for(int i=0; i<myNumCalFactors; i++)
		myCalFactorDescriptors[i].name.clear();

	myCalFactorDescriptors.clear();
	delete myCalDataObject;
}

BoolS UTL_HMM_CAL_OBJECT::SetupCalObject(RFCalibrationScopeS calScope, PinML portList, BoolS useServiceFFF, BoolS useDefaultFFF)
{
    HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
    std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
    if (hmm_drv.IsDebugActive()) hmm_dbg<<"UTL_HMM_CAL_OBJECT::SetupCalObject"<<std::endl;
    if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "UTL_HMM_CAL_OBJECT::SetupCalObject" << endl;
    
    if (hmm_drv.IsDebugActive(RF_DEBUG_INFO)) hmm_dbg<<"calscope: "<<(int)calScope<<", useServiceFFF "<<(useServiceFFF?"true":"false")<<", useDefaultFFF  "<<(useDefaultFFF?"true":"false")<<std::endl;
    if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "calscope: "<< calScope << "useServiceFFF "<< (useServiceFFF?"true":"false")<< ", useDefaultFFF "<< (useDefaultFFF?"true":"false") <<endl;

	BoolS flag = false; 
    // read in the focus freq information and create the maps for the port lists
    // 
    // 
    switch ( calScope )
    {
        case RF_CALIBRATION_FULL_CAL:
        {
	        myCalDataObject->ClearCalData();
	        break;
        }
        case RF_CALIBRATION_SMART_CAL:
        {
	        flag = fileExist(myCalDataObject->calfilename);
	        break;
        }
        case RF_CALIBRATION_RESUME_CAL:
        {
	        if ( fileExist(myCalDataObject->calfilename_tmp) )
	        {
		        myCalDataObject->ReadBinaryCalData( myCalDataObject->calfilename_tmp); //this popluates the maps with the calfactors that were set in the temp Cal file
		        flag = true;
	        }
	        else
		        flag = false;  //forces user to select full calibration so they know resume is not an option
	        break;
        }
	case RF_CALIBRATION_VERIFY:
	{
            std::cerr<<"TODO: handle RF_CALIBRATION_VERIFY"<<std::endl;
            break;
	}
	case RF_CALIBRATION_MODE_NUM:
	{
            std::cerr<<"TODO: handle RF_CALIBRATION_MODE_NUM"<<std::endl;
            break;
	}
	default:
	{
            std::cerr<<"Unhandled case"<<std::endl;
            break;
	}
    }

    // Now read the frequency files either user specified or default file
    createFFFMaps( useServiceFFF, useDefaultFFF); 
    return flag;
}; 


// ----------------------------------------------------------------------------------------------------------------------------------
//           Function to create default focus frequency file if it doesnt exist
// 			     /ltx/testers/<the name of the tester>/calfiles/DEFAULT_HMMCALCFG.csv
// ----------------------------------------------------------------------------------------------------------------------------------
  void UTL_HMM_CAL_OBJECT::DefaultFFFileExists()
  {
    HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
    std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
    if (hmm_drv.IsDebugActive()) hmm_dbg<<"UTL_HMM_CAL_OBJECT::DefaultFFFileExists";
    if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "UTL_HMM_CAL_OBJECT::DefaultFFFileExists" << endl;

    const char *testerEnv = getenv("LTX_TESTER");

    if (testerEnv && *testerEnv != '\0')
    {
      std::string defaultFileDest = "/ltx/testers/";
      defaultFileDest += testerEnv;
        defaultFileDest += "/calfiles/DEFAULT_HMMCALCFG.csv";
        std::vector<std::string> diagTaskPaths = Plugin::GetDiagnosticTaskPaths("hmm");
        std::string defaultFile = diagTaskPaths[0];
        defaultFile += "/DEFAULT_HMMCALCFG.csv";   	  	  

        if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) 
        {
            hmm_dbg<<"DefaultFile: ";
            hmm_dbg<<defaultFileDest;
            hmm_dbg<<std::endl;
        }

        if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "DefaultFile: "<< defaultFileDest << endl;
        
        if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO))
        {
            hmm_dbg<<"DefaultFile Source: ";
            hmm_dbg<<defaultFile;
            hmm_dbg<<std::endl;
        }
        
        if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "defaultFile Source: "<< defaultFile << endl;

      if (!fileExist(defaultFileDest ))
      {
            if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"DefaultFile does not exist on tester. Copying from file from OS Source"<<std::endl;
            if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "DefaultFile does not exist on tester. Copying from file from OS Source" << endl;

		  // the file doesnt exist lets copy it to the tester.
		  std::ifstream infile(defaultFile.c_str(), std::ios_base::binary);
		  std::ofstream outfile(defaultFileDest.c_str(), std::ios_base::binary);

		  outfile << infile.rdbuf();
      }
    }
  }

// ----------------------------------------------------------------------------------------------------------------------------------
//           Function to create service focus frequency file if it doesnt exist
// 			     /ltx/testers/<the name of the tester>/calfiles/SERVICE_HMMCALCFG.csv
// ----------------------------------------------------------------------------------------------------------------------------------
void UTL_HMM_CAL_OBJECT::ServiceFFFileExists()
{
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
	if (hmm_drv.IsDebugActive()) hmm_dbg<<"UTL_HMM_CAL_OBJECT::ServiceFFFileExists";
	if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "UTL_HMM_CAL_OBJECT::ServiceFFFileExists" << endl;

	const char *testerEnv = getenv("LTX_TESTER");
    if( testerEnv && *testerEnv != '\0' )
    {
        std::string serviceFileDest = "/ltx/testers/";
        serviceFileDest += testerEnv;
		
        serviceFileDest += "/calfiles/SERVICE_HMMCALCFG.csv";
		std::vector<std::string> diagTaskPaths = Plugin::GetDiagnosticTaskPaths("hmm");
        std::string serviceFile = diagTaskPaths[0];
        serviceFile += "/SERVICE_HMMCALCFG.csv";   	  	  
		
		if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO))
		{
			hmm_dbg<<"serviceFile: ";
			hmm_dbg<<serviceFileDest;
			hmm_dbg<<std::endl;
		}
		
		if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "serviceFile: "<< serviceFileDest << endl;
		
		if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO))
		{
			hmm_dbg<<"serviceFile Source: ";
			hmm_dbg<<serviceFile;
			hmm_dbg<<std::endl;
		}
		
		if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "serviceFile Source: "<< serviceFile << endl;

		if( !fileExist(serviceFileDest ) )
        {
			if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"ServiceFile does not exist on tester. Copying from file from OS Source"<<std::endl;
			if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "ServiceFile does not exist on tester. Copying from file from OS Source" << endl;

			// the file doesnt exist lets copy it to the tester.
            std::ifstream infile(serviceFile.c_str(), std::ios_base::binary);
            std::ofstream outfile(serviceFileDest.c_str(), std::ios_base::binary);
            outfile << infile.rdbuf();
        }
    }
}


// ----------------------------------------------------------------------------------------------------------------------------------
//           Function to create all FFFMaps by reading in the FFFfile and parsing the data
// 			 
// ----------------------------------------------------------------------------------------------------------------------------------

int convertStringToSetupMode( std::string modeFromFreqFile)
{
	if ( modeFromFreqFile == "RF_SETUP_SOURCE" )
		return 1;
	if ( modeFromFreqFile == "RF_SETUP_MEASURE" )
		return 2;
	if ( modeFromFreqFile == "RF_SETUP_NOISE" )
		return 3;
	if ( modeFromFreqFile == "RF_MEASURE_1PORT_VECTOR" ||  modeFromFreqFile == "RF_SETUP_VECTOR" || modeFromFreqFile == "RF_MEASURE_2PORT_VECTOR")
		return 4;
	return 0;
}


void UTL_HMM_CAL_OBJECT::createFFFMaps( BoolS useServiceFFF, BoolS useDefaultFFF )
{
	HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
	std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
	if (hmm_drv.IsDebugActive()) hmm_dbg<<"UTL_HMM_CAL_OBJECT::createFFFMaps"<<std::endl;
	if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "UTL_HMM_CAL_OBJECT::createFFFMaps" << endl;

	unsigned int numHmmModules = HMM_HARDWARE::get().getHmm()->getNumPortModules() ; // only one HMM brick

    // Empty the FFFMaps
    for (unsigned short mode = 1 ; mode <= 5 ; mode++)
        if ( !FFFMap[mode-1].empty() )
            FFFMap[mode-1].clear();

    // Create default focus frequency file if it doesn't exist
    DefaultFFFileExists(); 

    // Create service focus frequency file if it doesn't exist
    ServiceFFFileExists();

    // Diagnostics FFFile
    std::vector<std::string> diagTaskPaths = Plugin::GetDiagnosticTaskPaths("hmm");
    std::string DiagFile = diagTaskPaths[0];
    DiagFile += "/HMMCalibration_HMMCALCFG.csv";   	  	  

	if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO))
	{
		hmm_dbg<<"Diag FFFile: ";
		hmm_dbg<<DiagFile;
		hmm_dbg<<std::endl;
	}

	if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "Diag FFFile: "<< DiagFile << endl;

	// Service and Default FFFiles
    const char *testerEnv = getenv("LTX_TESTER");
    static const char *ltxTester = "/ltx/testers/";
    string serviceFile = ltxTester; 
    string defaultFile = ltxTester; 
    if (testerEnv && *testerEnv != '\0')
    {
        serviceFile += testerEnv;
        defaultFile += testerEnv;

        serviceFile += "/calfiles/SERVICE_HMMCALCFG.csv";
        defaultFile += "/calfiles/DEFAULT_HMMCALCFG.csv";
    }

	if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO))
	{
		hmm_dbg<<"serviceFile: ";
		hmm_dbg<<serviceFile;
		hmm_dbg<<std::endl;

		hmm_dbg<<"defaultFile: ";
		hmm_dbg<<defaultFile;
		hmm_dbg<<std::endl;
	}

	if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "serviceFile: "<< serviceFile << endl;
	if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "defaultFile: "<< defaultFile << endl;

	// Read the focused frequency files
	int numFF = 0;
	if( useServiceFFF==false && useDefaultFFF==false )
    {
		if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"Normal User Mode. Reading Focus Freq Files"<<std::endl;
		if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "Normal User Mode. Reading Focus Freq Files"<< endl;

		// NORMAL USER MODE
		// first read the user focus frequency files.  If no user focus frequency files then read the default focus frequency file.

		// Set useHMMDefaultFFF = true if HMM is installed to use HMM default frequency list.
		const char *nullFileName = "";
		numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_HMMCALCFG.csv", true, nullFileName, false);

		if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"NumFF "<<numFF<<std::endl;
		if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "NumFF"<< numFF << endl;

		if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"Reading Diag Focus Freq Files"<<std::endl;
		if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "Reading Diag Focus Freq Files"<< endl;

		// next read the diagnostic frequencies.  numFF is updated.
		numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_HMMCALCFG.csv", true, DiagFile.c_str());

		if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"NumFF "<<numFF<<std::endl;
		if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "NumFF"<< numFF << endl;
    }
    else
    {
        // SPECIAL OPTIONS
        bool clearFFDataFirst=true;
        if( useDefaultFFF )
        {
			if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"Default Mode Reading Default Focus Freq File"<<std::endl;
			if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "Default Mode Reading Default Focus Freq File"<< endl;

			// first read the default frequencies
            numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_HMMCALCFG.csv", true, defaultFile.c_str(), clearFFDataFirst);

			if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"NumFF "<<numFF<<std::endl;
			if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "NumFF"<< numFF << endl;

			if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"Reading Diag Focus Freq Files"<<std::endl;
			if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "Reading Diag Focus Freq Files"<< endl;

			// next read the diagnostic frequencies.  numFF is updated.
            numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_HMMCALCFG.csv", true, DiagFile.c_str()); 

			if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"NumFF "<<numFF<<std::endl;
			if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "NumFF"<< numFF << endl;
        }
        if( useServiceFFF )
        {
			if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"Service Mode. Reading Service Focus Freq Files"<<std::endl;
			if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "Service Mode. Reading Service Focus Freq Files"<< endl;

			// only read the service frequencies.
            numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, "DEFAULT_HMMCALCFG.csv", true, serviceFile.c_str(), clearFFDataFirst);

			if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"NumFF "<<numFF<<std::endl;
			if (  getenv("HMM_DEBUG_GETPORTLIST" )) cout << "NumFF"<< numFF << endl;
        }
    }

    bool DEBUG_FFFMAPS = false;
    if ( getenv("HMM_DEBUG_FFFMAPS") )	DEBUG_FFFMAPS = true;

	if( DEBUG_FFFMAPS) 
    {
	  string thefile = getenv("HOME");
	  thefile += "/HmmFocusFreqFileDump.log";
	  FILE* log = fopen(thefile.c_str(), "w");
      UTLFocusFrequencySupport::DebugDump(log, 0);
      fclose(log);
    }

    // Populate the focus frequency maps with data read from the files      
	for ( int arryIdx = 0 ; arryIdx < numFF; arryIdx++ )
	{
		UTLFocusFrequencySupport::UTLFocusFrequencyStruct *data = UTLFocusFrequencySupport::GetFocusFreqData(arryIdx);
		int currentMode = convertStringToSetupMode(data->mode);
		double freq = data->frequency;

		if ( (freq >= 10e6) && (freq <= 18e9) )	// we support fundamental frequencies between 10MHz and 8GHz, and Harmonic Frequencies from 8GHz to 18GHz.
		{
			int removeDecimals = (int)(freq/1e6);
			double freqToStore = (removeDecimals*1e6);
			double freqToStoreForInterpolation = (freqToStore+1e6);
			int currentPort = data->port;
			bool needsInterpolation = ( ((freq-freqToStore) != 0) ? true : false);

			// skip all measure related cals if 'SourceOnly' (ie. LO Generator doesn't exist)
			// skip currentModes RF_SETUP_MEASURE(2), RF_MEASURE_1PORT_VECTOR(4), and RF_MEASURE_2PORT_VECTOR(4)  if 'SourceOnly'
			//if ( ( SourceOnly ) 
			//	 && ( (currentMode == 2) || (currentMode == 4) ) )
			//	continue;	// skip to next line in csv file

            // skip even ports in when 2 or less HMM modules are installed
            bool oddPortsOnly = (numHmmModules<=2);
            if (currentPort > 0 && currentPort%2 == 0 && oddPortsOnly)
					continue;	

			// loop all or just the current port
			if (currentPort)
			{
				AddToMap(currentPort ,freqToStore, currentMode);
				if ( needsInterpolation )
					AddToMap(currentPort ,freqToStoreForInterpolation, currentMode);

				//  RF_SETUP_MEASURE calfactors require the source to be calibrated so lets call add with the source option
				if ( currentMode == 2 )
				{
					AddToMap(currentPort ,freqToStore, 1);
					if ( needsInterpolation )
						AddToMap(currentPort ,freqToStoreForInterpolation, 1);
				}
			}
			else
			{
				int numPorts = numHmmModules*2; 
                int portList[8] = {9,11,13,15,10,12,14,16}; //HMM no longer only operates on ports 9-16.  converted to 1..8 in AddToMap    DSL
				for ( int i = 0 ; i <numPorts; i++ )
				{
					AddToMap(portList[i] ,freqToStore, currentMode);
					if ( needsInterpolation )
						AddToMap(portList[i] ,freqToStoreForInterpolation, currentMode);

					//  RF_SETUP_MEASURE calfactors require the source to be calibrated so lets call add with the source option
					if ( currentMode == 2 )
					{
						AddToMap(portList[i] ,freqToStore, 1);
						if ( needsInterpolation )
							AddToMap(portList[i] ,freqToStoreForInterpolation, 1);
					}
				}
			}
		} // if(freq => 8e9 && freq => 18e9)  // we only support frequencies betweeen 8GHz and 18GHz
		delete data;
	}//for 

	if ( DEBUG_FFFMAPS ) // causes a invalid pin ... SPR to be filed ... do not enable DSL 06/2/2020
	{
        freqIter myfreqIter;
		for (unsigned short mode = 1 ; mode <= 5 ; mode++)
            for ( int i = 1; i <= 8; i++ )
			{
				myfreqIter = FFFMap[mode][pair<int,int>(i, 0)].begin();
				if (myfreqIter != FFFMap[mode][pair<int,int>(i, 0)].end())
				{
					cout << "FFFMap[" << mode << "][" << i << "]";
					for ( ; myfreqIter != FFFMap[mode][pair<int,int>(i, 0)].end(); myfreqIter++ )
						cout << " " << *myfreqIter;
					cout <<  endl;
				}
			}
	}
}//createFFFMaps

bool UTL_HMM_CAL_OBJECT::AddToMap ( int Port, double Freq, int mode, int Port2 )
{
    // convert Port numbers from 9..16 to 1..8 while adding to the map   DSL
    Port  -= 8;
    Port2 -= 8;

	bool insertedToSet = false;
	fffMapIter mapiter;
	freqIter myfreqIter;
	switch ( mode )
	{
		case 1:	// RF_SETUP_SOURCE and all others
		case 2:	// RF_SETUP_MEASURE
		case 3:	// RF_SETUP_NOISE
		case 4:	// RF_MEASURE_1PORT_VECTOR  
		case 5:	// RF_MEASURE_2PORT_VECTOR

			mapiter = FFFMap[mode-1].find(pair<int,int>(Port,Port2));	// we store i not currentport since that is equal to zero.
			// here we found the port  so lets populate it with the freq

			if ( mapiter != FFFMap[mode-1].end() )
			{
				mapiter->second.insert(Freq);  // we only calibrate in 1MHz resolution so i am removing redundancies here

				insertedToSet = true;
				if ( DEBUG_MODE ) cout << '\n' << " Port: "    << Port << "  Freq: "<< Freq << "  Mode: "<< mode << (insertedToSet ? " was" : "was not **  " ) << " inserted to list";
			}
			else
			{  //port isnt stored yet so lets do it 
				doubleSet myFreqList;
				myFreqList.insert(Freq);
				insertedToSet = true;
				if ( DEBUG_MODE ) cout << '\n' <<  " Port: "    << Port << "  Freq: "<< Freq << "  Mode: "<< mode << (insertedToSet ? " was" : "was not **  " ) << " inserted to set";
				FFFMap[mode-1][pair<int,int>(Port,Port2)] = myFreqList;  
			}//else

			break;

		default:
			{
				if ( DEBUG_MODE ) cout << "The mode was not valid" << endl;
				break;
			}

	}
	return insertedToSet;
}

    struct Cal2PortGroup
    {int A;int B;};

    struct Cal4PortGroup
    {int A;int B;int C;int D;};

    constexpr struct Cal2PortGroup  PortGroupSized2[4] = { {1, 3}, {5, 7}};
    constexpr struct Cal4PortGroup  PortGroupSized4[2] = { {  1, 2, 3, 4 }, { 5, 6, 7, 8 }}; 

    struct Cal4PortGroup GetCal4PortGroup(int index)  
    {
	    return PortGroupSized4[index];
    }

	struct Cal2PortGroup GetCal2PortGroup(int index)  
	{
		return PortGroupSized2[index];
	}



// Function to convert HMM port number into the Generic Adapter Board pin that is auto-generated
PinM UTL_HMM_CAL_OBJECT::GetGabPin(IntS port)
{
	StringS newPinName("Slot");

    Core::Resource hmmPins("HMM");
    IntS slot(hmmPins.getFirstResourceItem().getSlotId());
    newPinName += slot.GetText() + StringS("_HMM_") + port.GetText();
    
	PinM gabPin(newPinName);

	return (gabPin);
}

// ----------------------------------------------------------------------------------------------------------------------------------
//                                            GetPortList
// 	This function parses the FFFMaps and creates the parallel port / frequecy lists for DCV.  DCV can manually modify the
//  FFFMap using the optional function pointer.  This modification will be done before the parallel algorithm is called
// ----------------------------------------------------------------------------------------------------------------------------------
	RFCalPortFreqList*  UTL_HMM_CAL_OBJECT::GetPortList(RFSetupModeS Mode, RFAutoCalConnectModeS CalLoadboardMode, RFPortListRestrictionS  FreqRestriction, fffMap (*myFuncPtr)(fffMap myFFFMaps))
	{
		HMM_DRIVER &hmm_drv(HMM_DRIVER::get());
		std::ostream &hmm_dbg(hmm_drv.GetDebugLog());
		PinML pins;
		FloatM1D FreqM1D;
		doubleSet myFreqList;

		fffMap workingFFFMap;
		fffMap::iterator  myMapIter;


        //////////////   Port Mapping ///////////////////////
        //  HMM Brick1 => HM_9,  HMM_11, HMM_13, HMM_15
        //  HMM Brick2 => HMM_10, HMM_12, HMM_14, HMM_16
        //
        // 1 HB Dig & 1 RF Brick yields  2 groups of 2 ports {9, 11}, {13, 15}
        // 2 HB Dig & 1 RF Brick yield   2 groups of 2 ports {9, 11}, {13, 15} - 2nd Dig adds nothing because there are no even ports from 1 RF Brick
		// 1 HB Dig & 2 RF Bricks yields 2 groups of 2 ports {9, 11}, {13, 15} - 2nd RF Brick adds nothing because there are no even ports wired to 1st HB Dig
		// 2 HB Dig & 2 RF Bricks yields 2 groups of 4 ports {9, 10, 11, 12}, {13, 14, 15, 16}
        
        // DSL
        // For all releases U1909 back to U4.4 the HMM Ports in RF APIs, RFDIAG APIs, FFF and Calfile are 9..16 
        // In U1909 the HMM Ports in RF APIs and RFDIAG SPIs are 1..8.

        int numRFBricks = HMM_HARDWARE::get().getNumBricks(); //number of RF bricks
        int numDigs = HMM_HARDWARE::get().getNumDIGs();
        unsigned int numHmmModules =  HMM_HARDWARE::get().getHmm()->getNumPortModules();
        if (hmm_drv.IsDebugActive()) hmm_dbg<<"UTL_HMM_CAL_OBJECT::GetPortList"<<std::endl;        
        if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO))
		{
			hmm_dbg<<numRFBricks<<" RF Bricks found"<<std::endl;
        	hmm_dbg<<numHmmModules<<" HMM Modules found"<<std::endl;
        	hmm_dbg<<numDigs<<" Digitizers found"<<std::endl;
        	hmm_dbg<<"Digitizer is HummingBird"<<std::endl;
		}

        if (  getenv("HMM_DEBUG_GETPORTLIST" ))
        {
            cout << "UTL_HMM_CAL_OBJECT::GetPortList:" << endl;
            cout << "RF Bricks found  : " << numRFBricks << endl;
            cout << "HMM Modules found: " << numHmmModules << endl;
            cout << "Digitizers found : " << numDigs << endl;
                cout << "Digitizer is HummingBird" << endl;
        }

        //based on Mode, select the correct map.
		if ( Mode == RF_MEASURE || Mode == RF_MEASURE_EXTENDED) workingFFFMap = FFFMap[1];
		else                      workingFFFMap = FFFMap[0];		   
        


				myCalPortFreqList.clear(); 
				if ( !workingFFFMap.empty() )
				{
					if ( myFuncPtr !=NULL )
                    {
                        //based on Mode we can select the correct map.
                        if ( Mode == RF_MEASURE ) workingFFFMap = myFuncPtr(FFFMap[1]);
						else workingFFFMap = myFuncPtr(FFFMap[0]);			 
                    }
					
                    // determine maxPortGroupSize
					unsigned short maxPortGroupSize = 1;
					if ( myCalDataObject->GetCalMode() == RF_ENG_CAL_SERIAL )
					{
						// serial, so, always one port at a time
						maxPortGroupSize = 1;
					}
					else
					{
                        if(numDigs >= 2 && numRFBricks >= 2 && numHmmModules == 4)
                            maxPortGroupSize = 4;
                        else
                            maxPortGroupSize = 2;
					}

		if (getenv("HMM_DEBUG_GETPORTLIST" )) cout << "maxPortGroupSize:" << maxPortGroupSize << endl;
                    
					if ( 2 == maxPortGroupSize) //parallel
					{
						for(int idx=0; idx < 2; idx++)
						{
							struct Cal2PortGroup cal2Ports = GetCal2PortGroup(idx);
							pins = GetGabPin(cal2Ports.A)+GetGabPin(cal2Ports.B);
				if (  getenv("HMM_DEBUG_GETPORTLIST" ))	cout << "GetCal2PortGroup(" <<idx <<"), Ports: "<< pins << endl ;

							doubleSet            freqSuperSet;
							doubleSet            freqList;
							doubleSet::iterator  myFreqIter;

							for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
							{
								// create superset of freq for ports A, B
								if ( ((*myMapIter).first.first == cal2Ports.A) 
									 || ((*myMapIter).first.first == cal2Ports.B))
								{
									freqList = (*myMapIter).second;
									for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
									{
										freqSuperSet.insert(*myFreqIter);
									}
								}
							}

							if ( freqSuperSet.size() )
							{
                                int i=0;

								FreqM1D.Resize(freqSuperSet.size());
                                
								for (i=0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
								{
									FreqM1D[SITE_1][i] = *myFreqIter;
						if (  getenv("HMM_DEBUG_GETPORTLIST" ))	cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << endl;
									i++;
								}

								TestFreqPortStructure myStruct(pins, FreqM1D, UTL_VOID, UTL_VOID);
								myCalPortFreqList.push_back(myStruct);
							}
						}
					}
					else if ( 4 == maxPortGroupSize) //parallel
					{
						for(int idx=0; idx < 2; idx++)
						{
							struct Cal4PortGroup cal4Ports = GetCal4PortGroup(idx);
							pins = GetGabPin(cal4Ports.A)+GetGabPin(cal4Ports.B)+GetGabPin(cal4Ports.C)+GetGabPin(cal4Ports.D);
				if (  getenv("HMM_DEBUG_GETPORTLIST" ))	cout << "GetCal4PortGroup(" <<idx <<"), Ports: "<< pins << endl ;

							doubleSet            freqSuperSet;
							doubleSet            freqList;
							doubleSet::iterator  myFreqIter;

							for (myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end();myMapIter++)
							{
								// create superset of freq for ports A, B, C & D
								if ( ((*myMapIter).first.first == cal4Ports.A) 
									 || ((*myMapIter).first.first == cal4Ports.B)
									 || ((*myMapIter).first.first == cal4Ports.C) 
									 || ((*myMapIter).first.first == cal4Ports.D) )
								{
									freqList = (*myMapIter).second;
									for (myFreqIter = freqList.begin(); myFreqIter != freqList.end(); myFreqIter++)
									{
										freqSuperSet.insert(*myFreqIter);
									}
								}
							}

							if ( freqSuperSet.size() )
							{
                                int i=0;

								FreqM1D.Resize(freqSuperSet.size());
                                
								for (i=0, myFreqIter = freqSuperSet.begin(); myFreqIter != freqSuperSet.end(); myFreqIter++ )
								{
									FreqM1D[SITE_1][i] = *myFreqIter;
						if (  getenv("HMM_DEBUG_GETPORTLIST" ))	cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << endl;
									i++;
								}

								TestFreqPortStructure myStruct(pins, FreqM1D, UTL_VOID, UTL_VOID);
								myCalPortFreqList.push_back(myStruct);
							}
						}
					}
					else    //serial
					{
						// iterate thru FFFMap
						for ( myMapIter = workingFFFMap.begin(); myMapIter != workingFFFMap.end(); myMapIter++ )
						{
							pins = GetGabPin(myMapIter->first.first);

							//The FFFMap may have even ports in it, but these are only valid HMM ports if there are 4 HMM modules present in the system
							if(numHmmModules < 4 && 0 == myMapIter->first.first%2)
							{
					if (  getenv("HMM_DEBUG_GETPORTLIST" ))	cout << "Port " << pins  << " in FFFMap is not supported by current config " << endl ;
							}
                            else
                            {
					if (  getenv("HMM_DEBUG_GETPORTLIST" ))	cout << "Serial Port Map, Port: " << pins << endl ;

    							// now we can convert from a set to a vector to be stored in the TestFreqPortStructure
    							myFreqList = myMapIter->second; 
    							doubleSet::iterator myFreqIter;
    							int i = 0;
    							if (myFreqList.size())
    							{
    								FreqM1D.Resize(myFreqList.size());
    								for ( myFreqIter = myFreqList.begin(); myFreqIter != myFreqList.end(); myFreqIter++ )
    								{
    									FreqM1D[SITE_1][i] = *myFreqIter;
							if (  getenv("HMM_DEBUG_GETPORTLIST" ))	 cout << "FreqM1D[SITE_1]["<< i <<"] = " << *myFreqIter << endl;
    									i++;
    								}
    								TestFreqPortStructure myStruct(pins, FreqM1D, UTL_VOID, UTL_VOID);
    								myCalPortFreqList.push_back(myStruct);
    							}
                            }
						}//mapiter loop
					}
				}//end if WorkingFFFMap != empty
                else
                {
		if (hmm_drv.IsDebugActive(HMM_DEBUG_INFO)) hmm_dbg<<"WorkingFFFMap is Empty!"<<std::endl;
		if (  getenv("HMM_DEBUG_GETPORTLIST" ))	cout << "WorkingFFFMap is Empty! Returning Empty PortList" << endl;
                }
		return &myCalPortFreqList;
	}
//This function is required since it is declared as a pure virtual function in the calobject super class, however it is not used on this instrument thus it simply returns NULL.	
RFCalPortFreqList* UTL_HMM_CAL_OBJECT::GetSweptPortList(
          RFSetupModeS Mode,
          fffSweptMap(*mySweptFuncPtr)(fffSweptMap myFFFSweptMaps),
          RFAutoCalConnectModeS CalLoadboardMode,
          RFPortListRestrictionS FreqRestriction, 
          fffMap(*myFuncPtr)(fffMap myFFFMaps))
{
    return NULL;
}

