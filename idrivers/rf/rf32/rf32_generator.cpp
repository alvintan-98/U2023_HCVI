//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_generator.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-11-07 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32.h"

// sgma
#include "rssgs.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// delay manager object pointer
extern UTL_DELAY_MANAGER* RF32DM;
// evtc or utlrt?
extern int ev_i_am_utlrt;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_GEN::Initialize(const bool full, double input_ref, double output_ref)
{
	// full reset
	if (full)
	{
		// reset
		SendCommand(RF_GENERATOR_RESET);

		// fast mode
		if (PCIe())
			SendCommand(RF_GENERATOR_FAST_SETTINGS);

		// set to external reference
		SendCommand(RF_GENERATOR_EXTERNAL_REFERENCE);
		
        //set the external reference signal input and output frequencies
        if (ev_i_am_utlrt)
            SetExternalRefFrequencies(input_ref, output_ref);  

		// turn rf on
		SendCommand(RF_GENERATOR_OUTPUT_ON);

		// turn off modulation if applicable
		if (CanModulate())
			SendCommand(RF_GENERATOR_MODULATION_OFF);
	}

	// set frequency and level to minimum
	SetFrequencyAndLevel(GetMinFrequency(CanModulate()), GetMinLevel());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN::SetFrequencyAndLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32_GEN::SetFrequencyAndLevel(const double frequency, const double level, const bool fast_sync)
{ 
	return SendCommand(RF_GENERATOR_FREQUENCY_AND_LEVEL, frequency, level, fast_sync); 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN::SetModulation()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32_GEN::SetModulation(const bool modulation)			
{ 
	return SendCommand(modulation ? RF_GENERATOR_MODULATION_ON : RF_GENERATOR_MODULATION_OFF); 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN::SetExternalRefFrequencies()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_GEN::SetExternalRefFrequencies(double inputRefFreq, double outputRefFreq)
{
  SendCommand(RF_GENERATOR_EXTERNAL_REFERENCE_FREQUENCY, inputRefFreq);
  SendCommand(RF_GENERATOR_EXTERNAL_REF_OUTPUT_FREQUENCY, outputRefFreq);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN_SGS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_GEN_SGS::~RF32_GEN_SGS()
{
  // Restore the generator frequencies to not trip older builds that don't initialize those.
  SetExternalRefFrequencies(10e6, 10e6);
  
   rssgs_close(Address());
  // Clear the dlerror string in case tssgs_close reported an error
	 dlerror();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN_SGS::SendCommand()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- command version
bool RF32_GEN_SGS::SendCommand(const RF_GENERATOR_COMMAND command, double data1, double data2, const bool fast_sync)
{
	// execute commands
	ViStatus status;
  ViChar vichar[256];
  ViInt16 viint16;
  ViInt32 viint32;
  switch (command)
  {
    case RF_GENERATOR_EXTERNAL_REFERENCE:
			rssgs_SetROSCSource(Address(), RSSGS_SOURCE_EXT);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SetROSCSource(RSSGS_SOURCE_EXT)\n");
			break;

		case RF_GENERATOR_EXTERNAL_REFERENCE_FREQUENCY:
            viint32 = (data1 == 1000e6 ? RSSGS_ROSC_EXT_REF_FREQ_EF1000M : RSSGS_ROSC_EXT_REF_FREQ_EF10M);
			rssgs_SetROSCExternalReferenceFrequency(Address(), viint32);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SetROSCExternalReferenceFrequency(%f)\n", data1);
			break;

        case RF_GENERATOR_EXTERNAL_REF_OUTPUT_FREQUENCY:
            viint32 = (data1 == 1000e6 ? RSSGS_ROSC_EXT_REF_FREQ_EF1000M : RSSGS_ROSC_EXT_REF_FREQ_EF10M);
            rssgs_SetROSCReferenceOutputFrequency (Address(), viint32);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SetROSCReferenceOutputFrequency(%f)\n", data1);
			break;

		case RF_GENERATOR_FAST_SETTINGS:
			rssgs_UseFastSettings(Address(), VI_TRUE, VI_TRUE);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_UseFastSettings(VI_TRUE, VI_TRUE)\n");
			break;

		case RF_GENERATOR_FAST_SYNC:
			rssgs_FastSync(Address());
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_FastSync()\n");
      break;

    case RF_GENERATOR_FREQUENCY_AND_LEVEL:
      if (data1 >= GetMinFrequency() && data1 <= GetMaxFrequency() && data2 >= GetMinLevel() && data2 <= GetMaxLevel())
      {
        rssgs_SetFrequencyAndLevel(Address(), data1, data2);
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SetFrequencyAndLevel(%f, %f)\n", data1, data2);
				Frequency(data1);
				Level(data2);
				if (fast_sync && PCIe())
					SendCommand(RF_GENERATOR_FAST_SYNC);
      }
      else
			{ 
				if (data1 < GetMinFrequency() || data1 > GetMaxFrequency())
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SGMA generator frequency", UTL_VOID, NO_SITES, "Value", FloatS(data1), "Min", FloatS(GetMinFrequency()), "Max", 
													FloatS(GetMaxFrequency()), __FILE__, __LINE__);
				else
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SGMA generator level", UTL_VOID, NO_SITES, "Value", FloatS(data2), "Min", FloatS(GetMinLevel()), "Max", 
												FloatS(GetMaxLevel()), __FILE__, __LINE__);
				return false;
			}
      break;

    case RF_GENERATOR_ID:
			rssgs_IdentificationQuery(Address(), vichar);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_IdentificationQuery(%d) = %s\n", Address(), vichar);
			Result(vichar);
			break;

		case RF_GENERATOR_INTERNAL_REFERENCE:
			rssgs_SetROSCSource(Address(), RSSGS_SOURCE_EXT);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SetROSCSource(RSSGS_SOURCE_INT)\n");
			break;

    case RF_GENERATOR_MODULATION_OFF:
      if (CanModulate() && Modulation())
      {
        rssgs_ConfigureIQ(Address(), VI_FALSE, VI_FALSE);
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_ConfigureIQ(VI_FALSE, VI_FALSE)\n");
        Modulation(false);
				if (fast_sync && PCIe())
					SendCommand(RF_GENERATOR_FAST_SYNC);
      }
      break;

    case RF_GENERATOR_MODULATION_ON:
      if (CanModulate() && !Modulation())
      {
        rssgs_ConfigureIQ(Address(), VI_TRUE, VI_TRUE);
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_ConfigureIQ(VI_TRUE, VI_TRUE)\n");
        Modulation(true);
				if (fast_sync && PCIe())
					SendCommand(RF_GENERATOR_FAST_SYNC);
			}
			break;

		case RF_GENERATOR_OPTIONS_ID:
			rssgs_OptionIdentificationQuery(Address(), vichar);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_OptionIdentificationQuery(%d) = %s\n", Address(), vichar);
			Result(vichar);
      break;

    case RF_GENERATOR_OUTPUT_OFF:
      rssgs_SetRFState(Address(), VI_FALSE);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SetRFState(VI_FALSE)\n");
      break;

    case RF_GENERATOR_OUTPUT_ON:
      rssgs_SetRFState(Address(), VI_TRUE);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SetRFState(VI_TRUE)\n");
      break;

    case RF_GENERATOR_REFERENCE:
      rssgs_GetROSCSource(Address(), &viint32);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_GetROSCSource() = %ld\n", viint32);
      Result((viint32 == 0 ? "INT" : "EXT"));
      break;

    case RF_GENERATOR_RESET:
      rssgs_reset(Address());
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_reset(%d)\n", Address());
      Modulation(false);
      break;

    case RF_GENERATOR_SELF_TEST:
      rssgs_self_test(Address(), &viint16, vichar);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_self_test() = %d %s\n", viint16, vichar);
      Result(vichar);
      break;

    case RF_GENERATOR_SELF_TEST_RESULT:
			rssgs_TESTSelftestResult(Address(), &viint32);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_TESTSelftestResult() = %ld\n", viint32);
			Result() = (viint32 == 2 ? "RUNNING" : (viint32 == 0 ? "PASS" : "ERROR") );
			break;

    case RF_GENERATOR_SELF_TEST_START:
      rssgs_TESTSelftestStart(Address());
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_TESTSelftestStart()\n");
      break;

    case RF_GENERATOR_SYSTEM_ERROR_ALL:
      rssgs_SYSTemErrorQueueAll(Address(), sizeof(vichar), vichar);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SYSTemErrorQueueAll() = %s\n", vichar);
      Result(vichar);
      break;

    case RF_GENERATOR_SYSTEM_ERROR_STATIC:
      rssgs_SYSTemStaticErrorQueue(Address(), sizeof(vichar), vichar);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SYSTemStaticErrorQueue() = %s\n", vichar);
      Result(vichar);
      break;

    case RF_GENERATOR_TRIGGER_MODE:
      rssgs_SetTrigConnnectorOpMode(Address(), (unsigned short)data1);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_SetTrigConnnectorOpMode(%d)\n", (unsigned short)data1);
      break;
  }

	// USB check
	if (!PCIe())
		rssgs_WaittoContinue(Address());

	// post delay (400us)
  RF32DM->QueueSystemDelay ( RF32_DELAY_SRC_GENERATOR_EVENT );

	// if we got here there were no errors
  return true;
}

//---------- scpi version
bool RF32_GEN_SGS::SendCommand(const string command)
{
	// mark result as invalid
	Result("__INVALID__");

	// send scpi command
	return rssgs_writeInstrData(Address(), (char*)(command.c_str()));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN_SGS::ReadResponse()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
string RF32_GEN_SGS::ReadResponse()
{
	// query result if scpi
	ViStatus status = 0;
	if (Result() == "__INVALID__")
	{
		ViChar result[1024] = { "" };
		if (!using_sim)
		{
			ViInt32 result_size;
			status = rssgs_readInstrData(Address(), 1024, result, &result_size);
			result[result_size - (result_size ? 1 : 0)] = 0;
		}
		Result(result);
	}
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_GENERATORS, "rssgs_readInstrData(%d) = [%s] [%08X]\n", Address(), Result().c_str(), status);

	// return result from last command
	return Result();
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_GEN_SGS100A_20G::RF32_GEN_SGS100A_20G()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_GEN_SGS100A_20G::RF32_GEN_SGS100A_20G(const unsigned int address, const unsigned int serial) : 
RF32_GEN_SGS(RF32_GEN_MODEL_SGS100A_20G, address, serial, -20.0, +25.0, 1e6, 20e9, 0.0, false)
{
	ViInt32 selection;
	rssgs_GetExtensionSelect(Address(), &selection);
	ViInt32 sn[2];
	ViInt32 num;
	if (selection == 0)
	{
		rssgs_SetExtensionInstScanState(Address(), VI_TRUE);
		ViBoolean state;
		do
			rssgs_GetExtensionInstScanState(Address(), &state);
		while (state == VI_TRUE);
		rssgs_ExtensionInstSerialNumbers(Address(), 2, sn, &num);
		for (short ext = 1 ; ext <= num ; ext++)
			if (sn[ext-1] >= 100000 && sn[ext-1] <= 199999)
			{
				rssgs_SetExtensionSelect(Address(), ext);
				selection = ext;
				break;
			}
		if (selection == 0)
			std::cout << "RF32 HMM LOADBOARD SGU NOT FOUND" << std::endl;
	}
	else
	{
		rssgs_ExtensionInstSerialNumbers(Address(), 2, sn, &num);
		for (short ext = 1 ; ext <= num ; ext++)
			if (sn[ext-1] >= 100000 && sn[ext-1] <= 199999)
				std::cout << "RF32 HMM LOADBOARD SGU S/N: " << sn[ext-1] << std::endl;
	}
}

