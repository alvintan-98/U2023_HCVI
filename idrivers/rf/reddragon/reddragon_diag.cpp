/*************************************************************************\
* (c) Copyright 2019-2023 Cohu Inc.                                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// inspired from /vobs/idrivers/rf/raven/raven_diag.cpp@@/main/UTL_integration/U1909_RF_integration/U1909_5G_integration/2}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_diag.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "reddragon.h"
#include "reddragon_driver.h"
#include "reddragon_background.h"
#include "include/dev/UTLRFDiagSupport.h"

#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE REDDRAGON
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace REDDRAGON {
  RF_SYSTEM _system = RF_SYSTEM_REDDRAGON;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace REDDRAGON;
using namespace RFS;
using namespace LTXC;

namespace {
  // temporarely enable SBC Clock, disable guaranteed since it's called in dtor
  class SBCClock : public RFSystem::BrickClockContext {
  public:
    SBCClock(bool isKeepEnabledAtDisable = true) : 
        RFSystem::BrickClockContext(Core::HWContext::getCurrentThreadHWContext(), *REDDRAGONHW),
        isKeepEnabledAtDisable(isKeepEnabledAtDisable) { // SBC Clock is enabled on creation.
    }

    ~SBCClock() { // turn off SBC Clock on destruction.
        setKeepEnabledUponExit(isKeepEnabledAtDisable);
    }

    void setKeepEnabledAtDisable(bool isKeepEnabled) { isKeepEnabledAtDisable = isKeepEnabled; }

  private:
    bool isKeepEnabledAtDisable;
  };

  // copied from RF32_HARDWARE. REDDRAGON has same config as RF32
  // brick and module specify the MUX/DM to control
  // mode specifies the input connection mode of the MUX/DM
  // returns true if mux input configuration is valid
  bool GetMuxInputValid(RF_BRICK brick, RF_MODULE module, RF_MUX_MODE mode) {
    // check for system brick only
    if (brick < RF_BRICK_1 || brick > RF_BRICK_2 ||
        module < RF_MODULE_1 || module > RF_MODULE_3)
      return false;
    unsigned short const NumBricks(REDDRAGONHW->GetNumBricks());
    unsigned short const NumGenerators(REDDRAGONHW->GetNumGenerators());
    // lo always present
    // bm inpA otrb inpB
    // 1   lo   na   na
    // 11 g1/2  na   na
    // 12 g1/2  na  g3/4
    // 22 g1/2  ob   om
    // check for each mode
    switch (mode) {
    case RF_MUX_INPUT_A:
      return (!(NumGenerators == 1 && ((NumBricks == 2 && brick == RF_BRICK_2 && module == RF_MODULE_1) || (brick == RF_BRICK_1 && module == RF_MODULE_2))));

    case RF_MUX_INPUT_B:
      return (NumGenerators > 1 && (module == RF_MODULE_1 || (module == RF_MODULE_3 && !REDDRAGONHW->GetLOGenerator())));

    case RF_MUX_2TONE:
      return module == RF_MODULE_1 && NumGenerators >= 2;

    case RF_MUX_OTHER_BRICK:
      return (NumBricks == 2 && module == RF_MODULE_1 && ((brick == RF_BRICK_1 && NumGenerators == 3) || (brick == RF_BRICK_2 && NumGenerators == 2) || (brick == RF_BRICK_1 && NumGenerators == 1)));

    case RF_MUX_LO_MUX: // no lomux input
      return !REDDRAGONHW->GetLOGenerator() && module != RF_MODULE_3;

    case RF_MUX_OTHER_MUX:
      return module == RF_MODULE_2 && NumGenerators >= 2;

    case RF_MUX_ISOLATED:
    case RF_MUX_HMM:
    case RF_MUX_TERM:
    default:
      break;
    }
    return false;
  }

  // returns the full path total gain based on frequency, gain stage and dsas
  double GetGain(double frequency, double mux_dsa_in, bool mux_gain) {
    return -mux_dsa_in + (mux_gain ? 5.1 : -10.2) - (frequency / 8.5e9 * 12.0);
  }

  // returns the gain based on the given input and frequency
  double GetGain(double frequency, RF_MUX_MODE mode) {
    // calculate discrete components gain
    double const PE42552(frequency / 8.5e9 * -0.1 + -0.5);
    double gain(PE42552);              // in any case 1 switch is used
    if (mode == RF_MUX_OTHER_BRICK)    // next brick (another switch)
      gain += PE42552;
    else if (mode == RF_MUX_OTHER_MUX) // LO mux (another 2 switches) TODO bug from RF32: same case as next one
      gain += 2.0 * PE42552;
    else if (mode == RF_MUX_OTHER_MUX) // 2nd tone send (another 3 switches)
      gain += 3.0 * PE42552;
    return gain;
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_CONFIGURATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns various configuration parameters
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_CONFIGURATION : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_CONFIGURATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_CONFIGURATION::Write()");

			// get reference to struct
			const UTL_RF_CONFIGURATION_STRUCT& st = (const UTL_RF_CONFIGURATION_STRUCT&)value;

      // process system task first
      if (st.Task == UTL_RF_CONFIGURATION_SYSTEM_TASK)
        _system = (RF_SYSTEM)((int)(st.UnsignedValue));
        			
			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// check task
			switch(st.Task)
			{
				// rf system
				case UTL_RF_CONFIGURATION_SYSTEM_TASK:
				  break;

				// # of bricks - RedDragon supports 1 and 2 bricks
				case UTL_RF_CONFIGURATION_BRICKS_TASK:
					st.UnsignedValue = REDDRAGONHW->GetNumBricks();
					break;

                // # of modules - should always be 7 with full Reddragon Brick
                case UTL_RF_CONFIGURATION_MODULES_TASK:
                {
                    RF_BRICK brickSelected = (RF_BRICK)((int)st.UnsignedValue);
                    st.UnsignedValue = 0; // return 0 for all invalid cases
                    if (brickSelected >= 1 && brickSelected <= 4) //RF_BRICK_1 to RF_BRICK_4 valid brick values for RF
                    {
                        REDDRAGON_RFBRICK *pReddragonBrick = REDDRAGONHW->GetBrick(brickSelected);

                        if (pReddragonBrick)
                            st.UnsignedValue = pReddragonBrick->numMsbModules(); 
                    }
                    break;
                }
				// # of generators - RedDragon supports 1 and 2 generators per brick
				case UTL_RF_CONFIGURATION_GENERATORS_TASK:
					st.UnsignedValue = REDDRAGONHW->GetNumGenerators();
					break;

				// # of generators options
				case UTL_RF_CONFIGURATION_GENERATOR_OPTIONS_TASK:
					st.UnsignedValue = (REDDRAGONHW->GetNumGenerators() == 1) ? 1 : 2;
					break;

				// get LO Generator
				case UTL_RF_CONFIGURATION_LO_GENERATORS_TASK:
					st.UnsignedValue = (!REDDRAGONHW->GetLOGenerator()) ? 0 : 1;
					break;

				// # of digitizers
				case UTL_RF_CONFIGURATION_DIGS_TASK:
					st.UnsignedValue = REDDRAGONHW->GetNumDIGs();
					break;

				// # of awgs
				case UTL_RF_CONFIGURATION_AWGS_TASK:
					st.UnsignedValue = REDDRAGONHW->GetNumAWGs();
					break;

				// slot number of brick
				case UTL_RF_CONFIGURATION_BRICK_SLOT: {
					REDDRAGON_RFBRICK *pReddragonBrick(REDDRAGONHW->GetBrick((RF_BRICK)((int)(st.UnsignedValue))));
					st.UnsignedValue = (!pReddragonBrick) ? -1 : pReddragonBrick->getConfigMod().getInstrInfo().getSlotId();
					break;
				}

				// slot number of awg
				case UTL_RF_CONFIGURATION_AWG_SLOT_TASK:
					*(st.IntValue) = REDDRAGONHW->GetAWGSlot((RF_GENERATOR)(int)st.UnsignedValue);
					break;

				// slot number of dig
				case UTL_RF_CONFIGURATION_DIG_SLOT_TASK:
					st.UnsignedValue = REDDRAGONHW->GetDIGSlot((int)st.UnsignedValue);
					break;

				// mux type TODO remove task to become invalid
				case UTL_RF_CONFIGURATION_MUX_TYPE_TASK:
					break;

				case UTL_RF_CONFIGURATION_BRICK_NUM_TASK:
				  st.UnsignedValue = REDDRAGON_BRICK_PORT((RF_PORT)(*st.IntValue));
				  break;

				case UTL_RF_CONFIGURATION_MODULE_NUM_TASK:
				  st.UnsignedValue = REDDRAGON_PORT_MOD((RF_PORT)(*st.IntValue));
				  break;

				case UTL_RF_CONFIGURATION_PORT_OF_PORT_MODULE_NUM_TASK:
				  st.UnsignedValue = REDDRAGON_PORT_MOD_PORT((RF_PORT)(*st.IntValue));
				  break;
				  
				case UTL_RF_CONFIGURATION_MAX_GENERATOR_FREQ_SUPPORTED:
					// Store the frequency in MHz so we can use the unsigned int
					st.UnsignedValue = static_cast<unsigned int>(static_cast<int>(REDDRAGONHW->GetMaxGenFrequency()/1e6));
                  break;
                case UTL_RF_CONFIGURATION_MAX_MEASURE_FREQ_SUPPORTED:
					// Store the frequency in MHz so we can use the unsigned int
					st.UnsignedValue = static_cast<unsigned int>(static_cast<int>(REDDRAGONHW->GetMaxMeasureFrequency()/1e6));
                  break;
                case UTL_RF_CONFIGURATION_RF_SYSTEM_VERSION_TASK:
                    st.UnsignedValue = REDDRAGON_SUPPORT::GetRDVersion();  
                  break;
				// invalid task
			  default:
				  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_GENERATOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns various generators parameters
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_GENERATOR : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_GENERATOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_GENERATOR::Write()");

			// get reference to struct
			const UTL_RF_GENERATOR_STRUCT& st = (const UTL_RF_GENERATOR_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

                        auto gen = REDDRAGONHW->GetGenerator(st.Generator);
                        RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
			if (!rfsGen)
				return;

            BackGroundMgr::get().waitForGenBusy(st.Generator);
			// check task
			switch(st.Task)
			{
				// command
				case UTL_RF_GENERATOR_SEND_COMMAND_TASK:
					{
						if (st.Command != UTL_VOID)
						{
							unsigned short parameters = 0;
							double* data = NULL, *dummy;
							if (st.Parameters != UTL_VOID)
							{
								parameters = st.Parameters.GetSize();
								FloatS1DRef ref = st.Parameters;
								ref.GetPointers(data, dummy);
							}
							rfsGen->SendCommand((RFS::COMMAND)(int)st.Command, parameters >= 1 ? data[0] : -1e-20, parameters == 2 ? data[1] : -1e-20);
						}
						else
						{
							std::string command = (const char*)(st.Response);
							rfsGen->SendCommand(command);
						}
					}
					break;

				// response
				case UTL_RF_GENERATOR_READ_RESPONSE_TASK:
					st.Response = rfsGen->ReadResponse().c_str();
					break;

				// min frequency
				case UTL_RF_GENERATOR_MIN_FREQUENCY_TASK:
					st.Limit = rfsGen->GetMinFrequency();
					break;

				// max frequency
				case UTL_RF_GENERATOR_MAX_FREQUENCY_TASK:
					st.Limit = rfsGen->GetMaxFrequency();
					break;

				// min level
				case UTL_RF_GENERATOR_MIN_LEVEL_TASK:
					st.Limit = rfsGen->GetMinLevel();
					break;

				// max level
				case UTL_RF_GENERATOR_MAX_LEVEL_TASK:
					st.Limit = rfsGen->GetMaxLevel();
					break;

				// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_REVISION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_REVISION : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_REVISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_REVISION::Write()");

			// get reference to struct
			const UTL_RF_REVISION_STRUCT& st = (const UTL_RF_REVISION_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// check task
			switch(st.Task)
			{
				// brick revision
                case UTL_RF_REVISION_BRICK_TASK: {
                    REDDRAGON_RFBRICK *brk(REDDRAGONHW->GetBrick(st.Brick));
					st.Revision =  brk && !hwc.isSimMode() ? brk->readRevision(hwc) : 0;
					break;
                }
				// mux module revision
				case UTL_RF_REVISION_MUX_TASK: {
                    REDDRAGON_MODULE *mod = REDDRAGONHW->GetMuxModule(st.Brick, st.Module);
                    st.Revision =  mod && !hwc.isSimMode() ? mod->readRevision(hwc) : 0;
					break;
                }
                // port module revision
                case UTL_RF_REVISION_PORT_TASK: {
                    REDDRAGON_MODULE *mod = REDDRAGONHW->GetPortModule(st.Brick, st.Module);
                    st.Revision =  mod && !hwc.isSimMode() ? mod->readRevision(hwc) : 0;
					break;
                }
				// module revision
                case UTL_RF_REVISION_MODULE_TASK: {
                    REDDRAGON_MODULE *mod = REDDRAGONHW->GetModule(st.Brick, st.Module);
                    st.Revision =  mod && !hwc.isSimMode() ? mod->readRevision(hwc) : 0;
					break;
                }
				// probe modules
				case UTL_RF_REVISION_PROBE_TASK:
					st.Brick = REDDRAGONHW->ProbeTestModule();
					break;

				// brick revision
                case UTL_RF_REVISION_DUMP_TASK: {
                    REDDRAGON_RFBRICK *brk(REDDRAGONHW->GetBrick(st.Brick));
					if (brk) 
                        brk->dump(hwc, std::cout);
					break;
                }

				// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_REGISTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_REGISTER : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_REGISTER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_TEST_REG::Write()");

			// get reference to struct
			const UTL_RF_REGISTER_STRUCT& st = (const UTL_RF_REGISTER_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            
			// check task
			switch(st.Task) {
				// brick write
            case UTL_RF_REGISTER_BRICK_WRITE_TASK: {
                REDDRAGON_RFBRICK *brk(REDDRAGONHW->GetBrick(st.Brick));
                if (brk) {
                    reg.setRegisterBus(brk->getConfigMod().getRegBus());
                    reg.write(st.Address, st.Value);
                }
                break;
            }

				// brick read
            case UTL_RF_REGISTER_BRICK_READ_TASK: {
                REDDRAGON_RFBRICK *brk(REDDRAGONHW->GetBrick(st.Brick));
                if (brk) {
                    reg.setRegisterBus(brk->getConfigMod().getRegBus());
                    if (!reg.isSimMode()) st.Value = reg.read(st.Address);
                }
                else st.Value = 0;
                break;
            }
				// mux module write
            case UTL_RF_REGISTER_MUX_WRITE_TASK: {
                REDDRAGON_MODULE *mod = REDDRAGONHW->GetMuxModule(st.Brick, st.Module);
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    reg.write(st.Address, st.Value);
                }
                break;
            }

				// mux module read
            case UTL_RF_REGISTER_MUX_READ_TASK: {
                REDDRAGON_MODULE *mod = REDDRAGONHW->GetMuxModule(st.Brick, st.Module);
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
                REDDRAGON_MODULE *mod = REDDRAGONHW->GetPortModule(st.Brick, st.Module);
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    reg.write(st.Address, st.Value);
                }
                break;
            }

				// port module read
            case UTL_RF_REGISTER_PORT_READ_TASK: {
                REDDRAGON_MODULE *mod = REDDRAGONHW->GetPortModule(st.Brick, st.Module);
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
                REDDRAGON_MODULE *mod(REDDRAGONHW->GetModule(st.Brick, st.Module));
                if (mod) {
                    reg.setRegisterBus(mod->getConfigMod().getRegisterBus());
                    reg.setOffs(mod->getConfigMod().getRegOffset());
                    reg.write(st.Address, st.Value);
                }
                break;
            }

				// module read
            case UTL_RF_REGISTER_MODULE_READ_TASK: {
                REDDRAGON_MODULE *mod(REDDRAGONHW->GetModule(st.Brick, st.Module));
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
// UTL_REDDRAGON_PR_MONITOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_MONITOR : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_MONITOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MONITOR::Write()");

			// get reference to struct
			const UTL_RF_MONITOR_STRUCT& st = (const UTL_RF_MONITOR_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			SBCClock sbcClock; // turn off in destructor

			// check task
			st.Result = -200.0;
			switch(st.Task) { 
            case UTL_RF_MONITOR_BRICK_TASK: {
                REDDRAGON_RFBRICK *brk(REDDRAGONHW->GetBrick(st.Brick));
                if (brk)
                    st.Result = brk->readMonitor(hwc, st.BrickMonitor);
                break;
            }

            case UTL_RF_MONITOR_MUX_TASK: {
                REDDRAGON_MUX_MODULE *mux = REDDRAGONHW->GetMuxModule(st.Brick, st.Module);
                if (mux)
                    st.Result = mux->readMonitor(hwc, st.MuxMonitor);
                break;
            }

            case UTL_RF_MONITOR_MUX_DETECTOR_TASK: {
                // check for valid input
                if (!GetMuxInputValid(st.Brick, st.Module, st.MuxMode)) {
                    // std::cout << "UTL_RF_MONITOR_MUX_DETECTOR_TASK InvalidInput: st.Brick " << st.Brick << ", st.Module " << st.Module << ", st.MuxMode " << st.MuxMode << std::endl;
                    // break; << if it breaks here the result is 200
                }

                // define detector's brick #
                RF_BRICK brick((st.MuxMode == RF_MUX_OTHER_BRICK) ? REDDRAGON_OTHER_BRICK(st.Brick) : static_cast<RF_BRICK>(st.Brick));

                // determine detector's mux module #
                RF_MODULE module((st.MuxMode != RF_MUX_INPUT_A && st.MuxMode != RF_MUX_INPUT_B)
                                 ? ((st.MuxMode == RF_MUX_LO_MUX) ? RF_MODULE_3 : REDDRAGON_OTHER_MUX(st.Module))
                                 : static_cast<RF_MODULE>(st.Module));

                // determine detector
                RF_MUX_MONITOR detector(((st.Module == 1 && (st.MuxMode == RF_MUX_INPUT_B || st.MuxMode == RF_MUX_LO_MUX)) ||
                                         (st.Module == 2 &&  st.MuxMode == RF_MUX_OTHER_MUX))
                                        ? RF_MUX_DETECTOR_2 : RF_MUX_DETECTOR_1);
                // read detector
                REDDRAGON_MUX_MODULE *mux = REDDRAGONHW->GetMuxModule(brick, module);
                if (mux)
                    st.Result = mux->readMonitor(hwc, detector);
                break;
            }

				// port module monitors
            case UTL_RF_MONITOR_PORT_TASK: {
                REDDRAGON_PORT_MODULE *port = REDDRAGONHW->GetPortModule(st.Brick, st.Module);
                if (port)
                    st.Result = port->readMonitor(hwc, st.PortMonitor);
                break;
            }

            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_IF_MATRIX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_IF_MATRIX : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_IF_MATRIX(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_IF_MATRIX::Write()");

			// get reference to struct
			const UTL_RF_IF_MATRIX_STRUCT& st = (const UTL_RF_IF_MATRIX_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// get pointer to brick object
			REDDRAGON_RFBRICK* brick = REDDRAGONHW->GetBrick(st.Brick);
			if (!brick)
				return;
				
			// check task
			switch(st.Task)
			{
				case UTL_RF_IF_MATRIX_TASK:
				case UTL_RF_IF_MATRIX_INPUT_TASK:
				case UTL_RF_IF_MATRIX_CONNECT_TASK:
				case UTL_RF_IF_MATRIX_GAIN_TASK:
				case UTL_RF_IF_MATRIX_OUTPUT_TASK:
				case UTL_RF_IF_MATRIX_DISCONNECT_TASK:
				case UTL_RF_IF_MATRIX_GET_OUTPUT_TASK:
				case UTL_RF_IF_MATRIX_GET_GAIN_TASK:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Not supported by RedDragon", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_MUX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_SOURCE_MUX : public UTL_PROPERTY_STRUCT
{
public:

  // constructor
  UTL_REDDRAGON_PR_SOURCE_MUX(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description) 
  {
  }

  // write
  void Write(const UTL_GENERIC_STRUCT& value)
  {
    // get reference to struct
    const UTL_RF_SOURCE_MUX_STRUCT& st = (const UTL_RF_SOURCE_MUX_STRUCT&)value;

    if (REDDRAGONDebugActive)
      REDDRAGON_DEBUG("UTL_REDDRAGON_PR_SOURCE_MUX::Write() B%dM%d Mode=%d", (unsigned)st.Brick, (unsigned)st.Module, (unsigned)st.Mode);

    // check system
    if (_system != RF_SYSTEM_REDDRAGON)
      return;

    // turn on SBC Clock
    SBCClock sbcClock; // turn off in destructor
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // check task
    switch(st.Task) {
    case UTL_RF_SOURCE_MUX_TASK: { // source task
      // check for valid input mode
      st.Valid = GetMuxInputValid(st.Brick, st.Module, st.Mode);
      if (!st.Valid)
      {
          //std::cout << "UTL_REDDRAGON_PR_SOURCE_MUX::Write() InvalidInput: st.Brick " << st.Brick << ", st.Module " << st.Module << ", st.Mode " << st.Mode << std::endl;
          return;
      }

      // st.Brick and st.Module specify the MUX/DM to control
      // st.Mode specifies the input connection mode of the MUX/DM
      // generator is the gen id seen on the input of the MUX/DM (RF_GENERATOR_NONE if none) (could be via multiple MUX/DM)
      // brick_generator is the brick the gen is connected to via cable
      RF_GENERATOR generator = REDDRAGONHW->GetGeneratorMux(st.Brick, st.Module, st.Mode);
      RF_BRICK brick_generator((generator == RF_GENERATOR_5) ? static_cast<RF_BRICK>(st.Brick) : REDDRAGON_BRICK_GEN(generator));
      // set the input switches of the MUX/DM to control
      REDDRAGON_MUX_MODULE *mux = REDDRAGONHW->GetMuxModule(st.Brick, st.Module);
            
      //TODO: Modified SetInput to behave as before now that inputDSA defaults to RF_DSA_IGNORE instead of 0.0
      // ( from SetInput(RF_MUX_INPUT_B) to SetInput(RF_MUX_INPUT_B, 0.0) )
      // is this the intended behavior?
            
      if (mux)
          mux->setInput(hwc, st.Mode, 0.0);
      
      mux = REDDRAGONHW->GetMuxModule(brick_generator, RF_MODULE_1);
      if (brick_generator != st.Brick && mux)
        // gen is on other brick: on that brick, select path gen to other brick which is cabled to inputA of MUX/DM B
          mux->setInput(hwc, RF_MUX_OTHER_BRICK, 0.0);

      mux = REDDRAGONHW->GetMuxModule(st.Brick, RF_MODULE_2);
      if (st.Mode == RF_MUX_INPUT_B && mux)
        // gen is seen on inputA of MUX/DM B: select path inputA of MUX/DM B to other mux which is cabled to other mux of MUX/DM A
          mux->setInput(hwc, RF_MUX_OTHER_MUX, 0.0);

      mux = REDDRAGONHW->GetMuxModule(st.Brick, RF_MODULE_1);
      if (st.Mode == RF_MUX_OTHER_MUX && mux)
          mux->setInput(hwc, RF_MUX_INPUT_B, 0.0);

      // calculate gain
      double gain = GetGain(st.Frequency[0], st.Mode);
      if (brick_generator != st.Brick)
        gain += GetGain(st.Frequency[0], RF_MUX_OTHER_BRICK);
      if (st.Mode == RF_MUX_INPUT_B)
        gain += GetGain(st.Frequency[0], RF_MUX_OTHER_MUX);
      if (st.Mode == RF_MUX_OTHER_MUX)
        gain += GetGain(st.Frequency[0], RF_MUX_INPUT_B);

      // setup generator
      auto gen = REDDRAGONHW->GetGenerator(generator);
      RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
      if (rfsGen) {
        BackGroundMgr::get().waitForGenBusy(generator);
        rfsGen->SetFrequencyAndLevel(st.Frequency[0], st.Level[0] - gain);
      }

      if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "BRICK_GEN=%d GEN=%d GAIN=%f LEVEL=%f\n", brick_generator, generator, gain, st.Level[0] - gain);
      break;
    }

    case UTL_RF_SOURCE_MUX_2TONE_TASK: // source 2 tones task
      break;

    case UTL_RF_SOURCE_MUX_GENERATOR_ID_TASK: // generator id task
      st.Generator = REDDRAGONHW->GetGeneratorMux(st.Brick, st.Module, st.Mode);
      break;

    default:
      break;
    }
  }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_PORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_SOURCE_PORT: public UTL_PROPERTY_STRUCT
{
public:

    // constructor
    UTL_REDDRAGON_PR_SOURCE_PORT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT(property_id, description)
    {
    }

    // write
    void Write(const UTL_GENERIC_STRUCT& value)
    {
        // debug
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG("UTL_REDDRAGON_PR_SOURCE_PORT::Write()");

        // get reference to struct
        const UTL_RF_SOURCE_PORT_STRUCT& st = (const UTL_RF_SOURCE_PORT_STRUCT&) value;

        // check system
        if (_system != RF_SYSTEM_REDDRAGON or (int) st.Brick < 1 or (int) st.Brick > REDDRAGONHW->GetNumBricks() or (int) st.Module < 1 or (int) st.Module > 4)
        {
            st.Valid = false;
            return;
        }

        // turn on SBC Clock
        SBCClock sbcClock; // turn off in destructor
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

        // determine first port based on brick and port module #s
        RF_PORT portId = REDDRAGON_FIRST_PORT(st.Brick, st.Module);

        // copied from RF32
        RF_MODULE muxId = (st.Mode == RF_PORT_SRC_MODE_A) ? RF_MODULE_1 : RF_MODULE_2;
        // determine generator based on brick and mux #s (just for mux input A)
        RF_GENERATOR generator(REDDRAGONHW->GetGeneratorMux(st.Brick, muxId, RF_MUX_INPUT_A));

        auto gen = REDDRAGONHW->GetGenerator(generator);
        RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
        if (rfsGen)
        { // valid generator
            RF_BRICK brick_generator = REDDRAGON_BRICK_GEN(generator);

            // setup mux module where generator is directly connected to
            REDDRAGON_MUX_MODULE *mux = REDDRAGONHW->GetMuxModule(st.Brick, muxId);
            if (mux)
				mux->set(hwc, RF_MUX_INPUT_A, 0.0, REDDRAGON_MUX_MOD_PORT(portId), 0.0, false);


            //TODO: Modified SetInput to behave as before now that inputDSA defaults to RF_DSA_IGNORE instead of 0.0
            // from SetInput(RF_MUX_INPUT_B) to SetInput(RF_MUX_INPUT_B, 0.0)
            // is this the intended behavior?     
            if (brick_generator != st.Brick) {
                REDDRAGON_MUX_MODULE *mux1 = REDDRAGONHW->GetMuxModule(brick_generator, RF_MODULE_1);
                if (mux1)
					mux1->setInput(hwc, RF_MUX_OTHER_BRICK, 0.0);
            }
            // calculate generator level (considering cables mux(s) routing)
            double gain(GetGain(st.Frequency, 0.0, true));
            if (brick_generator != st.Brick)
                gain += GetGain(st.Frequency, RF_MUX_OTHER_BRICK);

            // std::cout<< "generator = "<< generator <<", mux = "<< mux << ", frequency = " << st.Frequency << ", level = ("<<st.Level<<",  "<< st.Level - gain<<")" << std::endl;
            // setup generator
            BackGroundMgr::get().waitForGenBusy(generator);
            rfsGen->SetFrequencyAndLevel(st.Frequency, st.Level - gain);

            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_INFO, "MUX=%d GEN=%d GAIN=%f LEVEL=%f\n", mux, generator, gain, (double) st.Level - gain);
        }
        st.Valid = generator;
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_LO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_LO : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_LO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_LO::Write()");

			// get reference to struct
			const UTL_RF_SOURCE_PORT_STRUCT& st = (const UTL_RF_SOURCE_PORT_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// determine first port based on brick and port module #s
			RF_PORT port = REDDRAGON_FIRST_PORT(st.Brick, st.Module);

			// determine generator based on brick and mux #s
			RF_GENERATOR generator = REDDRAGONHW->GetGeneratorMux(st.Brick, RF_MODULE_3, (st.Mode == RF_PORT_SRC_MODE_A) ? RF_MUX_INPUT_A : RF_MUX_INPUT_B);

			// if valid generator
                        auto gen = REDDRAGONHW->GetGenerator(generator);
                        RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
			if (rfsGen)
			{
				// determine brick # wher generator is connected to
				RF_BRICK brick_generator((generator == RF_GENERATOR_5) ? static_cast<RF_BRICK>(st.Brick) : REDDRAGON_BRICK_GEN(generator));

				// setup mux module where generator is directly connected to
				// TODO commented code are copied from RF32, uncommented code are from Raven
				REDDRAGONHW->GetLOMuxModule(st.Brick)->set(hwc, RF_MUX_INPUT_A, 0.0, REDDRAGON_MUX_MOD_PORT(port), 0.0, true/*(st.Frequency <= REDDRAGON_LO_MUX_SWITCH_FREQUENCY_1 || st.Frequency >= REDDRAGON_LO_MUX_SWITCH_FREQUENCY_2)*/);

				// calculate generator level considering cables mux(s) routing
				double gain(GetGain(st.Frequency, 0.0, true));
				if (brick_generator != st.Brick)
					gain += GetGain(st.Frequency, RF_MUX_OTHER_BRICK);

				// setup generator
				double level = st.Level - gain;
                BackGroundMgr::get().waitForGenBusy(generator);
                rfsGen->SetFrequencyAndLevel(st.Frequency, level);

				// debug
				if (REDDRAGONDebugActive)
					REDDRAGON_DEBUG(RF_DEBUG_INFO, "GEN=%d GAIN=%f LEVEL=%f\n", generator, gain, level);
			}

			// return status
			st.Valid = generator;
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_INFO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_MEASURE_INFO : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_MEASURE_INFO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MEASURE_INFO::Write()");

			// get reference to struct
			const UTL_RF_MEASURE_INFO_STRUCT& st = (const UTL_RF_MEASURE_INFO_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// check task
			switch(st.Task)
			{
				case UTL_RF_MEASURE_INFO_MAX_LEVEL_TASK:
					st.Level = REDDRAGON_DATA::GetMeasureMaxLevel(st.Path, st.Frequency, st.UseDetector);
					break;

                case UTL_RF_MEASURE_INFO_SWEPT_FREQ_PLAN_TASK:
                {
                    std::set<double, std::less<double> > m_measureFreqSet;
                    //use arbitrary values for the path arguments so the freq plan knows this is for dcv; the value itself otherwise has no effect when passed in non-zero
                    REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan(UTL_VOID, UTL_VOID, RF_RCV_PATH_6, RF_RCV_PATH_6, UTL_VOID, UTL_VOID, st.Frequency, st.StopFrequency, st.FrequencyStep, m_measureFreqSet, RF_SWEPT_USER_FREQ_GRID);
                    break;
                }
                
				case UTL_RF_MEASURE_INFO_SWEPT_TUNING_WORDS_TASK: // do not implement code to be similar to RF32 at this time because caller (UNUSED_CODE;code commented)REDDRAGONBase::SetTuningWords
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MUX_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_MUX_SETUP : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_MUX_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MUX_SETUP::Write()");

			// get reference to struct
			const UTL_RF_MUX_SETUP_STRUCT& st = (const UTL_RF_MUX_SETUP_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// get pointer to mux module object
			REDDRAGON_MUX_MODULE *mux = REDDRAGONHW->GetMuxModule(st.Brick, st.Module);

			// report error if invalid module
			if (!mux) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mux module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, __FILE__, __LINE__);
				return;
			}

      // check task
      switch(st.Task) {
      case UTL_RF_MUX_SETUP_RESET_TASK:
        mux->reset(hwc, false);
        break;

      case UTL_RF_MUX_SETUP_TASK:
        if (st.Ports != UTL_VOID) {
          bool const *ports, *dummy;
          st.Ports.GetPointers(ports, dummy);
          mux->set(hwc, st.Mode, ports, st.DSAIn, st.DSAOut, st.Gain);
        }
        else
            mux->set(hwc, st.Mode, st.DSAIn, st.Port, st.DSAOut, st.Gain);
        break;

      case UTL_RF_MUX_SETUP_INPUT_TASK:
          mux->setInput(hwc, st.Mode, st.DSAIn);
        break;

      case UTL_RF_MUX_SETUP_OUTPUT_TASK:
        if (st.Ports != UTL_VOID) {
            bool const *ports, *dummy;
            st.Ports.GetPointers(ports, dummy);       
            mux->setOutput(hwc, st.DSAOut, ports, st.Gain);

        }
        else {
            mux->setOutput(hwc, st.DSAOut, st.Port, st.Gain);
        }
        break;

      case UTL_RF_MUX_SETUP_OUTPUT_TERMINATED_TASK:
        if (st.Ports != UTL_VOID) {
            bool const *ports, *dummy;
            st.Ports.GetPointers(ports, dummy);
            mux->resetPort(hwc, ports);
        }
        else
            mux->resetPort(hwc, st.Port);
        break;

      case UTL_RF_MUX_SETUP_INPUT_DSA_TASK:
          mux->setInputDSA(hwc, st.Mode, st.DSAIn);
          break;

      case UTL_RF_MUX_SETUP_GET_INPUT_DSA_TASK:
          st.FloatReadback = mux->getInputDSA(st.Mode);
          break;

      case UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK:
        
          if (st.Port != UTL_VOID)
              mux->setOutputDSA(hwc, st.DSAOut, st.Port);
          else if (st.Ports != UTL_VOID) {
              bool const *ports, *dummy;
              st.Ports.GetPointers(ports, dummy);
              for(int i(0); i < 4; ++i)
                  if (ports[i])
                      mux->setOutputDSA(hwc, st.DSAOut, (UTL::RF_PORT)(RF_PORT_1 + i));
          }
          else {
              double const *dsas_out, *dummy;
              st.DSAsOut.GetPointers(dsas_out, dummy);
              for(int i(0); i < 4; ++i)
                  mux->setOutputDSA(hwc, dsas_out[i], (UTL::RF_PORT)(RF_PORT_1 + i));
          }
        
        break;

      case UTL_RF_MUX_SETUP_GET_OUTPUT_DSA_TASK:
          st.FloatReadback = mux->getOutputDSA(st.Port);
        break;

      case UTL_RF_MUX_SETUP_DUMP_TASK:
        mux->dump(hwc, std::cout);
        break;

      default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
        break;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_PORT_SETUP_SRC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_PORT_SETUP_SRC : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_PORT_SETUP_SRC(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_PORT_SETUP_SRC::Write()");

			// get reference to struct
			const UTL_RF_PORT_SETUP_SRC_STRUCT& st = (const UTL_RF_PORT_SETUP_SRC_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// get pointer to port module
			REDDRAGON_PORT_MODULE* port = REDDRAGONHW->GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}


			RF_PORT_SRC_GAIN const srcInGain((st.Noise) ? RF_PORT_SRC_NOISE :
                                             (st.Gain) ? RF_PORT_SRC_GAIN_ON : RF_PORT_SRC_GAIN_OFF);

			// check task
			switch(st.Task) {
				case UTL_RF_PORT_SETUP_SRC_RESET_TASK:
					port->reset(hwc, false);
					break;

				case UTL_RF_PORT_SETUP_SRC_TASK:
					port->setSrcIn(hwc, st.Mode, st.DSAIn, srcInGain);
					port->setSrcOut(hwc, st.Port, st.DSAOut);
					break;

				case UTL_RF_PORT_SETUP_SRC_INPUT_TASK:
					port->setSrcIn(hwc, st.Mode, st.DSAIn, srcInGain);
					break;

                case UTL_RF_PORT_SETUP_SRC_NOISE_TASK:
                    port->setPortForNoise(hwc, st.Port, 0.0, st.Noise, RF_PORT_RCV_MODE_SOURCE);
					break;

				case UTL_RF_PORT_SETUP_SRC_OUTPUT_TASK:
					port->setSrcOut(hwc, st.Port, st.DSAOut);
					break;

				case UTL_RF_PORT_SETUP_SRC_INPUT_DSA_TASK:
					port->setPortInputDSA(hwc, st.Mode, st.DSAIn);
					break;

				case UTL_RF_PORT_SETUP_SRC_OUTPUT_DSA_TASK:
					port->setPortOutputDSA(hwc, st.Port, st.DSAOut);
					break;

				case UTL_RF_PORT_SETUP_SRC_DUMP_TASK:
                    port->dump(hwc, std::cout);
					break;

				case UTL_RF_PORT_SETUP_SRC_GET_INPUT_DSA_TASK: {
                    int which(st.Mode+4);    // Inputs A and B are DSA Indices 5 and 6
					st.FloatReadback = port->GetDSA(which);
					break;
                }
				case UTL_RF_PORT_SETUP_SRC_GET_OUTPUT_DSA_TASK: {
                    int which(st.Port);   // Ports 1-4 are DSAs 1-4
                    st.FloatReadback = port->GetDSA(which);
					break;
                }
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_PORT_SETUP_RCV
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_PORT_SETUP_RCV : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_PORT_SETUP_RCV(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_PORT_SETUP_RCV::Write()");

			// get reference to struct
			const UTL_RF_PORT_SETUP_RCV_STRUCT& st = (const UTL_RF_PORT_SETUP_RCV_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// get pointer to port module object
			REDDRAGON_PORT_MODULE* port = REDDRAGONHW->GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}

			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_SETUP_RCV_RESET_TASK:
					port->reset(hwc, false);
					break;

				case UTL_RF_PORT_SETUP_RCV_TASK:
					//DSAIn = Vector DSA, DSA = IF DSA, if Gain = true, set it to 2 (which = RF_GAIN_ON), otherwise set it to 1 (RF_GAIN_OFF)
					port->setPortForMeas(hwc, st.Port, st.Mode, st.DSAIn, (RF_PORT_GAIN)(((int)st.Gain1) + 1), st.DSAVector,
                                         (st.Gain2 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF), st.Discriminator,
                                         st.Diplexer, st.DSA, st.Filter);
					
					if (st.LOTerminated != UTL_VOID)
						port->terminateLO(hwc, st.LOTerminated/*, st.LOLowFrequency*/);
					break;

				case UTL_RF_PORT_SETUP_RCV_INPUT_TASK:
					port->setRcvIn(hwc, st.Mode, st.Port, st.DSAIn, st.DSAVector, (RF_PORT_GAIN)(((int)st.Gain1) + 1));
					break;

				case UTL_RF_PORT_SETUP_RCV_RF_TASK:
					port->setRcvRF(hwc, st.Gain2 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF, st.Discriminator);
					if (st.LOTerminated != UTL_VOID/* && st.LOLowFrequency != UTL_VOID*/)
						port->terminateLO(hwc, st.LOTerminated/*, st.LOLowFrequency*/);
					break;

				case UTL_RF_PORT_SETUP_RCV_DISCRIMINATOR_TASK:
					port->setRcvRF(hwc, (RF_PORT_GAIN) -1, st.Discriminator);
					break;

				case UTL_RF_PORT_SETUP_RCV_IF_TASK:
					port->setRcvIF(hwc, st.Diplexer, st.DSA, st.Filter);
					break;

				case UTL_RF_PORT_SETUP_RCV_GET_IF_DSA_TASK: {
					st.FloatReadback = port->GetDSA(RD_DSA_7);
					break;
                }
				case UTL_RF_PORT_SETUP_RCV_VECTOR_DSA_TASK:
					port->setPortVectorDSA(hwc, (RF_PORT)st.Port, st.DSAVector);
					break;
				case UTL_RF_PORT_SETUP_RCV_GET_VECTOR_DSA_TASK: {
                    // Ports 1-4 map to DSAs 8-11, but not in order
                    //                  1   2  3   4
                    int portRemap[] = { 8, 11, 9, 10 };
                    int which(portRemap[st.Port-1]);
					st.FloatReadback = port->GetDSA(which);
					break;
                }
				case UTL_RF_PORT_SETUP_RCV_OUTPUT_DSA_TASK: // TODO dead code api never called except by raven, remove?
					port->setPortOutputDSA(hwc, (RF_PORT)st.Port, st.DSA);
					break;

				case UTL_RF_PORT_SETUP_RCV_DUMP_TASK:
                    port->dump(hwc, std::cout);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
			sbcClock.setKeepEnabledAtDisable(false);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_PORT_DISCRIMINATOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set the port module discriminator
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_PORT_DISCRIMINATOR : public UTL_PROPERTY_ENUM_PM1D<RF_PORT_DISCRIMINATOR>
{
public:
  // constructor
  UTL_REDDRAGON_PR_PORT_DISCRIMINATOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_PORT_DISCRIMINATOR>(property_id, description, maxChannels, RF_PORT_DISCRIMINATOR_BYPASS) {
  }

  // write
  void Write(utl_IPinML const &pins, RFPortDiscriminatorM1D const &value) {
    // check system
    if (_system != RF_SYSTEM_REDDRAGON)
      return;	

    // turn on SBC Clock
    SBCClock sbcClock; // turn off in destructor
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    RFPortDiscriminatorS discriminator = value.GetScalarValue();
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
        REDDRAGON_PORT_MODULE* port = REDDRAGONHW->GetPortModule((RF_PORT)(*pinItr).GetBoardChannel());
        if (port)
            port->setRcvRF(hwc, (RF_PORT_GAIN) -1, discriminator);
    }
  }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MODULE_FLASH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_MODULE_FLASH : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_MODULE_FLASH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MODULE_FLASH::Write()");

			// get reference to struct
			const UTL_RF_MODULE_FLASH_STRUCT& st = (const UTL_RF_MODULE_FLASH_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// get pointer to module object
			REDDRAGON_MODULE* module = REDDRAGONHW->GetModule(st.Brick, st.Module);
			// report error if invalid module
			if (!module)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Eeprom &flashMem(module->getConfigMod().getFlashMem());
            if (!flashMem.getSize()) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FlashMemory not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
            }

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
			// check task
			switch(st.Task)
			{
				case UTL_RF_MODULE_FLASH_ERASE_TASK:
					if (flashMem.clear(hwc, 0x00, 0x200) >= 0x1ff) { // Core::Eeprom operates with bytes.
                        if (flashMem.clear(hwc, 0x200, 0x200) < 0x3ff) {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
                        }
					} else {
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					}
					break;

				case UTL_RF_MODULE_FLASH_READ_TASK:
					{
						unsigned short data(0);
						if (!flashMem.read(hwc, st.Address*2, (unsigned char*) &data, 2)) // Core::Eeprom operates with bytes.
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
						st.Value = data;
					}
					break;

				case UTL_RF_MODULE_FLASH_WRITE_TASK:
					{
						unsigned short data = st.Value;
						if (!flashMem.write(hwc, st.Address*2, (unsigned char*) &data, 2)) // Core::Eeprom operates with bytes.
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					}
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_PORT_DIG_POT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_PORT_DIG_POT : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_PORT_DIG_POT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_PORT_DIG_POT::Write()");

			// get reference to struct
			const UTL_RF_PORT_DIG_POT_STRUCT& st = (const UTL_RF_PORT_DIG_POT_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// get pointer to port module object
			REDDRAGON_PORT_MODULE* port = REDDRAGONHW->GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}

			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_DIG_POT_TASK:
					port->setSrcPA(hwc, st.Value);
					break;

				case UTL_RF_PORT_DIG_POT_GET_TASK:
					st.UnsignedReadback = port->getSrcPA();
					break;

				case UTL_RF_PORT_DIG_POT_CAL_PA_TASK:
                    port->getConfigMod().calibratePA(hwc, -1, true);
                    break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MODULE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_MODULE_SETUP : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_MODULE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MODULE_SETUP::Write()");

			// get reference to struct
			const UTL_RF_MODULE_SETUP_STRUCT& st = (const UTL_RF_MODULE_SETUP_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// get pointer to module
			REDDRAGON_MODULE* module = REDDRAGONHW->GetModule(st.Brick, st.Module);
			// report error if invalid module
			if (!module)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// check task
			switch(st.Task)
			{
				case UTL_RF_MODULE_SETUP_RESET_TASK:
                    module->reset(hwc, false);
					break;

				case UTL_RF_MODULE_SETUP_DUMP_TASK:
                    module->dump(hwc, std::cout);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MUX_DSA_CAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_MUX_DSA_CAL : public UTL_PROPERTY_STRUCT
{
public:
  // constructor
  UTL_REDDRAGON_PR_MUX_DSA_CAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT(property_id, description) {
  }
	
  // write
  void Write(UTL_GENERIC_STRUCT const &value) {
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MUX_DSA_CAL::Write()");

    // get reference to struct
    UTL_RF_MUX_DSA_CAL_STRUCT const &st(static_cast<UTL_RF_MUX_DSA_CAL_STRUCT const &>(value));

    // check system
    if (_system != RF_SYSTEM_REDDRAGON)
      return;

    // get pointer to module object
    REDDRAGON_MUX_MODULE *mux = REDDRAGONHW->GetMuxModule(st.Brick, st.Module);
    // report error if invalid module
    if (!mux) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mux module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
      return;
    }
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Eeprom &flashMem(mux->getConfigMod().getFlashMem());
    if (!flashMem.getSize()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FlashMemory not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
        return;
    }
    
    // turn on SBC Clock
    SBCClock sbcClock; // turn off in destructor
    // check task
    switch (st.Task) {
    case UTL_RF_MUX_DSA_CAL_WRITE_TASK: {
        if (flashMem.clear(hwc, 0x00, 0x200) < 0x1ff) { // Core::Eeprom operates with bytes.
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
            return;
        }
        if (flashMem.clear(hwc, 0x200, 0x200) < 0x3ff) { // Core::Eeprom operates with bytes.
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
            return;
        }
        unsigned short signature = 0xA501;
        if (!flashMem.write(hwc, 0, (unsigned char*)&signature, 2)) { // Core::Eeprom operates with bytes.
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Address", IntS(0), "Values", IntS(160), __FILE__, __LINE__);
            return;
        }
        unsigned short data[160];
        for (unsigned short amp = 0 ; amp < 2 ; ++amp) {
            for (unsigned short frequency_index = 0 ; frequency_index < 160 ; ++frequency_index) {
                data[frequency_index] = 0x0000;
                for (unsigned short dsa = 0 ; dsa < 4 ; ++dsa)
                    data[frequency_index] |= ((amp ? st.AmpOn[dsa][frequency_index] : st.AmpOff[dsa][frequency_index]) << (dsa << 2));
            }
            if (!flashMem.write(hwc, (amp * 160 + 1)*2, (unsigned char*)data, 160*2)) { // Core::Eeprom operates with bytes.
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Address", IntS(amp * 160 + 1), "Values", IntS(160), __FILE__, __LINE__);
                return;
            }
        }
        if (!flashMem.write(hwc, 321*2, (unsigned char*)&signature, 2)) { // Core::Eeprom operates with bytes.
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Address", IntS(321), "Values", IntS(1), __FILE__, __LINE__);
            return;
        }
        break;
    }
    case UTL_RF_MUX_DSA_CAL_READ_TASK: {
        // check first signature
        unsigned short signature;
        if (!flashMem.read(hwc, 0, (unsigned char*)&signature, 2)) {  // Core::Eeprom operates with bytes.
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
            return;
        }
        if ((signature >> 8) != 0xA5) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid flash signature", UTL_VOID, NO_SITES, "Signature", UnsignedS(signature), __FILE__, __LINE__);
            return;
        }
        
        // read all data
        for (unsigned short amp = 0 ; amp < 2 ; ++amp) {
            unsigned short data[160];
            if (!flashMem.read(hwc, 1*2, (unsigned char*)data, 160*2)) { // Core::Eeprom operates with bytes.
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
                return;
            }
            for (unsigned short frequency_index = 0 ; frequency_index < 160 ; ++frequency_index)
                for (unsigned short dsa = 0 ; dsa < 4 ; ++dsa)
                    st.AmpOff[dsa][frequency_index] = (data[frequency_index] >> (dsa << 2)) & 0x0007;
            if (!flashMem.read(hwc, 161*2, (unsigned char*)data, 160*2)) { // Core::Eeprom operates with bytes.
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
                return;
            }
            for (unsigned short frequency_index = 0 ; frequency_index < 160 ; ++frequency_index)
                for (unsigned short dsa = 0 ; dsa < 4 ; ++dsa)
                    st.AmpOn[dsa][frequency_index] = (data[frequency_index] >> (dsa << 2)) & 0x0007;
        }
        
        // check second signature
        if (!flashMem.read(hwc, 321*2, (unsigned char*) &signature, 1*2)) { // Core::Eeprom operates with bytes.
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
            return;
        }
        if ((signature >> 8) != 0xA5) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid flash signature", UTL_VOID, NO_SITES, "Signature", UnsignedS(signature), __FILE__, __LINE__);
            return;
        }
        break;
    }
    default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
        return;
    }
  }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MODULE_SWITCHES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_MODULE_SWITCHES : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_REDDRAGON_PR_MODULE_SWITCHES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
        {
			// debug
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MODULE_SWITCHES::Write()");

			// get reference to struct
			const UTL_RF_MODULE_SWITCHES_STRUCT& st = (const UTL_RF_MODULE_SWITCHES_STRUCT&)value;
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// check task
			switch(st.Task)
			{
            case UTL_RF_MODULE_SWITCHES_MUX_TASK: {
                REDDRAGON_MUX_MODULE *mux = REDDRAGONHW->GetMuxModule(st.Brick, st.Module);
                if (mux)
                    mux->flipSwitch(hwc, (RF_MUX_SWITCH)st.Switch);
                break;
            }

            case UTL_RF_MODULE_SWITCHES_PORT_TASK: {
                REDDRAGON_PORT_MODULE *port = REDDRAGONHW->GetPortModule(st.Brick, st.Module);
                if (port)
                    port->flipSwitch(hwc, (RF_PORT_SWITCH)st.Switch);
                break;
            }

            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
                return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_PORT_VECTOR_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port vector DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_PORT_VECTOR_DSA : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_REDDRAGON_PR_PORT_VECTOR_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
		{
		}
	
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value)
		{

        	// check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// loop pins and data
			utl_IPinMLIter i_pin;
			utl_IRFloatM1DIter i_dsa(value, i_pin);
			for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
			{
				// get port
				RF_PORT portId = (RF_PORT)(*i_pin).GetBoardChannel();
	
				// set dsa
                REDDRAGON_PORT_MODULE *port = REDDRAGONHW->GetPortModule(portId);
				if (port)
					port->setPortVectorDSA(hwc, REDDRAGON_PORT_MOD_PORT(portId), *i_dsa);
			}
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_PORT_OUTPUT_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port input DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_PORT_OUTPUT_DSA : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_REDDRAGON_PR_PORT_OUTPUT_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) :
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0)
		{
		}
	
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value)
		{
            // check system
			if (_system != RF_SYSTEM_REDDRAGON)
			  return;
        
			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

			// loop pins and data
			utl_IPinMLIter i_pin;
			utl_IRFloatM1DIter i_dsa(value, i_pin);
			for (i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin)
			{
				// get port
				RF_PORT portId = (RF_PORT)(*i_pin).GetBoardChannel();
	
				// set dsa
                REDDRAGON_PORT_MODULE *port = REDDRAGONHW->GetPortModule(portId);
				if (port)
					port->setPortOutputDSA(hwc, REDDRAGON_PORT_MOD_PORT(portId), *i_dsa);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_DIGITIZER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the measure digitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_MEASURE_DIGITIZER: public UTL_PROPERTY_STRUCT
{
    public:
        // constructor
        UTL_REDDRAGON_PR_MEASURE_DIGITIZER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
        UTL_PROPERTY_STRUCT(property_id, description)
        {
        }

        // write
        void Write(const UTL_GENERIC_STRUCT& value)
        {
            // get reference to struct
            const UTL_RF_MEASURE_DIGITIZER_STRUCT& st = (const UTL_RF_MEASURE_DIGITIZER_STRUCT&) value;
            if (REDDRAGONHW->GetBrick(REDDRAGON_BRICK_PORT(st.Port)) != NULL)
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RedDragon does not support RDDIAG.DigOptionToDigIndex API call.");
        }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source attenuation mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_REDDRAGON_PR_DEBUG : public UTL_PROPERTY_ENUM_S<RF_DEBUG>
{
	public:

		// constructor
		UTL_REDDRAGON_PR_DEBUG(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_DEBUG>(property_id, description, RF_DEBUG_OFF)
		{
		}

		// write
		void Write(const RFDebugS& debug)
		{
			REDDRAGONDebug = debug;
			REDDRAGONDebugActive = (debug != RF_DEBUG_OFF);
		}
};


class UTL_REDDRAGON_PR_MSB_CONTROL: public UTL_PROPERTY_STRUCT
{
public:
    UTL_REDDRAGON_PR_MSB_CONTROL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
                                    UTL_PROPERTY_STRUCT(property_id, description)
    {
    }

    void Write(const UTL_GENERIC_STRUCT& value)
    {
        const UTL_RF_PR_MSB_CONTROL_STRUCT& st = (const UTL_RF_PR_MSB_CONTROL_STRUCT&) value;

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        SBCClock sbcClock;

        REDDRAGON_RFBRICK* brick = REDDRAGONHW->GetBrick(st.Brick);
        if (brick)
        {
            switch (st.Task)
            {
                case UTL_RF_PR_MSB_SET_IF_FILTER_TASK:
                    brick->setIFFilter(hwc, st.Module, st.Filter);
                    break;

                case UTL_RF_PR_MSB_SET_IF_DSA_TASK:
                    brick->setIFDSA(hwc, st.Module, st.DsaValue);
                    break;

                case UTL_RF_PR_MSB_GET_IF_DSA_TASK:
                    st.DsaReadback = brick->GetIFDSA(st.Module);
                    break;

                case UTL_RF_PR_MSB_CONNECT_IF_OUTPUT:
                    brick->connectIFOutput(hwc, st.Module, st.Output);
                    break;
                default:
                    break;
            }
        }
    }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::RegisterDiagProperties()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DRIVER::RegisterDiagProperties(int maxChannels)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("RegisterDiagProperties()");

	// register properties
	UTL_PROPERTY_DESCRIPTION mode = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE);
	RegisterProperty (new UTL_REDDRAGON_PR_CONFIGURATION         (UTL_RF_PR_CONFIGURATION,          mode));
	RegisterProperty (new UTL_REDDRAGON_PR_DEBUG                 (UTL_RF_PR_DEBUG,                  mode));
	RegisterProperty (new UTL_REDDRAGON_PR_GENERATOR             (UTL_RF_PR_GENERATOR,              mode));
	RegisterProperty (new UTL_REDDRAGON_PR_IF_MATRIX             (UTL_RF_PR_IF_MATRIX,              mode));
	RegisterProperty (new UTL_REDDRAGON_PR_LO                    (UTL_RF_PR_LO,                     mode));
	RegisterProperty (new UTL_REDDRAGON_PR_MEASURE_INFO          (UTL_RF_PR_MEASURE_INFO,           mode));
	RegisterProperty (new UTL_REDDRAGON_PR_MODULE_FLASH          (UTL_RF_PR_MODULE_FLASH,           mode));
	RegisterProperty (new UTL_REDDRAGON_PR_MODULE_SWITCHES       (UTL_RF_PR_MODULE_SWITCHES,        mode));
	RegisterProperty (new UTL_REDDRAGON_PR_MONITOR               (UTL_RF_PR_MONITOR,                mode));
	RegisterProperty (new UTL_REDDRAGON_PR_MUX_DSA_CAL           (UTL_RF_PR_MUX_DSA_CAL,            mode));
	RegisterProperty (new UTL_REDDRAGON_PR_MUX_SETUP             (UTL_RF_PR_MUX_SETUP,              mode));
	RegisterProperty (new UTL_REDDRAGON_PR_MODULE_SETUP          (UTL_RF_PR_MODULE_SETUP,           mode));
	RegisterProperty (new UTL_REDDRAGON_PR_PORT_DIG_POT          (UTL_RF_PR_PORT_DIG_POT,           mode));
	RegisterProperty (new UTL_REDDRAGON_PR_PORT_DISCRIMINATOR    (UTL_RF_PR_PORT_DISCRIMINATOR,     mode, maxChannels));
	RegisterProperty (new UTL_REDDRAGON_PR_PORT_SETUP_RCV        (UTL_RF_PR_PORT_SETUP_RCV,         mode));
	RegisterProperty (new UTL_REDDRAGON_PR_PORT_SETUP_SRC        (UTL_RF_PR_PORT_SETUP_SRC,         mode));
	RegisterProperty (new UTL_REDDRAGON_PR_REGISTER              (UTL_RF_PR_REGISTER,               mode));
	RegisterProperty (new UTL_REDDRAGON_PR_REVISION              (UTL_RF_PR_REVISION,               mode));
	RegisterProperty (new UTL_REDDRAGON_PR_SOURCE_MUX            (UTL_RF_PR_SOURCE_MUX,             mode));
	RegisterProperty (new UTL_REDDRAGON_PR_SOURCE_PORT           (UTL_RF_PR_SOURCE_PORT,            mode));
	RegisterProperty (new UTL_REDDRAGON_PR_MEASURE_DIGITIZER     (UTL_RF_PR_MEASURE_DIGITIZER,      mode));
	RegisterProperty (new UTL_REDDRAGON_PR_PORT_VECTOR_DSA       (UTL_RF_PR_PORT_VECTOR_DSA,        mode, maxChannels));
	RegisterProperty (new UTL_REDDRAGON_PR_PORT_OUTPUT_DSA       (UTL_RF_PR_PORT_OUTPUT_DSA,        mode, maxChannels));
	RegisterProperty (new UTL_REDDRAGON_PR_MSB_CONTROL           (UTL_RF_PR_MSB_CONTROL,            mode));
}
