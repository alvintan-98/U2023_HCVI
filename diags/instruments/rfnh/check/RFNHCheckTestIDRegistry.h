// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckTestIDRegistry.h
// Description: RF32 DCV source file
// 

#ifndef RFNHCHECKTESTIDREGISTRY_H
#define RFNHCHECKTESTIDREGISTRY_H
#include "diagRegistryClass.hxx" // for DiagRegistry
static   DiagRegistry localRegistry[] =
{
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Title                                                                                         First     Last+1
    // ------------------------------------------                                                   --------  --------
    
    { "RFNH Check FPGA",                                                                              100000000,   100010000 },
    { "RFNH Check BaseBand Memory",                                                                   100010000,   100020000 },
    { "RFNH Check Power Stats",                                                                       100020000,   100030000 },
    { "RFNH Check Synth Adc",                                                                         100030000,   100040000 },
    { "RFNH Check Awg Adc",                                                                           100040000,   100050000 },
    { "RFNH Check Source Adc",                                                                        100050000,   100060000 },
    { "RFNH Check Fem Rms Detector",                                                                  100060000,   100070000 },
    { "RFNH Check Dig ADC Bits",                                                                      100070000,   100080000 },
    { "RFNH Check Dig BB Offset Gain",                                                                100080000,   100090000 }, 
    { "RFNH Check Loop Back Internal Parallel Diag",                                                  100090000,   100100000 },  
    { "RFNH Check Loop Back Internal Parallel Diag Phase Noise",                                      100100000,   100110000 },
    { "RFNH Check Loop Back Internal Single",                                                         100110000,   100120000 }, 
    { "RFNH Check Awg IQ Cables",                                                                     100120000,   100130000 }, 
    { "RFNH Check Source and AWG Filters",                                                            100130000,   100140000 }, 
    { "RFNH Check High Pass Filters" ,                                                                100140000,   100150000 }, 
    { "RFNH Check IO" ,                                                                               100150000,   100160000 }, 
    { "RFNH Check Cal Timestamp" ,                                                                    104000000,   105000000 },
  ///////////////////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
};


#endif // RFNHCHECKTESTIDREGISTRY_H

