////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  WaferMap.h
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
#include "UTL_OA_Bin.h"

// UTL namespace
namespace UTL
{


	
    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************
    enum WAFER_DIRECTION
    {
       WAFER_DIR_NONE,        // Undefined direction.
       WAFER_DIR_LEFT,        // Incrementing left.
       WAFER_DIR_RIGHT,       // Incrementing right.
       WAFER_DIR_TOP,         // Incrementing up.
       WAFER_DIR_BOTTOM       // Incrementing down. 
    };

    //--------------------------------------------------------------------------
    enum WAFER_STATE
    {
       WAFER_NOT_TESTED,      // This die was not tested.
       WAFER_DIE_FAILED,      // This die failed.
       WAFER_DIE_PASSED       // This die passed.
    };

    //--------------------------------------------------------------------------
    typedef EnumS<WAFER_DIRECTION>      WaferDirectionS;
    typedef EnumS<WAFER_STATE>          WaferStateS;

    // STRUCT DECLARATIONS *****************************************************
    struct WaferPoint
    {
          int         XCoord;           // X axis coordinate.
          int         YCoord;           // Y axis coordinate.
          WAFER_STATE State;            // NotTested, fail, or pass.
          SITE        Site;             // Site number.
          unsigned    SerialNumber;     // Serial number.
          int         HWBin;            // Hardware bin number.
          Bin         SWBin;            // Software bin object.
    };

    // CLASS DECLARATION *******************************************************
	
    class WaferMap : public Object
    {
        public:


            WaferMap();

            WaferMap( const Object & );

            WaferMap( const WaferMap & );

            explicit WaferMap( const MagicVar & );

            WaferMap( const StringS & );

            WaferMap( const char * );
            ~WaferMap();

            WaferMap & operator= ( const Object & );
            WaferMap & operator= ( const WaferMap & );
            OA_INHERIT_ASSIGN(Object);


          const StringS GetSubstrateType () const;


          const FloatS GetWaferSize () const;


          const FloatS GetDieHeight() const;
          const FloatS GetWaferHeight() const;      // Deprecated, please use GetDieHeight method


          const FloatS GetDieWidth() const;
          const FloatS GetWaferWidth() const;     // Deprecated, please use GetDieHeight method


          const UnsignedS GetNumberDieX() const;

          const UnsignedS GetNumberDieY() const;


          const StringS GetOriginLocation () const;


          const WaferDirectionS GetOrientation() const;


          const IntS GetFirstDieXCoord() const;


          const IntS GetFirstDieYCoord() const;


          const IntS GetFirstDieXPosition() const;


          const IntS GetFirstDieYPosition() const;


          int GetNumberOfXPoints() const;

          WaferDirectionS GetXDirection() const;


          int GetNumberOfYPoints() const;

          WaferDirectionS GetYDirection() const;


          int GetNumberOfTestedPoints() const;

          int GetNumberOfPoints() const;

          WaferPoint GetPoint( int Index ) const;

          WaferPoint GetPoint( int XCoord, int YCoord ) const;


            static WaferMap Find( const StringS & ); // finds an object by name

            static WaferMap Find( const char * );    // finds an object by name


        private:
    };

	
} // namespace UTL
//------------------------------------------------------------------------------

