////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Flow.h
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonVars.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************
    // ENUM DECLARATIONS ***********************************************************
    enum FLOW_ENTRY_POINT
    {
      FLOW_ON_START,           /* Main test flow, start flow */
      FLOW_ON_RESTART,         /* Restart test flow */
      FLOW_ON_INIT,            /* Power up or initialization flow */
      FLOW_ON_POWERDOWN,       /* Power down or reset flow */
      FLOW_ON_LOAD,            /* Program load flow */
      FLOW_ON_UNLOAD,          /* Program unload flow */
      FLOW_ON_RESET,           /* Program reset flow */
      FLOW_ON_RUNTIME_ERROR,   /* Runtime error flow */
      FLOW_ON_BEGIN_LOT,       /* Beginning of lot flow */
      FLOW_ON_END_LOT,         /* End of lot flow */
      FLOW_ON_AFTER_BIN,       /* Flow after binning */
      FLOW_ON_START_WAFER,     /* Start of wafer flow */
      FLOW_ON_END_WAFER,       /* End of wafer flow */
      FLOW_ON_BIN_OVERFLOW,    /* Flow at bin overflow */
      FLOW_ON_SUSPEND,         /* Site suspend flow */
      FLOW_ON_RESUME,          /* Site resume flow */
      FLOW_ON_USER_CAL,        /* User calibration flow */
      FLOW_ON_END_SITE,        /* Site finished flow */
      FLOW_USER_1,             /* User defined flow 1 */
      FLOW_USER_2,             /* User defined flow 2 */
      FLOW_USER_3,             /* User defined flow 3 */
      FLOW_USER_4,             /* User defined flow 4 */
      FLOW_USER_5,             /* User defined flow 5 */
      FLOW_USER_6,             /* User defined flow 6 */
      FLOW_USER_7,             /* User defined flow 7 */
      FLOW_USER_8,             /* User defined flow 8 */
      FLOW_USER_9              /* User defined flow 9 */
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    typedef EnumS<FLOW_ENTRY_POINT>   FlowEntryPointS;
    class Flow : public Object
    {
        public:

            Flow();
            Flow( const Object & );
            Flow( const Flow & );
            explicit Flow( const MagicVar & );
            Flow( const StringS & );
            Flow( const char * );
            ~Flow();

            Flow & operator= ( const Object & );
            Flow & operator= ( const Flow & );
            OA_INHERIT_ASSIGN(Object);


            SubFlow GetSubFlow( const FlowEntryPointS& ) const;

            void    SetSubFlow( const FlowEntryPointS&, const SubFlow& );


            static Flow Find( const StringS & ); /* finds an object by name */
            static Flow Find( const char * );    /* finds an object by name */


            int WalkFlow( Callback );


            FloatS GetExecuteTime() const;

        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

