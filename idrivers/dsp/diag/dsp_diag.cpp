//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dsp_diag.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-01-06 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonDiagnosticDrivers.h"
#include <UnisonDriverDiag.h>


UTL_DELAY_MANAGER	*delayMgr	= NULL;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VARIABLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver object
UTL::UTL_DSPDIAG DSPDIAG;

// property manager pointer
extern UTL_PROPERTY_MANAGER* dspPM;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// APIs
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RELAYS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSPDIAG::CloseRelay(const PinM pin, const unsigned int relays)
{
	dspPM->WriteProperty(UTL_DSP_PR_RELAY, pin, UTL_DSP_RELAY_STRUCT(UTL_DSP_RELAY_CLOSE_TASK, relays, UTL_VOID));
}

void UTL_DSPDIAG::OpenRelay(const PinM pin, const unsigned int relays)
{
	dspPM->WriteProperty(UTL_DSP_PR_RELAY, pin, UTL_DSP_RELAY_STRUCT(UTL_DSP_RELAY_OPEN_TASK, relays, UTL_VOID));
}

void UTL_DSPDIAG::LoadRelayCount(const PinM pin)
{
	dspPM->WriteProperty(UTL_DSP_PR_RELAY, pin, UTL_DSP_RELAY_STRUCT(UTL_DSP_RELAY_LOAD_SWITCH_COUNT_TASK, 0, UTL_VOID));
}

// Gets current switch count arrays from the driver
// outputSwitchCount will return an UnsignedS2D with dimensions [number of slots in passed in PinM][array of switch counts for that slot]
void UTL_DSPDIAG::GetRelayCount(const PinM pin, UnsignedS2D& outputSwitchCount)
{
	dspPM->WriteProperty(UTL_DSP_PR_RELAY, pin, UTL_DSP_RELAY_STRUCT(UTL_DSP_RELAY_GET_SWITCH_COUNT_TASK, 0, outputSwitchCount));
}

// Writes input UnsignedS2D switch count array to the DIG pin instrument's switch count driver cache
// switchCountToWrite must be of size [number of slots in the passed in PinM][number of relays counted by that instrument type]
void UTL_DSPDIAG::WriteRelayCount(const PinM pin, UnsignedS2D& switchCountToWrite)
{
	dspPM->WriteProperty(UTL_DSP_PR_RELAY, pin, UTL_DSP_RELAY_STRUCT(UTL_DSP_RELAY_WRITE_SWITCH_COUNT_TASK, 0, switchCountToWrite));
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REGISTERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSPDIAG::Write(const PinM pin, const unsigned short address, const unsigned int value)
{
	dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pin, UTL_DSP_REGISTER_STRUCT(UTL_DSP_REGISTER_WRITE_TASK, address, value));
}

unsigned int UTL_DSPDIAG::Read(const PinM pin, const unsigned short address)
{
	UTL_DSP_REGISTER_STRUCT st(UTL_DSP_REGISTER_READ_TASK, address, 0);
	dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pin, st);
	return st.Value;
}

void UTL_DSPDIAG::DumpRegisters(const PinM pin)
{
	dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pin, UTL_DSP_REGISTER_STRUCT(UTL_DSP_REGISTER_DUMP_TASK, 0, 0));
}

void UTL_DSPDIAG::DumpDDS(const PinM pin)
{
	dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pin, UTL_DSP_REGISTER_STRUCT(UTL_DSP_REGISTER_DUMP_DDS_TASK, 0, 0));
}

void UTL_DSPDIAG::DumpADC(const PinM pin)
{
	unsigned char a[] = {0x06,0x07,0x08,0x0B,0x0C,0x0D,0x0F,0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x1F,0x20};
  	Write(pin, 0x530, 0x000001D0); 			
  	delayMgr->QueueSystemDelay( 100e-3 );
	for (short i = 0 ; i < 18 ; i++)
	{
		Write(pin, 0x534, 0x0C000000); 			
		delayMgr->QueueSystemDelay( 100e-3 );
		Write(pin, 0x534, 0x0E000080|a[i]); 
		delayMgr->QueueSystemDelay( 100e-3 );
		Write(pin, 0x534, 0x00000000); 			
		delayMgr->QueueSystemDelay( 100e-3 );
		printf("%02X:%02X\n", a[i], (Read(pin, 0x538)&0x0000FF00)>>8);		// 32_to_64_porting
	}
}

void UTL_DSPDIAG::DumpCache(const PinM pin)
{
	dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pin, UTL_DSP_REGISTER_STRUCT(UTL_DSP_REGISTER_DUMP_CACHE_TASK, 0, 0));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ADC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSPDIAG::SetTestPatternADCLS(const PinM pin, const unsigned char mode, const unsigned short pattern1, const unsigned short pattern2)
{
  	Write(pin, 0x530, 0x000001D0); 						
	delayMgr->QueueSystemDelay( 100e-3 );

	Write(pin, 0x534, 0x0C000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x0E000010|(((pattern1>>8)&0xFF)<<8));	
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x00000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x0C000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x0E000011|(pattern1&0xFF)<<8);					
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x00000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );

	Write(pin, 0x534, 0x0C000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x0E000012|(((pattern2>>8)&0xFF)<<8));	
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x00000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x0C000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x0E000013|(pattern2&0xFF)<<8);					
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x00000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );

	Write(pin, 0x534, 0x0C000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x0E00000F|(mode<<8));									
	delayMgr->QueueSystemDelay( 1e-3 );
	Write(pin, 0x534, 0x00000000); 														
	delayMgr->QueueSystemDelay( 1e-3 );
	//dspPM->WriteProperty(UTL_DSP_PR_TEST_PATTERN, pin, UTL_DSP_TEST_PATTERN_STRUCT(UTL_DSP_TEST_PATTERN_TASK, mode, pattern1, pattern2));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REVISION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned int UTL_DSPDIAG::GetFPGARevision(const PinM pin)
{
	return Read(pin, 0x00FC);
}

unsigned int UTL_DSPDIAG::GetCPLDRevision(const PinM pin)
{
	return Read(pin, 0x0004);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLOCK
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSPDIAG::SetDDS(const PinM pin, const double frequency)
{
	// program DDS tunning word
	unsigned long long tw = static_cast<unsigned long long>(static_cast<long long>(frequency * (double)(1LL << 18)));
	Write(pin, 0x208, tw & (unsigned long long)0xFFFFFFFF);
	Write(pin, 0x20C, (tw >> 32) & (unsigned long long)0xFFFFFFFF);
	Write(pin, 0x204, 0x114);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TUNING WORD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSPDIAG::WriteTuningWord(const PinM pin, const unsigned long long& value)
{
    unsigned64 tw = value;
    unsigned dummyAvgs(0);
    std::vector<double> dummyFirFilters;
    dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pin, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, tw, dummyAvgs,dummyFirFilters));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Connect external trigger
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSPDIAG::ConnectTrigger(const PinML& Pins, const IntM& SyncLine)
{
    IntM1D syncLine(Pins.GetNumPins(), SyncLine);
    StringS syncRef = "SyncLine";

    // setup trigger
    dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLine, UTL_VOID, UTL_VOID));
}
