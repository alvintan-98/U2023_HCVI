/*  
   Author:       Niraj Rangwala
   Module:       FX1_EVe_DigitalReceive.cxx
   Created:      Aug 24, 2005
   Description:  This is the TPA side of the DigitalReceive ETIC.
  
   History:
*/

#include <etic/EVe_DigitalReceive.hxx>
#include <etic/EVe_Utilities.hxx>
#include <tpa.h>
#include <tr_error_handler.h>

#ifdef TPA
#include <tpa_context.h>
//#include <tpa.h>
#include <pin_group.h>

// const int PMDG_LGMD  = 0x1F00;
// const int IGINS_DNLD = 0x4000;
// const int IGINS_RPT  = 0x0008;
// const int IGINS_RPTP = 0x0018;
// const int DVM_MODE   = 0xC0;
// const int SVM_MODE   = 0x80;
const int DPRO_XOPCODE_NEXT = 0x1;

/* *************************************************************************** */

void EVe_DigitalReceive::
Execute ()
{
    TR_DEBUG1 (ZIPPER, BIT_6, 0, "    FX1 EVe_DigitalReceive::Execute (Pins %d)", (int) Pins);
    // Not implemented for FX1, as not used
}

/* *************************************************************************** */

void EVe_DigitalReceiveSetDproMode::
Execute ()
{
    TR_DEBUG2 (ZIPPER, BIT_6, 0, "    FX1 EVe_DigitalReceiveSetDproMode::Execute (Pins %d, mode %X)", (int) Pins, DproMode);
    int  resetPFMs = DproMode & 0x20;	// allow passing reset for pin fail mask 
                                        // should only be used for first pin group of a segment
//     int   execMode = DproMode & 0x10;	// allow passing in SVM or DVM mode
    DproMode &= 0x0F;			// strip out the DPRO logging mode
    if (DproMode >= 0 && DproMode < 3) {
	int dummy_pmdgMode = 0;		// Dummy value for FX1 (as its ignored by the FX1 driver)
	// send down Pins and mode 
	PatternManagement::SaveDproLogModes (PSeqId, Pins, dummy_pmdgMode, Vsegid, resetPFMs);
    }
    // Not implemented for FX1, as not needed at present
}

/* *************************************************************************** */

void EVe_DigitalReceiveClrDproMode::
Execute ()
{
    TR_DEBUG1 (ZIPPER, BIT_7, 0, "    FX1 EVe_DigitalReceiveClrDproMode::Execute (Pins %d)", (int) Pins);
    // Not implemented for FX1, as not used
}

/* *************************************************************************** */

void EVe_DigitalReceiveSetDproMask::
Execute ()
{
    TR_DEBUG3 (ZIPPER, BIT_6, 0, "    FX1 EVe_DigitalReceiveSetDproMask::Execute (Pins %d, CPMLoc %d, DproMask %x)",
	       (int) Pins, CpmLoc, DproMask);

    // At present on FX1, the only extended op-code used by VLSI model are HOLD (0) and NEXT (1)
    static   int  shiftOp[] = { 24, 16, 8, 0 };
    unsigned int dproData     = DPRO_XOPCODE_NEXT << (shiftOp [CpmLoc & 3]);
    unsigned int dproDataMask = 0x7 << (shiftOp [CpmLoc & 3]);

    TR_DEBUG5 (ZIPPER, BIT_6, 0, "     **** Set Vsegid %d CPM address %6d : CTCCON data 0x%8x, mask 0x%8x : Pins %5d\n",
	       Vsegid, CpmLoc, dproData, dproDataMask, (int) Pins);

    // Scope down to the segment we are updating
    evReg.Write (VSEGEN, 0, Vsegid);
    // there are 4 vectors per location
    evReg.Write (CPMPTR, 0, CpmLoc);

    VIntArray  PecsAlreadySet (-1, 10, 10);	// keep track of pecs which have been set
    int currSize = 0;
    int t_pin;
    TPAChannelIterator Loop (Pins, TRUE);
    while ((t_pin = Loop.Next()) != TR_NULL_PIN) {
	if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
	    int pec_number = t_pin / 16;	// 16 pins per pec card
	    if (PecsAlreadySet.FindValue (pec_number) < 0) {
		int ctccon_value = evReg.Read (CTCCON, t_pin);
		evReg.Write (CTCCON, t_pin, ((ctccon_value & ~dproDataMask) | dproData));
		TR_DEBUG3 (ZIPPER, BIT_6, 0, "\t\tpin %4d : CTCCON = %8x : Set to %8x",
			   t_pin, ctccon_value, evReg.Read (CTCCON, t_pin));
		PecsAlreadySet [currSize++] = pec_number;
	    }
	}
    }

    // Restore the segments to global context
    evReg.Write (VSEGEN, 0, EVr_PT_INVALID_VSEGID);
}

