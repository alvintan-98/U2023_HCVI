////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      getUNSOFile.h
// Created:     Oct 02, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/10/02       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(GETUNSOFILE_H)
#define GETUNSOFILE_H

#include <string>
#include <mtplib/evx_arch_name.hxx>

// INLINE DEFINITIONS **********************************************************
inline const char* getUnso( void )
{
    static std::string unso;
    unso = "/vobs/objects/method_interface/unit_test/";
    unso += evx_arch_name() ? : "";
#if __x86_64__
    unso += "_64";
#endif
    unso += "/libMidTestSource.un.so";
    return unso.c_str();
}

//------------------------------------------------------------------------------

#endif // GETUNSOFILE_H

// Local Variables:
// c-file-style: "ltx"
// End:
