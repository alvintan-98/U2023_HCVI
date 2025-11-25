//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// generic cbit driver header file - apps

#pragma once

#include "UnisonVars.h"

namespace UTL {

// UTL_CBIT provides the API for the user
// All functions in this class must be declared as static
// No data members are allowed in this class




class UTL_CBIT {

public:


    static void Open(const PinML& Pins);


    static void Close(const PinML& Pins);


    static void Set(const PinML& Pins, const UnsignedML& List);
    static void Set(const PinML& Pins, const PinML& RefPins);
    static void Set(const PinML& Pins, const UnsignedM& Mask);



    static BoolM1D GetBooleanStatus(const PinML& Pins);
    static BoolM GetBooleanStatus(const PinM& Pin);

    static UnsignedM GetUnsignedStatus(const PinML& Pins);



    static void ReadBooleanStatus(PinML const &pins, BoolM1D &status, BoolM1D simValue);
    static void ReadBooleanStatus(PinM const &pin, BoolM &status, BoolM simValue);


    static void ReadUnsignedStatus(PinML const &pins, UnsignedM &status, UnsignedM simValue);

};

// single object of this type is declared in cbit.cpp
extern UTL_CBIT CBIT;       /* Instantiated class for "CBIT.*" driver API calls */

} // namespace UTL

