/*************************************************************************\
* (c) Copyright 2023, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rfmux_driver.h"
#include "rfmux_module.h"
#include "rfmux_hardware.h"
#include "include/dev/UTLRFDiagSupport.h"


namespace RFMUX {
  RF_SYSTEM _system = RF_SYSTEM_NONE;
}

using namespace RFMUX;
using namespace LTXC;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_MUX_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// full RFDIAG control of module switches and DSAs
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFMUX_PR_MUX_SETUP : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RFMUX_PR_MUX_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{		
          // get reference to struct
          const UTL_RF_MUX_SETUP_STRUCT& st = (const UTL_RF_MUX_SETUP_STRUCT&)value;

          if (RFMUX_DRIVER::IsDebugPrintActive())
              RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MUX_SETUP::Write(brick=" << st.Brick << ", module=" << st.Module << ", mode=" << st.Mode << ")"  << std::endl;

          // check system
          if (_system != RF_SYSTEM_RFMUX)
              return;

          // turn on SBC Clock
          //SBCClock sbcClock; // turn off in destructor
          Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

          if (st.Ports != UTL_VOID && st.Ports.GetSize() != RFMUX_MOD_PORTS_PER_SECTION)
          {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Ports BoolS1D must be of size 4 (one for each output of the mux section)", UTL_VOID, NO_SITES, "Size", (IntS)st.Ports.GetSize(), __FILE__, __LINE__);
              return;
          }
          if (st.DSAsOut != UTL_VOID && st.DSAsOut.GetSize() != RFMUX_MOD_PORTS_PER_SECTION)
          {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DSA FloatS1D must be of size 4 (one for each output of the mux section)", UTL_VOID, NO_SITES, "Size", (IntS)st.DSAsOut.GetSize(), __FILE__, __LINE__);
              return;
          }

          RF_PORT muxOutputLeg = RF_PORT_NONE;
          RF_MODULE rfmuxModuleSelected = st.Module;
          RFMUX_MOD_SECTION modSection = RFMUX_MOD_SECTION_1;
          
          //if module 5-8 passed in, consider it second mod section of module 1-4 (ex. RF_MODULE_1 = mod1 sect1, RF_MODULE_5 = mod1 sect2)
          if (rfmuxModuleSelected >= RF_MODULE_5 && rfmuxModuleSelected <= RF_MODULE_8)
          {
                rfmuxModuleSelected = static_cast<RF_MODULE>((int)rfmuxModuleSelected - 4);
                modSection = RFMUX_MOD_SECTION_2;
          }

          if (st.Port != UTL_VOID)
          {
              //smart convertion here, either takes RF_MODULE and PORT1-4 for mux output #, OR takes in PORT 33-96 (rf mux pin) and driver converts to mux output #
              if (st.Port >= RF_PORT_1 && st.Port <= RF_PORT_4)
              {
                  muxOutputLeg = st.Port;
              }
              else if (st.Port >= RF_PORT_33 && st.Port <= RF_PORT_64)
              {
                  rfmuxModuleSelected = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN((int)st.Port);
                  muxOutputLeg = (RF_PORT)RFMUX_MOD_OUTPUT_FROM_PIN((int)st.Port);
                  modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN((int)st.Port);
              }
              else
              {
                  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid RFPortS- needs to be either 1-4 for mux section output #, or 33-64 for PORTEXP output pin", UTL_VOID, NO_SITES, "Port Value", st.Port, __FILE__, __LINE__);
                  return;
              }
          }
          
          std::vector<double> dsaVals (RFMUX_MOD_PORTS_PER_SECTION, RFMUX_MODULE::RF_DSA_IGNORE);
          std::vector<bool> portsConnected (RFMUX_MOD_PORTS_PER_SECTION, false);
          if (st.Ports != UTL_VOID)
          {
              bool const *ports, *dummy;
              st.Ports.GetPointers(ports, dummy);

              for (int i = 0; i < st.Ports.GetSize(); i++)
              {
                  portsConnected[i] = ports[i];
                  dsaVals[i] = st.DSAOut;    
              }
          }
          
          if (st.Mode != UTL_VOID && st.Mode != RF_MUX_MUX_PATH && st.Mode != RF_MUX_SPLIT_PATH && st.Mode != RF_MUX_BYPASS)
          {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RFMuxModeS chosen not supported in PORTEXP. Must use RF_MUX_BYPASS, RF_MUX_SPLIT_PATH, or RF_MUX_MUX_PATH.", 
                    UTL_VOID, NO_SITES, "Module", EnumS<RF_MODULE>(rfmuxModuleSelected), "RFMuxModeS Selected", st.Mode, __FILE__, __LINE__);
              return;
          }

          // get pointer to mux module object
          RFMUX_MODULE *mux = RFMUX_HARDWARE::get().GetModule(rfmuxModuleSelected);

          // report error if invalid module
          if (!mux) {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "PORTEXP Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", EnumS<RF_MODULE>(rfmuxModuleSelected), __FILE__, __LINE__);
              return;
          }

          RF_MUX_MODE selectedInputMode = RF_MUX_BYPASS;

          // check task
          switch(st.Task) {
          case UTL_RF_MUX_SETUP_RESET_TASK:
            mux->reset(hwc, modSection, false);
            break;
    
          case UTL_RF_MUX_SETUP_TASK:
          
            selectedInputMode = RF_MUX_BYPASS;
            if (st.Ports != UTL_VOID) 
            {
                mux->setModSectionSplit(hwc, modSection, portsConnected, dsaVals);
                selectedInputMode = RF_MUX_SPLIT_PATH;
            }
            else
            {
                mux->setModSectionMux(hwc, modSection, muxOutputLeg, st.DSAOut);
                selectedInputMode = RF_MUX_MUX_PATH;
            }

            //override mux input if user requested it
            if (st.Mode != selectedInputMode)
                mux->setModSectionInput(hwc, modSection, st.Mode);
            break;
    
          case UTL_RF_MUX_SETUP_INPUT_TASK:
              //Enums for SetMuxInput(): RF_MUX_BYPASS = RF_MUX_BYPASS, RF_MUX_SPLIT_PATH = Split Path, RF_MUX_MUX_PATH = Mux Path
              mux->setModSectionInput(hwc, modSection, st.Mode);
            break;
    
          case UTL_RF_MUX_SETUP_OUTPUT_TASK:
            if (st.Ports != UTL_VOID) 
                mux->setModSectionSplit(hwc, modSection, portsConnected, dsaVals);
            else 
                 mux->setModSectionMux(hwc, modSection, muxOutputLeg, st.DSAOut);
            break;
    
          case UTL_RF_MUX_SETUP_OUTPUT_TERMINATED_TASK:
            if (st.Ports != UTL_VOID)
                mux->resetPorts(hwc, modSection, portsConnected);
            else
                mux->resetPort(hwc, modSection, muxOutputLeg);

            break;

          case UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK:
              if (st.Port != UTL_VOID)
              {
                  mux->setDSA(hwc, modSection, muxOutputLeg, st.DSAOut);
              }
              else if (st.Ports != UTL_VOID) 
              {

                  for(int i=0; i < portsConnected.size(); ++i)
                      if (portsConnected[i])
                          mux->setDSA(hwc, modSection, static_cast<RF_PORT>(i+1), st.DSAOut);
              }
              else 
              { //no Port or Ports, means using API with FloatS1D DSA values

                  if (st.DSAsOut.GetSize() != RFMUX_MOD_PORTS_PER_SECTION)
                  {
                      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DSA FloatS1D must be of size 4 (all 4 DSAs of module section). (FloatS)UTL_VOID can be used to not set specific ones.", UTL_VOID, NO_SITES, "Ports BoolS1D Size", (IntS)st.Ports.GetSize(), __FILE__, __LINE__);
                      return;
                  }
                  double const *dsas_out, *dummy;
                  st.DSAsOut.GetPointers(dsas_out, dummy);

                  for(int i=0; i < RFMUX_MOD_PORTS_PER_SECTION; ++i)
                      mux->setDSA(hwc, modSection, static_cast<RF_PORT>(i+1), dsas_out[i]);
              }
            break;
            
        case UTL_RF_MUX_SETUP_GET_OUTPUT_DSA_TASK:
            {
                int dsaNum = muxOutputLeg + (modSection == 2? 4 : 0); //dsas 1-4 = Mod Section, dsas 5-8 = Mod Section 2
                st.FloatReadback = mux->GetDSA(dsaNum);
            }
            break;

          case UTL_RF_MUX_SETUP_DUMP_TASK:
            mux->dump(hwc, std::cout);
            break;
    
          default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Setup task - API likely not implemented by PORTEXP", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            break;
                }
            }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_CONFIGURATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// used in some RF configurations APIs like SetRFSystem()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFMUX_PR_CONFIGURATION : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RFMUX_PR_CONFIGURATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
            // get reference to struct
			const UTL_RF_CONFIGURATION_STRUCT& st = (const UTL_RF_CONFIGURATION_STRUCT&)value;

            if (RFMUX_DRIVER::IsDebugPrintActive())
                RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MUX_CONFIGURATION::Write()" << std::endl;

            // process system task first
            if (st.Task == UTL_RF_CONFIGURATION_SYSTEM_TASK)
                _system = (RF_SYSTEM)((int)(st.UnsignedValue));

			// check system
			if (_system != RF_SYSTEM_RFMUX)
			  return;

			// check task
			switch(st.Task)
			{
				// rf system
				case UTL_RF_CONFIGURATION_SYSTEM_TASK:
				  break;
                case UTL_RF_CONFIGURATION_BRICKS_TASK:
                    st.UnsignedValue =  RFMUX_HARDWARE::get().getNumBricks();
                    break;
                case UTL_RF_CONFIGURATION_BRICK_SLOT:
                    st.UnsignedValue = 230;
                    break;
                case UTL_RF_CONFIGURATION_MODULES_TASK:
                {
                    RFMUX_BRICK* brk = RFMUX_HARDWARE::get().GetBrick();
                    if (brk)
                        st.UnsignedValue = brk->GetNumModules();
                    else
                        st.UnsignedValue = 0;
                    break;  
                }

				// invalid task / not registered
                default:
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Configuration task - API likely not implemented by PORTEXP", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_MONITOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFMUX_PR_MONITOR : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RFMUX_PR_MONITOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
            if (RFMUX_DRIVER::IsDebugPrintActive())
                RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_MONITOR::Write()" << std::endl;

			// get reference to struct
			const UTL_RF_MONITOR_STRUCT& st = (const UTL_RF_MONITOR_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RFMUX)
			  return;

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			//SBCClock sbcClock; // turn off in destructor TODO: How to use SBCclock here?

			// check task
			st.Result = -200.0;
			switch(st.Task) 
			{
                case UTL_RF_MONITOR_BRICK_TASK: 
                {
                    RFMUX_BRICK* brk = RFMUX_HARDWARE::get().GetBrick();
                    if (brk)
                        st.Result = brk->readMonitor(hwc, st.BrickMonitor);
                    break;
                }

                case UTL_RF_MONITOR_MUX_TASK:
                {
                    // get pointer to mux module object
                    RFMUX_MODULE *mux = RFMUX_HARDWARE::get().GetModule(st.Module);
                    
                    if (st.MuxMonitor != RF_MUX_TEMP_1 && st.MuxMonitor != RF_MUX_TEMP_2 && 
                                st.MuxMonitor != RF_MUX_HUMIDITY_1 && st.MuxMonitor != RF_MUX_HUMIDITY_2)
                    {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only supported monitors for PORTEXP Module are RF_MUX_TEMP_1 and _2, and RF_MUX_HUMIDITY_1 and _2.", 
                                            UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
                        return;
                    }
                    if (mux)
                        st.Result = mux->readMonitor(hwc, st.MuxMonitor);
                    
                    break;
                }
                case UTL_RF_MONITOR_MUX_DETECTOR_TASK:
                case UTL_RF_MONITOR_PORT_TASK:
                default:
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Monitor API not supported by PORTEXP. Try using ReadMuxMonitor() or ReadBrickMonitor()", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            }
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_REGISTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFMUX_PR_REGISTER : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RFMUX_PR_REGISTER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
            if (RFMUX_DRIVER::IsDebugPrintActive())
                RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_TEST_REG::Write()" << std::endl;

			// get reference to struct
			const UTL_RF_REGISTER_STRUCT& st = (const UTL_RF_REGISTER_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RFMUX)
			  return;

			// turn on SBC Clock
			//SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            
            RFMUX_BRICK* brk = RFMUX_HARDWARE::get().GetBrick();
            
			// check task
			switch(st.Task) {
				// brick write
            case UTL_RF_REGISTER_BRICK_WRITE_TASK: {
                if (brk) {
                    reg.setRegisterBus(brk->getConfigMod().getRegBus());
                    reg.write(st.Address, st.Value);
                }
                break;
            }
				// brick read
            case UTL_RF_REGISTER_BRICK_READ_TASK: {
                if (brk) {
                    reg.setRegisterBus(brk->getConfigMod().getRegBus());
                    if (!reg.isSimMode()) st.Value = reg.read(st.Address);
                }
                else st.Value = 0;
                break;
            }
				// mux module write
            case UTL_RF_REGISTER_MUX_WRITE_TASK: {
                RFMUX_MODULE *mod = brk->GetModule(st.Module);
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    reg.write(st.Address, st.Value);
                }
                break;
            }

				// mux module read
            case UTL_RF_REGISTER_MUX_READ_TASK: {
                RFMUX_MODULE *mod = brk->GetModule(st.Module);
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    if (!reg.isSimMode()) st.Value = reg.read(st.Address);
                }
                else st.Value = 0;
                break;
            }

				// port module write
            case UTL_RF_REGISTER_PORT_WRITE_TASK: {
                RFMUX_MODULE *mod = brk->GetModule(st.Module);
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    reg.write(st.Address, st.Value);
                }
                break;
            }

				// port module read
            case UTL_RF_REGISTER_PORT_READ_TASK: {
                RFMUX_MODULE *mod = brk->GetModule(st.Module);
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    if (!reg.isSimMode()) st.Value = reg.read(st.Address);
                }
                else st.Value = 0;
                break;
            }

				// module write
            case UTL_RF_REGISTER_MODULE_WRITE_TASK: {
                RFMUX_MODULE *mod = brk->GetModule(st.Module);
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    reg.write(st.Address, st.Value);
                }
                break;
            }

				// module read
            case UTL_RF_REGISTER_MODULE_READ_TASK: {
                RFMUX_MODULE *mod = brk->GetModule(st.Module);
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    if (!reg.isSimMode()) st.Value = reg.read(st.Address);
                }
                else st.Value = 0;
                break;
            }

				// invalid task
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_REVISION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RFMUX_PR_REVISION : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RFMUX_PR_REVISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
            if (RFMUX_DRIVER::IsDebugPrintActive())
                RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_REVISION::Write()" << std::endl;

			// get reference to struct
			const UTL_RF_REVISION_STRUCT& st = (const UTL_RF_REVISION_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RFMUX)
			  return;

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// check task
			switch(st.Task)
			{
				// brick revision
                case UTL_RF_REVISION_BRICK_TASK: {
                    RFMUX_BRICK *brk = RFMUX_HARDWARE::get().GetBrick();
					st.Revision =  brk && !hwc.isSimMode() ? brk->readRevision(hwc) : 0;
					break;
                }
				// mux module revision
				case UTL_RF_REVISION_MUX_TASK: 
				case UTL_RF_REVISION_MODULE_TASK:
				{
                    RFMUX_MODULE *mod = RFMUX_HARDWARE::get().GetModule(st.Module);
                    st.Revision =  mod && !hwc.isSimMode() ? mod->readRevision(hwc) : 0;
					break;
                }

				// brick revision
                case UTL_RF_REVISION_DUMP_TASK: {
                    RFMUX_BRICK *brk = RFMUX_HARDWARE::get().GetBrick();
					if (brk) 
                        brk->dump(hwc, std::cout);
					break;
                }

				// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Revision task- API likely not implemented by PORTEXP", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_DRIVER::RegisterDiagProperties()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_DRIVER::RegisterDiagProperties()
{
    // debug
    if (IsDebugPrintActive())
        GetDebugLog() << "RFMUX_DRIVER::RegisterDiagProperties()" << std::endl;

	// register properties
	UTL_PROPERTY_DESCRIPTION mode = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE);

	RegisterProperty (new UTL_RFMUX_PR_MUX_SETUP             (UTL_RF_PR_MUX_SETUP,              mode));
	RegisterProperty (new UTL_RFMUX_PR_CONFIGURATION         (UTL_RF_PR_CONFIGURATION,          mode));
    RegisterProperty (new UTL_RFMUX_PR_MONITOR               (UTL_RF_PR_MONITOR,                mode));
    RegisterProperty (new UTL_RFMUX_PR_REVISION              (UTL_RF_PR_REVISION,               mode));
    RegisterProperty (new UTL_RFMUX_PR_REGISTER              (UTL_RF_PR_REGISTER,               mode));
}
