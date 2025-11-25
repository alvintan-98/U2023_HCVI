////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Adapterboard.h
// Created: Friday July 13, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/07/13       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "UTL_OA_PinType.h"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
namespace UTL
{


    // STRUCT DECLARATIONS *****************************************************
    struct AdapterPinInfo  
    {
        StringS PinName;       /* Name of DUT pin */
        PinML   Pin;           /* PinML of DUT pin */
        StringS PPId;          /* Package Pin Identifier */
        PinType Type;          /* PinType reference */
        IntM    Channels;      /* Per site channel number */
        IntM    Slots;         /* Per site slot number */
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    class Adapterboard : public Object
    {
        public:

            Adapterboard();

            Adapterboard(const StringS & name);
            Adapterboard(const char * name);
            Adapterboard(const Object &);      
            Adapterboard(const Adapterboard &);
            explicit Adapterboard(const MagicVar &);
            ~Adapterboard();
        

            Adapterboard &operator = (const Object &);
            Adapterboard &operator = (const Adapterboard &);
            OA_INHERIT_ASSIGN(Object);
        
            int GetNumberOfSerMaps() const;
	    SerMap GetSerMap( const int index ) const;
            SerMap GetSerMap( const StringS &name ) const;
            SerMap GetSerMap( const char *name) const;


            int GetNumberOfPins() const;

            AdapterPinInfo GetPinInfo(const int) const;
            AdapterPinInfo GetPinInfo(const PinML&) const;

            int GetNumberOfSites() const;

            PinML GetPinList() const;

            FloatML GetCalibrationRTD (const PinML&) const;

            void SetCalibrationRTD (const PinML&, const FloatML&);


            void UpdateResourceCache();
        

            static Adapterboard Find(const StringS &);  // finds an object by name
            static Adapterboard Find(const char *);     // finds an object by name
            
        private:
    };
}
//------------------------------------------------------------------------------

