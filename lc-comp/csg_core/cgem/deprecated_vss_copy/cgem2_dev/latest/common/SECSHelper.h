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

void readDATAID(const CDataItem& di);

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
