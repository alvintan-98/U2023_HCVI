#pragma once
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file                                    *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "support_lib/include/vis72/vis72.h"
#include "dev/UTLDriverSupport.h"

class VIS72_VI_CAL_SUPPORT
{
public:
    static void GetCalIndex(const VIS72::CAL::CAL_STRUCTURE structure, int& index_lvl0, int& index_lvl1);
    static void AccessCalValues(
                    const int slot, 
                    const int channel, 
                    const VIS72::CAL::CAL_STRUCTURE structure, 
                    const VIS72::CAL::CAL_RANGE_INDEX rangeindex, 
                    LTXC::Cosmos::ArrayOfDouble& values,
                    bool update);
                    
    static void WriteCalToHW(const utl_IPinML& pins);
    static void WriteCalToHW(const utl_IPinML& pins, const VIS72::CAL::CAL_STRUCTURE structure);
    static void WriteDefaultCalToHW(const utl_IPinML& pins);
    static void WriteDefaultCalToHW(const utl_IPinML& pins, const VIS72::CAL::CAL_STRUCTURE structure);
    static void SaveCalValues(const int slot);
};
