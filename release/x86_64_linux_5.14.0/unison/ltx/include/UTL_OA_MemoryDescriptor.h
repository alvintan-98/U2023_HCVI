////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  MemoryDescriptor.h
// Created: Friday June 29, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/06/29       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <UnisonEnums.h>


// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
namespace UTL
{

    // STRUCT DECLARATIONS *****************************************************
    struct MemoryBusInfo
    {
         int       NumberOfPins;   // number of pins in the bus
         PinML     Pins;           // PinML identifying the pins
         char      BusName;        // character name of bus
         unsigned  NumberOfValues; // number of possible values of bus
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    class MemoryDescriptor : public Object
    {
        public:

        
                    MemoryDescriptor();
        
                    MemoryDescriptor( const Object & );
        
                    MemoryDescriptor( const MemoryDescriptor & );
        
                    explicit MemoryDescriptor( const MagicVar & );
        
                    MemoryDescriptor( const StringS & );
        
                    MemoryDescriptor( const char * );
        
                    ~MemoryDescriptor();
        
                    MemoryDescriptor & operator= ( const Object & );
        
                    MemoryDescriptor & operator= ( const MemoryDescriptor & );
                    OA_INHERIT_ASSIGN(Object);
            

        
            
                    static MemoryDescriptor Find( const StringS & Name); // finds an object by name
                    static MemoryDescriptor Find( const char * Name);    // finds an object by name
            

        
        
                    int GetIdentifier() const;
        

        
        
                    int GetNumberOfBusses() const;
            

        
        
                    MemoryBusInfo GetBusInfo( int BusIndex ) const;
                    MemoryBusInfo GetBusInfo( char BusName ) const;
            

        
                    
                    int GetRowSize() const;
        

        
                    
                    int GetColumnSize() const;
            

        
                    
                    int GetMaxFailSetting() const;
        

        
                    
                    void SetMaxFailSetting( int NumFails );
            

        
                    int GetLatency() const;
        

        
                    
                    int GetRowValue( int XV, int YV, int ZV, int QV ) const;
        
        

        
                    
                    int GetColumnValue( int XV, int YV, int ZV, int QV ) const;
            
 
            void SetScrambleTable( int NumRows, int NumCols,
                                   IntS1D XV, IntS1D YV,
                                   IntS1D ZV, IntS1D QV,
                                   IntS1D Row, IntS1D Col );
    
        private:
    };
}
//------------------------------------------------------------------------------

