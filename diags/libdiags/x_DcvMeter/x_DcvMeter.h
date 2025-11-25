////////////////////////////////////////////////////////////////////////////////
// File:        x_DcvMeter.h
//
// Detailed comments on DcvMeter functions appear in the base class
// (DcvMeter.cpp).  The comments in this file are mainly limited to pointing
// out implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef INC_X_DCVMETER
#define INC_X_DCVMETER


#include "DcvMeter.h"

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

class DCVMETER_CLASS x_DcvMeter : public DcvMeter
{
public:
			x_DcvMeter();
			~x_DcvMeter();

	virtual bool ConnectDVMCurrent(int slot);
	virtual bool ConnectDVMVoltage(int slot);
	virtual bool ConnectDVMVoltage(int slot, bool viaRelay);
	virtual bool ConnectDVMResistance(int slot, bool fourWire);
	virtual bool DisconnectDVM(int slot);

private:

	void			*sba_ptr;
};

#endif /* INC_X_DCVMETER */
