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
#include "include/dev/UTLRFDiagSupport.h"
#include "udc_driver.h"
#include "udc_hardware.h"

using namespace LTXC;
using namespace mmWave_UpDownConverter;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
	RF_SYSTEM _system = RF_SYSTEM_REDDRAGON; // Default setting disables UDC access.

	// temporarely enable SBC Clock, disable guaranteed since it's called in dtor
	class SBCClock {
		Core::HWContext &_hwc;
		bool _keepEnabled;
	public:
		SBCClock(Core::HWContext &h, bool kEna = true):
			_hwc(h), _keepEnabled(kEna) {
			UDC_HARDWARE::get().setSbcClock(_hwc, 1); // turn on SBC Clock, needed to access registers.
		}

		~SBCClock() {
			UDC_HARDWARE::get().setSbcClock(_hwc, _keepEnabled); // turn off SBC Clock
		}
		void setKeepEnabledAtDisable(bool val) { _keepEnabled = val; }
	};
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_CONFIGURATION : public UTL_PROPERTY_STRUCT
{ // Diag access to various configuration parameters
public:

	UTL_UDC_PR_CONFIGURATION(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }

	void Write(const UTL_GENERIC_STRUCT& value) {
		const UTL_RF_CONFIGURATION_STRUCT& st((const UTL_RF_CONFIGURATION_STRUCT&)value);
		if (UDC_DRIVER::IsDebugActive())
			UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_CONFIGURATION::Write()"<<std::endl;

		if (st.Task == UTL_RF_CONFIGURATION_SYSTEM_TASK) // Check system Task first.
			_system = (RF_SYSTEM)((int)(st.UnsignedValue));
        			
		if (_system != RF_SYSTEM_UDC)
			return; // UDC not selected, other RF Area needs to process it.

		UDC_HARDWARE &udcHw(UDC_HARDWARE::get());

		switch(st.Task) {
		case UTL_RF_CONFIGURATION_SYSTEM_TASK: break; // Already did it.

		case UTL_RF_CONFIGURATION_BRICKS_TASK:     st.UnsignedValue = udcHw.getNumBricks();     break;
		case UTL_RF_CONFIGURATION_GENERATORS_TASK: st.UnsignedValue = udcHw.getNumGenerators(); break;

		case UTL_RF_CONFIGURATION_BRICK_SLOT: {
			RFSystem::MsbBrick *brick(udcHw.getBrick((RF_BRICK)((int)(st.UnsignedValue))));
			st.UnsignedValue = (!brick) ? -1 : brick->getInstrInfo().getSlotId();
			break;
		}

		case UTL_RF_CONFIGURATION_TASK_NUM:
		case UTL_RF_CONFIGURATION_GENERATOR_OPTIONS_TASK:
		case UTL_RF_CONFIGURATION_LO_GENERATORS_TASK:
		case UTL_RF_CONFIGURATION_AWGS_TASK:
		case UTL_RF_CONFIGURATION_DIGS_TASK:
		case UTL_RF_CONFIGURATION_DIG_TYPE_TASK:
		case UTL_RF_CONFIGURATION_DIG_SLOT_TASK:
		case UTL_RF_CONFIGURATION_MUX_TYPE_TASK: // mux type TODO remove task to become invalid
			st.UnsignedValue = 0; // Not applicable to UDC. Look at RFPort.
			break;

		case UTL_RF_CONFIGURATION_AWG_SLOT_TASK:  *(st.IntValue) = 0; break;
		case UTL_RF_CONFIGURATION_BRICK_NUM_TASK:
			st.UnsignedValue = 0; //REDDRAGON_BRICK_PORT((RF_PORT)(*st.IntValue));
			break;

		case UTL_RF_CONFIGURATION_MODULE_NUM_TASK:
			st.UnsignedValue = 0; //REDDRAGON_PORT_MOD((RF_PORT)(*st.IntValue));
			break;

		case UTL_RF_CONFIGURATION_PORT_OF_PORT_MODULE_NUM_TASK:
			st.UnsignedValue = 0; //REDDRAGON_PORT_MOD_PORT((RF_PORT)(*st.IntValue));
			break;

		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, 
							"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_REVISION : public UTL_PROPERTY_STRUCT
{ // Diag access to various revision info
public:
	UTL_UDC_PR_REVISION(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }

	void Write(const UTL_GENERIC_STRUCT& value) {
		if (UDC_DRIVER::IsDebugActive())
			UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_REVISION::Write()"<<std::endl;

		if (_system != RF_SYSTEM_UDC)
			return; // UDC not selected, other RF Area needs to process it.

		const UTL_RF_REVISION_STRUCT& st = (const UTL_RF_REVISION_STRUCT&)value;
		if (st.Task != UTL_RF_REVISION_PROBE_TASK) {
			st.Brick = RF_BRICK_NONE;
			return;
		}

		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		SBCClock sbcClock(hwc); // Enable sbcClock so we can talk.

		UDC_HARDWARE &udcHw(UDC_HARDWARE::get());
		UDC_BRICK *brick(udcHw.getBrick(st.Brick));
		RFSystem::MsbModule *mod(0);
		if (brick &&
			st.Task != UTL_RF_REVISION_DUMP_TASK && 
			st.Task != UTL_RF_REVISION_BRICK_TASK)
			mod = brick->getMsbModule(st.Module);				

		st.Revision = 0; // default return value;
		switch(st.Task) {
		case UTL_RF_REVISION_DUMP_TASK:   if (brick) brick->dump(hwc, std::cout); break;
		case UTL_RF_REVISION_BRICK_TASK:  if (brick) st.Revision = brick->readRevision(hwc); break;
		case UTL_RF_REVISION_MODULE_TASK: if (mod)   st.Revision = mod  ->readRevision(hwc); break;
		case UTL_RF_REVISION_MUX_TASK:    if (mod && mod->getConfigMod().isDistMod()) st.Revision = mod->readRevision(hwc); break;
		case UTL_RF_REVISION_PORT_TASK:   if (mod && mod->getConfigMod().isPortMod()) st.Revision = mod->readRevision(hwc); break;
		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES,
							"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_REGISTER : public UTL_PROPERTY_STRUCT
{ // Diag register access
public:
	UTL_UDC_PR_REGISTER(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }

	void Write(const UTL_GENERIC_STRUCT& value) {
		if (UDC_DRIVER::IsDebugActive())
			UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_TEST_REG::Write()"<<std::endl;

		if (_system != RF_SYSTEM_UDC)
			return; // UDC not selected, other RF Area needs to process it.

		const UTL_RF_REGISTER_STRUCT& st = (const UTL_RF_REGISTER_STRUCT&)value;
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		SBCClock sbcClock(hwc); // Enable sbcClock so we can talk.

		UDC_HARDWARE &udcHw(UDC_HARDWARE::get());
		UDC_BRICK *brick(udcHw.getBrick(st.Brick));
		if (!brick) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid brick", UTL_VOID, NO_SITES, 
							"Property", this->GetName(), "BrickId", st.Brick, __FILE__, __LINE__);
			st.Value = 0;
			return;
		}
		RFSystem::MsbModule *mod(0);
		bool doWr(false), doRd(false);
		switch(st.Task) {
		case UTL_RF_REGISTER_BRICK_WRITE_TASK:  doWr = true;       break;
		case UTL_RF_REGISTER_MODULE_WRITE_TASK: doWr = (mod = brick->getMsbModule(st.Module)); break;
		case UTL_RF_REGISTER_MUX_WRITE_TASK:    doWr = (mod = brick->getMuxModule(st.Module)); break;
		case UTL_RF_REGISTER_PORT_WRITE_TASK:   doWr = (mod = brick->getPortModule(st.Module)); break;
		case UTL_RF_REGISTER_BRICK_READ_TASK:   doRd = true;       break;
		case UTL_RF_REGISTER_MODULE_READ_TASK:  doRd = (mod = brick->getMsbModule(st.Module)); break;
		case UTL_RF_REGISTER_MUX_READ_TASK:     doRd = (mod = brick->getMuxModule(st.Module)); break;
		case UTL_RF_REGISTER_PORT_READ_TASK:    doRd = (mod = brick->getPortModule(st.Module)); break;
		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, 
							"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
		if (doWr || doRd) {
			Core::Register &reg(hwc.getRegister());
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

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_GENERATOR : public UTL_PROPERTY_STRUCT
{ // Diag access to various various generators parameters
public:
	UTL_UDC_PR_GENERATOR(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }
	
	void Write(const UTL_GENERIC_STRUCT& value) {
		if (UDC_DRIVER::IsDebugActive())
			UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_GENERATOR::Write()"<<std::endl;

		if (_system != RF_SYSTEM_UDC)
			return; // UDC not selected, other RF Area needs to process it.

		const UTL_RF_GENERATOR_STRUCT& st = (const UTL_RF_GENERATOR_STRUCT&)value;
		UDC_HARDWARE &udcHw(UDC_HARDWARE::get());
		RFSystem::Generator *gen(udcHw.getGenerator(st.Generator));
		if (!gen) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid generator", UTL_VOID, NO_SITES, 
							"Property", this->GetName(), "GeneratorId", st.Generator, __FILE__, __LINE__);
			return;
		}
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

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
				gen->sendCommand(hwc, (int)st.Command, 
								 parameters >= 1 ? data[0] : -1e-20, 
								 parameters == 2 ? data[1] : -1e-20);
			}
			else {
				std::string command = (const char*)(st.Response);
				gen->sendCommand(hwc, command);
			}
			break;

		case UTL_RF_GENERATOR_READ_RESPONSE_TASK: st.Response = gen->readResponse(hwc).c_str(); break;
		case UTL_RF_GENERATOR_MIN_FREQUENCY_TASK: st.Limit    = gen->getMinFrequency();      break;
		case UTL_RF_GENERATOR_MAX_FREQUENCY_TASK: st.Limit    = gen->getMaxFrequency();      break;
		case UTL_RF_GENERATOR_MIN_LEVEL_TASK:     st.Limit    = gen->getMinLevel();          break;
		case UTL_RF_GENERATOR_MAX_LEVEL_TASK:     st.Limit    = gen->getMaxLevel();          break;

		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, 
							"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_MONITOR : public UTL_PROPERTY_STRUCT
{ // Diag access to various various monitor parameters
public:
	UTL_UDC_PR_MONITOR(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc):
		UTL_PROPERTY_STRUCT(propId, propDesc) { }

	void Write(const UTL_GENERIC_STRUCT& value) {
		if (UDC_DRIVER::IsDebugActive())
			UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_MONITOR::Write()"<<std::endl;

		if (_system != RF_SYSTEM_UDC)
			return; // UDC not selected, other RF Area needs to process it.

		const UTL_RF_MONITOR_STRUCT& st = (const UTL_RF_MONITOR_STRUCT&)value;
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		SBCClock sbcClock(hwc); // Enable sbcClock so we can talk.

		st.Result = -200.0;
		UDC_HARDWARE &udcHw(UDC_HARDWARE::get());
		RFSystem::MsbBrick *brick(udcHw.getBrick(st.Brick));
		if (!brick) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid brick", UTL_VOID, NO_SITES, 
							"Property", this->GetName(), "BrickId", st.Brick, __FILE__, __LINE__);
			return;
		}
		RFSystem::MsbModule *mod(brick->getMsbModule(st.Module));

		switch(st.Task) {
		case UTL_RF_MONITOR_BRICK_TASK: st.Result = brick->readMonitor(hwc, st.BrickMonitor); break;
		case UTL_RF_MONITOR_MUX_TASK:   if (mod && mod->getConfigMod().isDistMod()) st.Result = mod->readMonitor(hwc, st.MuxMonitor); break;
		case UTL_RF_MONITOR_PORT_TASK: 
			if (mod && mod->getConfigMod().isPortMod()) 
				st.Result = mod->readMonitor(hwc, st.PortMonitor);
			break;

		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, 
							"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		}
	}
};

#ifdef skipit
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_IF_MATRIX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_IF_MATRIX : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_IF_MATRIX(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_IF_MATRIX::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_IF_MATRIX_STRUCT& st = (const UTL_RF_IF_MATRIX_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// get pointer to brick object
			REDDRAGON_BRICK* brick = udcHw.getBrick(st.Brick);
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
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_SOURCE_MUX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_SOURCE_MUX : public UTL_PROPERTY_STRUCT
{
public:

  // constructor
  UTL_UDC_PR_SOURCE_MUX(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc) 
  {
  }

  // write
  void Write(const UTL_GENERIC_STRUCT& value)
  {
    // get reference to struct
    const UTL_RF_SOURCE_MUX_STRUCT& st = (const UTL_RF_SOURCE_MUX_STRUCT&)value;

    if (UDC_DRIVER::IsDebugActive())
		UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_SOURCE_MUX::Write() B"<<st.Brick
								 <<"M"<<st.Module<<" Mode="st.Mode<<std::endl;

    // check system
    if (_system != RF_SYSTEM_UDC)
      return;

    // turn on SBC Clock
    SBCClock sbcClock; // turn off in destructor

    // check task
    switch(st.Task) {
    case UTL_RF_SOURCE_MUX_TASK: { // source task
      // check for valid input mode
      st.Valid = GetMuxInputValid(st.Brick, st.Module, st.Mode);
      if (!st.Valid)
      {
          //std::cout << "UTL_UDC_PR_SOURCE_MUX::Write() InvalidInput: st.Brick " << st.Brick << ", st.Module " << st.Module << ", st.Mode " << st.Mode << std::endl;
          return;
      }

      // st.Brick and st.Module specify the MUX/DM to control
      // st.Mode specifies the input connection mode of the MUX/DM
      // generator is the gen id seen on the input of the MUX/DM (RF_GENERATOR_NONE if none) (could be via multiple MUX/DM)
      // brick_generator is the brick the gen is connected to via cable
      RF_GENERATOR generator = udcHw.GetGeneratorMux(st.Brick, st.Module, st.Mode);
      RF_BRICK brick_generator((generator == RF_GENERATOR_5) ? static_cast<RF_BRICK>(st.Brick) : REDDRAGON_BRICK_GEN(generator));
      // set the input switches of the MUX/DM to control
      REDDRAGON_MUX_MODULE *mux(udcHw.GetMuxModule(st.Brick, st.Module));
      if (mux)
        mux->SetInput(st.Mode);

      mux = udcHw.GetMuxModule(brick_generator, RF_MODULE_1);
      if (brick_generator != st.Brick && mux)
        // gen is on other brick: on that brick, select path gen to other brick which is cabled to inputA of MUX/DM B
        mux->SetInput(RF_MUX_OTHER_BRICK);

      mux = udcHw.GetMuxModule(st.Brick, RF_MODULE_2);
      if (st.Mode == RF_MUX_INPUT_B && mux)
        // gen is seen on inputA of MUX/DM B: select path inputA of MUX/DM B to other mux which is cabled to other mux of MUX/DM A
        mux->SetInput(RF_MUX_OTHER_MUX);

      mux = udcHw.GetMuxModule(st.Brick, RF_MODULE_1);
      if (st.Mode == RF_MUX_OTHER_MUX && mux)
        mux->SetInput(RF_MUX_INPUT_B);

      // calculate gain
      double gain = GetGain(st.Frequency[0], st.Mode);
      if (brick_generator != st.Brick)
        gain += GetGain(st.Frequency[0], RF_MUX_OTHER_BRICK);
      if (st.Mode == RF_MUX_INPUT_B)
        gain += GetGain(st.Frequency[0], RF_MUX_OTHER_MUX);
      if (st.Mode == RF_MUX_OTHER_MUX)
        gain += GetGain(st.Frequency[0], RF_MUX_INPUT_B);

      // setup generator
      if (udcHw.GetGenerator(generator))
        udcHw.GetGenerator(generator)->SetFrequencyAndLevel(st.Frequency[0], st.Level[0] - gain);

      if (UDC_DRIVER::IsDebugActive(RF_DEBUG_INFO))
		  UDC_DRIVER::GetDebugLog()<<"BRICK_GEN="<<brick_generator
								   <<" GEN="<<generator
								   <<" GAIN="<<gain
								   <<" LEVEL="(st.Level[0] - gain)
								   <<std::endl;
      break;
    }

    case UTL_RF_SOURCE_MUX_2TONE_TASK: // source 2 tones task
      break;

    case UTL_RF_SOURCE_MUX_GENERATOR_ID_TASK: // generator id task
      st.Generator = udcHw.GetGeneratorMux(st.Brick, st.Module, st.Mode);
      break;

    default:
      break;
    }
  }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_SOURCE_PORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_SOURCE_PORT : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_SOURCE_PORT(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_SOURCE_PORT::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_SOURCE_PORT_STRUCT& st = (const UTL_RF_SOURCE_PORT_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC ||
			    st.Brick < RF_BRICK_1 || st.Brick > RF_BRICK_2 ||
			    st.Module < RF_MODULE_1 || st.Module > RF_MODULE_3) {
				st.Valid = false;
				return;
			}

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// determine first port based on brick and port module #s
			RF_PORT port = REDDRAGON_FIRST_PORT(st.Brick, st.Module);

			// copied from RF32
			//RF_MODULE mux((st.Mode == RF_PORT_SRC_MODE_A) ? RF_MODULE_1 : RF_MODULE_2);
			// determine generator based on brick and mux #s (just for mux input A)
			//RF_GENERATOR generator(udcHw.GetGeneratorMux(st.Brick, mux, RF_MUX_INPUT_A));
			RF_GENERATOR generator(udcHw.GetGeneratorMux(st.Brick, st.Module, RF_MUX_INPUT_A));
			if (generator) { // valid generator
				RF_BRICK brick_generator((generator == RF_GENERATOR_5) ? static_cast<RF_BRICK>(st.Brick) : REDDRAGON_BRICK_GEN(generator));

				// setup mux module where generator is directly connected to
				REDDRAGON_MUX_MODULE *mux(udcHw.GetMuxModule(st.Brick, st.Module));
				if (mux)
					// TODO commented code are copied from RF32, uncommented code are from Raven
					//mux->Set(RF_MUX_INPUT_A, 0.0, REDDRAGON_MUX_MOD_PORT(port), 0.0, true);
					mux->Set(RF_MUX_INPUT_A, 0.0, REDDRAGON_MUX_MOD_PORT(port), 0.0, true);

				mux = udcHw.GetMuxModule(brick_generator, RF_MODULE_1);
				if (brick_generator != st.Brick && mux)
					mux->SetInput(RF_MUX_OTHER_BRICK);

				// calculate generator level (not considering cables mux(s) routing)
				double gain(GetGain(st.Frequency, 0.0, true));
				if (brick_generator != st.Brick)
					gain += GetGain(st.Frequency, RF_MUX_OTHER_BRICK);

				// setup generator
				udcHw.GetGenerator(generator)->SetFrequencyAndLevel(st.Frequency, st.Level - gain);

				if (UDC_DRIVER::IsDebugActive(RF_DEBUG_INFO))
					UDC_DRIVER::GetDebugLog()<<"GEN="<<generator
											 <<" GAIN="<<gain
											 <<" LEVEL="<<((double)st.Level - gain)
											 <<std::endl;
			}
			st.Valid = generator;
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_LO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_LO : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_LO(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_LO::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_SOURCE_PORT_STRUCT& st = (const UTL_RF_SOURCE_PORT_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// determine first port based on brick and port module #s
			RF_PORT port = REDDRAGON_FIRST_PORT(st.Brick, st.Module);

			// determine generator based on brick and mux #s
			RF_GENERATOR generator = udcHw.GetGeneratorMux(st.Brick, RF_MODULE_3, (st.Mode == RF_PORT_SRC_MODE_A) ? RF_MUX_INPUT_A : RF_MUX_INPUT_B);

			// if valid generator
			if (generator)
			{
				// determine brick # wher generator is connected to
				RF_BRICK brick_generator((generator == RF_GENERATOR_5) ? static_cast<RF_BRICK>(st.Brick) : REDDRAGON_BRICK_GEN(generator));

				// setup mux module where generator is directly connected to
				// TODO commented code are copied from RF32, uncommented code are from Raven
				udcHw.GetLOMuxModule(st.Brick)->Set(RF_MUX_INPUT_A, 0.0, REDDRAGON_MUX_MOD_PORT(port), 0.0, true/*(st.Frequency <= REDDRAGON_LO_MUX_SWITCH_FREQUENCY_1 || st.Frequency >= REDDRAGON_LO_MUX_SWITCH_FREQUENCY_2)*/);

				// calculate generator level considering cables mux(s) routing
				double gain(GetGain(st.Frequency, 0.0, true));
				if (brick_generator != st.Brick)
					gain += GetGain(st.Frequency, RF_MUX_OTHER_BRICK);

				// setup generator
				double level = st.Level - gain;
				udcHw.GetGenerator(generator)->SetFrequencyAndLevel(st.Frequency, level);

				// debug
				if (UDC_DRIVER::IsDebugActive(RF_DEBUG_INFO))
					UDC_DRIVER::GetDebugLog()<<"GEN="<<generator
											 <<" GAIN="<<gain
											 <<" LEVEL="<<level
											 <<std::endl;
			}

			// return status
			st.Valid = generator;
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_MEASURE_INFO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_MEASURE_INFO : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_MEASURE_INFO(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_MEASURE_INFO::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_MEASURE_INFO_STRUCT& st = (const UTL_RF_MEASURE_INFO_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// check task
			switch(st.Task)
			{
				case UTL_RF_MEASURE_INFO_MAX_LEVEL_TASK:
					st.Level = REDDRAGON_DATA::GetMeasureMaxLevel(st.Path, st.Frequency, st.UseDetector);
					break;

				case UTL_RF_MEASURE_INFO_POWER_AVERAGE_TASK:
					st.PowerAverage = RFS::MATH::PowerAverage(st.TimeDomain, st.Averages, 0, REDDRAGON_NOISE_SAMPLES, REDDRAGON_NOISE_FIRST_BIN, REDDRAGON_NOISE_LAST_BIN, REDDRAGON_NOISE_SPUR_LIMIT, REDDRAGON_NOISE_LO_OFFSET_INDEX, 
					                                           REDDRAGON_NOISE_BANDWIDTH);
					break;

				case UTL_RF_MEASURE_INFO_SWEPT_TUNING_WORDS_TASK: // do not implement code to be similar to RF32 at this time because caller (UNUSED_CODE;code commented)REDDRAGONBase::SetTuningWords
				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_MUX_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_MUX_SETUP : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_MUX_SETUP(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_MUX_SETUP::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_MUX_SETUP_STRUCT& st = (const UTL_RF_MUX_SETUP_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// get pointer to mux module object
			REDDRAGON_MUX_MODULE *mux(udcHw.GetMuxModule(st.Brick, st.Module));
			double const dsaIn ((st.DSAIn  == UTL_VOID) ? 0.0 : (double)st.DSAIn);
			double const dsaOut((st.DSAOut == UTL_VOID) ? 0.0 : (double)st.DSAOut);
			bool const isMux(st.Module != RF_MODULE_3);

			// report error if invalid module
			if (!mux) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, (isMux) ? "Mux module not found" : "LO Mux module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, __FILE__, __LINE__);
				return;
			}

      // check task
      switch(st.Task) {
      case UTL_RF_MUX_SETUP_RESET_TASK:
        mux->Reset(false);
        break;

      case UTL_RF_MUX_SETUP_TASK:
        if (st.Ports != UTL_VOID) {
          bool const *ports, *dummy;
          st.Ports.GetPointers(ports, dummy);
          mux->Set(st.Mode, ports, dsaIn, dsaOut, st.Gain);
        }
        else
          mux->Set(st.Mode, dsaIn, st.Port, dsaOut, st.Gain);
        break;

      case UTL_RF_MUX_SETUP_INPUT_TASK:
        mux->SetInput(st.Mode, dsaIn);
        break;

      case UTL_RF_MUX_SETUP_OUTPUT_TASK:
        if (st.Ports != UTL_VOID) {
          bool const *ports, *dummy;
          st.Ports.GetPointers(ports, dummy);
          if (isMux)
            mux->SetOutput(dsaOut, ports, st.Gain);
          else
            mux->SetOutput(0, ports, true);
        }
        else {
          if (isMux)
            mux->SetOutput(dsaOut, st.Port, st.Gain);
          else
                      mux->SetOutput(0, st.Port, true);
        }
        break;

      case UTL_RF_MUX_SETUP_OUTPUT_TERMINATED_TASK:
        if (st.Ports != UTL_VOID) {
          bool const *ports, *dummy;
          st.Ports.GetPointers(ports, dummy);
          mux->ResetPort(ports);
        }
        else
          mux->ResetPort(st.Port);
        break;

      case UTL_RF_MUX_SETUP_INPUT_DSA_TASK:
        mux->SetInputDSA(st.Mode, dsaIn);
        break;

      case UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK:
        if (isMux) {
          if (st.Port != UTL_VOID)
            mux->SetOutputDSA(dsaOut, st.Port);
          else if (st.Ports != UTL_VOID) {
            bool const *ports, *dummy;
            st.Ports.GetPointers(ports, dummy);
            mux->SetOutputDSA(dsaOut, ports);
          }
          else {
            double const *dsas_out, *dummy;
            st.DSAsOut.GetPointers(dsas_out, dummy);
            mux->SetOutputDSA(dsas_out);
          }
        }
        break;

      case UTL_RF_MUX_SETUP_NOISE_TASK: // TODO dead code no api calling this task, remove?
        mux->SetSrcNoise(st.Noise);
        break;

      case UTL_RF_MUX_SETUP_CAL_PA_TASK: // TODO dead code api never called, remove?
        //mux->CalibratePA(RF_PORT_DIG_POT_1_CH_1);
        break;

      case UTL_RF_MUX_SETUP_DIG_POT_TASK: // TODO dead code no api calling this task, remove?
        mux->SetDigitalPotentiometer(1, 1, st.DigPot);
        break;

      case UTL_RF_MUX_SETUP_DUMP_TASK:
        mux->Dump();
        break;

      default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
        break;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_PORT_SETUP_SRC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_PORT_SETUP_SRC : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_PORT_SETUP_SRC(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_PORT_SETUP_SRC::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_PORT_SETUP_SRC_STRUCT& st = (const UTL_RF_PORT_SETUP_SRC_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// get pointer to port module
			REDDRAGON_PORT_MODULE* port = udcHw.GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}

			double const dsaIn ((st.DSAIn  == UTL_VOID) ? 0.0 : (double)st.DSAIn);
			double const dsaOut((st.DSAOut == UTL_VOID) ? 0.0 : (double)st.DSAOut);
			RF_PORT_SRC_GAIN const srcInGain((st.Noise) ? RF_PORT_SRC_NOISE :
                                       (st.Gain) ? RF_PORT_SRC_GAIN_ON : RF_PORT_SRC_GAIN_OFF);

			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_SETUP_SRC_RESET_TASK:
					port->Reset(false);
					break;

				case UTL_RF_PORT_SETUP_SRC_TASK:
					port->SetSrcIn(st.Mode, dsaIn, srcInGain);
					port->SetSrcOut(st.Port, dsaOut);
					break;

				case UTL_RF_PORT_SETUP_SRC_INPUT_TASK:
					port->SetSrcIn(st.Mode, dsaIn, srcInGain);
					break;

				case UTL_RF_PORT_SETUP_SRC_NOISE_TASK:
					port->SetSrcIn(RF_PORT_SRC_MODE_ISOLATED, 31.5, RF_PORT_SRC_NOISE);
					port->SetSrcOut(st.Port, 0.0);  
					port->SetSrcNoise(st.Noise);
					break;

				case UTL_RF_PORT_SETUP_SRC_OUTPUT_TASK:
					port->SetSrcOut(st.Port, dsaOut);
					break;

				case UTL_RF_PORT_SETUP_SRC_INPUT_DSA_TASK:
					port->SetPortInputDSA(st.Mode, dsaIn);
					break;

				case UTL_RF_PORT_SETUP_SRC_OUTPUT_DSA_TASK:
					port->SetPortOutputDSA(st.Port, dsaOut);
					break;

				case UTL_RF_PORT_SETUP_SRC_DUMP_TASK:
					port->Dump();
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_PORT_SETUP_RCV
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_PORT_SETUP_RCV : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_PORT_SETUP_RCV(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_PORT_SETUP_RCV::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_PORT_SETUP_RCV_STRUCT& st = (const UTL_RF_PORT_SETUP_RCV_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// get pointer to port module object
			REDDRAGON_PORT_MODULE* port = udcHw.GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}

			double const dsaIn((st.DSAIn == UTL_VOID) ? 0.0 : (double)st.DSAIn);

			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_SETUP_RCV_RESET_TASK:
					port->Reset(false);
					break;

				case UTL_RF_PORT_SETUP_RCV_TASK:
					//DSAIn = Vector DSA, DSA = IF DSA, if Gain = true, set it to 2 (which = RF_GAIN_ON), otherwise set it to 1 (RF_GAIN_OFF)
					port->SetRcvIn(st.Mode, st.Port, dsaIn, st.DSAVector, (RF_PORT_GAIN)(((int)st.Gain1) + 1));
					port->SetRcvRF(st.Gain2 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF, st.Discriminator);
					port->SetRcvIF(st.Diplexer, st.DSA, st.Filter);
					
					if (st.LOTerminated != UTL_VOID)
						port->SetRcvLO(st.LOTerminated/*, st.LOLowFrequency*/);
					break;

				case UTL_RF_PORT_SETUP_RCV_INPUT_TASK:
					port->SetRcvIn(st.Mode, st.Port, dsaIn, st.DSAVector, (RF_PORT_GAIN)(((int)st.Gain1) + 1));
					break;

				case UTL_RF_PORT_SETUP_RCV_RF_TASK:
					port->SetRcvRF(st.Gain2 ? RF_PORT_GAIN_ON : RF_PORT_GAIN_OFF, st.Discriminator);
					if (st.LOTerminated != UTL_VOID/* && st.LOLowFrequency != UTL_VOID*/)
						port->SetRcvLO(st.LOTerminated/*, st.LOLowFrequency*/);
					break;

				case UTL_RF_PORT_SETUP_RCV_DISCRIMINATOR_TASK:
					port->SetRcvRFDiscriminator(st.Discriminator);
					break;

				case UTL_RF_PORT_SETUP_RCV_IF_TASK:
					port->SetRcvIF(st.Diplexer, st.DSA, st.Filter);
					break;

				case UTL_RF_PORT_SETUP_RCV_VECTOR_DSA_TASK:
					port->SetPortVectorDSA((RF_PORT)st.Port, (double)st.DSAVector);
					break;

				case UTL_RF_PORT_SETUP_RCV_OUTPUT_DSA_TASK: // TODO dead code api never called except by raven, remove?
					port->SetPortOutputDSA((RF_PORT)st.Port, (double)st.DSA);
					break;

				case UTL_RF_PORT_SETUP_RCV_DUMP_TASK:
					port->Dump();
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
			sbcClock.setKeepEnabledAtDisable(false);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_PORT_DISCRIMINATOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set the port module discriminator
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_PORT_DISCRIMINATOR : public UTL_PROPERTY_ENUM_PM1D<RF_PORT_DISCRIMINATOR>
{
public:
  // constructor
  UTL_UDC_PR_PORT_DISCRIMINATOR(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<RF_PORT_DISCRIMINATOR>(propId, propDesc, maxChannels, RF_PORT_DISCRIMINATOR_BYPASS) {
  }

  // write
  void Write(utl_IPinML const &pins, RFPortDiscriminatorM1D const &value) {
    // check system
    if (_system != RF_SYSTEM_UDC)
      return;	

    // turn on SBC Clock
    SBCClock sbcClock; // turn off in destructor

    RFPortDiscriminatorS discriminator = value.GetScalarValue();
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr)
      udcHw.GetPortModule((RF_PORT)(*pinItr).GetBoardChannel())->SetRcvRFDiscriminator(discriminator);
  }
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_MODULE_FLASH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_MODULE_FLASH : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_MODULE_FLASH(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_MODULE_FLASH::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_MODULE_FLASH_STRUCT& st = (const UTL_RF_MODULE_FLASH_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// get pointer to module object
			MODULE* module = udcHw.GetModule(st.Brick, st.Module);

			// report error if invalid module
			if (!module)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}

			// check task
			switch(st.Task)
			{
				case UTL_RF_MODULE_FLASH_ERASE_TASK:
					if (!module->EraseFlash(0x00))
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					if (!module->EraseFlash(0x100))
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					break;

				case UTL_RF_MODULE_FLASH_READ_TASK:
					{
						unsigned short data;
						if (!module->ReadFlash(st.Address, 1, &(data)))
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read failed", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
						st.Value = data;
					}
					break;

				case UTL_RF_MODULE_FLASH_WRITE_TASK:
					{
						unsigned short data = st.Value;
						if (!module->WriteFlash(st.Address, 1, &(data)))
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
// UTL_UDC_PR_PORT_DIG_POT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_PORT_DIG_POT : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_PORT_DIG_POT(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_PORT_DIG_POT::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_PORT_DIG_POT_STRUCT& st = (const UTL_RF_PORT_DIG_POT_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// get pointer to port module object
			REDDRAGON_PORT_MODULE* port = udcHw.GetPortModule(st.Brick, st.Module);

			// report error if invalid module
			if (!port)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Port module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
				return;
			}

			// check task
			switch(st.Task)
			{
				case UTL_RF_PORT_DIG_POT_TASK:
					port->SetSrcPA(st.Value);
					break;

				case UTL_RF_PORT_DIG_POT_CAL_PA_TASK:
                    port->CalibratePAs();
                    break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_MODULE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_MODULE_SETUP : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_MODULE_SETUP(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_MODULE_SETUP::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_MODULE_SETUP_STRUCT& st = (const UTL_RF_MODULE_SETUP_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// get pointer to module
			MODULE* module = udcHw.GetModule(st.Brick, st.Module);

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
					switch(module->GetType())
					{
						case MODULE_MUX:
							{
								REDDRAGON_MUX_MODULE* muxModule = (REDDRAGON_MUX_MODULE*)module;
								muxModule->Reset(false);
							}
							break;

						case MODULE_PORT:
							{
								REDDRAGON_PORT_MODULE* portModule = (REDDRAGON_PORT_MODULE*)module;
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
						case MODULE_MUX:
							{
								REDDRAGON_MUX_MODULE* muxModule = (REDDRAGON_MUX_MODULE*)module;
								muxModule->Dump();
							}
							break;

						case MODULE_PORT:
							{
								REDDRAGON_PORT_MODULE* portModule = (REDDRAGON_PORT_MODULE*)module;
								portModule->Dump();
							}
							break;

						default:
							break;
					}
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_MUX_DSA_CAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_MUX_DSA_CAL : public UTL_PROPERTY_STRUCT
{
public:
  // constructor
  UTL_UDC_PR_MUX_DSA_CAL(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) :
    UTL_PROPERTY_STRUCT(propId, propDesc) {
  }
	
  // write
  void Write(UTL_GENERIC_STRUCT const &value) {
    // debug
    if (UDC_DRIVER::IsDebugActive()) 
		UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_MUX_DSA_CAL::Write()"<<std::endl;

    // get reference to struct
    UTL_RF_MUX_DSA_CAL_STRUCT const &st(static_cast<UTL_RF_MUX_DSA_CAL_STRUCT const &>(value));

    // check system
    if (_system != RF_SYSTEM_UDC)
      return;

    // turn on SBC Clock
    SBCClock sbcClock; // turn off in destructor

    // get pointer to module object
    REDDRAGON_MUX_MODULE *mux(udcHw.GetMuxModule(st.Brick, st.Module));
    // report error if invalid module
    if (!mux) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mux module not found", UTL_VOID, NO_SITES, "Brick", st.Brick, "Module", st.Module, __FILE__, __LINE__);
      return;
    }

    // check task
    switch (st.Task) {
    case UTL_RF_MUX_DSA_CAL_WRITE_TASK: {
      if (!mux->EraseFlash(0x000)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
        return;
      }
      if (!mux->EraseFlash(0x100)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash erase error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
        return;
      }
      unsigned short signature = 0xA501;
      if (!mux->WriteFlash(0, 1, &signature)) {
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
        if (!mux->WriteFlash(amp * 160 + 1, 160, data)) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Address", IntS(amp * 160 + 1), "Values", IntS(160), __FILE__, __LINE__);
          return;
        }
      }
      if (!mux->WriteFlash(321, 1, &signature)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash write error", UTL_VOID, NO_SITES, "Address", IntS(321), "Values", IntS(1), __FILE__, __LINE__);
        return;
      }
      break;
    }
    case UTL_RF_MUX_DSA_CAL_READ_TASK: {
      // check first signature
      unsigned short signature;
      if (!mux->ReadFlash(0, 1, &signature)) {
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
        if (!mux->ReadFlash(1, 160, data)) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
          return;
        }
        for (unsigned short frequency_index = 0 ; frequency_index < 160 ; ++frequency_index)
          for (unsigned short dsa = 0 ; dsa < 4 ; ++dsa)
            st.AmpOff[dsa][frequency_index] = (data[frequency_index] >> (dsa << 2)) & 0x0007;
        if (!mux->ReadFlash(161, 160, data)) {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Flash read error", UTL_VOID, NO_SITES, "Task", IntS(st.Task), __FILE__, __LINE__);
          return;
        }
        for (unsigned short frequency_index = 0 ; frequency_index < 160 ; ++frequency_index)
          for (unsigned short dsa = 0 ; dsa < 4 ; ++dsa)
            st.AmpOn[dsa][frequency_index] = (data[frequency_index] >> (dsa << 2)) & 0x0007;
      }

      // check second signature
      if (!mux->ReadFlash(321, 1, &signature)) {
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
// UTL_UDC_PR_MODULE_SWITCHES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// diagnostic driver only
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_MODULE_SWITCHES : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_UDC_PR_MODULE_SWITCHES(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}

		// write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
			// debug
			if (UDC_DRIVER::IsDebugActive())
				UDC_DRIVER::GetDebugLog()<<"UTL_UDC_PR_MODULE_SWITCHES::Write()"<<std::endl;

			// get reference to struct
			const UTL_RF_MODULE_SWITCHES_STRUCT& st = (const UTL_RF_MODULE_SWITCHES_STRUCT&)value;

			// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// check task
			switch(st.Task)
			{
				case UTL_RF_MODULE_SWITCHES_MUX_TASK: {
					REDDRAGON_MUX_MODULE *mux(udcHw.GetMuxModule(st.Brick, st.Module));
					if (mux)
						mux->FlipSwitch((RF_MUX_SWITCH)st.Switch);
					break;
				}

				case UTL_RF_MODULE_SWITCHES_PORT_TASK:
					udcHw.GetPortModule(st.Brick, st.Module)->FlipSwitch((RF_PORT_SWITCH)st.Switch);
					break;

				default:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_PORT_VECTOR_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port vector DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_PORT_VECTOR_DSA : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_UDC_PR_PORT_VECTOR_DSA(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc, int maxChannels) :
		UTL_PROPERTY_FLOAT_PM1D (propId, propDesc, maxChannels, 0.0)
		{
		}
	
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value)
		{

        	// check system
			if (_system != RF_SYSTEM_UDC)
			  return;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// loop pins and data
			utl_IPinMLIter i_pin;
			utl_IRFloatM1DIter i_dsa(value, i_pin);
			for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
			{
				// get port
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
	
				// set dsa
				udcHw.GetPortModule(port)->SetPortVectorDSA(REDDRAGON_PORT_MOD_PORT(port), *i_dsa);
			}
		}
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_PORT_OUTPUT_DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the port input DSA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_PORT_OUTPUT_DSA : public UTL_PROPERTY_FLOAT_PM1D
{
	public:
	
		// constructor
		UTL_UDC_PR_PORT_OUTPUT_DSA(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc, int maxChannels) :
		UTL_PROPERTY_FLOAT_PM1D (propId, propDesc, maxChannels, 0.0)
		{
		}
	
		// write
		void Write (const utl_IPinML& pins, const FloatM1D& value)
		{
            // check system
			if (_system != RF_SYSTEM_UDC)
			  return;
        
			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			// loop pins and data
			utl_IPinMLIter i_pin;
			utl_IRFloatM1DIter i_dsa(value, i_pin);
			for (i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin)
			{
				// get port
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
	
				// set dsa
				udcHw.GetPortModule(port)->SetPortOutputDSA(REDDRAGON_PORT_MOD_PORT(port), *i_dsa);
			}
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_MEASURE_DIGITIZER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the measure digitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_MEASURE_DIGITIZER : public UTL_PROPERTY_STRUCT
{
	public:
	
		// constructor
		// constructor
		UTL_UDC_PR_MEASURE_DIGITIZER(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_STRUCT(propId, propDesc)
		{
		}
	
        // write
		void Write(const UTL_GENERIC_STRUCT& value)
		{
            // get reference to struct
			const UTL_RF_MEASURE_DIGITIZER_STRUCT& st = (const UTL_RF_MEASURE_DIGITIZER_STRUCT&)value;

			// turn on SBC Clock
			SBCClock sbcClock; // turn off in destructor

			st.Digindex = udcHw.GetDIGIndexFromDIGOption(st.Port, st.Option);
		}
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_UDC_PR_DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stores the source attenuation mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_UDC_PR_DEBUG : public UTL_PROPERTY_ENUM_S<RF_DEBUG>
{
	public:

		// constructor
		UTL_UDC_PR_DEBUG(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) : UTL_PROPERTY_ENUM_S<RF_DEBUG>(propId, propDesc, RF_DEBUG_OFF)
		{
		}

		// write
		void Write(const RFDebugS& debug)
		{
			REDDRAGONDebug = debug;
			UDC_DRIVER::IsDebugActive() = (debug != RF_DEBUG_OFF);
		}
};


class UTL_UDC_PR_MSB_CONTROL: public UTL_PROPERTY_STRUCT
{
public:
    UTL_UDC_PR_MSB_CONTROL(UTL_RF_PR propId, UTL_PROPERTY_DESCRIPTION propDesc) :
                                    UTL_PROPERTY_STRUCT(propId, propDesc)
    {
    }

    void Write(const UTL_GENERIC_STRUCT& value)
    {
        const UTL_RF_PR_MSB_CONTROL_STRUCT& st = (const UTL_RF_PR_MSB_CONTROL_STRUCT&) value;

        REDDRAGON_BRICK* brick = udcHw.getBrick(st.Brick);
        if (brick)
        {
            switch (st.Task)
            {
                case UTL_RF_PR_MSB_SET_IF_FILTER_TASK:
                    brick->SetIFFilter((UTL::RF_MODULE) st.Module, (UTL::RF_MSB_FILTER) st.Filter);
                    break;
                case UTL_RF_PR_MSB_SET_IF_DSA_TASK:
                    brick->SetIFDSA((UTL::RF_MODULE) st.Module, (double) st.DsaValue);
                    break;

                case UTL_RF_PR_MSB_CONNECT_IF_OUTPUT:
                    brick->ConnectIFOutput((UTL::RF_MODULE) st.Module, st.Output);
                    break;
                default:
                    break;
            }
        }
    }
};
#endif // Skipit.

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UDC_DRIVER::RegisterDiagProperties()
{
	if (UDC_DRIVER::IsDebugActive())
		UDC_DRIVER::GetDebugLog()<<"RegisterDiagProperties()"<<std::endl;

	UTL_PROPERTY_DESCRIPTION mode = (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE);
	RegisterProperty (new UTL_UDC_PR_CONFIGURATION         (UTL_RF_PR_CONFIGURATION,          mode));
	RegisterProperty (new UTL_UDC_PR_REGISTER              (UTL_RF_PR_REGISTER,               mode));
	RegisterProperty (new UTL_UDC_PR_REVISION              (UTL_RF_PR_REVISION,               mode));
	RegisterProperty (new UTL_UDC_PR_GENERATOR             (UTL_RF_PR_GENERATOR,              mode));

	//	RegisterProperty (new UTL_UDC_PR_MONITOR               (UTL_RF_PR_MONITOR,                mode));

	//RegisterProperty (new UTL_UDC_PR_MODULE_SETUP          (UTL_RF_PR_MODULE_SETUP,           mode));
	//RegisterProperty (new UTL_UDC_PR_MODULE_SWITCHES       (UTL_RF_PR_MODULE_SWITCHES,        mode));
	//RegisterProperty (new UTL_UDC_PR_PORT_SETUP_RCV        (UTL_RF_PR_PORT_SETUP_RCV,         mode));
	//RegisterProperty (new UTL_UDC_PR_PORT_SETUP_SRC        (UTL_RF_PR_PORT_SETUP_SRC,         mode));

	/*RegisterProperty (new UTL_UDC_PR_MUX_SETUP             (UTL_RF_PR_MUX_SETUP,              mode));
	RegisterProperty (new UTL_UDC_PR_DEBUG                 (UTL_RF_PR_DEBUG,                  mode));
	RegisterProperty (new UTL_UDC_PR_IF_MATRIX             (UTL_RF_PR_IF_MATRIX,              mode));
	RegisterProperty (new UTL_UDC_PR_LO                    (UTL_RF_PR_LO,                     mode));
	RegisterProperty (new UTL_UDC_PR_MEASURE_INFO          (UTL_RF_PR_MEASURE_INFO,           mode));
	RegisterProperty (new UTL_UDC_PR_MODULE_FLASH          (UTL_RF_PR_MODULE_FLASH,           mode));
	RegisterProperty (new UTL_UDC_PR_MUX_DSA_CAL           (UTL_RF_PR_MUX_DSA_CAL,            mode));
	RegisterProperty (new UTL_UDC_PR_SOURCE_MUX            (UTL_RF_PR_SOURCE_MUX,             mode));
	RegisterProperty (new UTL_UDC_PR_SOURCE_PORT           (UTL_RF_PR_SOURCE_PORT,            mode));
	RegisterProperty (new UTL_UDC_PR_MEASURE_DIGITIZER     (UTL_RF_PR_MEASURE_DIGITIZER,      mode));
	RegisterProperty (new UTL_UDC_PR_PORT_DIG_POT          (UTL_RF_PR_PORT_DIG_POT,           mode));
	RegisterProperty (new UTL_UDC_PR_PORT_DISCRIMINATOR    (UTL_RF_PR_PORT_DISCRIMINATOR,     mode, maxChannels));
	RegisterProperty (new UTL_UDC_PR_PORT_VECTOR_DSA       (UTL_RF_PR_PORT_VECTOR_DSA,        mode, maxChannels));
	RegisterProperty (new UTL_UDC_PR_PORT_OUTPUT_DSA       (UTL_RF_PR_PORT_OUTPUT_DSA,        mode, maxChannels));
	RegisterProperty (new UTL_UDC_PR_MSB_CONTROL           (UTL_RF_PR_MSB_CONTROL,            mode));
	*/
}
