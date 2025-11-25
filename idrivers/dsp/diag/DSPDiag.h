//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DSPDiag.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-01-06 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef DSP_DIAG_H
#define DSP_DIAG_H

#include "../../dsp/apps/DSP.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CLASS UTL_DSPDIAG
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_DSPDIAG : public UTL_DSP
	{
		public:

			// constructor
			UTL_DSPDIAG() {}

			// methods
			static void CloseRelay(const PinM pin, const unsigned int relays);
			static void OpenRelay(const PinM pin, const unsigned int relays);
			static void LoadRelayCount(const PinM pin);
			static void GetRelayCount(const PinM pin, UnsignedS2D& currentSwitchCount);
			static void WriteRelayCount(const PinM pin, UnsignedS2D& switchCountToWrite);
			static void Write(const PinM pin, const unsigned short address, const unsigned int value);
			static unsigned int Read(const PinM pin, const unsigned short address);
			static void DumpRegisters(const PinM pin);
			static void DumpDDS(const PinM pin);
			static void DumpADC(const PinM pin);
			static void DumpCache(const PinM pin);
			static void SetTestPatternADCLS(const PinM pin, const unsigned char mode = 0x00, const unsigned short pattern1 = 0x0000, const unsigned short pattern2 = 0x0000);
			static unsigned int GetFPGARevision(const PinM pin);
			static unsigned int GetCPLDRevision(const PinM pin);
			static void SetDDS(const PinM pin, const double frequency);
			static void WriteTuningWord(const PinM pin, const unsigned long long & value);
			static void ConnectTrigger(const PinML& Pins, const IntM& SyncLine);
	};

	extern UTL_DSPDIAG DSPDIAG;
}

#endif

