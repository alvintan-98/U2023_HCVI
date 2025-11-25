/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// inspired from /vobs/idrivers/rf/reddragon/reddragon_diag.cpp@@/main/UTL_integration/U1909_RF_integration/2
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "hmm_diag.h"
#include "include/dev/UTLRFDiagSupport.h"
#include "support_lib/rf/rf_generator.h"
#include "hmm_driver.h"
#include "hmm_hardware.h"
#include "hmm_module.h"
#include "instrument_generic/generic/InstrumentModule.h"

using namespace LTXC;
using namespace mmWave_HMM;

namespace
{
	RF_SYSTEM _system = RF_SYSTEM_NONE;

    const bool validHMM(const int brick = RF_BRICK_3)
    {
        if (_system != RF_SYSTEM_HMM)
            return false;
        if (brick != RF_BRICK_3)
            return false;
        return true;
    }

    class SBCClockHelper
    {
    private:
        HMM_HARDWARE &_hmmHardware;
    public:
        SBCClockHelper(HMM_HARDWARE &hw) : _hmmHardware(hw)
        {
            _hmmHardware.EnableSBCClock();
        }

        ~SBCClockHelper()
        {
            _hmmHardware.DisableSBCClock();
        }

        SBCClockHelper(const SBCClockHelper&) = delete; // No copies;
		SBCClockHelper &operator=(const SBCClockHelper&) = delete; // No assignment;
    };
}

class UTL_HMM_FLASH : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_HMM_FLASH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
            // debug
            if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"UTL_HMM_FLASH::Write()"<<std::endl;

            // get reference to struct
            const UTL_RF_MODULE_FLASH_STRUCT& st = (const UTL_RF_MODULE_FLASH_STRUCT&)value;

            if (!validHMM(st.Brick)) return;
	
			// turn on SBC Clock
			SBCClockHelper clockHelper(HMM_HARDWARE::get());

			// get pointer to module object
			HMM_MODULE *module = (HMM_MODULE *)HMM_HARDWARE::get().getHmm()->getMsbModule(st.Module);
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_MODULE_FLASH_ERASE_TASK:
					if (!module->EraseFlash(0x00))
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase failed", UTL_VOID, NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					if (!module->EraseFlash(0x100))
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase failed", UTL_VOID, NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					break;
	
				case UTL_RF_MODULE_FLASH_READ_TASK:
					{
						unsigned short data;
						if (!module->ReadFlash(st.Address, 1, &(data)))
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read failed", UTL_VOID, NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
						st.Value = data;
					}
					break;
	
				case UTL_RF_MODULE_FLASH_WRITE_TASK:
					{
						unsigned short data = st.Value;
						if (!module->WriteFlash(st.Address, 1, &(data)))
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write failed", UTL_VOID, NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					}
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					HMM_HARDWARE::get().DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			HMM_HARDWARE::get().DisableSBCClock();
		}
};

namespace
{
    		int _getRevision(const Core::InstrumentModule &mod)
		{
            
            const Core::FpgaList &fpgaList(mod.getFpgaList());
            Core::Fpga *fpga(fpgaList[0]);
            return fpga->getDesignRev();
		}
}

class UTL_HMM_PR_REVISION : public UTL_PROPERTY_STRUCT
{ // Diag access to various revision info
public:
	UTL_HMM_PR_REVISION(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }

