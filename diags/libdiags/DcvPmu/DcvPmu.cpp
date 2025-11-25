////////////////////////////////////////////////////////////////////////////////
// File:        /vobs/diags/common/DcvPmu.cpp
//
// Generic DcvPmu base class.
//
////////////////////////////////////////////////////////////////////////////////
//
// Notes for class DcvPmu:
//
// * Comments for DcvPmu member functions belong in this file, only.
//   All other comments or documentation should refer to this file
//   to avoid copy/paste inconsistencies.
//
// * Most of the base class functions are empty;
//   the code is implemented in the tester-specific derived classes,
//   ovi_dvcpmu, thctl_dcvpmu, dvi_dcvpmu, etc.
//
// * Slot numbers
//   All DcvPmu methods are designed to accept the instrument slot.
//   They will convert the instrument_slot internally to the PMU slot
//   which serves that instrument, as appropriate for the system's
//   pmu type (OVI, THCTL or DVI).
//
//   The calling code should not duplicate the code to compute the OVI or PMU slot;
//   existing (redundant) code should be removed.
//
//   For compatibility with existing diags which still have the redundant code,
//   an OVI slot number is also accepted and is re-converted internally.
//
// * utl_IPinML
//   New code should pass the new utl_IPinML API's, rather than the slot-based API's.
//   the new API's convert the utl_IPinML to slot, and loop on multiple PMU's
//   when the pingroup includes pins from multiple cages.
//
////////////////////////////////////////////////////////////////////////////////
//
// * Also see the "DCV Generic PMU API Specification," located at
//   http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/DCV/DCV_Generic_PMU_API_Specification.doc
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <string.h>
#include <fstream>

#include "DcvPmu.h"
#include "utl_PinML.h"
#include "dev/PinGroupFilter.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace Core;

// **********************************************************************
// Global meter used for Calibration and Verify
// Pointer to meter object
DcvPmu			*g_pmu;		// pointer to meter object

// ************************************************************************

// ************************************************************************
DcvPmu::DcvPmu()
{
	// Fill in pmu info structure
	pmu_info.pmu_type = UNDEFINED;
	pmu_info.num_channels = 0;
	pmu_info.first_channel_num = 0;

}
// ************************************************************************

DcvPmu::~DcvPmu()
{
	// There's nothing to do here either.
}

// ************************************************************************

