//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_diag.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-04-12 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_driver.h"
#include "rf/rf32/rf32_hardware.h"
#include "rf/rf32/rf32_math.h"
#include "include/dev/UTLRFDiagSupport.h"

// legacy driver
#include "DigHsb/DigHsb.h"
#include "InitTester.h"

using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32 hardware object pointer
extern RF32_HARDWARE* RF32HW;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STATIC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_SYSTEM _rf_system = RF_SYSTEM_DRAGON;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_CONFIGURATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns various configuration parameters
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_CONFIGURATION : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_CONFIGURATION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_CONFIGURATION::Write()");
	
			// get reference to struct
			const UTL_RF_CONFIGURATION_STRUCT& st = (const UTL_RF_CONFIGURATION_STRUCT&)value;
	
      // process system task first
      if (st.Task == UTL_RF_CONFIGURATION_SYSTEM_TASK)
        _rf_system = (RF_SYSTEM)((int)(st.UnsignedValue));
        			
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
            int channel = 0; //used in some tasks below
			// check task
			switch (st.Task)
			{
				// rf system
				case UTL_RF_CONFIGURATION_SYSTEM_TASK:
				  break;

				// # of bricks
				case UTL_RF_CONFIGURATION_BRICKS_TASK:
					st.UnsignedValue = RF32HW->GetNumBricks();
					break;
					
                // # of modules (should be 7 with a full RF32 brick)
				case UTL_RF_CONFIGURATION_MODULES_TASK:
				{
                    RF_BRICK brickSelected = (RF_BRICK)((int)(st.UnsignedValue));
                    st.UnsignedValue = 0; // return 0 for all invalid cases
                    
                    if (brickSelected >= 1 && brickSelected <= 4) //RF_BRICK_1 to RF_BRICK_4 valid brick values for RF
                    {
                        RF32_BRICK *pRf32Brick = RF32HW->GetBrick(brickSelected);
                        
                        if (pRf32Brick)
                            st.UnsignedValue = pRf32Brick->GetNumModules();
					}
					break;
                }

				// # of generators
				case UTL_RF_CONFIGURATION_GENERATORS_TASK:
					st.UnsignedValue = RF32HW->GetNumGenerators();
					break;
	
				// # of generators options
				case UTL_RF_CONFIGURATION_GENERATOR_OPTIONS_TASK:
					st.UnsignedValue = (RF32HW->GetNumGenerators() == 1 ? 1 : 2);
					break;
	
				// get LO Generator
				case UTL_RF_CONFIGURATION_LO_GENERATORS_TASK:
					st.UnsignedValue = RF32HW->GetLOGenerator() != NULL;
					break;
	
				// # of digitizers
				case UTL_RF_CONFIGURATION_DIGS_TASK:
					st.UnsignedValue = RF32HW->GetNumDIGs();
					break;
	
				// # of awgs
				case UTL_RF_CONFIGURATION_AWGS_TASK:
					st.UnsignedValue = RF32HW->GetNumAWGs();
					break;
	
				// slot number of brick
				case UTL_RF_CONFIGURATION_BRICK_SLOT:
					{ 
						RF_BRICK    brickNum  = (RF_BRICK)((int)(st.UnsignedValue));
						RF32_BRICK  *pRf32Brick = RF32HW->GetBrick( brickNum );
	
						st.UnsignedValue = -1;
						if ( pRf32Brick != NULL )
						{
							st.UnsignedValue = pRf32Brick->getInstrInfo().getSlotId();
						}
						break;
					}
	
				// slot number of awg
				case UTL_RF_CONFIGURATION_AWG_SLOT_TASK:
					{ 
						UnsignedS awgNum = st.UnsignedValue;
						*(st.IntValue) = RF32HW->GetAWGSlot( (int)(st.UnsignedValue) );
						break;
					}
	
				// slot number of dig
				case UTL_RF_CONFIGURATION_DIG_SLOT_TASK:
					{ 
						UnsignedS digNum = st.UnsignedValue;
						st.UnsignedValue = RF32HW->GetDIGSlot( digNum );
						break;
					}
	
				// dig type
				case UTL_RF_CONFIGURATION_DIG_TYPE_TASK:
					{ 
						st.UnsignedValue = RF32HW->IsDIGHSB() ? 0 : 1;
						break;
					}
                
                case UTL_RF_CONFIGURATION_BRICK_NUM_TASK:
                    channel = *(st.IntValue);
                    
                    st.UnsignedValue = RF32_BRICK_PORT((RF_PORT)channel);
                    
                break;
                
                case UTL_RF_CONFIGURATION_MODULE_NUM_TASK:
                channel = *(st.IntValue);
                
                st.UnsignedValue = RF32_PORT_MOD_PORT((RF_PORT)channel);
                break;
                
                case UTL_RF_CONFIGURATION_PORT_OF_PORT_MODULE_NUM_TASK:
                
                channel = *(st.IntValue);
                
                st.UnsignedValue = RF32_PORT_MOD_PORT_PORT((RF_PORT)channel);
                break;
                
				// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_GENERATOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns various generators parameters
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_GENERATOR : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_GENERATOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_GENERATOR::Write()");
	
			// get reference to struct
			const UTL_RF_GENERATOR_STRUCT& st = (const UTL_RF_GENERATOR_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// check task
			switch (st.Task)
			{
				// command
				case UTL_RF_GENERATOR_SEND_COMMAND_TASK:
					{
						if (st.Command != UTL_VOID)
						{
							unsigned short parameters = 0;
							double *data = NULL, *dummy;
							if (st.Parameters != UTL_VOID)
							{
								parameters =  st.Parameters.GetSize();
								FloatS1DRef ref = st.Parameters;
								ref.GetPointers(data, dummy);
							}
							RF32HW->GetGenerator(st.Generator)->SendCommand(st.Command, parameters >= 1 ? data[0] : -1e-20, parameters == 2 ? data[1] : -1e-20);
						}
						else
						{
							std::string command = (const char*)(st.Response);
							RF32HW->GetGenerator(st.Generator)->SendCommand(command);
						}
					}
					break;
	
					// response
				case UTL_RF_GENERATOR_READ_RESPONSE_TASK:
					st.Response = RF32HW->GetGenerator(st.Generator)->ReadResponse().c_str();
					break;
	
					// min frequency
				case UTL_RF_GENERATOR_MIN_FREQUENCY_TASK:
					st.Limit = RF32HW->GetGenerator(st.Generator)->GetMinFrequency();
					break;
	
					// max frequency
				case UTL_RF_GENERATOR_MAX_FREQUENCY_TASK:
					st.Limit = RF32HW->GetGenerator(st.Generator)->GetMaxFrequency();
					break;
	
					// min level
				case UTL_RF_GENERATOR_MIN_LEVEL_TASK:
					st.Limit = RF32HW->GetGenerator(st.Generator)->GetMinLevel();
					break;
	
					// max level
				case UTL_RF_GENERATOR_MAX_LEVEL_TASK:
					st.Limit = RF32HW->GetGenerator(st.Generator)->GetMaxLevel();
					break;
	
					// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_REVISION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_REVISION : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_REVISION(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_REVISION::Write()");
	
			// get reference to struct
			const UTL_RF_REVISION_STRUCT& st = (const UTL_RF_REVISION_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// check task
			switch (st.Task)
			{
				// brick revision
				case UTL_RF_REVISION_BRICK_TASK:
                    if(using_sim)
                        st.Revision = 0x08;
                    else
					    st.Revision = RF32HW->GetBrick(st.Brick) ? RF32HW->GetBrick(st.Brick)->GetRevision() : 0;   
					break;
	
					// mux module revision
				case UTL_RF_REVISION_MUX_TASK:
                    if(using_sim)
                        st.Revision = 0x06;
                    else
					    st.Revision = RF32HW->GetMuxModule(st.Brick, st.Module) ? RF32HW->GetMuxModule(st.Brick, st.Module)->GetRevision() : 0;   
					break;
	
					// port module revision
				case UTL_RF_REVISION_PORT_TASK:
                    if(using_sim)
                        st.Revision = 0x06;
                    else
					    st.Revision = RF32HW->GetPortModule(st.Brick, st.Module) ? RF32HW->GetPortModule(st.Brick, st.Module)->GetRevision() : 0;   
					break;
	
					// module revision
				case UTL_RF_REVISION_MODULE_TASK:
                    if(using_sim)
                        st.Revision = 0x06;
                    else
    					st.Revision = RF32HW->GetModule(st.Brick, st.Module) ? RF32HW->GetModule(st.Brick, st.Module)->GetRevision() : 0;   
					break;

					// probe modules
				case UTL_RF_REVISION_PROBE_TASK:
					st.Brick = RF32HW->ProbeTestModule();   
					break;
	
					// brick revision
				case UTL_RF_REVISION_DUMP_TASK:
					if (RF32HW->GetBrick(st.Brick))
						RF32HW->GetBrick(st.Brick)->Dump();
					break;
	
					// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_REGISTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_REGISTER : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_REGISTER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_TEST_REG::Write()");
			
			// get reference to struct
			const UTL_RF_REGISTER_STRUCT& st = (const UTL_RF_REGISTER_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();
	
			// check task
			switch (st.Task)
			{
				// brick write
				case UTL_RF_REGISTER_BRICK_WRITE_TASK:
					if (RF32HW->GetBrick(st.Brick))
						RF32HW->GetBrick(st.Brick)->WriteReg16(st.Address, st.Value);
					break;
	
					// brick read
				case UTL_RF_REGISTER_BRICK_READ_TASK:
					st.Value = RF32HW->GetBrick(st.Brick) ? RF32HW->GetBrick(st.Brick)->ReadReg16(st.Address, (const unsigned short)st.Value) : 0;   
					break;
	
					// mux module write
				case UTL_RF_REGISTER_MUX_WRITE_TASK:
					if (RF32HW->GetMuxModule(st.Brick, st.Module))
						RF32HW->GetMuxModule(st.Brick, st.Module)->WriteReg16(st.Address, st.Value);
					break;
	
					// mux module read
				case UTL_RF_REGISTER_MUX_READ_TASK:
					st.Value = RF32HW->GetMuxModule(st.Brick, st.Module) ? RF32HW->GetMuxModule(st.Brick, st.Module)->ReadReg16(st.Address, 0) : 0;   
					break;
	
					// port module write
				case UTL_RF_REGISTER_PORT_WRITE_TASK:
					if (RF32HW->GetPortModule(st.Brick, st.Module))
						RF32HW->GetPortModule(st.Brick, st.Module)->WriteReg16(st.Address, st.Value);
					break;
	
					// port module read
				case UTL_RF_REGISTER_PORT_READ_TASK:
					st.Value = RF32HW->GetPortModule(st.Brick, st.Module) ? RF32HW->GetPortModule(st.Brick, st.Module)->ReadReg16(st.Address, 0) : 0;   
					break;
	
					// module write
				case UTL_RF_REGISTER_MODULE_WRITE_TASK:
					if (RF32HW->GetModule(st.Brick, st.Module))
						RF32HW->GetModule(st.Brick, st.Module)->WriteReg16(st.Address, st.Value);
					break;

					// module read
				case UTL_RF_REGISTER_MODULE_READ_TASK:
					st.Value = RF32HW->GetModule(st.Brick, st.Module) ? RF32HW->GetModule(st.Brick, st.Module)->ReadReg16(st.Address, (const unsigned short)st.Value) : 0;   
                    break;
                    
					// invalid task
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MONITOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MONITOR : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_MONITOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MONITOR::Write()");

			// get reference to struct
			const UTL_RF_MONITOR_STRUCT& st = (const UTL_RF_MONITOR_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();
	
			// check task
			st.Result = -200.0;
			switch (st.Task)
			{
				// brick monitors
				case UTL_RF_MONITOR_BRICK_TASK:
				
                    if (st.BrickMonitor == RF_BRICK_ADC_TEMP || st.BrickMonitor == RF_BRICK_BOARD_TEMP)
                    {
                        UTL_ReportWarning("Brick Temp Monitors (RF_BRICK_ADC_TEMP, RF_BRICK_BOARD_TEMP) have not been implemented in RF32");
                        return;
                    }
                    
					if (RF32HW->GetBrick(st.Brick))
						st.Result = RF32HW->GetBrick(st.Brick)->ReadMonitor(st.BrickMonitor);
					break;
	
					// mux module monitors
				case UTL_RF_MONITOR_MUX_TASK:    
					if (RF32HW->GetMuxModule(st.Brick, st.Module))
						st.Result = RF32HW->GetMuxModule(st.Brick, st.Module)->ReadMonitor(st.MuxMonitor);
					break;
	
					// mux module detectors
				case UTL_RF_MONITOR_MUX_DETECTOR_TASK:    
					{
						// check for valid input
						if (RF32HW->GetMuxInputValid(st.Brick, st.Module, st.MuxMode))
						{
							// define detector's brick #
							RF_BRICK brick = (st.MuxMode == RF_MUX_OTHER_BRICK ? RF32_OTHER_BRICK(st.Brick) : (RF_BRICK)st.Brick);
	
							// determine detector's mux module #
							RF_MODULE module = st.Module;
							if (st.MuxMode != RF_MUX_INPUT_A && st.MuxMode != RF_MUX_INPUT_B)
								module = (st.MuxMode == RF_MUX_LO_MUX ? RF_MODULE_3 : RF32_OTHER_MUX(st.Module));
	
							// determine detector
							RF_MUX_MONITOR detector = RF_MUX_DETECTOR_1;
							if ((st.Module == 1 && (st.MuxMode == RF_MUX_INPUT_B || st.MuxMode == RF_MUX_LO_MUX)) || (st.Module == 2 && st.MuxMode == RF_MUX_OTHER_MUX))
								detector = RF_MUX_DETECTOR_2;
	
							// read detector
							if (RF32HW->GetMuxModule(brick, module))
								st.Result = RF32HW->GetMuxModule(brick, module)->ReadMonitor(detector);
						}
						break;
					}
	
					// port module monitors
				case UTL_RF_MONITOR_PORT_TASK:    
					if (RF32HW->GetPortModule(st.Brick, st.Module))
						st.Result = RF32HW->GetPortModule(st.Brick, st.Module)->ReadMonitor(st.PortMonitor, st.DetectorWait);
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_MATRIX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_IF_MATRIX : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_IF_MATRIX(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_IF_MATRIX::Write()");
	
			// get reference to struct
			const UTL_RF_IF_MATRIX_STRUCT& st = (const UTL_RF_IF_MATRIX_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// get pointer to brick object
			RF32_BRICK* brick = RF32HW->GetBrick(st.Brick);
			if (!brick)
				return;
			// check task
			switch (st.Task)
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
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_MUX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_MUX : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_SOURCE_MUX(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SOURCE_MUX::Write()");
	
			// get reference to struct
			const UTL_RF_SOURCE_MUX_STRUCT& st =(const UTL_RF_SOURCE_MUX_STRUCT&) value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// check task
			switch (st.Task)
			{
				// source task
				case UTL_RF_SOURCE_MUX_TASK:
					{
						// check for valid input mode
						st.Valid = RF32HW->GetMuxInputValid(st.Brick, st.Module, st.Mode);
						if (st.Valid)
						{
							// get generator # and the corresponding brick #
							RF_GENERATOR generator = RF32HW->GetGeneratorMux(st.Brick, st.Module, st.Mode);
							RF_BRICK brick_generator = RF32_BRICK_GEN(generator);
	
							// setup main mux module input
							RF32HW->GetMuxModule(st.Brick, st.Module)->SetInput(st.Mode);
	
							// setup mux module if generator from other brick
							if (brick_generator != st.Brick)
								RF32HW->GetMuxModule(brick_generator, RF_MODULE_1)->SetInput(RF_MUX_OTHER_BRICK);
	
							// setup other mux module if input B mode
							if (st.Mode == RF_MUX_INPUT_B)
								RF32HW->GetMuxModule(st.Brick, RF_MODULE_2)->SetInput(RF_MUX_OTHER_MUX);
	
							// setup other mux module if other mux mode
							if (st.Mode == RF_MUX_OTHER_MUX)
								RF32HW->GetMuxModule(st.Brick, RF_MODULE_1)->SetInput(RF_MUX_INPUT_B);
	
							// calculate gain and setup generator
							double gain = RF32_13FT_CABLE(st.Frequency[0]);
							gain += RF32_CONFIG::GetGain(st.Frequency[0], st.Mode);
							if (brick_generator != st.Brick)
								gain += RF32_CONFIG::GetGain(st.Frequency[0], RF_MUX_OTHER_BRICK);
							if (st.Mode == RF_MUX_INPUT_B)
								gain += RF32_CONFIG::GetGain(st.Frequency[0], RF_MUX_OTHER_MUX);
							if (st.Mode == RF_MUX_OTHER_MUX)
								gain += RF32_CONFIG::GetGain(st.Frequency[0], RF_MUX_INPUT_B);
							RF32HW->GetGenerator(generator)->SetFrequencyAndLevel(st.Frequency[0], st.Level[0] - gain);
	
							// debug
							if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "GAIN=%f\n", gain);
						}
	
						break;
					}
	
					// source 2 tones task
				case UTL_RF_SOURCE_MUX_2TONE_TASK:
					break;
	
					// generator id task
				case UTL_RF_SOURCE_MUX_GENERATOR_ID_TASK:
					st.Generator = RF32HW->GetGeneratorMux(st.Brick, st.Module, st.Mode);
					break;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_PORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_SOURCE_PORT : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_SOURCE_PORT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SOURCE_PORT::Write()");
	
			// get reference to struct
			const UTL_RF_SOURCE_PORT_STRUCT& st =(const UTL_RF_SOURCE_PORT_STRUCT&) value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();
	
			// determine first port based on brick and port module #s
			RF_PORT port = RF32_FIRST_PORT(st.Brick, st.Module);
	
			// determine mux based on port module's input
			RF_MODULE mux = (st.Mode == RF_PORT_SRC_MODE_A ? RF_MODULE_1 : RF_MODULE_2);
	
			// determine generator based on brick and mux #s (just for mux input A)
			RF_GENERATOR generator = RF32HW->GetGeneratorMux(st.Brick, mux, RF_MUX_INPUT_A);
	
			// if valid generator
			if (generator)
			{
				// determine brick # wher generator is connected to
				RF_BRICK brick_generator = RF32_BRICK_GEN(generator);
	
				// setup mux module where generator is directly connected to
				RF32HW->GetMuxModule(st.Brick, mux)->Set(RF_MUX_INPUT_A, 0.0, RF32_MUX_MOD_PORT_PORT(port), 0.0, true);
	
				// setup mux module if generator from other brick
				if (brick_generator != st.Brick)
					RF32HW->GetMuxModule(brick_generator, RF_MODULE_1)->SetInput(RF_MUX_OTHER_BRICK);
	
				// calculate generator level (considering cables mux(s) routing)
				RF32_SRC_FACTORS factors; factors.mux_dsa_in = 0.0; factors.mux_gain = true;
				double gain = RF32_13FT_CABLE(st.Frequency) + RF32_CONFIG::GetGain(st.Frequency, factors);
				if (brick_generator != st.Brick)
					gain += (RF32_CONFIG::GetGain(st.Frequency, RF_MUX_OTHER_BRICK) + RF32_2FT_CABLE(st.Frequency));
	
				// setup generator
				double level = st.Level - gain;
				RF32HW->GetGenerator(generator)->SetFrequencyAndLevel(st.Frequency, level);
	
				// debug
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "MUX=%d GEN=%d GAIN=%f LEVEL=%f\n", mux, generator, gain, level);
			}
	
			// return status
			st.Valid = generator; 
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_LO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_LO : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_LO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_LO::Write()");
	
			// get reference to struct
			const UTL_RF_SOURCE_PORT_STRUCT& st =(const UTL_RF_SOURCE_PORT_STRUCT&) value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();
	
			// determine first port based on brick and port module #s
			RF_PORT port = RF32_FIRST_PORT(st.Brick, st.Module);
	
			// determine generator based on brick and mux #s
			RF_GENERATOR generator = RF32HW->GetGeneratorMux(st.Brick, RF_MODULE_3, st.Mode == RF_PORT_SRC_MODE_A ? RF_MUX_INPUT_A : RF_MUX_INPUT_B);
	
			// if valid generator
			if (generator)
			{
				// determine brick # wher generator is connected to
				RF_BRICK brick_generator = (generator == RF_GENERATOR_5 ? (RF_BRICK)st.Brick : RF32_BRICK_GEN(generator));
	
				// setup mux module where generator is directly connected to
				RF32HW->GetMuxModule(st.Brick, RF_MODULE_3)->Set(RF_MUX_INPUT_A, 0.0, RF32_MUX_MOD_PORT_PORT(port), 0.0, (st.Frequency <= RF32_LO_MUX_SWITCH_FREQUENCY_1 || st.Frequency >= RF32_LO_MUX_SWITCH_FREQUENCY_2));
	
				// setup mux module if no lo generator
				if (generator != RF_GENERATOR_5)
					RF32HW->GetMuxModule(st.Brick, RF32_MUX_GEN(generator))->SetInput(RF_MUX_OTHER_MUX);
	
				// setup mux module if generator from other brick
				if (brick_generator != st.Brick)
					RF32HW->GetMuxModule(brick_generator, RF_MODULE_1)->SetInput(RF_MUX_OTHER_BRICK);
	
				// calculate generator level considering cables mux(s) routing
				RF32_SRC_FACTORS factors; factors.mux_dsa_in = 0.0; factors.mux_gain = true;
				double gain = RF32_13FT_CABLE(st.Frequency) + RF32_CONFIG::GetGain(st.Frequency, factors);
				if (brick_generator != st.Brick)
					gain += (RF32_CONFIG::GetGain(st.Frequency, RF_MUX_OTHER_BRICK) + RF32_2FT_CABLE(st.Frequency));
	
				// setup generator
				double level = st.Level - gain;
				RF32HW->GetGenerator(generator)->SetFrequencyAndLevel(st.Frequency, level);
	
				// debug
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "GEN=%d GAIN=%f LEVEL=%f\n", generator, gain, level);
			}
	
			// return status
			st.Valid = generator; 
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DIGITIZER_LO_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets LO Tuning Word (dighsb)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DIGITIZER_LO_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
		public:
		
		// constructor
		UTL_RF32_PR_DIGITIZER_LO_FREQUENCY(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0) 
		{
		}
		
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value) 
		{
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
		
			// loop pins and data
			utl_IPinMLIter i_pin;
			utl_IRFloatM1DIter i_loFrequency(value, i_pin);
			for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
			{
				int slot    = (*i_pin).GetBoardSlot();
				int channel = (*i_pin).GetBoardChannel();
		
				// set tuning word
				StiDigHsb*          dighsbDriver = (StiDigHsb*)GetIDriverPointer(TH_SLOT_DIGHSB);
				StiDigHsbBoard*     board        = dighsbDriver->GetBoard(slot); 
				StiDigHsbShadow*    shadow       = board->GetShadowPtr(); 
		
				dighsbDriver->SetLoFrequency(slot, channel, *i_loFrequency, shadow->GetClockFreq());
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_INFO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MEASURE_INFO : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_MEASURE_INFO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MEASURE_INFO::Write()");
	
			// get reference to struct
			const UTL_RF_MEASURE_INFO_STRUCT& st = (const UTL_RF_MEASURE_INFO_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// check task
			switch (st.Task)
			{
				case UTL_RF_MEASURE_INFO_MAX_LEVEL_TASK:    
					st.Level = RF32_DATA::GetMeasureMaxLevel(st.Path, st.Frequency, st.UseDetector);
					break;
	
				case UTL_RF_MEASURE_INFO_POWER_AVERAGE_TASK:    
					st.PowerAverage = RF32_MATH::PowerAverage(st.TimeDomain, st.Averages);
					break;

				case UTL_RF_MEASURE_INFO_SWEPT_TUNING_WORDS_TASK:
					{
						RF32_SWEPT_MEASURE_STEP_SETTING stepdata = RF32_DATA::GetSweptMeasureStepData(st.FreqIndex);
						st.SWGTuningWord = stepdata.swgTuningWord;
						st.DDCTuningWord = stepdata.ddcTuningWord;
					}
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MUX_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MUX_SETUP : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_MUX_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MUX_SETUP::Write()");
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// get reference to struct
			const UTL_RF_MUX_SETUP_STRUCT& st = (const UTL_RF_MUX_SETUP_STRUCT&)value;
	
			// get pointer to mux module object
			RF32_MUX_MODULE* mux = RF32HW->GetMuxModule(st.Brick, st.Module);
	
			// report error if invalid module
			if (!mux)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mux module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RF32HW->DisableSBCClock();
				return;
			}
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_MUX_SETUP_RESET_TASK:    
					mux->Reset(false);   
					break;
	
				case UTL_RF_MUX_SETUP_TASK:    
					mux->Set(st.Mode, st.DSAIn, (RF_PORT)(int)(st.Port), st.DSAOut, st.Gain);   
					break;
	
				case UTL_RF_MUX_SETUP_INPUT_TASK:    
					mux->SetInput(st.Mode, st.DSAIn);   
					break;
	
				case UTL_RF_MUX_SETUP_INPUT_DSA_TASK:    
					mux->SetInputDSA(st.Mode, st.DSAIn);   
					break;
	
				case UTL_RF_MUX_SETUP_OUTPUT_TASK:   
					if (st.Port == UTL_VOID)
					{
						const bool *ports, *dummy;
						st.Ports.GetPointers(ports, dummy);
						mux->SetOutput(st.DSAOut, st.Gain, ports);  
					}
					else
						mux->SetOutput(st.DSAOut, st.Gain, st.Port);  
					break;
	
				case UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK:    
					if (!(st.Port == UTL_VOID))
						mux->SetOutputDSA(st.DSAOut, st.Port);
					else if (!(st.Ports == UTL_VOID))
					{
						const bool *ports, *dummy;
						st.Ports.GetPointers(ports, dummy);
						mux->SetOutputDSA(st.DSAOut, ports);   
					}
					else
					{
						const double *dsas_out, *dummy;
						st.DSAsOut.GetPointers(dsas_out, dummy);
						mux->SetOutputDSA(dsas_out);   
					}
					break;
	
				case UTL_RF_MUX_SETUP_OUTPUT_TERMINATED_TASK:   
					if (st.Port == UTL_VOID)
					{
						const bool *ports, *dummy;
						st.Ports.GetPointers(ports, dummy);
						mux->ResetPort(ports);  
					}
					else
						mux->ResetPort(st.Port);  
					break;
	
				case UTL_RF_MUX_SETUP_DUMP_TASK:  
					mux->Dump(); 
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RF32HW->DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PORT_SETUP_SRC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_PORT_SETUP_SRC : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_PORT_SETUP_SRC(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_PORT_SETUP_SRC::Write()");
	
			// get reference to struct
			const UTL_RF_PORT_SETUP_SRC_STRUCT& st = (const UTL_RF_PORT_SETUP_SRC_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// get pointer to port module
			RF32_PORT_MODULE* port = RF32HW->GetPortModule(st.Brick, st.Module);
	
			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RF32HW->DisableSBCClock();
				return;
			}
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_PORT_SETUP_SRC_RESET_TASK:    
					port->Reset(false);   
					break;
	
				case UTL_RF_PORT_SETUP_SRC_TASK:    
					port->SetSrcIn(st.Mode, st.DSAIn, st.Gain ? RF_PORT_SRC_GAIN_ON : RF_PORT_SRC_GAIN_OFF);   
					port->SetSrcOut(st.Port, st.DSAOut);  
					break;
	
				case UTL_RF_PORT_SETUP_SRC_INPUT_TASK:    
					port->SetSrcIn(st.Mode, st.DSAIn, st.Gain ? RF_PORT_SRC_GAIN_ON : RF_PORT_SRC_GAIN_OFF);   
					break;
	
				case UTL_RF_PORT_SETUP_SRC_INPUT_DSA_TASK:    
					port->SetSrcDSA(st.DSAIn, st.Mode);   
					break;
	
				case UTL_RF_PORT_SETUP_SRC_OUTPUT_TASK:   
					port->SetSrcOut(st.Port, st.DSAOut);  
					break;
	
				case UTL_RF_PORT_SETUP_SRC_OUTPUT_DSA_TASK:    
					port->SetPortDSA(st.DSAOut, st.Port);   
					break;
	
				case UTL_RF_PORT_SETUP_SRC_NOISE_TASK:    
					port->SetSrcIn(RF_PORT_SRC_MODE_ISOLATED, 31.75, RF_PORT_SRC_NOISE);   
					port->SetSrcOut(st.Port, 0.0);  
					port->SetSrcNoise(st.Noise);   
					break;
	
				case UTL_RF_PORT_SETUP_SRC_DUMP_TASK:  
					port->Dump(); 
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RF32HW->DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PORT_SETUP_RCV
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_PORT_SETUP_RCV : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_PORT_SETUP_RCV(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_PORT_SETUP_RCV::Write()");
	
			// get reference to struct
			const UTL_RF_PORT_SETUP_RCV_STRUCT& st = (const UTL_RF_PORT_SETUP_RCV_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// get pointer to port module object
			RF32_PORT_MODULE* port = RF32HW->GetPortModule(st.Brick, st.Module);
	
			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RF32HW->DisableSBCClock();
				return;
			}
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_PORT_SETUP_RCV_RESET_TASK:    
					port->Reset(false);   
					break;
	
				case UTL_RF_PORT_SETUP_RCV_TASK:    
					port->SetRcvIn(st.Port, st.Mode, st.DSAIn, st.Gain1 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF);   
					port->SetRcvRF(st.Gain2 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF, st.Discriminator, st.Gain3 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF);   
					port->SetRcvLO(st.LOTerminated, st.LOLowFrequency);   
					port->SetRcvIF(st.Diplexer, st.DSA, st.Filter);   
					break;
	
				case UTL_RF_PORT_SETUP_RCV_INPUT_TASK:    
					port->SetRcvIn(st.Port, st.Mode, st.DSAIn, st.Gain1 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF);   
					break;
	
				case UTL_RF_PORT_SETUP_RCV_RF_TASK:    
					port->SetRcvRF(st.Gain2 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF, st.Discriminator, st.Gain3 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF);   
					if (st.LOTerminated != UTL_VOID && st.LOLowFrequency != UTL_VOID)
						port->SetRcvLO(st.LOTerminated, st.LOLowFrequency);
					break;
	
				case UTL_RF_PORT_SETUP_RCV_DISCRIMINATOR_TASK:
					port->SetRcvRFDiscriminator(st.Discriminator);   
					break;
	
				case UTL_RF_PORT_SETUP_RCV_IF_TASK:    
					port->SetRcvIF(st.Diplexer, st.DSA, st.Filter);   
					break;
	
				case UTL_RF_PORT_SETUP_RCV_INPUT_DSA_TASK:    
					port->SetPortDSA(st.DSAIn, st.Port);
					break;
	
				case UTL_RF_PORT_SETUP_RCV_DUMP_TASK:  
					port->Dump(); 
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RF32HW->DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock(false);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PORT_DISCRIMINATOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set the port module discriminator
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_PORT_DISCRIMINATOR : public UTL_PROPERTY_ENUM_PM1D<RF_PORT_DISCRIMINATOR>
{
	public:
	
		// constructor
		UTL_RF32_PR_PORT_DISCRIMINATOR(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
		UTL_PROPERTY_ENUM_PM1D<RF_PORT_DISCRIMINATOR> (property_id, description, maxChannels, RF_PORT_DISCRIMINATOR_BYPASS) 
		{
		}
	
		// write
		void Write(const utl_IPinML& pins, const RFPortDiscriminatorM1D& value)
		{
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			RFPortDiscriminatorS discriminator = value.GetScalarValue();
			utl_IPinMLIter i_pin;
			for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
				RF32HW->GetPortModule((RF_PORT)(*i_pin).GetBoardChannel())->SetRcvRFDiscriminator(discriminator);

			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PORT_OUTPUT_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port input DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_PORT_OUTPUT_DSA : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_RF32_PR_PORT_OUTPUT_DSA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels) : 
		UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxChannels, 0.0) 
		{
		}
	
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value) 
		{
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// loop pins and data
			utl_IPinMLIter i_pin;
			utl_IRFloatM1DIter i_dsa(value, i_pin);
			for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
			{
				// get port
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
	
				// set dsa
				RF32HW->GetPortModule(port)->SetPortDSA(*i_dsa, RF32_PORT_MOD_PORT_PORT(port));
			}

			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MODULE_FLASH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MODULE_FLASH : public UTL_PROPERTY_STRUCT
{
	public:
		// constructor
		UTL_RF32_PR_MODULE_FLASH(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MODULE_FLASH::Write()");
	
			// get reference to struct
			const UTL_RF_MODULE_FLASH_STRUCT& st = (const UTL_RF_MODULE_FLASH_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// get pointer to module object
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			RF32_MODULE* module = RF32HW->GetModule(st.Brick, st.Module);
	
			// report error if invalid module
			if (!module)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				RF32HW->DisableSBCClock();
				return;
			}
	
            Core::Eeprom &flashMem(module->getConfigMod().getFlashMem());
            if (!flashMem.getSize()) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FlashMemory not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				RF32HW->DisableSBCClock();
				return;
            }

			// check task
			switch (st.Task)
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
					// turn off SBC Clock
					RF32HW->DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PORT_DIG_POT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_PORT_DIG_POT : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_PORT_DIG_POT(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_PORT_DIG_POT::Write()");
	
			// get reference to struct
			const UTL_RF_PORT_DIG_POT_STRUCT& st = (const UTL_RF_PORT_DIG_POT_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// get pointer to port module object
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			RF32_PORT_MODULE* port = RF32HW->GetPortModule(st.Brick, st.Module);
	
			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RF32HW->DisableSBCClock();
				return;
			}
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_PORT_DIG_POT_TASK:
					port->SetDigitalPotentiometer((short)st.DigPot / 2 + 1, (short)st.DigPot % 2 + 1, st.Value);
					break;
	
				case UTL_RF_PORT_DIG_POT_CAL_PA_TASK: // All power control moved to config driver, including PA cal.
                    port->getConfigMod().calibratePA(hwc, st.DigPot, true);
					break;
	
                case UTL_RF_PORT_DIG_POT_RESET_PA_TASK: // Trigger a powerup reset sequence.
					port->getConfigMod().hwProbe(hwc);
					port->getConfigMod().configFinalize(hwc, Core::InstrumentConfig::Update);
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RF32HW->DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MODULE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MODULE_SETUP : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_MODULE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MODULE_SETUP::Write()");
	
			// get reference to struct
			const UTL_RF_MODULE_SETUP_STRUCT& st = (const UTL_RF_MODULE_SETUP_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// get pointer to module
			RF32_MODULE* module = RF32HW->GetModule(st.Brick, st.Module);
	
			// report error if invalid module
			if (!module)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RF32HW->DisableSBCClock();
				return;
			}
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_MODULE_SETUP_RESET_TASK:    
                    switch(module->GetType())
                    {
                        case RF32_MODULE_MUX:
                            {
                                RF32_MUX_MODULE * muxModule = (RF32_MUX_MODULE *) module;
                                muxModule->Reset(false);
                            }
                            break;
                            
                        case RF32_MODULE_PORT:
                            {
                                RF32_PORT_MODULE * portModule = (RF32_PORT_MODULE *) module;
                                portModule->Reset(false);
                            }
                            break;
                            
                        default:    
                            break;
                    }  
					break;
			
				case UTL_RF_MODULE_SETUP_DUMP_TASK:
                    switch(module->GetType())
                    {
                        case RF32_MODULE_MUX:
                            {
                                RF32_MUX_MODULE * muxModule = (RF32_MUX_MODULE *) module;
                                muxModule->Dump();
                            }
                            break;
                            
                        case RF32_MODULE_PORT:
                            {
                                RF32_PORT_MODULE * portModule = (RF32_PORT_MODULE *) module;
                                portModule->Dump();
                            }
                            break;
                            
                        default:    
                            break;
                    }  
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RF32HW->DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MUX_DSA_CAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MUX_DSA_CAL : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_MUX_DSA_CAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MUX_DSA_CAL::Write()");
	
			// get reference to struct
			const UTL_RF_MUX_DSA_CAL_STRUCT& st = (const UTL_RF_MUX_DSA_CAL_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();

			// get pointer to module object
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			RF32_MUX_MODULE* mux = RF32HW->GetMuxModule(st.Brick, st.Module);
	
			// report error if invalid module
			if (!mux)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mux module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				// turn off SBC Clock
				RF32HW->DisableSBCClock();
				return;
			}
	
            Core::Eeprom &flashMem(mux->getConfigMod().getFlashMem());
            if (!flashMem.getSize()) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FlashMemory not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
            }

			// check task
			switch (st.Task)
			{
				case UTL_RF_MUX_DSA_CAL_WRITE_TASK:
					{
                        if (flashMem.clear(hwc, 0x00, 0x200) < 0x1ff) { // Core::Eeprom operates with bytes.
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
							RF32HW->DisableSBCClock();
                            return;
                        }
                        if (flashMem.clear(hwc, 0x200, 0x200) < 0x3ff) { // Core::Eeprom operates with bytes.
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
							RF32HW->DisableSBCClock();
                            return;
                        }
                        unsigned short signature = 0xA501;
                        if (!flashMem.write(hwc, 0, (unsigned char*)&signature, 2)) { // Core::Eeprom operates with bytes.
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Address", IntS(0), "Values", IntS(160), __FILE__, __LINE__);
							RF32HW->DisableSBCClock();
                            return;
                        }
						unsigned short data[160];
						for (unsigned short amp = 0 ; amp < 2 ; amp++)
						{
							for (unsigned short frequency_index = 0 ; frequency_index < 160 ; frequency_index++)
							{
								data[frequency_index] = 0x0000;
								for (unsigned short dsa = 0 ; dsa < 4 ; dsa++)
									data[frequency_index] |= ((amp ? st.AmpOn[dsa][frequency_index] : st.AmpOff[dsa][frequency_index]) << (dsa << 2));
							}
                            if (!flashMem.write(hwc, (amp * 160 + 1)*2, (unsigned char*)data, 160*2)) { // Core::Eeprom operates with bytes.
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Address", IntS(amp * 160 + 1), "Values", IntS(160), __FILE__, __LINE__);
							    RF32HW->DisableSBCClock();
                                return;
                            }
						}
                        if (!flashMem.write(hwc, 321*2, (unsigned char*)&signature, 2)) { // Core::Eeprom operates with bytes.
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Address", IntS(321), "Values", IntS(1), __FILE__, __LINE__);
							RF32HW->DisableSBCClock();
                            return;
                        }
					}
					break;
	
				case UTL_RF_MUX_DSA_CAL_READ_TASK:
					{
						// check first signature
						unsigned short signature;
                        if (!flashMem.read(hwc, 0, (unsigned char*)&signature, 2)) {  // Core::Eeprom operates with bytes.
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
							RF32HW->DisableSBCClock();
							return;
						}
						if ((signature >> 8) != 0xA5) {
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid flash signature", UTL_VOID, NO_SITES, "Signature", UnsignedS(signature), __FILE__, __LINE__);
							RF32HW->DisableSBCClock();
							return;
						}
	
						// read all data
						for (unsigned short amp = 0 ; amp < 2 ; amp++) {
							unsigned short data[160];
                            if (!flashMem.read(hwc, 1*2, (unsigned char*)data, 160*2)) { // Core::Eeprom operates with bytes.
								UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
								RF32HW->DisableSBCClock();
								return;
							}
							for (unsigned short frequency_index = 0 ; frequency_index < 160 ; frequency_index++)
								for (unsigned short dsa = 0 ; dsa < 4 ; dsa++)
									st.AmpOff[dsa][frequency_index] = (data[frequency_index] >> (dsa << 2)) & 0x0007;
                            if (!flashMem.read(hwc, 161*2, (unsigned char*)data, 160*2)) { // Core::Eeprom operates with bytes.
								UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
								RF32HW->DisableSBCClock();
								return;
							}
							for (unsigned short frequency_index = 0 ; frequency_index < 160 ; frequency_index++)
								for (unsigned short dsa = 0 ; dsa < 4 ; dsa++)
									st.AmpOn[dsa][frequency_index] = (data[frequency_index] >> (dsa << 2)) & 0x0007;
						}
	
						// check second signature
                        if (!flashMem.read(hwc, 321*2, (unsigned char*) &signature, 1*2)) { // Core::Eeprom operates with bytes.
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
							RF32HW->DisableSBCClock();
							return;
						}
						if ((signature >> 8) != 0xA5) {
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid flash signature", UTL_VOID, NO_SITES, "Signature", UnsignedS(signature), __FILE__, __LINE__);
							RF32HW->DisableSBCClock();
							return;
						}
					}
					break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RF32HW->DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MODULE_SWITCHES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_MODULE_SWITCHES : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		UTL_RF32_PR_MODULE_SWITCHES(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}
	
		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MODULE_SWITCHES::Write()");
	
			// get reference to struct
			const UTL_RF_MODULE_SWITCHES_STRUCT& st = (const UTL_RF_MODULE_SWITCHES_STRUCT&)value;
	
      // check system
      if (_rf_system != RF_SYSTEM_DRAGON)
        return;	
	
			RF32_BRICK* brick = RF32HW->GetBrick(st.Brick);
			if (!brick)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid brick selected", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), "Brick Number", st.Brick, __FILE__, __LINE__);
				return;
			}
        
			// turn on SBC Clock
			RF32HW->EnableSBCClock();
	
			// check task
			switch (st.Task)
			{
				case UTL_RF_MODULE_SWITCHES_MUX_TASK:    
					RF32HW->GetMuxModule(st.Brick, st.Module)->FlipSwitch((RF_MUX_SWITCH)st.Switch);   
					break;
	
				case UTL_RF_MODULE_SWITCHES_PORT_TASK:    
					RF32HW->GetPortModule(st.Brick, st.Module)->FlipSwitch((RF_PORT_SWITCH)st.Switch);   
					break;
	
                case UTL_RF_MODULE_SWITCHES_GET_COUNT_TASK:
                    brick->GetRelayCountData(st.SwitchCountData);
                    break;
                    
                case UTL_RF_MODULE_SWITCHES_SET_COUNT_TASK:
                    brick->SetRelayCountData(st.SwitchCountData);
                    break;
	
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					// turn off SBC Clock
					RF32HW->DisableSBCClock();
					return;
			}
	
			// turn off SBC Clock
			RF32HW->DisableSBCClock();
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source attenuation mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_RF32_PR_DEBUG : public UTL_PROPERTY_ENUM_S<RF_DEBUG>
{
	public:
	
		// constructor
		UTL_RF32_PR_DEBUG(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
		UTL_PROPERTY_ENUM_S<RF_DEBUG> (property_id, description, RF_DEBUG_OFF) 
		{
		}
	
		// write
		void Write(const RFDebugS& debug)
		{
			RF32Debug = debug;
			RF32DebugActive = (debug != RF_DEBUG_OFF);
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::RegisterDiagProperties()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_DRIVER::RegisterDiagProperties (int maxChannels)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("RegisterDiagProperties()");

	// register properties
	RegisterProperty (new UTL_RF32_PR_CONFIGURATION       (UTL_RF_PR_CONFIGURATION,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_DEBUG               (UTL_RF_PR_DEBUG,               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_GENERATOR           (UTL_RF_PR_GENERATOR,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_IF_MATRIX           (UTL_RF_PR_IF_MATRIX,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_LO                  (UTL_RF_PR_LO,                  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_MEASURE_INFO        (UTL_RF_PR_MEASURE_INFO,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_MODULE_FLASH        (UTL_RF_PR_MODULE_FLASH,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_MODULE_SWITCHES     (UTL_RF_PR_MODULE_SWITCHES,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_MONITOR             (UTL_RF_PR_MONITOR,             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_MUX_DSA_CAL         (UTL_RF_PR_MUX_DSA_CAL,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_MUX_SETUP           (UTL_RF_PR_MUX_SETUP,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_MODULE_SETUP        (UTL_RF_PR_MODULE_SETUP,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_PORT_DIG_POT        (UTL_RF_PR_PORT_DIG_POT,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_PORT_DISCRIMINATOR  (UTL_RF_PR_PORT_DISCRIMINATOR,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));
	RegisterProperty (new UTL_RF32_PR_PORT_OUTPUT_DSA     (UTL_RF_PR_PORT_OUTPUT_DSA,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));
	RegisterProperty (new UTL_RF32_PR_PORT_SETUP_RCV      (UTL_RF_PR_PORT_SETUP_RCV,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_PORT_SETUP_SRC      (UTL_RF_PR_PORT_SETUP_SRC,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_REGISTER            (UTL_RF_PR_REGISTER,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_REVISION            (UTL_RF_PR_REVISION,            (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_SOURCE_MUX          (UTL_RF_PR_SOURCE_MUX,          (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_SOURCE_PORT         (UTL_RF_PR_SOURCE_PORT,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RF32_PR_DIGITIZER_LO_FREQUENCY(UTL_RF_PR_DIGITIZER_LO_FREQUENCY, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));
}

