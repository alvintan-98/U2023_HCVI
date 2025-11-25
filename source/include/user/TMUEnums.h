////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      TMUEnums.h
// Created:     Aug 17, 2007
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/08/17       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(TMUENUMS_H)
#define TMUENUMS_H

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

// ENUM DECLARATIONS ***********************************************************
// UTL NAMESPACE

// PMM 1-Apr-08 moved everything from here and put it into TMU.h

#ifdef NOWAY
namespace UTL
{
    enum TMU_TRIGGER_PATH
    {
        TMU_TRIGGER_TO_SYNC_REF,    // The trigger is connected to a Sync
                                    // Reference.

        TMU_TRIGGER_TO_PIN,         // The trigger is connected to an instrument pin.
        TMU_TRIGGER_DISCONNECTED    // The trigger connection is undefined.
    };

    enum TMU_TRIGGER_MODE
    {
        TMU_TRIGGER_NOW,            // Trigger immediately.
        TMU_TRIGGER_START,          // Start upon trigger.
        TMU_TRIGGER_SAMPLE          // Sample upon trigger.
    };

    typedef EnumS<TMU_TRIGGER_PATH>       TMUTriggerPathS;
    typedef EnumM<TMU_TRIGGER_PATH>       TMUTriggerPathM;
    typedef EnumM1D<TMU_TRIGGER_PATH>     TMUTriggerPathM1D;

    typedef EnumS<TMU_TRIGGER_MODE>       TMUTriggerModeS;
    typedef EnumM<TMU_TRIGGER_MODE>       TMUTriggerModeM;
    typedef EnumM1D<TMU_TRIGGER_MODE>     TMUTriggerModeM1D;

} // UTL namespace

//------------------------------------------------------------------------------

#endif 
#endif
