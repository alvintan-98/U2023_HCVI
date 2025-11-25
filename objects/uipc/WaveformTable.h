/**
 * WaveformTable.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/WaveformTableInterface.h"
#include "client_lib/Common.h"

namespace UTL { class WaveformTable; }
class UNO_WaveformTable;

namespace LTXC
{
    namespace ObjectAccess
    {
        class WaveformTableServantImpl : virtual public LTXC::ObjectAccess::UipcWaveformTableServant, virtual public ObjectServantImpl
        {
        public:
            WaveformTableServantImpl(BaseSymbol * ptr);
            virtual ~WaveformTableServantImpl() {}

            // Get
            virtual AllWaveformTableData GetData(GetDataContext const &);

            UNO_WaveformTable * GetWaveformTable();

            //Set common
            virtual void SetDefault( const std::string &value , LTXC::ObjectAccess::WAVFORM_FSAM_TABS tab );
            virtual void InsertRow ( int index, LTXC::ObjectAccess::WAVFORM_FSAM_TABS tab );
            virtual bool DeleteRow ( int index, LTXC::ObjectAccess::WAVFORM_FSAM_TABS tab );
            virtual bool SetPins ( int index, const std::string &value , LTXC::ObjectAccess::WAVFORM_FSAM_TABS tab );
            virtual void SetName( int rowindex, const std::string &Name, LTXC::ObjectAccess::WAVFORM_FSAM_TABS tab );
            virtual void SetRow( int rowindex, const std::string &Name, const std::string &pinName, LTXC::ObjectAccess::WAVFORM_FSAM_TABS tab );


            //Set AliasMap
            virtual void SetDefaultAliasMap( const std::string &value );
            virtual void InsertAliasMapRow( int index );
            virtual bool DeleteAliasMapRow( int index );
            virtual bool SetAliasMapPins( int index, const std::string &value );
            virtual void SetAliasMapName( int rowindex, const std::string &aliasName );
            virtual void SetAliasMapRow(int rowindex, const std::string &aliasName,const std::string &pinName);
            
            //Set FormatSet
            virtual void SetDefaultFormatSet( const std::string &value );
            virtual void InsertFormatSetRow( int index );
            virtual bool DeleteFormatSetRow( int index );
            virtual bool SetFormatSetPins( int index, const std::string &value );
            virtual void SetFormatSetName( int rowindex, const std::string &formatName );
            virtual void SetFormatSetRow(int rowindex, const std::string &formatName,const std::string &pinName);

        };
    }
}
