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

    /** @file
    @brief Defines @ref Method_Callback "Method Callback Registration" APIs */
    /** @defgroup Method_Callback Method Callback Registration
    @{
    @ingroup Method_Create
    */
    /** @par Callback Functions

    Callback functions may be coded into a method in order to allow
    search and characterization routines to call the method code. When
    the callback routine is executed, it can be properly set up to
    execute within the context of the method instance. Callback
    functions might be called from anywhere in the test program,
    because they might be inserted into a Margins object performing a
    search.

    @par Callback Declarations

    Callback routines are registered with the search and plot
    mechanisms by declaring an instance of the CallbackFunction()
    class, using the callback routine name to initialize it. The
    routine to be called is registered within the scope of the C++
    block containing the registering CallbackFunction(my_func) class.
    There may be multiple callback routines registered, but only one
    can be valid at any given location in the method code. Which
    routine is selected as the callback is determine by which
    CallbackFunction() class is in scope. 
    */

    /** @brief Used in test method search and characterization */
    class CallbackFunction {
        private:
            // These constructors and operator are not implemented and disallowed
            CallbackFunction();
            CallbackFunction(const CallbackFunction&);
            CallbackFunction &operator=(const CallbackFunction &);

        public:
            /** 
            @par Synopsis
            
            - CallbackFunction(callback);

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ callback }
                 @cell{ I }
                 @cell{ The name of the routine to be called. }
              @endrow
            @endtable
            @par Description
            
            This registers the name of the routine to be called for each
            Search, Margin, or plot execution step.
            
            The callback function must have a signature of no
            input arguments, returning a multisite structured variable
            BoolM, IntM, UnsignedM, FloatM, or TMResultM.
                      
            For example, FuncTest.cpp has this declaration of a
            CallbackFunction in scope in the FuncTest::TestPhase() routine:
            @code
            CallbackFunction callback(Callback);
            @endcode
            and later defines the routine
            @code
            TMResultM FuncTest::Callback()
            @endcode
            which performs the action taken at each Search::Execute() step.

             */
            CallbackFunction(CallbackBool     callback);
            /** See @ref CallbackFunction(CallbackBool callback) */
            CallbackFunction(CallbackInt      callback);
            /** See @ref CallbackFunction(CallbackBool callback) */
            CallbackFunction(CallbackUnsigned callback);
            /** See @ref CallbackFunction(CallbackBool callback) */
            CallbackFunction(CallbackFloat    callback);
            /** See @ref CallbackFunction(CallbackBool callback) */
            CallbackFunction(CallbackTMResult callback);
            /** Method callback destructor */
            ~CallbackFunction();
    };
    /** @} */

} // namespace UTL

//------------------------------------------------------------------------------

