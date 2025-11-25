////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  PatternBurst.h
// Created: Thursday August 02, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/02       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "UTL_OA_Expression.h"
#include "UTL_OA_Pattern.h"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
namespace UTL
{
// ENUM DECLARATIONS ***********************************************************



    typedef EnumS<BURST_ACTION>          BurstActionS;	// BURST_ACTION Enum is declared in DigitalEnums.h
    typedef EnumM<BURST_ACTION>          BurstActionM;	// BURST_ACTION Enum is declared in DigitalEnums.h


// STRUCT DECLARATIONS *********************************************************
   struct PatternBurstRowInfo
   {
         StringS         Tag;        // Tag name of row.
         Expression      StartLabel; // Start Pattern label expression.
         Expression      EndLabel;   // End Pattern label expression.
         Expression      ActionExpr; // Action event expression.
         BurstActionS    Action;     // Actual Action event.
         Pattern         Pat;        // Pattern object.
   };

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    class PatternBurst : public Object
    {

        public:

            

        
                    PatternBurst();
                    
                    PatternBurst( const Object & );
                    
                    
                    
                    PatternBurst( const PatternBurst & );
                    
                    
                    explicit PatternBurst( const MagicVar & );
                    
                    
                    
                    PatternBurst( const StringS & );
                    
                    
                    
                    PatternBurst( const char * );
                    
                    
                    
                    ~PatternBurst();
            
                    
                    PatternBurst & operator= ( const Object & );
                    
                    
                    PatternBurst & operator= ( const PatternBurst & );
                    OA_INHERIT_ASSIGN(Object);
           

        
        
                     int GetIdentifier () const;
                    
                    

        
        
                    int GetNumberOfPatterns () const;
                    

        
                    
                    Pattern GetPattern ( const int PatIndex ) const;
                    
                    

        
        
                    
                    int GetStopCount () const;
                    
                    

        
                    
                    void SetStopCount ( const int Count );
                    

        
                    
                    int GetIgnoreCount () const;
                    

        
                    
                    void SetIgnoreCount ( const int Count );
                    
                    

        
        
                    int GetNumberOfRows () const;
                    
                    

        
                    
                    PatternBurstRowInfo GetRowInfo ( const int RowIndex ) const;
                    
                    



            static PatternBurst Find( const StringS & ); // finds an object by name
            
            
            static PatternBurst Find( const char * );    // finds an object by name
    
    
        private:
    };
}
//------------------------------------------------------------------------------

