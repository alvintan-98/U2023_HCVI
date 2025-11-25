#pragma once
/*************************************************************************\
* (c) Copyright 2013-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

// generic matrix driver header file - apps

#include "UnisonVars.h"
#include "GlobalEnums.h"

namespace UTL {

// UTL_MATRIX provides the API for the user
// All functions in this class must be declared as static
// No data members are allowed in this class




// MATRIX parameter enums for user APIs.
    enum MATRIX_CONNECT_MODE
    {
        MATRIX_MODE_TRACKING,        // Sense lines track force.
        MATRIX_MODE_FORCE_ONLY,      // Force line only. 
        MATRIX_MODE_SENSE_ONLY,      // Sense line only. 
        MATRIX_MODE_LOSENSE_ONLY     // Lo-Sense line only (HPVIx). 
    };
    typedef EnumS<MATRIX_CONNECT_MODE>          MatrixConnectModeS;
    typedef EnumM<MATRIX_CONNECT_MODE>          MatrixConnectModeM;
    typedef EnumM1D<MATRIX_CONNECT_MODE>        MatrixConnectModeM1D;

class UTL_MATRIX {

public:

    // Path connect interface.

    static void Connect(const PinML& PinA, const PinML& PinB, bool Overlay, const MatrixConnectModeM &Mode=MATRIX_MODE_TRACKING);


    static void Connect(const PinML& Pins, const MatrixConnectModeM &Mode=MATRIX_MODE_TRACKING);


    static void Disconnect(const PinML& Pins, bool Clean=false, const MatrixConnectModeM &Mode=MATRIX_MODE_TRACKING);


    static ConnectStateM  GetConnectState(const PinM& PinA, const PinM& PinB, const MatrixConnectModeM &Mode=MATRIX_MODE_FORCE_ONLY);
    static ConnectStateM1D GetConnectState(const PinML& PinA, const PinML& PinB, const MatrixConnectModeM &Mode=MATRIX_MODE_FORCE_ONLY);
    static ConnectStateM    GetConnectState(const PinM& Pin, const MatrixConnectModeM &Mode=MATRIX_MODE_FORCE_ONLY);
    static ConnectStateM1D GetConnectState(const PinML& Pins, const MatrixConnectModeM &Mode=MATRIX_MODE_FORCE_ONLY);


};

// single object of this type is declared in matrix.cpp
extern UTL_MATRIX MATRIX;       /* Instantiated class for "MATRIX.*" driver API calls */

} // namespace UTL

