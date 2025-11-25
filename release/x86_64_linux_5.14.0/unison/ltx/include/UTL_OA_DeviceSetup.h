////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Cohu Corporation  2022
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  DeviceSetup.h
// Created: Monday June 6, 2022
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2022/06/06       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
#include "UnisonVars.h"

// UTL namespace
namespace UTL
{



    // STRUCT DECLARATIONS *********************************************************
    struct DeviceSetupRow
    {
        StringS     tag;        /*Tag assigned to row.*/
        StringS     task;       /*Task assigned to row.*/
        PinML       pins;       /*Pins assigned to row.*/
        Expression  value;      /*Value assigned to row.*/
        StringS     comment;    /*Comment assigned to row.*/
    };

    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
    class DeviceSetup : public Object
    {
        public:

            DeviceSetup();
            DeviceSetup( const Object & );
            DeviceSetup( const DeviceSetup & );
            explicit DeviceSetup( const MagicVar & );
            DeviceSetup( const StringS & );
            DeviceSetup( const char * );
            ~DeviceSetup();

            DeviceSetup & operator= ( const Object & );
            DeviceSetup & operator= ( const DeviceSetup & );
            OA_INHERIT_ASSIGN(Object);


        static DeviceSetup Find(const StringS &);
        static DeviceSetup Find(const char *);


        bool Execute() const;


        int GetNumRows() const;


        DeviceSetupRow GetRow(int row_index) const;

        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------
