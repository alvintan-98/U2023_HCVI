//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_diag.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/raven/raven.h"
#include "rf/raven/raven_debug.h"
#include "include/dev/UTLRFDiagSupport.h"
#include "support_lib/rf/rf_math.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE RAVEN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RAVEN
{
  RF_SYSTEM _system = RF_SYSTEM_DRAGON;
  RF_MUX_TYPE _mux_type = RF_MUX_TYPE_QUAD_15G;  
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;
using namespace LTXC;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_CONFIGURATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns various configuration parameters
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_CONFIGURATION : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_CONFIGURATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_CONFIGURATION::Write()");

			// get reference to struct
			const UTL_RF_CONFIGURATION_STRUCT& st = (const UTL_RF_CONFIGURATION_STRUCT&)value;

      // process system task first
      if (st.Task == UTL_RF_CONFIGURATION_SYSTEM_TASK)
        _system = (RF_SYSTEM)((int)(st.UnsignedValue));
        			
			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

            int channel; //used in some tasks below

			// check task
			switch(st.Task)
			{
				// rf system
				case UTL_RF_CONFIGURATION_SYSTEM_TASK:
				  break;

				// # of bricks/generators
				case UTL_RF_CONFIGURATION_BRICKS_TASK:
				case UTL_RF_CONFIGURATION_GENERATORS_TASK:
					st.UnsignedValue = RAVENHW->GetNumBricks();
					break;
				
				// # of modules installed in a brick
                case UTL_RF_CONFIGURATION_MODULES_TASK:
                {
                    RF_BRICK brickSelected = (RF_BRICK)((int)(st.UnsignedValue));
                    st.UnsignedValue = 0; // return 0 for all invalid cases

                    if (brickSelected >= 1 && brickSelected <= 4) //RF_BRICK_1 to RF_BRICK_4 valid brick values for RF
                    {
                        RAVEN_BRICK* brk = RAVENHW->GetBrick(brickSelected); 
                        if (brk)
                            st.UnsignedValue = brk->GetNumModules();
                    }
                    break;
                }

				// # of generators options
				case UTL_RF_CONFIGURATION_GENERATOR_OPTIONS_TASK:
					st.UnsignedValue = 1;
					break;

				// get LO Generator
				case UTL_RF_CONFIGURATION_LO_GENERATORS_TASK:
					st.UnsignedValue = UnsignedS(RAVENHW->GetLOGenerator() == NULL ? 0 : 1);
					break;

				// # of digitizers
				case UTL_RF_CONFIGURATION_DIGS_TASK:
					st.UnsignedValue = RAVENHW->GetNumDIGs();
					break;

				// # of awgs
				case UTL_RF_CONFIGURATION_AWGS_TASK:
					st.UnsignedValue = RAVENHW->GetNumAWGs();
					break;

				// slot number of brick
				case UTL_RF_CONFIGURATION_BRICK_SLOT:
					{
						RF_BRICK brick = (RF_BRICK)((int)(st.UnsignedValue));
						st.UnsignedValue = -1;
						if (RAVENHW->GetBrick(brick))
							st.UnsignedValue = RAVENHW->GetBrick(brick)->getInstrInfo().getSlotId();
					}
					break;

				// slot number of awg
				case UTL_RF_CONFIGURATION_AWG_SLOT_TASK:
					*(st.IntValue) = RAVENHW->GetAWGSlot((RF_GENERATOR)(int)st.UnsignedValue);
					break;

				// slot number of dig
				case UTL_RF_CONFIGURATION_DIG_SLOT_TASK:
					st.UnsignedValue = RAVENHW->GetDIGSlot((int)st.UnsignedValue);
					break;

				// dig type
				case UTL_RF_CONFIGURATION_DIG_TYPE_TASK:
					st.UnsignedValue = 1;
					break;

				// dig type
				case UTL_RF_CONFIGURATION_MUX_TYPE_TASK:
				  _mux_type = (RF_MUX_TYPE)(int)(st.UnsignedValue);
					break;
					
                case UTL_RF_CONFIGURATION_BRICK_NUM_TASK:
                    channel = *(st.IntValue);
                    
                    st.UnsignedValue = RAVEN_BRICK_PORT((RF_PORT)channel);
                    
                break;
                
                case UTL_RF_CONFIGURATION_MODULE_NUM_TASK:
                channel = *(st.IntValue);
                
                st.UnsignedValue = RAVEN_PORT_MOD((RF_PORT)channel);
                break;

                case UTL_RF_CONFIGURATION_PORT_OF_PORT_MODULE_NUM_TASK:
                channel = *(st.IntValue);
                
                st.UnsignedValue = RAVEN_PORT_MOD_PORT((RF_PORT)channel);
                break;

				// invalid task
			  default:
				  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_GENERATOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns various generators parameters
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_GENERATOR : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_GENERATOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_GENERATOR::Write()");

			// get reference to struct
			const UTL_RF_GENERATOR_STRUCT& st = (const UTL_RF_GENERATOR_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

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
							RAVENHW->GetGenerator(st.Generator)->SendCommand((RFS::COMMAND)(int)st.Command, parameters >= 1 ? data[0] : -1e-20, parameters == 2 ? data[1] : -1e-20);
						}
						else
						{
							std::string command = (const char*)(st.Response);
							RAVENHW->GetGenerator(st.Generator)->SendCommand(command);
						}
					}
					break;

				// response
				case UTL_RF_GENERATOR_READ_RESPONSE_TASK:
					st.Response = RAVENHW->GetGenerator(st.Generator)->ReadResponse().c_str();
					break;

				// min frequency
				case UTL_RF_GENERATOR_MIN_FREQUENCY_TASK:
					st.Limit = RAVENHW->GetGenerator(st.Generator)->GetMinFrequency();
					break;

				// max frequency
				case UTL_RF_GENERATOR_MAX_FREQUENCY_TASK:
					st.Limit = RAVENHW->GetGenerator(st.Generator)->GetMaxFrequency();
					break;

				// min level
				case UTL_RF_GENERATOR_MIN_LEVEL_TASK:
					st.Limit = RAVENHW->GetGenerator(st.Generator)->GetMinLevel();
					break;

				// max level
				case UTL_RF_GENERATOR_MAX_LEVEL_TASK:
					st.Limit = RAVENHW->GetGenerator(st.Generator)->GetMaxLevel();
					break;

				// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_REVISION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_REVISION : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_REVISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_REVISION::Write()");

			// get reference to struct
			const UTL_RF_REVISION_STRUCT& st = (const UTL_RF_REVISION_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// check task
			switch(st.Task)
			{
				// brick revision
				case UTL_RF_REVISION_BRICK_TASK:
					st.Revision = RAVENHW->GetBrick(st.Brick) ? RAVENHW->GetBrick(st.Brick)->GetRevision() : 0;
					break;

				// mux module revision
				case UTL_RF_REVISION_MUX_TASK:
					st.Revision = RAVENHW->GetMuxModule(st.Brick) ? RAVENHW->GetMuxModule(st.Brick)->GetRevision() : 0;
					break;

				// port module revision
				case UTL_RF_REVISION_PORT_TASK:
					st.Revision = RAVENHW->GetPortModule(st.Brick, st.Module) ? RAVENHW->GetPortModule(st.Brick, st.Module)->GetRevision() : 0;
					break;

				// module revision
				case UTL_RF_REVISION_MODULE_TASK:
					st.Revision = RAVENHW->GetModule(st.Brick, st.Module) ? RAVENHW->GetModule(st.Brick, st.Module)->GetRevision() : 0;
					break;

				// probe modules
				case UTL_RF_REVISION_PROBE_TASK:
					st.Brick = RAVENHW->ProbeTestModule();
					break;

				// brick revision
				case UTL_RF_REVISION_DUMP_TASK:
					if (RAVENHW->GetBrick(st.Brick))
						RAVENHW->GetBrick(st.Brick)->Dump();
					break;

				// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_REGISTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_REGISTER : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_REGISTER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_TEST_REG::Write()");

			// get reference to struct
			const UTL_RF_REGISTER_STRUCT& st = (const UTL_RF_REGISTER_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// check task
			switch(st.Task)
			{
				// brick write
				case UTL_RF_REGISTER_BRICK_WRITE_TASK:
					if (RAVENHW->GetBrick(st.Brick))
						RAVENHW->GetBrick(st.Brick)->WriteReg16(st.Address, st.Value);
					break;

				// brick read
				case UTL_RF_REGISTER_BRICK_READ_TASK:
					st.Value = RAVENHW->GetBrick(st.Brick) ? RAVENHW->GetBrick(st.Brick)->ReadReg16(st.Address, (const unsigned short)st.Value) : 0;
					break;

				// mux module write
				case UTL_RF_REGISTER_MUX_WRITE_TASK:
				  if (_mux_type == RF_MUX_TYPE_QUAD_15G)
				  {
            if (RAVENHW->GetMuxModule(st.Brick))
              RAVENHW->GetMuxModule(st.Brick)->WriteReg16(st.Address, st.Value);
          }
          else
            if (RAVENHW->GetLOMuxModule(st.Brick))
              RAVENHW->GetLOMuxModule(st.Brick)->WriteReg16(st.Address, st.Value);
					break;

				// mux module read
				case UTL_RF_REGISTER_MUX_READ_TASK:
                  if (_mux_type == RF_MUX_TYPE_QUAD_15G)
            st.Value = RAVENHW->GetMuxModule(st.Brick) ? RAVENHW->GetMuxModule(st.Brick)->ReadReg16(st.Address, 0) : 0;
          else
            st.Value = RAVENHW->GetLOMuxModule(st.Brick) ? RAVENHW->GetLOMuxModule(st.Brick)->ReadReg16(st.Address, 0) : 0;
					break;

				// port module write
				case UTL_RF_REGISTER_PORT_WRITE_TASK:
					if (RAVENHW->GetPortModule(st.Brick, st.Module))
						RAVENHW->GetPortModule(st.Brick, st.Module)->WriteReg16(st.Address, st.Value);
					break;

				// port module read
				case UTL_RF_REGISTER_PORT_READ_TASK:
					st.Value = RAVENHW->GetPortModule(st.Brick, st.Module) ? RAVENHW->GetPortModule(st.Brick, st.Module)->ReadReg16(st.Address, 0) : 0;
					break;

				// module write
				case UTL_RF_REGISTER_MODULE_WRITE_TASK:
					if (RAVENHW->GetModule(st.Brick, st.Module))
						RAVENHW->GetModule(st.Brick, st.Module)->WriteReg16(st.Address, st.Value);
					break;

				// module read
				case UTL_RF_REGISTER_MODULE_READ_TASK:
					st.Value = RAVENHW->GetModule(st.Brick, st.Module) ? RAVENHW->GetModule(st.Brick, st.Module)->ReadReg16(st.Address, (const unsigned short)st.Value) : 0;
					break;

				// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MONITOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_MONITOR : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_MONITOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_MONITOR::Write()");

			// get reference to struct
			const UTL_RF_MONITOR_STRUCT& st = (const UTL_RF_MONITOR_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// check task
			st.Result = -200.0;
			switch(st.Task)
			{
				// brick monitors
				case UTL_RF_MONITOR_BRICK_TASK:
				
                if (st.BrickMonitor == RF_BRICK_ADC_TEMP || st.BrickMonitor == RF_BRICK_BOARD_TEMP)
                {
                    UTL_ReportWarning("Brick Temp Monitors (RF_BRICK_ADC_TEMP, RF_BRICK_BOARD_TEMP) have not been implemented in RAVEN");
                    return;
                }

          if (RAVENHW->GetBrick(st.Brick))
            st.Result = RAVENHW->GetBrick(st.Brick)->ReadMonitor(st.BrickMonitor);
					break;

				// mux module monitors
				case UTL_RF_MONITOR_MUX_TASK:
				  if (_mux_type == RF_MUX_TYPE_QUAD_15G)
				  {
            if (RAVENHW->GetMuxModule(st.Brick))
              st.Result = RAVENHW->GetMuxModule(st.Brick)->ReadMonitor(st.MuxMonitor);
          }
          else
            if (RAVENHW->GetLOMuxModule(st.Brick))
              st.Result = RAVENHW->GetLOMuxModule(st.Brick)->ReadMonitor(st.MuxMonitor);
					break;

  				// src/lo mux module detector
				case UTL_RF_MONITOR_MUX_DETECTOR_TASK:
                    if (RAVENHW->GetMuxModule(st.Brick))
                        st.Result = RAVENHW->GetMuxModule(st.Brick)->ReadMonitor(RF_MUX_DETECTOR_1);
					break;

				// port module monitors
				case UTL_RF_MONITOR_PORT_TASK:
					if (RAVENHW->GetPortModule(st.Brick, st.Module))
						st.Result = RAVENHW->GetPortModule(st.Brick, st.Module)->ReadMonitor(st.PortMonitor);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_IF_MATRIX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_IF_MATRIX : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_IF_MATRIX(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_IF_MATRIX::Write()");

			// get reference to struct
			const UTL_RF_IF_MATRIX_STRUCT& st = (const UTL_RF_IF_MATRIX_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// get pointer to brick object
			RAVEN_BRICK* brick = RAVENHW->GetBrick(st.Brick);
			if (!brick)
				return;
				
			// check task
			switch(st.Task)
			{
				case UTL_RF_IF_MATRIX_TASK:
					brick->SetIFMatrixInput((RF_MODULE)(unsigned short)st.Input, (RF_MODULE)(unsigned short)st.Output);
					brick->SetIFMatrixOutput((RF_MODULE)(unsigned short)st.Output, (RF_MODULE)(unsigned short)st.Input);
					brick->SetIFMatrixOutputGain((RF_MODULE)(unsigned short)st.Output, st.Wideband);
					brick->ConnectIFMatrixOutput((RF_MODULE)(unsigned short)st.Output, st.Port);
					break;

				case UTL_RF_IF_MATRIX_INPUT_TASK:
					brick->SetIFMatrixInput((RF_MODULE)(unsigned short)st.Input, (RF_MODULE)(unsigned short)st.Output);
					break;

				case UTL_RF_IF_MATRIX_OUTPUT_TASK:
					brick->SetIFMatrixOutput((RF_MODULE)(unsigned short)st.Output, (RF_MODULE)(unsigned short)st.Input);
					break;

				case UTL_RF_IF_MATRIX_GAIN_TASK:
					brick->SetIFMatrixOutputGain((RF_MODULE)(unsigned short)st.Output, st.Wideband);
					break;

				case UTL_RF_IF_MATRIX_CONNECT_TASK:
					brick->ConnectIFMatrixOutput((RF_MODULE)(unsigned short)st.Output, st.Port);
					break;

				case UTL_RF_IF_MATRIX_DISCONNECT_TASK:
					brick->DisconnectIFMatrixOutput((RF_MODULE)(unsigned short)st.Output);
					break;

				case UTL_RF_IF_MATRIX_GET_OUTPUT_TASK:
					st.Output = brick->GetIFMatrixOutput((RF_MODULE)(unsigned short)st.Input);
					break;

				case UTL_RF_IF_MATRIX_GET_GAIN_TASK:
					st.Wideband = brick->GetIFMatrixOutputGain((RF_MODULE)(unsigned short)st.Input);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_MUX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_SOURCE_MUX : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_SOURCE_MUX(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_SOURCE_MUX::Write()");

			// get reference to struct
			const UTL_RF_SOURCE_MUX_STRUCT& st = (const UTL_RF_SOURCE_MUX_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// check task
			switch(st.Task)
			{
				// source task
				case UTL_RF_SOURCE_MUX_TASK:
				{
          // setup main mux module input
          RAVENHW->GetMuxModule(st.Brick)->SetInput(st.Mode);
  
          // setup generator
          RAVENHW->GetGenerator(RAVENHW->GetGeneratorMux(st.Brick, st.Module))->SetFrequencyAndLevel(st.Frequency[0], st.Level[0]);
				}
				break;

				// generator id task
				case UTL_RF_SOURCE_MUX_GENERATOR_ID_TASK:
					st.Generator = RAVENHW->GetGeneratorMux(st.Brick, st.Module);
					break;
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_PORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_SOURCE_PORT : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_SOURCE_PORT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_SOURCE_PORT::Write()");

			// get reference to struct
			const UTL_RF_SOURCE_PORT_STRUCT& st = (const UTL_RF_SOURCE_PORT_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// determine first port based on brick and port module #s
			RF_PORT port = RAVEN_FIRST_PORT(st.Brick, st.Module);

      // setup mux module
      RAVENHW->GetMuxModule(st.Brick)->Set(RF_MUX_INPUT_A, RAVEN_MUX_MOD_PORT(port));

      // setup generator
      RF_GENERATOR generator = (RF_GENERATOR)2;
      RAVENHW->GetGenerator(generator)->SetFrequencyAndLevel(st.Frequency, st.Level);

      // debug
      if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_INFO, "GEN=%d LEVEL=%f\n", generator, (double)st.Level);

			// return status
			st.Valid = generator;

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_LO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_LO : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_LO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_LO::Write()");

			// get reference to struct
			const UTL_RF_SOURCE_PORT_STRUCT& st = (const UTL_RF_SOURCE_PORT_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// determine first port based on brick and port module #s
			RF_PORT port = RAVEN_FIRST_PORT(st.Brick, st.Module);

			// determine generator based on brick and mux #s
			RF_GENERATOR generator = RAVENHW->GetGeneratorMux(st.Brick, RF_MODULE_3);

			// if valid generator
			if (generator)
			{
				// determine brick # wher generator is connected to
				RF_BRICK brick_generator = (generator == RF_GENERATOR_5 ? (RF_BRICK)st.Brick : RAVEN_BRICK_GEN(generator));

				// FIX setup mux module where generator is directly connected to
				RAVENHW->GetLOMuxModule(st.Brick)->Set(RF_MUX_INPUT_A, 0.0, RAVEN_MUX_MOD_PORT(port), 0.0, true);

				// calculate generator level considering cables mux(s) routing
				double gain = 0.0;

				// setup generator
				double level = st.Level - gain;
				RAVENHW->GetGenerator(generator)->SetFrequencyAndLevel(st.Frequency, level);

				// debug
				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "GEN=%d GAIN=%f LEVEL=%f\n", generator, gain, level);
			}

			// return status
			st.Valid = generator;

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_INFO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_MEASURE_INFO : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_MEASURE_INFO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_MEASURE_INFO::Write()");

			// get reference to struct
			const UTL_RF_MEASURE_INFO_STRUCT& st = (const UTL_RF_MEASURE_INFO_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// check task
			switch(st.Task)
			{
				case UTL_RF_MEASURE_INFO_MAX_LEVEL_TASK:
					st.Level = RAVEN_DATA::GetMeasureMaxLevel(st.Path, st.Frequency, st.UseDetector);
					break;

				case UTL_RF_MEASURE_INFO_POWER_AVERAGE_TASK:
					st.PowerAverage = RFS::MATH::PowerAverage(st.TimeDomain, st.Averages, 0, RAVEN_NOISE_SAMPLES, RAVEN_NOISE_FIRST_BIN, RAVEN_NOISE_LAST_BIN, RAVEN_NOISE_SPUR_LIMIT, RAVEN_NOISE_LO_OFFSET_INDEX, 
					                                           RAVEN_NOISE_BANDWIDTH);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MUX_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_MUX_SETUP : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_MUX_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_MUX_SETUP::Write()");

			// get reference to struct
			const UTL_RF_MUX_SETUP_STRUCT& st = (const UTL_RF_MUX_SETUP_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// get pointer to mux module object
			RAVEN_MUX_MODULE* mux = RAVENHW->GetMuxModule(st.Brick);
			RAVEN_LO_MUX_MODULE* lo_mux = RAVENHW->GetLOMuxModule(st.Brick);
			
			double inputDSA = st.DSAIn == UTL_VOID? 0 : (double)st.DSAIn;

			// report error if invalid module
			if (!mux)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mux module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RAVENHW->DisableSBCClock();
				return;
			}
			// check task
       switch(st.Task)
       {
       case UTL_RF_MUX_SETUP_RESET_TASK:
            if (_mux_type == RF_MUX_TYPE_QUAD_15G)
                mux->Reset(false);
			else
                lo_mux->Reset(false);
       break;

       case UTL_RF_MUX_SETUP_TASK:
            if (_mux_type == RF_MUX_TYPE_QUAD_15G)
            {
                if (st.Ports != UTL_VOID)
                {
                    const bool *ports, *dummy;
					st.Ports.GetPointers(ports, dummy);
                    mux->Set(st.Mode, ports, inputDSA);
                }
                else
                { 
                    mux->Set(st.Mode, (RF_PORT)(int)(st.Port), inputDSA);
                }

             }
            else
                lo_mux->Set(st.Mode, st.DSAIn, (RF_PORT)(int)(st.Port), st.DSAOut, st.Gain);
       break;

       case UTL_RF_MUX_SETUP_INPUT_TASK:
            if (_mux_type == RF_MUX_TYPE_QUAD_15G)
                mux->SetInput(st.Mode, inputDSA);
            else
                lo_mux->SetInput(st.Mode, st.DSAIn);
       break;

       case UTL_RF_MUX_SETUP_OUTPUT_TASK:
            if (_mux_type == RF_MUX_TYPE_QUAD_15G)
            {
                if (st.Ports != UTL_VOID)
                {
                    const bool *ports, *dummy;
                    st.Ports.GetPointers(ports, dummy);
					 
                    mux->SetOutput(ports);
				  
                }
                else
                    mux->SetOutput(st.Port);
            
             }
             else
                if (st.Port == UTL_VOID)
                {
                    const bool* ports, *dummy;
                    st.Ports.GetPointers(ports, dummy);
                     lo_mux->SetOutput(st.DSAOut, st.Gain, ports);
                }
                else
                    lo_mux->SetOutput(st.DSAOut, st.Gain, st.Port);
       break;
          
	   case UTL_RF_MUX_SETUP_OUTPUT_TERMINATED_TASK:   
			if (st.Port == UTL_VOID)
			{
				const bool *ports, *dummy;
				st.Ports.GetPointers(ports, dummy);
				lo_mux->ResetPort(ports);  
			}
			else
				lo_mux->ResetPort(st.Port);  
       break;
	
       case UTL_RF_MUX_SETUP_NOISE_TASK:
            if (_mux_type == RF_MUX_TYPE_QUAD_15G)
                 mux->SetSrcNoise(st.Noise);
       break;

	   case UTL_RF_MUX_SETUP_CAL_PA_TASK:
            //if (_mux_type == RF_MUX_TYPE_QUAD_15G)
              //   mux->CalibratePA(RF_PORT_DIG_POT_1_CH_1);
	   break;

	   case UTL_RF_MUX_SETUP_DIG_POT_TASK:
            if (_mux_type == RF_MUX_TYPE_QUAD_15G)
                mux->SetDigitalPotentiometer(1, 1, st.DigPot);
	   break;
	   
	   case UTL_RF_MUX_SETUP_INPUT_DSA_TASK:
       if (_mux_type == RF_MUX_TYPE_QUAD_15G)
            mux->SetInputDSA(inputDSA);
       else
            lo_mux->SetInputDSA(st.Mode, inputDSA);
        
	   break;
	   
	   case UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK:
	    if (_mux_type == RF_MUX_TYPE_QUAD_8G)
	    {
            if (!(st.Port == UTL_VOID))
                lo_mux->SetOutputDSA(st.DSAOut, st.Port);
			else if (!(st.Ports == UTL_VOID))
			{
                const bool *ports, *dummy;
				st.Ports.GetPointers(ports, dummy);
				lo_mux->SetOutputDSA(st.DSAOut, ports);   
			}
			else
			{
				const double *dsas_out, *dummy;
				st.DSAsOut.GetPointers(dsas_out, dummy);
				lo_mux->SetOutputDSA(dsas_out);   
			}
		}
	   break;

	   case UTL_RF_MUX_SETUP_DUMP_TASK:
            if (_mux_type == RF_MUX_TYPE_QUAD_15G)
                mux->Dump();
            else
                lo_mux->Dump();
       break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					break;
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_PORT_SETUP_SRC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_PORT_SETUP_SRC : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_PORT_SETUP_SRC(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_PORT_SETUP_SRC::Write()");

			// get reference to struct
			const UTL_RF_PORT_SETUP_SRC_STRUCT& st = (const UTL_RF_PORT_SETUP_SRC_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// get pointer to port module
			RAVEN_PORT_MODULE* port = RAVENHW->GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RAVENHW->DisableSBCClock();
				return;
			}
			
			double dsaIn = st.DSAIn? (double) st.DSAIn : 0;
			double dsaOut = st.DSAOut? (double) st.DSAOut: 0;
        
			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_SETUP_SRC_RESET_TASK:
					port->Reset(false);
					break;

				case UTL_RF_PORT_SETUP_SRC_TASK:
					port->SetSrcIn(st.Mode, dsaIn);
					port->SetSrcOut((RF_PORT)(int)st.Port, dsaOut);
					break;

				case UTL_RF_PORT_SETUP_SRC_INPUT_TASK:
					port->SetSrcIn(st.Mode, dsaIn);
					break;

				case UTL_RF_PORT_SETUP_SRC_NOISE_TASK:
					port->SetSrcNoise(st.Noise);
					break;

				case UTL_RF_PORT_SETUP_SRC_OUTPUT_TASK:
					port->SetSrcOut((RF_PORT)(int)st.Port, dsaOut);
					break;

				case UTL_RF_PORT_SETUP_SRC_DUMP_TASK:
					port->Dump();
					break;
					
				case UTL_RF_PORT_SETUP_SRC_INPUT_DSA_TASK:
                    port->SetPortInputDSA(dsaIn);
                    break;
					
				case UTL_RF_PORT_SETUP_SRC_OUTPUT_DSA_TASK:
                    port->SetPortOutputDSA((RF_PORT)st.Port, dsaOut);
                    break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					RAVENHW->DisableSBCClock();
					return;
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_PORT_SETUP_RCV
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_PORT_SETUP_RCV : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_PORT_SETUP_RCV(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_PORT_SETUP_RCV::Write()");

			// get reference to struct
			const UTL_RF_PORT_SETUP_RCV_STRUCT& st = (const UTL_RF_PORT_SETUP_RCV_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// get pointer to port module object
			RAVEN_PORT_MODULE* port = RAVENHW->GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RAVENHW->DisableSBCClock();
				return;
			}

			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_SETUP_RCV_RESET_TASK:
					port->Reset(false);
					break;

                //DSAIn = Vector DSA, DSA = IF DSA, if Gain = true, set it to 2 (which = RF_GAIN_ON), otherwise set it to 1 (RF_GAIN_OFF)
				case UTL_RF_PORT_SETUP_RCV_TASK:
					port->SetRcvIn(st.Mode, (RF_PORT)(int)st.Port, (double)st.DSAIn, (double)st.DSAVector, (RF_PORT_GAIN)(((int)st.Gain1) + 1));
					port->SetRcvRF((RF_PORT_GAIN)(((int)st.Gain2) + 1));
					port->SetRcvIF(st.DSA, st.Filter);
					break;

				case UTL_RF_PORT_SETUP_RCV_INPUT_TASK:
					port->SetRcvIn(st.Mode, (RF_PORT)(int)st.Port, (double)st.DSAIn, (double)st.DSAVector, (RF_PORT_GAIN)(((int)st.Gain1) + 1));
					break;
					
				case UTL_RF_PORT_SETUP_RCV_RF_TASK:
                    port->SetRcvRF((RF_PORT_GAIN)(((int)st.Gain1) + 1));
                    break;

				case UTL_RF_PORT_SETUP_RCV_IF_TASK:
					port->SetRcvIF(st.DSA, st.Filter);
					break;

				case UTL_RF_PORT_SETUP_RCV_DUMP_TASK:
					port->Dump();
					break;
					
				case UTL_RF_PORT_SETUP_RCV_VECTOR_DSA_TASK:
                    port->SetPortVectorDSA((RF_PORT)st.Port, (double)st.DSAVector);
				
				break;
				
				case UTL_RF_PORT_SETUP_RCV_OUTPUT_DSA_TASK:
                    port->SetPortOutputDSA((RF_PORT)st.Port, (double)st.DSA);
				
				break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					RAVENHW->DisableSBCClock();
					return;
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock(false);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MODULE_FLASH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_MODULE_FLASH : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_MODULE_FLASH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_MODULE_FLASH::Write()");

			// get reference to struct
			const UTL_RF_MODULE_FLASH_STRUCT& st = (const UTL_RF_MODULE_FLASH_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// get pointer to module object
			RAVEN_MODULE* module = RAVENHW->GetModule(st.Brick, st.Module);

			// report error if invalid module
			if (!module)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RAVENHW->DisableSBCClock();
				return;
			}
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Eeprom &flashMem(module->getConfigMod().getFlashMem());
            if (!flashMem.getSize()) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FlashMemory not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
            }

			// check task
			switch(st.Task)
			{
				case UTL_RF_MODULE_FLASH_ERASE_TASK:
                    if (flashMem.clear(hwc, 0x00, 0x200) < 0x1ff) // Core::Eeprom operates with bytes.
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
                    if (flashMem.clear(hwc, 0x200, 0x200) < 0x3ff) // Core::Eeprom operates with bytes.
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					break;

				case UTL_RF_MODULE_FLASH_READ_TASK:
					{
						unsigned short data;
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
					// turn off SBC Clock
					RAVENHW->DisableSBCClock();
					return;
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_PORT_DIG_POT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_PORT_DIG_POT : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_PORT_DIG_POT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_PORT_DIG_POT::Write()");

			// get reference to struct
			const UTL_RF_PORT_DIG_POT_STRUCT& st = (const UTL_RF_PORT_DIG_POT_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			RAVENHW->EnableSBCClock();

			// get pointer to port module object
			RAVEN_PORT_MODULE* port = RAVENHW->GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RAVENHW->DisableSBCClock();
				return;
			}

			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_DIG_POT_TASK:
					port->SetDigitalPotentiometer(2, (short)st.DigPot % 2 + 1, st.Value);
					break;

				case UTL_RF_PORT_DIG_POT_CAL_PA_TASK:
                    port->getConfigMod().calibratePA(hwc, -1, true);
                    break;
          
				case UTL_RF_PORT_DIG_POT_RESET_PA_TASK:
					port->getConfigMod().hwProbe(hwc);
					port->getConfigMod().configFinalize(hwc, Core::InstrumentConfig::Update);
                    break;
          
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RAVENHW->DisableSBCClock();
					return;
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MODULE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_MODULE_SETUP : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_MODULE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_MODULE_SETUP::Write()");

			// get reference to struct
			const UTL_RF_MODULE_SETUP_STRUCT& st = (const UTL_RF_MODULE_SETUP_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// get pointer to module
			RAVEN_MODULE* module = RAVENHW->GetModule(st.Brick, st.Module);

			// report error if invalid module
			if (!module)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RAVENHW->DisableSBCClock();
				return;
			}

			// check task
			switch(st.Task)
			{
				case UTL_RF_MODULE_SETUP_RESET_TASK:
                    module->Reset(false);
					break;

				case UTL_RF_MODULE_SETUP_DUMP_TASK:
                    module->Dump();
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RAVENHW->DisableSBCClock();
					return;
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MODULE_SWITCHES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_MODULE_SWITCHES : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_RAVEN_PR_MODULE_SWITCHES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG("UTL_RAVEN_PR_MODULE_SWITCHES::Write()");

			// get reference to struct
			const UTL_RF_MODULE_SWITCHES_STRUCT& st = (const UTL_RF_MODULE_SWITCHES_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;
			  
			// get pointer to mux module object
			RAVEN_MUX_MODULE* mux = RAVENHW->GetMuxModule(st.Brick);
			RAVEN_LO_MUX_MODULE* lo_mux = RAVENHW->GetLOMuxModule(st.Brick);

			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// check task
			switch(st.Task)
			{
				case UTL_RF_MODULE_SWITCHES_MUX_TASK:
                    if (_mux_type == RF_MUX_TYPE_QUAD_15G)
                        mux->FlipSwitch((RF_MUX_SWITCH)st.Switch);
                    else
                        lo_mux->FlipSwitch((RF_MUX_SWITCH)st.Switch);
                    break;

				case UTL_RF_MODULE_SWITCHES_PORT_TASK:
					RAVENHW->GetPortModule(st.Brick, st.Module)->FlipSwitch((RF_PORT_SWITCH)st.Switch);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RAVENHW->DisableSBCClock();
					return;
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_PORT_VECTOR_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port input DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_PORT_VECTOR_DSA : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_RAVEN_PR_PORT_VECTOR_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0) 
		{
		}
	
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value) 
		{

        	// check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;
			  
			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// loop pins and data
			utl_IPinMLIter i_pin;
			utl_IRFloatM1DIter i_dsa(value, i_pin);
			for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
			{
				// get port
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
	
				// set dsa
				RAVENHW->GetPortModule(port)->SetPortVectorDSA(RAVEN_PORT_MOD_PORT(port), *i_dsa);
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_PORT_OUTPUT_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port input DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_PORT_OUTPUT_DSA : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_RAVEN_PR_PORT_OUTPUT_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0) 
		{
		}
	
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value) 
		{
		
            // check system
			if (_system != RF_SYSTEM_RAVEN)
			  return;
        
			// turn on SBC Clock
			RAVENHW->EnableSBCClock();

			// loop pins and data
			utl_IPinMLIter i_pin;
			utl_IRFloatM1DIter i_dsa(value, i_pin);
			for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
			{
				// get port
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
	
				// set dsa
				RAVENHW->GetPortModule(port)->SetPortOutputDSA(RAVEN_PORT_MOD_PORT(port), *i_dsa);
			}

			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_PORT_OUTPUT_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port input DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_MEASURE_DIGITIZER : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		// constructor
		UTL_RAVEN_PR_MEASURE_DIGITIZER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_STRUCT(property_id, description)
		{
		}
	
        // write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
            // get reference to struct
			const UTL_RF_MEASURE_DIGITIZER_STRUCT& st = (const UTL_RF_MEASURE_DIGITIZER_STRUCT&)value;
			
			// turn on SBC Clock
			RAVENHW->EnableSBCClock();
			
			st.Digindex = RAVENHW->GetDIGIndexFromDIGOption(st.Port, st.Option);
			
			// turn off SBC Clock
			RAVENHW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source attenuation mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RAVEN_PR_DEBUG : public UTL_PROPERTY_ENUM_S<RF_DEBUG>
{
	public:

		// constructor
		UTL_RAVEN_PR_DEBUG(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : UTL_PROPERTY_ENUM_S<RF_DEBUG>(property_id, description, RF_DEBUG_OFF)
		{
		}

		// write
		void Write(const RFDebugS& debug)
		{
			RAVENDebug = debug;
			RAVENDebugActive = (debug != RF_DEBUG_OFF);
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::RegisterDiagProperties()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_DRIVER::RegisterDiagProperties(int maxChannels)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("RegisterDiagProperties()");

	// register properties
	UTL_PROPERTY_DESCRIPTION mode = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE);
	RegisterProperty (new UTL_RAVEN_PR_CONFIGURATION         (UTL_RF_PR_CONFIGURATION,          mode));
	RegisterProperty (new UTL_RAVEN_PR_DEBUG                 (UTL_RF_PR_DEBUG,                  mode));
	RegisterProperty (new UTL_RAVEN_PR_GENERATOR             (UTL_RF_PR_GENERATOR,              mode));
	RegisterProperty (new UTL_RAVEN_PR_IF_MATRIX             (UTL_RF_PR_IF_MATRIX,              mode));
	RegisterProperty (new UTL_RAVEN_PR_LO                    (UTL_RF_PR_LO,                     mode));
	RegisterProperty (new UTL_RAVEN_PR_MEASURE_INFO          (UTL_RF_PR_MEASURE_INFO,           mode));
	RegisterProperty (new UTL_RAVEN_PR_MODULE_FLASH          (UTL_RF_PR_MODULE_FLASH,           mode));
	RegisterProperty (new UTL_RAVEN_PR_MODULE_SWITCHES       (UTL_RF_PR_MODULE_SWITCHES,        mode));
	RegisterProperty (new UTL_RAVEN_PR_MONITOR               (UTL_RF_PR_MONITOR,                mode));
	RegisterProperty (new UTL_RAVEN_PR_MUX_SETUP             (UTL_RF_PR_MUX_SETUP,              mode));
	RegisterProperty (new UTL_RAVEN_PR_MODULE_SETUP          (UTL_RF_PR_MODULE_SETUP,           mode));
	RegisterProperty (new UTL_RAVEN_PR_PORT_DIG_POT          (UTL_RF_PR_PORT_DIG_POT,           mode));
	RegisterProperty (new UTL_RAVEN_PR_PORT_SETUP_RCV        (UTL_RF_PR_PORT_SETUP_RCV,         mode));
	RegisterProperty (new UTL_RAVEN_PR_PORT_SETUP_SRC        (UTL_RF_PR_PORT_SETUP_SRC,         mode));
	RegisterProperty (new UTL_RAVEN_PR_REGISTER              (UTL_RF_PR_REGISTER,               mode));
	RegisterProperty (new UTL_RAVEN_PR_REVISION              (UTL_RF_PR_REVISION,               mode));
	RegisterProperty (new UTL_RAVEN_PR_SOURCE_MUX            (UTL_RF_PR_SOURCE_MUX,             mode));
	RegisterProperty (new UTL_RAVEN_PR_SOURCE_PORT           (UTL_RF_PR_SOURCE_PORT,            mode));
	RegisterProperty (new UTL_RAVEN_PR_MEASURE_DIGITIZER     (UTL_RF_PR_MEASURE_DIGITIZER,       mode));
	RegisterProperty (new UTL_RAVEN_PR_PORT_VECTOR_DSA       (UTL_RF_PR_PORT_VECTOR_DSA,        mode,     maxChannels));
	RegisterProperty (new UTL_RAVEN_PR_PORT_OUTPUT_DSA       (UTL_RF_PR_PORT_OUTPUT_DSA,        mode,     maxChannels));
}

