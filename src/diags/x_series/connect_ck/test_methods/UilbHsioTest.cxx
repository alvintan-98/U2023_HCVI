//
// UilbHsioTest.cxx
// June 15, 2010
// Kurt R. bunce
// 
// This file implements the code to support connection testing for the HSIO
// 
#include "TestExecApi.h"			// For "tester->"
#include "UilbDutSiteChecker.h"
#include <etic/EVe_SerdesCurrentPpmu.hxx>
#include <etic/EVe_SerdesVoltagePpmu.hxx>
#include <etic/EVe_SerdesConnect.hxx>
#include <TestProg.hxx>
#include <evIterator.hxx>


trumped_result UilbHsioTest (int InstSlot)
{
    UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();
    const char 
        *names[] = {"HSIO_01_08", "HSIO_09_16", "HSIO_17_24", "HSIO_25_32", "HSIO_33_40", "HSIO_41_48", "HSIO_49_56", "HSIO_57_64", NULL},
        **nptr = names;
    EV_Pgid pin, pg;
    int tcn = HSIOTX1P, module, sl, ch;
    bool look = true;

    while (look)
    {
        if (!*nptr)
            return Untested_result;
        utl->GetSlotAndChannel(tcn, module, sl, ch);
        ch++;// the pins should be 1 based
        if (sl == InstSlot)
        {
            pg = ev_PG_PinName_To_Pin(*nptr);
            look = false;
        }
        else 
        {
            ++nptr;
            tcn += 32;
        }
    }
    serdes_current_ppmu
        (		
        pg,          // &pin_def,
        5e-3,       // &value,
        6e-3,       // i_range,
        TR_NO_FLOAT, // v_range,
        -500e-3,     // v_lim_lo,
        1.5,         // v_lim_hi,
        APPLY,       // state,
        5e-3         // delay,
        );
    serdes_connect_pins
    ( 
        pg,            // &pin_def,
        EV_SERDES_DCL, // relay_cntl,
        TR_NO_FLOAT    // delay,
    );

    evPinIterator pinInfo(pg);
    trumped_result res = Pass_result;

	tester->DLogTestTitle("Hsio DUT IO Test");
    for ( pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next())
        if (
            !tester->DLog 
                (
                1, "Shorted pin voltage", 
                measure_serdes_voltage_ppmu
                     (		
                      pin,         //  &pin_def,
                      TR_NO_FLOAT, //  v_range,
                      1000,        //  averages,
                      APPLY,       //  state,
                      TR_NO_FLOAT  //  delay,
                    ),
                 -100e-3,  100e-3, U_V, "", sl, ch++)
            )
            res = Fail_result;

    serdes_disconnect_pins(pg, EV_SERDES_DCL);
    return res;
}
