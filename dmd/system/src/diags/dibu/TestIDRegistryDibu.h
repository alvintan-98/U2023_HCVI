#pragma once
#include "diagRegistryClass.hxx"

static DiagRegistry localRegistryDibu[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First         Last+1
// ------------------------------------------          -----         ------

// Checker
{ "Verify Back Plane Power Supplies",                  20000000,     20000200 },
{ "Verify the Cal Relay",                              20000200,     20000400 },  
{ "Verify the Power Supplies",                         20000400,     20000600 },
{ "Verify the Cbits",                                  20000600,     20005000 },
{ "Geographic Address Test",                           20005000,     20005500 },
{ "Display BPM Version",                               20005500,     20006000 },
{ "Verify BPM Fail Mask",                              20006000,     20006500 },
{ "Verify BPM Fail Group",                             20006500,     20008000 },
{ "Verify Event Triggering",                           20008000,     20170000 },
{ "Cleanup",                                           20170000,     20180000 },
//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator

};
