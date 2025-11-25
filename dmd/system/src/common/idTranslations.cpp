//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   idTranslations.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Routines to translate between different types. 
//
//--------------------------------------------------------------

#include "idTranslations.h"

#if defined(_MSC_VER)
#pragma warning(disable : 4505)
#endif

/* Id formats:
 * InstrumentTypeID:  b' 0000_0000_0000_0000_tttt_tttt_vvvv_vvvv
 *  with t=instrument type, v=version
 *
 * SignalID        :  b' tttt_tttt_vvvv_vvvv_gggg_gggg_gggg_gggg
 *  with t=instrument type, v=version, g=signal group
 *
 * ResID           :  b' 0000_0000_tttt_tttt_ssss_ssss_bbbb_bbbb
 *  with t=instrument type, s=slot (absolute, not relative to module), b=board number
 */

csc::InstrumentTypeID createInstrumentTypeID(csc::teInstrumentType type, csc::InstrumentVersion version)
{
    return (((type & 0xFF) << 8) | (version & 0xFF));
}

csc::teInstrumentType getInstrumentType(csc::InstrumentTypeID typeID)
{
    return (csc::teInstrumentType)((typeID >> 8) & 0xFF);
}

void setInstrumentType(csc::InstrumentTypeID& typeID, const csc::teInstrumentType type)
{
    typeID = ((typeID & 0xFFFF00FF) | ((type & 0xFF) << 8));
}

void setInstrumentVersion(csc::InstrumentTypeID& typeID, const csc::InstrumentVersion ver)
{
    typeID = ((typeID & 0xFFFFFF00) | (ver & 0xFF));
}

const char* getInstrumentTypeName(csc::teInstrumentType type)
{
    if (type < csc::keInstrumentType_NumberOfInstruments)
    {
        return csc::getInstrumentName(type);
    }
    else
    {
        return 0;
    }
}

csc::SignalID createSignalID(const csc::InstrumentTypeID typeID, const csc::UINT16 group)
{
    return ((typeID << 16) | (group & 0xFFFF));
}

csc::InstrumentTypeID getInstrumentIDBySigID(csc::SignalID sigID)
{
    return (sigID >> 16);
}

csc::UINT16 getSignalGroup(csc::SignalID sigID)
{
    return (static_cast<csc::UINT16>(sigID & 0xFFFF));
}


csc::InstrumentTypeID getInstrumentIDByResID(csc::ResID resID)
{
    return (resID >> 16);
}

csc::Slot getSlot(csc::ResID resID)
{
    return ((resID >> 8) & 0xFF);
}


void setInstrumentIDInResID(csc::ResID& resID, const csc::InstrumentTypeID typeID)
{
    resID = ((resID & 0x0000FFFF) | (typeID << 16));
}

void setSlotInResID(csc::ResID& resID, const csc::Slot slot)
{
    resID = ((resID & 0xFFFF00FF) | ((slot & 0xFF) << 8));
}

void setBoardNoInResID(csc::ResID& resID, const csc::UINT08 boardNo)
{
    resID = ((resID & 0xFFFFFF00) | (boardNo & 0xFF));
}

csc::ResID maskBoardNoInResID(const csc::ResID resID)
{
    return (resID & 0xFFFFFF00);
}


