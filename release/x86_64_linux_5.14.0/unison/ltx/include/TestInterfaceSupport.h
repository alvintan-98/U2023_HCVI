////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  TestInterface.h
// Created: Friday July 10, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/07/10       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include "UnisonVars.h"
#include "GlobalEnums.h"

// UTL namespace
namespace UTL
{
    // TYPE DECLARATIONS ********************************************************

    typedef BoolM     (*CallbackBool)    ();
    typedef IntM      (*CallbackInt)     ();
    typedef UnsignedM (*CallbackUnsigned)();
    typedef FloatM    (*CallbackFloat)   ();
    typedef TMResultM (*CallbackTMResult)();

    // CLASS DECLARATION ***********************************************************





    class CallbackFunction {
        private:
            // These constructors and operator are not implemented and disallowed
            CallbackFunction();
            CallbackFunction(const CallbackFunction&);
            CallbackFunction &operator=(const CallbackFunction &);

        public:

            CallbackFunction(CallbackBool     callback);
            CallbackFunction(CallbackInt      callback);
            CallbackFunction(CallbackUnsigned callback);
            CallbackFunction(CallbackFloat    callback);
            CallbackFunction(CallbackTMResult callback);
            ~CallbackFunction();
    };

} // namespace UTL

//------------------------------------------------------------------------------