// Initializes the PMU hardware for a specified PMU / slot.  For example, open
// relays, and force 0V.  The slot parameter can be any slot in the same cage
// as the PMU, and the derived class is responsible for converting the input
// slot number to the actual PMU slot.  This capability for "flexible" slot
// number specification applies to all generic PMU functions that accept slot
// as input.
bool DcvPmu::init(int slot)
{
	cout << "Error: DcvPmu:init() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::init(utl_IPinML iPins)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->init(slot);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::connect_channel(unsigned short channel)
{
   // Here, and in other generic PMU functions, the slot number 2 is used as
   // the arbitrary slot number.  At the generic level, it's only used to
   // produce the error message in the other member function overload.  "2"
   // was chosen, because it does represent a valid slot in the first cage,
   // for all currently supported tester types.  It also happens to be the
   // location of OVI in X series, but again, we are not actually touching the
   // hardware here.
	return( connect_channel(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::connect_channel(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::connect_channel() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::connect_channel(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= connect_channel(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::disconnect_channel(unsigned short channel)
{
	return( disconnect_channel(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::disconnect_channel(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::disconnect_channel() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::disconnect_channel(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= disconnect_channel(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::connect_force(unsigned short channel)
{
	return( connect_force(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::connect_force(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::connect_force() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::connect_force(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= connect_force(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::disconnect_force(unsigned short channel)
{
	return( disconnect_force(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::disconnect_force(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::disconnect_force() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::disconnect_force(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= disconnect_force(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::connect_sense(unsigned short channel)
{
	return( connect_sense(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::connect_sense(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::connect_sense() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::connect_sense(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= connect_sense(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::disconnect_sense(unsigned short channel)
{
	return( disconnect_sense(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::disconnect_sense(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::disconnect_sense() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::disconnect_sense(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= disconnect_sense(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::close_relay_analog_bus(unsigned short channel)
{
	bool stat=true;
	//This Connect the ANALOG BUS 1,2,3,4 to  LOW FORCE,SENSE and HIGH FORCE,SENSE (respectively)
	stat&=close_relay_analog_bus_lo(2, channel, 1);
	stat&=close_relay_analog_bus_lo(2, channel, 2);
	stat&=close_relay_analog_bus_hi(2, channel, 3);
	stat&=close_relay_analog_bus_hi(2, channel, 4);

	return( stat );
}
#endif /* SLOTLESS */

// ************************************************************************

bool DcvPmu::close_relay_analog_bus_lo(int slot, unsigned short channel, int busNum)
{
	cout << "Error: DcvPmu::close_relay_analog_bus_lo() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::close_relay_analog_bus_lo(utl_IPinML iPins, unsigned short channel, int busNum)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= close_relay_analog_bus_lo(slot, channel, busNum);
	}
	return retval;
}

// ************************************************************************
bool DcvPmu::close_relay_analog_bus_hi(int slot, unsigned short channel, int busNum)
{
	cout << "Error: DcvPmu::close_relay_analog_bus_hi() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::close_relay_analog_bus_hi(utl_IPinML iPins, unsigned short channel, int busNum)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= close_relay_analog_bus_hi(slot, channel, busNum);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::open_relay_analog_bus(unsigned short channel)
{
	bool stat=true;
	//This Connect the ANALOG BUS 1,2,3,4 to LOW FORCE,SENSE and HIGH FORCE,SENSE (respectively)
	stat&=open_relay_analog_bus_lo(2, channel, 1);
	stat&=open_relay_analog_bus_lo(2, channel, 2);
	stat&=open_relay_analog_bus_hi(2, channel, 3);
	stat&=open_relay_analog_bus_hi(2, channel, 4);

	return( stat );
}
#endif /* SLOTLESS */

// ************************************************************************

bool DcvPmu::open_relay_analog_bus_lo(int slot, unsigned short channel, int busNum)
{
	cout << "Error: DcvPmu::open_relay_analog_bus_lo() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::open_relay_analog_bus_lo(utl_IPinML iPins, unsigned short channel, int busNum)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->open_relay_analog_bus_lo(slot, channel, busNum);
	}
	return retval;
}

// ************************************************************************

bool DcvPmu::open_relay_analog_bus_hi(int slot, unsigned short channel, int busNum)
{
	cout << "Error: DcvPmu::open_relay_analog_bus_hi() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::open_relay_analog_bus_hi(utl_IPinML iPins, unsigned short channel, int busNum)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->open_relay_analog_bus_hi(slot, channel, busNum);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::close_relay_cal_bus(unsigned short channel)
{
	return( close_relay_cal_bus(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::close_relay_cal_bus(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::close_relay_cal_bus() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::close_relay_cal_bus(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->close_relay_cal_bus(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::open_relay_cal_bus(unsigned short channel)
{
	return( open_relay_cal_bus(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::open_relay_cal_bus(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::open_relay_cal_bus() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::open_relay_cal_bus(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->open_relay_cal_bus(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::close_local_ground_sense()
{
	return( close_local_ground_sense(2) );
}
#endif /* SLOTLESS */

bool DcvPmu::close_local_ground_sense(int slot)
{
	cout << "Error: DcvPmu::close_local_ground_sense() must be implemented in derived class!" << endl;
	return(true);
}

bool DcvPmu::close_local_ground_sense(utl_IPinML iPins)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->close_local_ground_sense(slot);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::open_local_ground_sense()
{
	return( open_local_ground_sense(2) );
}
#endif /* SLOTLESS */

bool DcvPmu::open_local_ground_sense(int slot)
{
	cout << "Error: DcvPmu::open_local_ground_sense() must be implemented in derived class!" << endl;
	return(true);
}

bool DcvPmu::open_local_ground_sense(utl_IPinML iPins)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->open_local_ground_sense(slot);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::gate_on(unsigned short channel)
{
	return( gate_on(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::gate_on(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::gate_on() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::gate_on(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->gate_on(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::gate_off(unsigned short channel)
{
	return( gate_off(2, channel) );
}
#endif /* SLOTLESS */

bool DcvPmu::gate_off(int slot, unsigned short channel)
{
	cout << "Error: DcvPmu::gate_off() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::gate_off(utl_IPinML iPins, unsigned short channel)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->gate_off(slot, channel);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::force(unsigned short channel, double voltage, double vrange, double current, double irange, ForceMode mode)
{
   return (force(2, channel, voltage, vrange, current, irange, mode) );
}
#endif /* SLOTLESS */

bool DcvPmu::force(int slot, unsigned short channel, double voltage,
   double vrange, double current, double irange, ForceMode mode)
{
	cout << "Error: DcvPmu::force() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::force(utl_IPinML iPins, unsigned short channel,
	double voltage, double vrange, double current, double irange, ForceMode mode)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->force(slot, channel, voltage, vrange, current, irange, mode);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::set_measure_mode_voltage(unsigned short channel, double vrange)
{
	return( set_measure_mode_voltage(2, channel, vrange) );
}
#endif /* SLOTLESS */

bool DcvPmu::set_measure_mode_voltage(int slot, unsigned short channel, double vrange)
{
	cout << "Error: DcvPmu::set_measure_mode_voltage() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::set_measure_mode_voltage(utl_IPinML iPins, unsigned short channel, double vrange)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->set_measure_mode_voltage(slot, channel, vrange);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::set_measure_mode_current(unsigned short channel, double irange)
{
	return( set_measure_mode_current(2, channel, irange) );
}
#endif /* SLOTLESS */

bool DcvPmu::set_measure_mode_current(int slot, unsigned short channel, double irange)
{
	cout << "Error: DcvPmu::set_measure_mode_current() must be implemented in derived class!" << endl;
	return(false);
}

bool DcvPmu::set_measure_mode_current(utl_IPinML iPins, unsigned short channel, double irange)
{
	bool retval(true);
	PinGroupFilter filterOnePinPerSlot(iPins, 0);	// Select any available channel on the slot
	CageIPinMLMap cagePinGrpMap(filterOnePinPerSlot.CagePinMLGroupMap());

	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpMap.begin(); cageItr != cagePinGrpMap.end(); cageItr++ )
	{
		int thisCage = (*cageItr).first;
		const utl_IPinML ThisCageIPinMl =((*cageItr).second);
		utl_IPinMLIter pinIter(ThisCageIPinMl.Begin()); // this contains the first pin in this cage
		int slot = (*pinIter).GetBoardSlot();

		retval &= this->set_measure_mode_current(slot, channel, irange);
	}
	return retval;
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::measure(unsigned short channel, double *result)
{
	return( measure(2, channel, result) );
}
#endif /* SLOTLESS */

bool DcvPmu::measure(int slot, unsigned short channel, double *result)
{
	cout << "Error: DcvPmu::measure() must be implemented in derived class!" << endl;
	return(false);
}

// ************************************************************************

#ifdef SLOTLESS
bool DcvPmu::measure_average(unsigned short channel, int samples, double sample_period, double *result, double *stdev)
{
	return( measure_average(2, channel,
         samples, sample_period, result, stdev) );
}
#endif /* SLOTLESS */

bool DcvPmu::measure_average(int slot, unsigned short channel,
      int samples, double sample_period, double *result, double *stdev)
{
	cout << "Error: DcvPmu::measure_average() must be implemented in derived class!" << endl;
	return(false);
}

// ************************************************************************

bool DcvPmu::measure_setup(int slot, unsigned short channel, int instance,
      int samples, double sample_period, bool must_use_hw)
{
	cout << "Error: DcvPmu::measure_setup() must be implemented in derived class!" << endl;
	return(false);
}

// ************************************************************************

bool DcvPmu::read_measured(int slot, unsigned short channel, int instance,
      int samples, std::vector<double> &result)
{
	cout << "Error: DcvPmu::read_measured() must be implemented in derived class!" << endl;
	return(false);
}

// ************************************************************************
