//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
//
// Description: Contains cal related types.
//              
//
//
//------------------------------------------------------------------------

#ifndef __CSC_CAL_TYPES_H__
#define __CSC_CAL_TYPES_H__

#include <map>
#include "CSCInstrumentTypes.h"
#include <string>

// ----------------------------------------------------------------------------------
//
//                      Organization of fixture cal
//
//  AllInstrumentTypesFixtureCalMap  PerInstrumentTypeFixtureCalMap PerInstrumentFixtureCalMap
//
//   InstType                       module/Slot                     chnl #    cal value
//   ________________               ----------------                ---------------
//   | DPIN96  |-----|------------->| 0/1     | ----|------------->| 28  :  1.2ns  |
//   |_________|_____|              |_________|_____|              |---------------|
//   | DPINXXX |-----|------        | 0/4     |-----|------        | 33  :  1.8ns  |
//   |_________|_____|     |        ----------------      |        ----------------
//                         |                              |--->
//                         |------>
//

//-------------------------------------------------------------

typedef std::map<unsigned int, double *>                                  PerInstrumentFixtureCalMap;
typedef std::map<unsigned int, PerInstrumentFixtureCalMap *>              PerInstrumentTypeFixtureCalMap;
typedef std::map<csc::teInstrumentType, PerInstrumentTypeFixtureCalMap *> AllInstrumentTypesFixtureCalMap;


#endif
