#pragma once
#ifndef IDTRANSLATIONS_H_HEADER_INCLUDED
#define IDTRANSLATIONS_H_HEADER_INCLUDED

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
//  $Workfile:   idTranslations.h $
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

#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"

#if defined(_MSC_VER)
#pragma warning(disable : 4505)
#endif

extern csc::InstrumentTypeID createInstrumentTypeID(csc::teInstrumentType type, csc::InstrumentVersion version);
extern csc::teInstrumentType getInstrumentType(csc::InstrumentTypeID typeID);
extern void setInstrumentType(csc::InstrumentTypeID& typeID, const csc::teInstrumentType type);
extern void setInstrumentVersion(csc::InstrumentTypeID& typeID, const csc::InstrumentVersion ver);
extern const char* getInstrumentTypeName(csc::teInstrumentType type);
extern csc::SignalID createSignalID(const csc::InstrumentTypeID typeID, const csc::UINT16 group);
extern csc::InstrumentTypeID getInstrumentIDBySigID(csc::SignalID sigID);
extern csc::UINT16 getSignalGroup(csc::SignalID sigID);
extern csc::InstrumentTypeID getInstrumentIDByResID(csc::ResID resID);
extern csc::Slot getSlot(csc::ResID resID);
extern void setInstrumentIDInResID(csc::ResID& resID, const csc::InstrumentTypeID typeID);
extern void setSlotInResID(csc::ResID& resID, const csc::Slot slot);
extern void setBoardNoInResID(csc::ResID& resID, const csc::UINT08 boardNo);
extern csc::ResID maskBoardNoInResID(const csc::ResID resID);

#endif  //  IDTRANSLATIONS_H_HEADER_INCLUDED