/* *************************************************************************** */

void EVe_DigitalReceiveSetDproDnld::
Execute ()
{
    TR_DEBUG3 (ZIPPER, BIT_6, 0, "    FX1 EVe_DigitalReceiveSetDproDnld::Execute (Pins %d, CPMLoc %d, ExecMode %d)", (int) Pins, CpmLoc, ExecMode);
    // Nothing to do for DPRO DNLD on FX1
}

/* *************************************************************************** */

void EVe_DigitalReceiveClrDproCPM::
Execute ()
{
    TR_DEBUG5 (ZIPPER, BIT_7, 0, "    FX1 EVe_DigitalReceiveClrDproCPM::Execute (Pins %d, Addr %d, Len %d, ExecMode %d, Vsegid %d)",
	       (int) Pins, StartAddr, Range, ExecMode, Vsegid);
    TR_DEBUG4 (ZIPPER, BIT_6, 0, "\n     ====> Clear and Vsegid %d CPM addresses %d to %d for Pins %d <====\n",
	       Vsegid, StartAddr, (StartAddr + Range - 1), (int) Pins);

    // Scope down to the segment we are updating
    evReg.Write (VSEGEN, 0, Vsegid);

    // Make sure CPM is reloaded into memory before caching the memory for dpro setups.
    PatternManagement::EnsureThreadInMemory (ThreadReloadId);
    int cpm_pid = -1, cpm_offset = -1;
    ev_pt_reverse_lookup (EVr_CPM, StartAddr, &cpm_pid, &cpm_offset, Vsegid);
    GpidObject::CacheOidForPostProcess (StartAddr, Range, cpm_pid, Vsegid);

    TPAChannelIterator Loop (Pins, TRUE);
    unsigned int endLoc = StartAddr + Range;
    int t_pin = Loop.Next ();
    for (unsigned int addr = StartAddr; addr < endLoc; addr++, t_pin = Loop.Start ()) {
	TR_DEBUG1 (ZIPPER, BIT_7, 0, "     **** Clear CPM address %4d", addr );
	evReg.Write (IGSTART, 0, addr >> ((ExecMode != EVP_ExecuteNormal) ? 1 : 0) );	// Divide the CPM address by 2 under DVM mode
    	evReg.Write (CPMPTR, 0, addr);

// 	// clear out the DPRO downloads
// 	// IGINS is global so outside the pin loop
// 	int cpmInst = evReg.Read (IGINS, 0);
// 	if (cpmInst & IGINS_DNLD) {
// 	    evReg.Write (IGINS, 0, cpmInst & (~IGINS_DNLD));	// clear the DNLD bit
// 	    TR_DEBUG3 (ZIPPER, BIT_7, 0, "\t\tClear download at addr %d  : IGINS  = %08x -> %08x", 
// 		       addr, cpmInst, evReg.Read (IGINS, 0));
// 	}

	// clear out the CTCCON capture events
	while (t_pin != TR_NULL_PIN) {
	    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		// clear out the capture events
		int ctccon_value = evReg.Read (CTCCON, t_pin);
		int mask;
		switch (addr & 0x3) {
		    case 3:   mask = 0x00000007; break;
		    case 2:   mask = 0x00000700; break;
		    case 1:   mask = 0x00070000; break;
		    case 0:   mask = 0x07000000; break;
		    default:  break;
		}
		if (ctccon_value & mask) {
		    evReg.Write (CTCCON, t_pin, ctccon_value & (~mask));
		}
		TR_DEBUG5 (ZIPPER, BIT_7, 0, "\t\tClear addr %d : pin %4d  : CTCCON   = %08x -> %08x <mask : %08X>",
			   addr, t_pin, ctccon_value, evReg.Read (CTCCON, t_pin), mask);
	    }
	    t_pin = Loop.Next();
	}
    }

    // Restore the segments to global context
    evReg.Write (VSEGEN, 0, EVr_PT_INVALID_VSEGID);
}

/* *************************************************************************** */

#endif // of #ifdef TPA