	void Write(const UTL_GENERIC_STRUCT& value) {
		if (HMM_DRIVER::IsDebugActive())
			HMM_DRIVER::GetDebugLog()<<"UTL_HMM_PR_REVISION::Write()"<<std::endl;


		const UTL_RF_REVISION_STRUCT& st = (const UTL_RF_REVISION_STRUCT&)value;

        if (!validHMM(st.Brick)) // either an invalid brick or not the right system type
            return;

		HMM_HARDWARE &hmm_hw(HMM_HARDWARE::get());
		SBCClockHelper clockHelper(hmm_hw); // Enable sbcClock so we can talk.
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		HMM_BRICK *brick(hmm_hw.getHmm());

		// check task
		switch (st.Task)
		{
			// brick revision
			case UTL_RF_REVISION_BRICK_TASK:
				{
					Xseries::RF_ModuleSupportBoard &configMod(brick->getConfigMod());
					st.Revision = _getRevision(configMod);
				}
				break;

				// port module revision
			case UTL_RF_REVISION_PORT_TASK:
                {
					//st.Revision = brick->getPortModule(st.Module) ? brick->getPortModule(st.Module)->GetRevision() : 0;   
					HMM_MODULE *portMod(brick->getPortModule(st.Module));
					Xseries::RF_BrickModule &configMod(portMod->getConfigMod());
					st.Revision = _getRevision(configMod);
					
				}
				break;

				// module revision
			case UTL_RF_REVISION_MODULE_TASK:
                {
                    RFSystem::MsbModule *mod(brick->getMsbModule(st.Module));
                    Xseries::RF_BrickModule &configMod(mod->getConfigMod());
					st.Revision =  _getRevision(configMod);   
				}
				break;

				// hmm revision
            case UTL_RF_REVISION_HMM_TASK:
                {
                    RFSystem::MsbModule *mod(brick->getPortModule(st.Module));
                    Xseries::RF_BrickModule &configMod(mod->getConfigMod());
                    st.Revision =  _getRevision(configMod);
                }
				break;

				// probe modules
			case UTL_RF_REVISION_PROBE_TASK:
				st.Brick = RF_BRICK_3;   
				break;

				// brick revision
			case UTL_RF_REVISION_DUMP_TASK:
				brick->dump(hwc, std::cout);
				break;

				// invalid task
			default:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

class UTL_HMM_PR_REGISTER : public UTL_PROPERTY_STRUCT
{ // Diag register access
public:
	UTL_HMM_PR_REGISTER(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }

	void Write(const UTL_GENERIC_STRUCT& value) {
		if (HMM_DRIVER::IsDebugActive())
			HMM_DRIVER::GetDebugLog()<<"UTL_HMM_PR_TEST_REG::Write()"<<std::endl;

		const UTL_RF_REGISTER_STRUCT& st = (const UTL_RF_REGISTER_STRUCT&)value;

        if (!validHMM(st.Brick)) return;

		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		SBCClockHelper clockHelper(HMM_HARDWARE::get()); // Enable sbcClock so we can talk.

		HMM_HARDWARE &hmm_hw(HMM_HARDWARE::get());
		HMM_BRICK *brick(hmm_hw.getHmm());
		if (!brick) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid brick", UTL_VOID, NO_SITES, 
							"Property", GetName(), "BrickId", st.Brick, __FILE__, __LINE__);
			st.Value = 0;
			return;
		}
		HMM_MODULE *mod(0);
		bool doWr(false), doRd(false);
		switch(st.Task) {
		case UTL_RF_REGISTER_BRICK_WRITE_TASK:  doWr = true; break;
		case UTL_RF_REGISTER_PORT_WRITE_TASK:   break;
		case UTL_RF_REGISTER_BRICK_READ_TASK:   doRd = true; break;
		case UTL_RF_REGISTER_PORT_READ_TASK:    break;
        case UTL_RF_REGISTER_MODULE_WRITE_TASK: doWr = (mod = (HMM_MODULE *)(brick->getModule(st.Module))); break;
        case UTL_RF_REGISTER_MODULE_READ_TASK:  doRd = (mod = (HMM_MODULE *)(brick->getModule(st.Module))); break;
        case UTL_RF_REGISTER_HMM_WRITE_TASK:    doWr = (mod = (HMM_MODULE *)(brick->getModule(st.Module))); break;
        case UTL_RF_REGISTER_HMM_READ_TASK:     doRd = (mod = (HMM_MODULE *)(brick->getModule(st.Module))); break;
		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, 
							"Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
		if (doWr || doRd) {
			Core::Register &reg(hwc.getRegister());
			if (mod) 
				reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
			else 
				reg.setRegisterBus(brick->getConfigMod().getRegBus());
			unsigned int regAddr(st.Address);
			if (mod) regAddr += mod->getConfigMod().getRegOffset();
			if (doWr) 
				reg.write(regAddr, st.Value);
			else 
				st.Value = reg.read(regAddr); // Base RegBus object from xseries_config does proper # of reads.
		}
		else st.Value = 0;
	}
};

class UTL_HMM_PR_CONFIGURATION : public UTL_PROPERTY_STRUCT
{ // Diag access to various configuration parameters
public:

	UTL_HMM_PR_CONFIGURATION(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }

	void Write(const UTL_GENERIC_STRUCT& value) {
		const UTL_RF_CONFIGURATION_STRUCT& st((const UTL_RF_CONFIGURATION_STRUCT&)value);
		if (HMM_DRIVER::IsDebugActive())
			HMM_DRIVER::GetDebugLog()<<"UTL_HMM_PR_CONFIGURATION::Write()"<<std::endl;

		if (st.Task == UTL_RF_CONFIGURATION_SYSTEM_TASK) // Check system Task first.
			_system = (RF_SYSTEM)((int)(st.UnsignedValue));

		if (!validHMM()) return;

		HMM_HARDWARE &hmm_hw(HMM_HARDWARE::get());

		switch(st.Task) {
		case UTL_RF_CONFIGURATION_SYSTEM_TASK: break; // Already did it.

		case UTL_RF_CONFIGURATION_BRICKS_TASK:     st.UnsignedValue = hmm_hw.getNumBricks();     break;
		case UTL_RF_CONFIGURATION_GENERATORS_TASK: st.UnsignedValue = hmm_hw.getNumGenerators(); break;

		case UTL_RF_CONFIGURATION_BRICK_SLOT: {
			RFSystem::MsbBrick *brick(hmm_hw.getHmm());
			st.UnsignedValue = (!brick) ? -1 : brick->getInstrInfo().getSlotId();
			break;
		}
		case UTL_RF_CONFIGURATION_DIGS_TASK: st.UnsignedValue = hmm_hw.getNumDIGs(); break;
		case UTL_RF_CONFIGURATION_DIG_SLOT_TASK: st.UnsignedValue = hmm_hw.getDIGSlot(st.UnsignedValue); break;
		case UTL_RF_CONFIGURATION_TASK_NUM:
		case UTL_RF_CONFIGURATION_GENERATOR_OPTIONS_TASK:
		case UTL_RF_CONFIGURATION_LO_GENERATORS_TASK:
		case UTL_RF_CONFIGURATION_AWGS_TASK:
		case UTL_RF_CONFIGURATION_DIG_TYPE_TASK:
			st.UnsignedValue = 0; // Not applicable to UDC. Look at RFPort.
			break;

		case UTL_RF_CONFIGURATION_AWG_SLOT_TASK:  *(st.IntValue) = 0; break;
		case UTL_RF_CONFIGURATION_BRICK_NUM_TASK:
			st.UnsignedValue = 0;
			break;

		case UTL_RF_CONFIGURATION_MODULE_NUM_TASK:
			st.UnsignedValue = 0;
			break;

		case UTL_RF_CONFIGURATION_PORT_OF_PORT_MODULE_NUM_TASK:
			st.UnsignedValue = 0;
			break;

		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, 
							"Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

class UTL_HMM_PR_GENERATOR : public UTL_PROPERTY_STRUCT
{ // Diag access to various various generators parameters
public:
	UTL_HMM_PR_GENERATOR(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }
	
	void Write(const UTL_GENERIC_STRUCT& value) {
		if (HMM_DRIVER::IsDebugActive())
			HMM_DRIVER::GetDebugLog()<<"UTL_HMM_PR_GENERATOR::Write()"<<std::endl;

		const UTL_RF_GENERATOR_STRUCT& st = (const UTL_RF_GENERATOR_STRUCT&)value;
        if (!validHMM()) return;

		HMM_HARDWARE &hmm_hw(HMM_HARDWARE::get());
		RFS::GENERATOR *gen(hmm_hw.getLoGenerator()->getGen());
		if (!gen) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid generator", UTL_VOID, NO_SITES, 
							"Property", this->GetName(), "GeneratorId", st.Generator, __FILE__, __LINE__);
			return;
		}

		switch(st.Task) {
		case UTL_RF_GENERATOR_SEND_COMMAND_TASK: 
			if (st.Command != UTL_VOID) {
				unsigned short parameters = 0;
				double* data = NULL, *dummy;
				if (st.Parameters != UTL_VOID) {
					parameters = st.Parameters.GetSize();
					FloatS1DRef ref = st.Parameters;
					ref.GetPointers(data, dummy);
				}
				gen->SendCommand(commandConverter(st.Command), 
								 parameters >= 1 ? data[0] : -1e-20, 
								 parameters == 2 ? data[1] : -1e-20);
			}
			else {
				std::string command = (const char*)(st.Response);
				gen->SendCommand(command);
			}
			break;

		case UTL_RF_GENERATOR_READ_RESPONSE_TASK: st.Response = gen->ReadResponse().c_str(); break;
		case UTL_RF_GENERATOR_MIN_FREQUENCY_TASK: st.Limit    = gen->GetMinFrequency();      break;
		case UTL_RF_GENERATOR_MAX_FREQUENCY_TASK: st.Limit    = gen->GetMaxFrequency();      break;
		case UTL_RF_GENERATOR_MIN_LEVEL_TASK:     st.Limit    = gen->GetMinLevel();          break;
		case UTL_RF_GENERATOR_MAX_LEVEL_TASK:     st.Limit    = gen->GetMaxLevel();          break;

		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, 
							"Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

class UTL_HMM_PR_MONITOR : public UTL_PROPERTY_STRUCT
{ // Diag access to various various monitor parameters
public:
	UTL_HMM_PR_MONITOR(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }

	void Write(const UTL_GENERIC_STRUCT& value) {
		if (HMM_DRIVER::IsDebugActive())
			HMM_DRIVER::GetDebugLog()<<"UTL_HMM_PR_MONITOR::Write()"<<std::endl;


		const UTL_RF_HMM_MONITOR_STRUCT& st = (const UTL_RF_HMM_MONITOR_STRUCT&)value;

        if (!validHMM(st.Brick)) return;

		SBCClockHelper clockHelper(HMM_HARDWARE::get()); // Enable sbcClock so we can talk.

		st.Result = -200.0;
		HMM_HARDWARE &hmm_hw(HMM_HARDWARE::get());
		HMM_BRICK *brick(hmm_hw.getHmm());
		if (!brick) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid brick", UTL_VOID, NO_SITES, 
							"Property", GetName(), "BrickId", st.Brick, __FILE__, __LINE__);
			return;
		}
		HMM_MODULE *mod(brick->getPortModule(st.Module));

		switch(st.Task) {
        // HMM monitors
        case UTL_RF_MONITOR_HMM_TASK:    
            if (mod)
                st.Result = mod->ReadMonitor(st.Monitor);
            break;
		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, 
							"Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HMM_DIG_POT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HMM_DIG_PORT_POT : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_HMM_DIG_PORT_POT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"UTL_RF32_PR_HMM_DIG_POT::Write()";
	
			// get reference to struct
			const UTL_RF_HMM_DIG_POT_STRUCT& st = (const UTL_RF_HMM_DIG_POT_STRUCT&)value;
	
            // check system
            if (!validHMM(st.Brick))
                return;	
        

            HMM_HARDWARE &hmm_hw(HMM_HARDWARE::get());

            // turn on SBC Clock
            SBCClockHelper clockHelper(hmm_hw);

            // get pointer to hmm module
            HMM_MODULE* hmm = (HMM_MODULE *)(hmm_hw.getHmm()->getModule(st.Module));

			// report error if invalid module
			if (!hmm)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_HMM_DIG_POT_TASK:
                {
                    unsigned pot=1;
                    unsigned chan=1;  
                    switch(st.DigPot)
                    {
                        case RF_HMM_DIG_POT_1_CH_1:
                            pot=1;
                            chan=1;  
                            break;
                        case RF_HMM_DIG_POT_1_CH_2:
                            pot=1;
                            chan=2;  
                            break;
                        case RF_HMM_DIG_POT_2_CH_1:
                            pot=2;
                            chan=1;  
                            break;
                        case RF_HMM_DIG_POT_2_CH_2:
                            pot=2;
                            chan=2;  
                            break;
                        default:
                            break;
                    }
					hmm->SetDigitalPotentiometer(pot, chan, st.Value);
                }  
					break;
	
				case UTL_RF_HMM_DIG_POT_CAL_LO_TASK:   
					hmm->CalibrateHmmLO(st.Port);   
                    break;
		
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HMM_DIG_POT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HMM_DIG_POT : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_HMM_DIG_POT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"UTL_RF32_PR_HMM_DIG_POT::Write()";
	
			// get reference to struct
			const UTL_RF_HMM_DIG_POT_STRUCT& st = (const UTL_RF_HMM_DIG_POT_STRUCT&)value;
	
            // check system
            if (!validHMM(st.Brick));
                return;	
        
			// turn on SBC Clock
			SBCClockHelper clockHelper(HMM_HARDWARE::get());

			// get pointer to hmm module
			HMM_MODULE* hmm = (HMM_MODULE *)(HMM_HARDWARE::get().getHmm()->getModule(st.Module));
	
			// report error if invalid module
			if (!hmm)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_HMM_DIG_POT_TASK:
                {
                    unsigned pot=1;
                    unsigned chan=1;  
                    switch(st.DigPot)
                    {
                        case RF_HMM_DIG_POT_1_CH_1:
                            pot=1;
                            chan=1;  
                            break;
                        case RF_HMM_DIG_POT_1_CH_2:
                            pot=1;
                            chan=2;  
                            break;
                        case RF_HMM_DIG_POT_2_CH_1:
                            pot=2;
                            chan=1;  
                            break;
                        case RF_HMM_DIG_POT_2_CH_2:
                            pot=2;
                            chan=2;  
                            break;
                        default:
                            break;
                    }
					hmm->SetDigitalPotentiometer(pot, chan, st.Value);
                }  
					break;
	
				case UTL_RF_HMM_DIG_POT_CAL_LO_TASK:   
					hmm->CalibrateHmmLO(st.Port);   
                    break;
		
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HMM_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HMM_SETUP : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_HMM_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"UTL_RF32_PR_HMM_SETUP::Write()"<<std::endl;
	
			// get reference to struct
			const UTL_RF_HMM_SETUP_STRUCT& st = (const UTL_RF_HMM_SETUP_STRUCT&)value;
	
            // check system
            if (!validHMM(st.Brick))
                return;	

			// turn on SBC Clock
			SBCClockHelper clockHelper(HMM_HARDWARE::get());

			// get pointer to hmm module
			HMM_MODULE* hmm = (HMM_MODULE *)(HMM_HARDWARE::get().getHmm()->getPortModule(st.Module));
            
            
            // report error if invalid module
			if (!hmm)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_HMM_SETUP_IF_RCV_TASK:
					if (st.Port > RF_PORT_2)
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid HMM Channel", UTL_VOID, NO_SITES, "Property", this->GetName(), "Channel", st.Port, __FILE__, __LINE__);
					}
					hmm->SetIFFilter(st.Filter, st.Port);   
					hmm->SetIFDSA(st.DSA, st.Port);
					break;
	
				case UTL_RF_HMM_SETUP_IF_DSA_TASK:
                    if (st.Port > RF_PORT_2)
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid HMM Channel", UTL_VOID, NO_SITES, "Property", this->GetName(), "Channel", st.Port, __FILE__, __LINE__);
					}
					hmm->SetIFDSA(st.DSA, st.Port); 
					break;
	
				case UTL_RF_HMM_SETUP_IF_FILTER_TASK:
                    if (st.Port > RF_PORT_2)
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid HMM Channel", UTL_VOID, NO_SITES, "Property", this->GetName(), "Channel", st.Port, __FILE__, __LINE__);
					}
					hmm->SetIFFilter(st.Filter, st.Port);
                    break;
		
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HMM_PR_MODULE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HMM_PR_MODULE_SETUP : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_HMM_PR_MODULE_SETUP(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (HMM_DRIVER::IsDebugActive())
				HMM_DRIVER::GetDebugLog()<<"UTL_HMM_PR_MODULE_SETUP::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_MODULE_SETUP_STRUCT& st = (const UTL_RF_MODULE_SETUP_STRUCT&)value;

			// check system
			if (!validHMM(st.Brick))
			  return;
            
            HMM_HARDWARE &hmm_hw(HMM_HARDWARE::get());

			// turn on SBC Clock
			SBCClockHelper sbcClockHelper(hmm_hw); // turn off in destructor

			// get pointer to module
		    HMM_MODULE* module = (HMM_MODULE *)(hmm_hw.getHmm()->getModule(st.Module));

			// report error if invalid module
			if (!module)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}

			// check task
			switch(st.Task)
			{
				case UTL_RF_MODULE_SETUP_RESET_TASK:
					break;
				
				case UTL_RF_MODULE_SETUP_DUMP_TASK:
					module->dump(Core::HWContext::getCurrentThreadHWContext(), std::cout);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HMM_PR_MONITOR_BRICK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HMM_PR_MONITOR_BRICK : public UTL_PROPERTY_STRUCT
{
	public:
	
	// constructor
	UTL_HMM_PR_MONITOR_BRICK(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
	UTL_PROPERTY_STRUCT(property_id, description) 
	{
	}

	// write
	void Write (const UTL_GENERIC_STRUCT& value) 
	{
		// debug
		if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"UTL_RF32_PR_MONITOR::Write()";

		// get reference to struct
		const UTL_RF_MONITOR_STRUCT& st = (const UTL_RF_MONITOR_STRUCT&)value;

		// check system
		if (!validHMM(st.Brick))
			return;	

		HMM_HARDWARE &hmm_hw(HMM_HARDWARE::get());
		
		// turn on SBC Clock
		SBCClockHelper clockHelper(hmm_hw);
			
		// check task
		st.Result = -200.0;
		HMM_BRICK *brick(hmm_hw.getHmm());
		switch (st.Task)
		{
			// brick monitors
			case UTL_RF_MONITOR_BRICK_TASK:
			{
                if (st.BrickMonitor == RF_BRICK_ADC_TEMP || st.BrickMonitor == RF_BRICK_BOARD_TEMP)
                {
                    UTL_ReportWarning("Brick Temp Monitors (RF_BRICK_ADC_TEMP, RF_BRICK_BOARD_TEMP) have not been implemented in HMM");
                    return;
                }

				if (brick)
				{
					Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
					st.Result = brick->readMonitor(hwc, st.BrickMonitor);
				}
			}
				break;
			// port module monitors
			case UTL_RF_MONITOR_PORT_TASK:
			{
				st.Result = -200.0;
				break;
			}
			default:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

namespace
{
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RF32_DATA::GetScalarMeasureFrequency()
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // returns scalar measure frequency based on frequency index
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const double _getScalarMeasureFrequency(const unsigned short index)
    {
        // frequencies for scalar measure path
        constexpr double frequencies[HMM_SCALAR_MEASURE_FREQUENCIES] 
            =   { 
                  100e6
                , 1000e6
                , 2000e6
                , 4000e6
                , 6000e6
                , 8000e6
                };
        
        // return path
        return frequencies[index];
    }
    
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // _getScalarMeasureLevel()
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // returns scalar measure level based on frequency and level indexes
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const double _getScalarMeasureLevel( const unsigned short frequency_index
                                       , unsigned short level_index
                                       , const bool use_detector = false
                                       , const bool hb_150 = false
                                       , const bool enhanced = false
                                       )
    {
        // original table used by diag purposes                                                         1      2      3      4      5      6      7      8    
        constexpr double levels_diag[HMM_SCALAR_MEASURE_FREQUENCIES][HMM_SCALAR_MEASURE_LEVELS]
            = {
               // <= 100MHz
               { -62.0, -48.0, -30.0, -18.0,  -2.0,  23.0,  23.0,   7.0 },
               // <= 1GHz
               { -62.0, -48.0, -30.0, -18.0,  -2.0,  10.0,  23.0,   7.0 },
               // <= 2GHz
               { -62.0, -44.0, -26.0, -14.0,   2.0,  10.0,  23.0,   7.0 },
               // <= 4GHz
               { -56.0, -40.0, -24.0, -12.0,   4.0,  10.0,  23.0,   7.0 },
               // <= 6GHz
               { -48.0, -34.0, -22.0, -10.0,   6.0,  10.0,  23.0,   7.0 },
               // <= 8GHz
               { -32.0, -18.0,  -4.0,   6.0,  23.0,  23.0,  23.0,   7.0 }
              };
        // table adjusted for improved EVM
        constexpr double levels_apps[HMM_SCALAR_MEASURE_FREQUENCIES][HMM_SCALAR_MEASURE_LEVELS]
             = {
                // <= 100MHz
                { -62.0, -45.0, -29.0, -16.0, 1.0, 23.0, 23.0, 7.0 },
                // <= 1GHz
                { -62.0, -45.0, -29.0, -16.0,   1.0,  16.0,  23.0,   7.0 },
                // <= 2GHz
                { -57.0, -41.0, -27.0, -12.0,   4.0,  18.0,  23.0,   7.0 },
                // <= 4GHz
                { -49.0, -34.0, -19.0,  -5.0,  11.0,  20.0,  23.0,   7.0 },
                // <= 6GHz
                { -40.0, -28.0, -11.0,   2.0,  14.0,  20.0,  23.0,   7.0 },
                // <= 8GHz
                { -32.0, -24.0,  -8.0,   8.0,  20.0,  23.0,  23.0,   7.0 }
               };
        
        // table adjusted for improved EVM for HB  with 150MHz filter
        constexpr double levels_apps_hb[HMM_SCALAR_MEASURE_FREQUENCIES][HMM_SCALAR_MEASURE_LEVELS]
             = {
                 // <= 100MHz
                 { -62.0, -45.0, -29.0, -16.0, 1.0, 23.0, 23.0, 7.0 },
                 // <= 1GHz
                 { -62.0, -45.0, -29.0, -16.0, 1.0, 16.0, 23.0, 7.0 },
                 // <= 2GHz
                 { -57.0, -41.0, -27.0, -12.0,   4.0,  18.0,  23.0,   7.0 },
                 // <= 4GHz
                 { -49.0, -34.0, -19.0,  -5.0,  11.0,  20.0,  23.0,   7.0 },
                 // <= 6GHz
                 { -40.0, -28.0,  -5.0,   6.0,  14.0,  20.0,  23.0,   7.0 },
                 // <= 8GHz
                 { -32.0, -24.0,  -8.0,   8.0,  20.0,  23.0,  23.0,   7.0 }
                };
    
        // return level as required
        double level;
        if (HMM_DRIVER::get().IsDiagMode() || enhanced)
            level = levels_diag[frequency_index][level_index];
        else
            if (hb_150)
                level = levels_apps_hb[frequency_index][level_index];
            else
                level = levels_apps[frequency_index][level_index];
        if (use_detector)
            level += 20.0;
        return (level > 23.0 ? 23.0 : level);
    }

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // _getVectorMeasureLevel()
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // returns vector measure level based on level index
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const double _getVectorMeasureLevel(const unsigned short index, const bool useDetector)
    {
        // levels for vector and incident measure path (dB)
        constexpr double levels[HMM_VECTOR_MEASURE_LEVELS] 
         = { -22.0, -6.0, 23.0 };
        
        double level = levels[index];
        
        // if detector is used, adjust the level
        if (useDetector)
        {
            level += 20.0;
            level = (level > 23.0) ? 23.0 : level;
        }
        
        // return level
        return level;
    }

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // _getMeasureMaxLevel()
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // returns measure maximum level based on path and frequency
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    const double _getMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector)
    {
        // define level
        double max_level;
        if (path == RF_RCV_PATH_HMM_HARM)
        {
            max_level = (frequency<13.0e9) ? -36.0 : -30.0; //SPR179374 was -53.0; // SPR160743 -34.0; 
            return max_level;  
        }
        // scalar paths
        if (path <= RF_RCV_PATH_REF_0DB_THRU_GAIN)
        {
            // find frequency index
            unsigned short frequency_index;
            for (frequency_index = 0 ; frequency_index < HMM_SCALAR_MEASURE_FREQUENCIES ; ++frequency_index)
                if (frequency <= _getScalarMeasureFrequency(frequency_index))
                    break;
        
            // get level
            max_level = _getScalarMeasureLevel(frequency_index, path - RF_RCV_PATH_0DB_GAIN_GAIN_GAIN, useDetector);
        }
        // vector paths
        else
            max_level = _getVectorMeasureLevel(path - (path <= RF_RCV_PATH_INC_6DB_THRU_THRU ? RF_RCV_PATH_INC_6DB_GAIN_GAIN : RF_RCV_PATH_REF_6DB_GAIN_GAIN), useDetector);
            
        // return max level
        return max_level;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HMM_PR_MEASURE_INFO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HMM_PR_MEASURE_INFO : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_HMM_PR_MEASURE_INFO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"UTL_HMM_PR_MEASURE_INFO::Write()"<<std::endl;

	
			// get reference to struct
			const UTL_RF_MEASURE_INFO_STRUCT& st = (const UTL_RF_MEASURE_INFO_STRUCT&)value;
	
            // check system
            if (!validHMM())
                return; 
        
			// check task
			switch (st.Task)
			{
				case UTL_RF_MEASURE_INFO_MAX_LEVEL_TASK:    
					st.Level = _getMeasureMaxLevel(st.Path, st.Frequency, st.UseDetector);
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

HMM_DIAG::HMM_DIAG(HMM_DRIVER & hmmDriver) : _driver(hmmDriver)
{
    RegisterProperties();
}

void HMM_DIAG::RegisterProperties()
{   const UTL_PROPERTY_DESCRIPTION diag_desc((UTL_PROPERTY_DESCRIPTION)
                                             (  UTL_PROPERTY_WITHOUT_CACHE
                                               | UTL_PROPERTY_WITHOUT_READ
                                               | UTL_PROPERTY_WITHOUT_VALIDATE
                                             )
                                            );

    _driver.RegisterProperty( new UTL_HMM_FLASH(UTL_RF_PR_MODULE_FLASH, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_PR_REVISION(UTL_RF_PR_REVISION, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_PR_REGISTER(UTL_RF_PR_REGISTER, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_PR_CONFIGURATION(UTL_RF_PR_CONFIGURATION, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_PR_GENERATOR(UTL_RF_PR_GENERATOR, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_PR_MONITOR(UTL_RF_PR_HMM_MONITOR, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_DIG_PORT_POT(UTL_RF_PR_PORT_DIG_POT, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_DIG_POT(UTL_RF_PR_HMM_DIG_POT, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_SETUP(UTL_RF_PR_HMM_SETUP, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_PR_MODULE_SETUP(UTL_RF_PR_MODULE_SETUP, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_PR_MONITOR_BRICK(UTL_RF_PR_MONITOR, diag_desc));
    _driver.RegisterProperty( new UTL_HMM_PR_MEASURE_INFO(UTL_RF_PR_MEASURE_INFO, diag_desc));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HMM_PR_PORT_SETUP_RCV
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HMM_PR_PORT_SETUP_RCV : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_HMM_PR_PORT_SETUP_RCV(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (HMM_DRIVER::IsDebugActive())
				HMM_DRIVER::GetDebugLog()<<"UTL_HMM_PR_PORT_SETUP_RCV::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_PORT_SETUP_RCV_STRUCT& st = (const UTL_RF_PORT_SETUP_RCV_STRUCT&)value;

			// check system
			if (!validHMM(st.Brick))
			           return;

			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_SETUP_RCV_RESET_TASK:
					break;

				case UTL_RF_PORT_SETUP_RCV_DUMP_TASK:
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HMM_PR_DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source attenuation mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_HMM_PR_DEBUG : public UTL_PROPERTY_ENUM_S<RF_DEBUG>
{
	public:

		// constructor
		UTL_HMM_PR_DEBUG(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_ENUM_S<RF_DEBUG>(propId, propDesc, RF_DEBUG_OFF)
		{
		}

		// write
		void Write(const RFDebugS& debug)
		{
			HMM_DRIVER::SetDebugActive(debug);
		}
};

