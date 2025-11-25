
//
// HsioCalConnector.hxx
// Kurt R. Bunce
// Sept 24, 2009
// 
// A class to connect the calibration resources on the Hsio
// 
#include "HsioCalConnector.hxx"
#include "HsioDcvLibrary.hxx"

// #include <tm_globals.h>      // for EVt_delay

void HsioCalConnector::connect (ConnectPoint *pts)
{
    UINT
        rly_m = (1 << 1) | (1 << 3), // meter relay write enables
        mux, l_mux,
        rly_v, rs_rng, rs_kel;

    l_mux = mux = rly_v = rs_rng = rs_kel = 0;

    for (;*pts != CPOINT_LAST; ++pts)
        switch (*pts) 
        {
        case VREF3V0:   mux |= 1 << 11; break;// A/D Positive Inputs
        case P2V5INT:   mux |= 1 << 10; break;
        case VREF2V5LVL:mux |= 1 << 9; break; 
        case VREF2V5:   mux |= 1 << 8; break;
        case POS_GND:   mux |= 1 << 7; break;
        case CAL_HS:    mux |= 1 << 4; break;
        case CAL_HF:    mux |= 1 << 3; break;
        case PMU_MON:   mux |= 1 << 2; break;
        case REF_DAC1:  mux |= 1 << 1; break;
        case REF_DAC0:  mux |= 1 << 0; break;
//Updated for split functionality between two registers.
//-mpb- 2009/12/20
        case NEG_GND:   l_mux |= 1 << 3; break;// A/D Negative Inuts
        case NEG_CAL_HS:l_mux |= 1 << 2; break; 
        case INSTR_DZ:  l_mux |= 1 << 1; break;
        case CAL_LS:    l_mux |= 1 << 0; break;

        case DMM_VIN:   rly_m |= 1 << 2; break;// Cal bus relays to DMM
        case DMM_RSEN:  rly_m |= 1 << 0; break;
        case RCAL_VREF: rly_v = 3 << 4; break; // DPDT relay selecting resistor source voltage
        case RCAL_GND:  rly_v = 2 << 4; break;
        case RCAL_65:   rs_rng = 0x21 << 9; break;// Current Calibration Resistors
        case RCAL_250:  rs_rng = 0x21 << 8; break;// Only one allowed
        case RCAL_1K:   rs_rng = 0x21 << 7; break;
        case RCAL_4K:   rs_rng = 0x21 << 6; break;
        case RCAL_FRC:  rs_kel |= 0xf << 11; break; // Select Cal Resistor force and sense
        case RCAL_SEN:  rs_kel |= 0xf << 6; break;
        }
        int mask = 
            (1 << 11)   // Fifo not Empty
            | (1 << 4)  // ADC mux busy
            | (1 << 1)  // Cal Relay Busy
            | 1;        // Dut Relay Busy
                        
        HsioDcvPoll (BPEST, m_pg, mask, 0, 50e-3, "Relay State Machine");
        

//Updated for split functionality between two registers.
//-mpb- 2009/12/20
        tr_write_int (BADCMUXHI, m_pg, mux, 0);
        tr_write_int (BADCMUXLO, m_pg, l_mux, 0);

        assert (rly_v);  // DPDT relay position must be specified
        tr_write_int 
            (BCALRLYCTL, m_pg, 
             rly_v                    // Cal resistor source voltage selection
             | rly_m                  // Cal Bus relays
             | (rs_rng & rs_kel)      // Current calibration resistors
             | (1 << 10) | (1 << 15), 0);  // Write enables for resistors
        HsioDcvPoll (BPEST, m_pg, mask, 0, 50e-3, "Relay State Machine");
}

// HsioCalConnector::HsioCalConnector (int32 tcn)  // inverse passed directly to tr_write_int
// {
//     m_pg = TCH (tcn);
// }
HsioCalConnector::HsioCalConnector (EV_Pgid pg) // pin group passed directly to tr_write_int
{
    m_pg = pg;
}
HsioCalConnector::~HsioCalConnector (void)
{
}
