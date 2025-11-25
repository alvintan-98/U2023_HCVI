////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  BitMap.h
// Created: Wednesday August 01, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/01       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "UTL_OA_MemoryDescriptor.h"

// CONSTANT DECLARATION ********************************************************

namespace UTL
{
    // CLASS FORWARD REFERENCES ************************************************
    class  MemoryDescriptor;



    // ENUM DECLARATIONS *******************************************************
    enum BITMAP_VIEW
    {
        BITMAP_LOGICAL,           /* Logical (X,Y,Z,Q) perspective. */
        BITMAP_PHYSICAL           /* Physical (row,column) perspective. */
    };

    typedef EnumS<BITMAP_VIEW>           BitMapViewS;
    typedef EnumM<BITMAP_VIEW>           BitMapViewM;

    // STRUCT DECLARATIONS *********************************************************
    struct BitMapConfiguration
    {
        MemoryDescriptor Mem;               /* MemoryDescriptor if applicable. */
        int              NumXValues;        /* Number of X address values. */
        int              NumYValues;        /* Number of Y address values. */
        int              NumZValues;        /* Number of Z address values. */
        int              NumQValues;        /* Number of Q address values. */
        int              NumRowValues;      /* Number of row address values. */
        int              NumColValues;      /* Number of column address values. */
    };
    
    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    struct BitMapSparseFailS
    {
        IntS   NumRecords;        /* Integer indicating size of arrays. */
        IntS1D XVals;             /* Array of X or row addresses. */
        IntS1D YVals;             /* Array of Y or column addresses. */
        IntS1D ZVals;             /* Array of Z addresses or empty. */
        IntS1D QVals;             /* Array of output data bits or empty. */
    };
    struct BitMapSparseFailM
    {
        IntM   NumRecords;        /* Integer indicating size of arrays. */
        IntM1D XVals;             /* Array of X or row addresses. */
        IntM1D YVals;             /* Array of Y or column addresses. */
        IntM1D ZVals;             /* Array of Z addresses or empty. */
        IntM1D QVals;             /* Array of output data bits or empty. */
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    struct BitMapStuckFailS
    {
        IntS    NumRecords;       /* Integer indicating size of arrays. */
        BoolS1D YOriented;        /* Array of flags indicating orientation. */
        IntS1D  Ref;              /* Array of references, X or Y . */
        IntS1D  From;             /* Array of from, Y or X. */
        IntS1D  To;               /* Array of to, Y or X. */
        IntS1D  ZVals;            /* Array of Z addresses . */
        IntS1D  QVals;            /* Array of output data bits. */
    };
    struct BitMapStuckFailM
    {
        IntM    NumRecords;       /* Integer indicating size of arrays. */
        BoolM1D YOriented;        /* Array of flags indicating orientation. */
        IntM1D  Ref;              /* Array of references, X or Y . */
        IntM1D  From;             /* Array of from, Y or X. */
        IntM1D  To;               /* Array of to, Y or X. */
        IntM1D  ZVals;            /* Array of Z addresses . */
        IntM1D  QVals;            /* Array of output data bits. */
    };

    // CLASS DECLARATION *******************************************************
    class BitMap : public Object
    {

      public:
        BitMap();

        BitMap( const Object & );
        BitMap( const BitMap & );
        explicit BitMap( const MagicVar & );
        BitMap( const StringS & );
        BitMap( const char * );
        ~BitMap();


        BitMap & operator= ( const Object & );
        BitMap & operator= ( const BitMap & );
        OA_INHERIT_ASSIGN(Object);


        int GetIdentifier() const;


        MemoryDescriptor GetMemoryDescriptor() const;

        void             SetMemoryDescriptor( const MemoryDescriptor& );


        BitMapConfiguration GetConfiguration() const;

        void SetConfiguration( int NumXBits, int NumYBits, int NumZBits, int NumQPins );


        void Reset();

        int  AddFail( SITE Site, int XVal, int YVal, int ZVal, int QVal );


        IntM GetNumberOfRawFails( const BitMapViewS& View ) const;
        int  GetNumberOfRawFails( SITE Site, const BitMapViewS& View ) const;


        IntM GetNumberOfSparseFails( const BitMapViewS& View ) const;
        int  GetNumberOfSparseFails( SITE Site, const BitMapViewS& View ) const;


        IntM GetNumberOfStuckFails( const BitMapViewS& View ) const;
        int  GetNumberOfStuckFails( SITE Site, const BitMapViewS& View ) const;


        BitMapSparseFailM GetRawFails( const BitMapViewS& View, int MaxFails ) const;
        BitMapSparseFailS GetRawFails( SITE Site, const BitMapViewS& View, int MaxFails ) const;


        BitMapSparseFailM GetSparseFails( const BitMapViewS& View ) const;
        BitMapSparseFailS GetSparseFails( SITE Site, const BitMapViewS& View ) const;



        BitMapStuckFailM GetStuckFails( const BitMapViewS& View ) const;
        BitMapStuckFailS GetStuckFails( SITE Site, const BitMapViewS& View ) const;


        void AccumulateFails( const BitMap & From );


        bool SaveToCache( const StringS & FileName ) const;
        bool SaveToCache( const StringS & FileName, const StringS & Path ) const;


        bool LoadFromCache( const StringS & FileName );
        bool LoadFromCache( const StringS & FileName, const StringS & Path );


        static BitMap Find( const StringS & ); // finds an object by name
        static BitMap Find( const char * );    // finds an object by name


        static BitMap Create();
        static BitMap Create( const StringS & );
        static BitMap Create( const char* );


      private:
    };

    // FUNCTION DECLARATION ****************************************************

    BitMap CreateBitMap();
    BitMap CreateBitMap( const StringS & );
    BitMap CreateBitMap( const char* );

} // namespace of UTL

//------------------------------------------------------------------------------

