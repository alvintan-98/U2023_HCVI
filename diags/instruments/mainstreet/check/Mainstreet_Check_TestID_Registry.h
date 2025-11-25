#pragma once

#include "diagRegistryClass.hxx"

static DiagRegistry Mainstreet_ck_Registry[]
= {
////////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "Mainstreet Power Chk",                 110000000,      110500000 },
   { "Dut Power Cycle Chk",                  110500000,      110600000 },
   { "Finger Power Cycle Disable Pin Chk",   110600000,      110700000 },
   { "MainStreet DAC Chk",                   110800000,      119000000 },
   { "I2C Bus Chk",                          120000000,      130000000 },
   { "ABUS Chk",                             131000000,      140000000 },
   { "TCAL Chk",                             140000000,      150000000 },
   { "FingerBoard Voltage Chk",              150000000,      160000000 },
   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
