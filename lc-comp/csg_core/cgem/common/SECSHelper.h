#ifndef SECSHelper_h_included
#define SECSHelper_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SECSHelper.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Helpers functions for SECS2 message encoding/decoding.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           Oct 19 2012
//  Author:         Andranik Araratyan
//  Comment:        Made readDATAID return a pointer to SECS_U4 if dataID is from Ux group
//                  or NULL if not. This is to support DATAID EC variable in ST "standard".
//
//  Date:           10/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <list>
#include <string>

#include "secsapi.h"

void readSEMI_A(const CDataItem& di, std::string& sValue);
void readSEMI_A(const CDataItem& di, char* pszBuf, int iBufSize);

// Make it SECS_U4 to support setting DATAID equipment constant
// in ST "standard".
// If dataID in 'di' is convertible t U4, then returns pointer to it.
// Returns NULL otherwise.
// This way was chosen because there is no any elegant way to set that variable
// from this function.
const SECS_U4* readDATAID(const CDataItem& di);

//Remote commands helpers

void processCP(const CDataItem& di, std::string& sCPNAME);

void composeRCWrongParam(const std::string& sCPNAME,
    SECS_B CPACK, CDataItem& diWrongParam);

void composeRCWrongParams(const CDataItem& diCommand, 
    CDataItem& diRespond, SECS_COUNT nParamsCount);

void fillRCWrongParamsList(const std::list<CDataItem>& lstWrongParams,
    CDataItem& diRespond);

void addToRCWrongParamsList(const std::string& sCPNAME, 
    SECS_B CPACK, std::list<CDataItem>& lstWrongParams);

void processCP(const CDataItem& diCommand, std::string& sRCMD);

//Type helpers
bool isSupportedIDType(eSEMISecsType type);


#endif // #ifndef SECSHelper_h_included
