//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: diagRegistry.hxx
// Created: Aug 08, 2006
// Description:
//
// This is the class (structure) used to store the test ID registry.
//
// Notes:
// 20071126 - Lew Mullen
//   Slashes / are not allowed in title or subtitle strings.
//   They are used as delimiters internally to the datalogger.
//
// 20071105 - Lew Mullen
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. for IDs 100 to 199, use "100, 200", (not "100, 199")
//   When "end" is the same as the "start" on the next line,
//   it should be rectangularly copied.

#ifndef CLASSDIAGREGISTRY_HXX
#define CLASSDIAGREGISTRY_HXX

const int maxTestName = 255;

class DiagRegistry {
public:
   char testName[maxTestName];
   unsigned int  startTestID;
   unsigned int  endTestID;
};

#endif /* ifndef CLASSDIAGREGISTRY_HXX */
