
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DcvUtils.cpp
//
// Purpose: Utility functions for use by DCV diags.
//
// History:
//          04/22/2013 Ming Fu.  Created
//          06/13/2013 Sam Kirk w/ Lew Mullen
//                     Added RegWriteVector() and tagged delays to RegWrite()
//
//////////////////////////////////////////////////////////////////////////

#include "DcvUtils.h"                                // Class definition must be the first #include
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
// #include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
// #include "genericDlog.h"      // GenericDlog::
// #include "system/diag/SYSTEMDiag.h"                             // UTL_SYSTEMDIAG access
// #include "target_name.h"      // BOARD_ID
#include "dev/PinGroupFilter.h"

#include <math.h>

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
// using namespace DCV;
using namespace UTL; // For Unison data type
using namespace Core;


//------------------------------------------------------------------------
// DcvUtils::getInstance()
//------------------------------------------------------------------------

// No need for a destructor; no objects can be created.
DcvUtils::~DcvUtils()
{
}

//*************************************************************************
// DmaRead(): Use DMA to read register value into an UnsignedS1D
//*************************************************************************
void DcvUtils::DmaRead(const utl_IPinML& iPins, int addr, UnsignedS1D &values)
{
	unsigned int nPins = iPins.GetNumSRecs();
	values.Resize(nPins, SV_CONTENT_LOSE);

	// Get the hardware context
	HWContext &hwc(HWContext::getCurrentThreadHWContext());
    Register  &reg(hwc.getRegister());

	// DMA access buffer for the HW transaction, sized for the max number
	// of resources. The buffer can auto-resize if neccessary
	DmaAccessBuffer dmaBuff(hwc.getRegister(), iPins.GetNumSRecs());

	// Need to do one segment at a time in case MT is disabled:
	int idx(0);
	for (SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
	{
		// Loop through the individual resources and post a read
		// into the DMA buffer:
		for (RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr)
		{
			// Select the RegisterBus object for the resource item:
			dmaBuff.setResource(*rItr);

			// Use absolute resource IDs for the map to not mix the segments.
			dmaBuff.postRead(addr, values[idx++]);
		}

		// Process the buffer and wait for the tag, i.e. for the DMA to
		// finish. Clear the DMA buffer for the next segment after that.
		dmaBuff.doDma();
		dmaBuff.clear();
	}
}


//*************************************************************************
// DmaRead(): Use DMA to read register value:
//*************************************************************************
void DcvUtils::DmaRead(const utl_IPinML& iPins, int addr, RdDataMap &rdData,
                       int verbose)
{
	char strMsg[256];

	// Clear map
	rdData.clear();

	// Get the hardware context
	HWContext &hwc(HWContext::getCurrentThreadHWContext());
    Register  &reg(hwc.getRegister());

	// DMA access buffer for the HW transaction, sized for the max number
	// of resources. The buffer can auto-resize if neccessary
	DmaAccessBuffer dmaBuff(hwc.getRegister(), iPins.GetNumSRecs());

	// Need to do one segment at a time in case MT is disabled:
	for (SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
	{
		// Loop through the individual resources and post a read
		// into the DMA buffer:
		for (RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr)
		{
			int slot   = rItr.getSlotId();
			int pinNum = rItr.getIterId();
			int chNum  = rItr.getInstrRelativeId();

			// Select the RegisterBus object for the resource item:
			dmaBuff.setResource(*rItr);

			// Use absolute resource IDs for the map to not mix the segments.
			dmaBuff.postRead(addr, rdData[pinNum]);
		}

		// Process the buffer and wait for the tag, i.e. for the DMA to
		// finish. Clear the buffer for the next segment after that.
		dmaBuff.doDma();
		dmaBuff.clear();

		// Debug print (after done dma read)
		if (verbose)
		{
			for (RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr)
			{
				int slot   = rItr.getSlotId();
				int pinNum = rItr.getIterId();
				int chNum  = rItr.getInstrRelativeId();

				snprintf(strMsg, sizeof(strMsg), "Slot %2d: ch=%2d, pin=%4d, "
								"reg=0x%04X, rdData=0x%08X (DmaRead)",
								slot, chNum, pinNum, addr, rdData[pinNum]);
				DCV_INFO(verbose, strMsg);
			}
		}
	}
}

//*************************************************************************
// RegRead(): Use CPU to read register value:
//*************************************************************************
void DcvUtils::RegRead(const utl_IPinML& iPins, int addr, RdDataMap &rdData,
                       int verbose)
{
	char strMsg[256];

	// Clear map
	rdData.clear();

	// Get resources
	HWContext &hwc(HWContext::getCurrentThreadHWContext());
	Register  &reg(hwc.getRegister());

	// Loop through the individual resources:
	for (RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
		int slot   = rItr.getSlotId();
		int pinNum = rItr.getIterId();
		int chNum  = rItr.getInstrRelativeId();

		// Resource register: segNum=1, regFmt=1
		reg.setResource(*rItr);

		// Read register value
		rdData[pinNum] = reg.read(addr);
		snprintf(strMsg, sizeof(strMsg), "Slot %2d: ch=%2d, pin=%4d, "
				 "reg=0x%04X, rdData=0x%08X (RegRead)",
				 slot, chNum, pinNum, addr, rdData[pinNum]);
		DCV_INFO(verbose, strMsg);
	}
}

//*************************************************************************
// RegRead(): Use CPU to read register value and save in an UnsignedS1D
//*************************************************************************
void DcvUtils::RegRead(const utl_IPinML& iPins, int addr, UnsignedS1D &value,
                       int verbose)
{
	char strMsg[256];

	// Get resources
	HWContext &hwc(HWContext::getCurrentThreadHWContext());
	Register  &reg(hwc.getRegister());

	// Loop through the individual resources:
	int	index = 0;
	for (RsrcItemIter rItr(iPins.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {

		// Resource register: segNum=1, regFmt=1
		reg.setResource(*rItr);

		// Read register value
		value[index] = reg.read(addr);
		if (verbose)
		{
			int slot   = rItr.getSlotId();
			int chNum  = rItr.getInstrRelativeId();
			snprintf(strMsg, sizeof(strMsg), "Slot %2d: ch=%2d, "
					 "reg=0x%04X, value=0x%08X (RegRead)",
					 slot, chNum, addr, value[index]);
		}
		DCV_INFO(verbose, strMsg);
		index++;
	}
}

/*
The programming model used in RegWrite() and RegWriteVector() below is that of cascaded, overlapped I/O
in which all writes are iteratively dispatched as fast as possible.

Only CPU I/O (not DMA nor Sequencer I/O) RegWrite and RegWriteVector is used.
An aggregated tagged delay is made to ensure the data actually gets to the FPGA or board device.
With tagged delaying, this time is measured at the FPGA/board device interface
thereby factoring out all other I/O traffic time.

After the invocation of any number of instances of RegWrite() and RegWriteVector() caller must perform
	// Get hdw context from the thread.
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	// Wait for all segments to complete before return.
	hwc.usDelay().wait();

Note that this delay is not a time-out. Completion of write operation is not guaranteed,
However, the proper amount of time for the completion is so long as the above two lines are performed.

Also, no polling (as that with the Poller) is not implemented in this version of the code
(although that may be done in a later version).

For multiple registers per resource ("stacking" the writes[/reads] for a channel or device),
these routines would need to be revised.

For reading registers, use dmaRead().

REFERENCES

"Unison Driver Development: Instrument ConfigDriver," v1.0, W. Fritzche
	These routines were derivedfrom the examples in Figures 34 and 35 (p. 42)
*/

//*************************************************************************
// RegWrite(): Use CPU to write a single value via broadcasting
//  to all instances of the register in the PinML.
//  No error is returned.
//*************************************************************************
void DcvUtils::RegWrite(const utl_IPinML& iPins, int addr,
     unsigned int wrData, bool verbose, unsigned int segDelayUsecs)
{
	// Get resources
	HWContext &hwc(HWContext::getCurrentThreadHWContext());
	Register  &reg(hwc.getRegister());

	// Broadcast write to all slots and all pins
	for(SegmentRsrcIter sItr(iPins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {

		if (verbose) {
			std::cout
				<< "SegBus: " << sItr.getRegisterBus().getName()
				<< ", Rsrc: " << *sItr
				<< ", reg=0x" << std::hex << addr
				<< ", wrData=0x" << std::hex << wrData
				<< std::dec << std::endl;
		}

		reg.setResource(*sItr);
		reg.write(addr, wrData);
		// Add delay tag in each segment.
		hwc.usDelay() |= reg.getTag(segDelayUsecs).get();
	}
}

//*************************************************************************
// RegWriteVector(): Use CPU to write a value in the given array
//  to the corresponding instance of the register in the PinML.
//  If the size of the pinML is not the same as the value array an error is returned.
//*************************************************************************
bool DcvUtils::RegWriteVector(const utl_IPinML iPins, unsigned int regAddr, UnsignedS1D &values,
     const unsigned int segDelayUsecs)
{
	// Check agreement in size between the iPins and the values arrays.
	// We assume that the size of iPins is equivalent to the size of the resource.
	unsigned int nPins = iPins.GetNumSRecs();
	unsigned int nVals = values.GetSize();
	if (!(nPins == nVals)) {
		std::cout<<"**writeRegVector Error: #Pins "<<nPins;
		std::cout<<" not same as # values to write "<<nVals<<std::endl;
		return false;
	}
	// Get hdw context from the thread.
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

	// Get the register object for the hardware context.
	Core::Register &reg(hwc.getRegister());

	// Get the resource.
	Core::Resource iPinsRsrc(iPins.GetFilteredTesterBusResource());

	// Iterate thru the segments.
	int idx(0);  // index for the values array
	for(Core::SegmentRsrcIter segItr(iPinsRsrc); !segItr.atEnd(); ++segItr)
	{
		// Push the segment resource iterator onto the hdw context for access.
		Core::HWContext::ResourcePusher push(hwc, *segItr); // (Not a slot resource push.)
		// Get the resource for this segment.
		Core::Resource thisSegRsrc = hwc.getResource();

		// Could be handy !!
		unsigned int segmentPinCount = thisSegRsrc.getNumResourceItems();

		// Now iterate on every pin (PinItr) in this segment along with the values (idx).
		for(Core::RsrcItemIter PinItr(thisSegRsrc); !PinItr.atEnd(); ++PinItr, ++idx)
		{
			// Push pin resource into the hdw context for access.
			Core::HWContext::ResourcePusher push(hwc,*PinItr );   // or "pushit"

			// Get the resource of the hdw context and set it into the register object.
			reg.setResource(hwc.getResource());
			// Do it.
			reg.write(regAddr, values[idx]);
		}
		hwc.usDelay() |= reg.getTag(segDelayUsecs).get(); // Add delay tag to wait for.
				// This is no longer simply reg.tagDelay(segDelayUsecs)
	}
	return true;
}

