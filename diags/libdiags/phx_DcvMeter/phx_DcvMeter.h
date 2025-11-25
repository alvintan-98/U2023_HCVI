////////////////////////////////////////////////////////////////////////////////
// File:        phx_DcvMeter.h
//
// Detailed comments on DcvMeter functions appear in the base class
// (DcvMeter.cpp).  The comments in this file are mainly limited to pointing
// out implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef INC_PHX_DCVMETER
#define INC_PHX_DCVMETER

#include "DcvMeter.h"

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

class DCVMETER_CLASS phx_DcvMeter : public DcvMeter
{
public:
			phx_DcvMeter();
			~phx_DcvMeter();

	virtual bool ConnectDVMCurrent(int slot);
	virtual bool ConnectDVMVoltage(int slot, bool viaRelay);
	virtual bool ConnectDVMVoltage(int slot);
	virtual bool ConnectDVMResistance(int slot, bool fourWire);
	virtual bool DisconnectDVM(int slot);

private:

   unsigned int get_cage_for_slot(int slot);
   unsigned int get_thctl_slot_for_cage(int thctl);
};

#endif /* INC_PHX_DCVMETER */
