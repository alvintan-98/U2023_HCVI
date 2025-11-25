//-----------------------------------------------------------------------------
// Copyright (c) 2011 LTX-Credence
// All Rights Reserved
//
//-----------------------------------------------------------------------------
// Class: StiStepBus2TesterBus
// Intercepts StepBus I/O, and redirects it to the TesterBus for the same slot.
//
// 20110307
//   StiStepBus2TesterBus inherits from StiStepBus2Io.
//   Intercepted read/write's are sent to the TesterBus,
//   Non-intercepted read/writes are passed along by calling
//   the same-name method on the StiStepBus2 parent class.
//   
//-----------------------------------------------------------------------------
// BigBus to TesterBus Interception
//-----------------------------------------------------------------------------
// BigBus[slot]      0 to ~108, 1 per slot
//   On Xseries, there is one BigBus, where each slot sits at an offset.
//   Each slot has exactly 512 reserved locations for 16-bit registers.
//   In Unison, each slot has a dedicated TesterBus object(s) named "bigBus",
//   with exactly 512 16-bit registers (one slot)
//   A TesterBus cannot be used to talk to any other slots.
//
//   The "one slot" restriction is required when running on Phoenix,
//   where the BigBus is re-generated on the PHX-to-Xseries Adapter board,
//   creating a dedicated BigBus between the adapter board (CPIx)
//   and the instrument.
//
//   For the BigBus methods in this class,
//   The caller has already applied the slot offset to the bus address,
//   but has NOT shifted them left <<1 to match the hardware.
//   These methods extract and subtract the slot offset from the address,
//   and use the slot number to decide which TesterBus to access.
//
//   BigBus[0] is the backplane.
//
//-----------------------------------------------------------------------------
// Future:
// HugeBus[slot]     1 to ~108, 1 per slot
// DutBus            1 per tester (or is it per cage?) (actually cage 0-3, slot 0?)
// SsbiBus           1 per tester (== cage 32, slots commonly accessed as 0x1f)
// SequencerBus      1 per tester
//
//-----------------------------------------------------------------------------

#ifndef   StepBus2TesterBus_H
#define   StepBus2TesterBus_H
#include "StepBusIo.h"                  // for class StiStepBus2
#include "testerbus/hwaccess/RegisterBus.h"       // for Core::RegisterBus

class StepBus2TesterBus : public StiStepBus2
{
	LTXC::Core::RegisterBus *getNamedBus(int slot, std::string busName);
	LTXC::Core::RegisterBus *getBigBus(int slot);
	LTXC::Core::RegisterBus *getHugeBus(int slot);
	LTXC::Core::RegisterBus *getSsbiBus(void);

public:
    ULONG   WriteRegister       (UINT addr1, STEPREG data);
    ULONG   ReadRegister        (UINT addr1, STEPREG *data, BOOL doPreRead = TRUE);

    ULONG   ReadBurst           (UINT addr1, UINT numShort, STEPREG *data);

	// Mostly simple interceptions, with breakpoints:
	BOOL  OemTesterPresent();
	BOOL  BusFault();
	void  ClearPipeLine(UINT offset);
	ULONG WriteBlock (UINT addr1, UINT numShort, STEPREG *data, UINT inc);
	ULONG ReadBlock (UINT addr1, UINT numShort, STEPREG *data);
	void  WaitWithBoxWrite (UINT uSec);
	void  WaitWithSlotWrite(UINT uSec, UINT slot);
	ULONG WriteSsbiRegister(UINT offset, STEPREG data);
	ULONG ReadSsbiRegister(UINT offset, STEPREG *data);
	ULONG SequencerRegisterWrite (UINT offset, UINT data);
	ULONG SequencerRegisterRead (UINT offset, UINT *data);
	ULONG SequencerRegisterWrite (UINT offset, STEPREG data);
	ULONG SequencerRegisterRead (UINT offset, STEPREG *data);
	ULONG WaitForSequencer (int timeout);
	BOOL  RealTimeQueueAvailable();
	ULONG HoldStepBusQueue (BOOL hold);
public:
	// Constructor/Destructor
	StepBus2TesterBus();
	~StepBus2TesterBus();

}; // end class StepBus2TesterBus

#endif /* StepBus2TesterBus_H */
