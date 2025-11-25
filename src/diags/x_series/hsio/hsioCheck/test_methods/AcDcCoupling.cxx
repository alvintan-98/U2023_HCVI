// 
// AcDcCoupling.hxx
// Kurt R. Bunce
// March 15, 2010
// 
// This is a test of the switches that select AC or DC coupling between the Lodi and the DUT
// on the HSIO.

#include "AcDcCoupling.hxx"
#include "EVe_SerdesLevels.hxx"
#include "EVe_SerdesCurrentPpmu.hxx"

DcvStatus AcDcCoupling::Test()
{
    // Set up the Lodi to generate Vih on both pins when Term is low
    tr_write_int(LOTXOOBCTL, m_lanes.DlogGroup(), 
                 0x7                // dinh_on = 1
                 | (0x9 << 3), 0);  // pshifton, mshifton =0, shiftpol = 1
    tr_write_int(STXDPCTL, m_lanes.DlogGroup(),
                 (0x3 << 14)    // dignostic mode for the term signal
                 | (0x3 << 16), 0); // term_p/n H/L Shift off
    tr_write_int (LORXCSR, m_lanes.DlogGroup(), 0x2 << 2, 0); // Drive the term resistors

    const double
        v_term = 0, // voltage on the resistors
        i_force = 3e-3, // force current
        v_close = v_term + 50 * i_force, // voltage expected with switch closed
        v_open = 1.5, // voltage with switch open
        v_oway = v_term - 200e-3; // voltage out of the way

    serdes_levels
        (		
        m_lanes.DlogGroup(),  // pin_def,
		v_oway,	             // vil,
		v_term,	             // vih,
		v_oway,	             // vob	,
		TR_NO_FLOAT,	     // vcom,
		TR_NO_FLOAT,	     // emphasis,
		TR_NO_FLOAT,	     // vod,
		v_term,	             // vref,
		TR_NO_FLOAT	         // equalization
        );
    serdes_current_ppmu
        (		    
        m_wires.DlogGroup(),// &pin_def,
        i_force,            // &value,
        6e-3,               // i_range,
        3,                  // v_range,
        v_oway - 100e-3,    // v_lim_lo,
        v_open,             // v_lim_hi,
        APPLY,              // state,
        5e-6                // delay,
        );

    datalog (10, "All Closed", v_close);
    tr_write_int(BDUTRLYCTL, m_wires.DlogGroup(), 2, 0); // open all relays
    datalog (20, "All Open", v_open);

    int wire;
    EV_Pgid pin;
    bool any;

    for (wire = 0; wire < 32; ++wire)
    {
        evPinIterator pinInfo(m_wires.DlogGroup());

        any = false;
        for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())
            if (wire == (pin.GetTCNum() - HSIOTX1P) & 0x1f)
            {
                any = true;
                tr_write_int(BDUTRLYCTL, pin, 3, 0); // close the relay for this wire.
            }
        if (any)
            {
                datalog(100 + wire * 10, "Lane %d %s closed", v_open, wire, v_close);
                tr_write_int(BDUTRLYCTL, m_wires.DlogGroup(), 2, 0); // open all relays
            }
    }
        
    for (wire = 0; wire < 32; ++wire)
    {
        evPinIterator pinInfo(m_wires.DlogGroup());

        any = false;
        for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())
            if (wire == (pin.GetTCNum() - HSIOTX1P) & 0x1f)
            {
                any = true;
                tr_write_int(BDUTRLYCTL, pin, 2, 0); // open the relay for this wire.
            }
        if (any)
            {
                datalog(100 + wire * 10, "Lane %d %s open", v_open, wire, v_close);
                tr_write_int(BDUTRLYCTL, m_wires.DlogGroup(), 3, 0); // close all relays
            }
    }
    return DcvResultConverter().result();
}
void AcDcCoupling::datalog (int Id, const char *subtitle, double expect, int wire, double other)
{
    evPinIterator pinInfo(m_wires.DlogGroup());
    EV_Pgid pin;
    int good = 0, shud = m_wires.DlogGroup().NumPins(), smry = 0;
    char buf[100];
    const char *names[] = { "TXP", "TXN", "RXP", "RXN" };
    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();

    if (wire < 0)
        tester->DLogTestSubtitle(subtitle);
    else
    {
        sprintf(buf, subtitle, wire / 4, names[wire % 4]);
        tester->DLogTestSubtitle(buf);
    }
    DiagCriteria::bp_disableBreakPts ();
    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) 
    {
        utl->GetSlotAndChannel(pin.GetTCNum(), module, slot, ch);
    }
    DiagCriteria::bp_enableBreakPts ();
    tester->DLog (-10000, "Good Wires", good, shud, shud, U_INT, "", smry, 0);
}
