////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  WaferMap.cpp
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <WaferDescriptor.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>

// UTL namespace
namespace UTL
{
    // CONSTANT DECLARATION ****************************************************


    // GLOBAL VARIABLE DECLARATION *********************************************

    static WaferPoint EMPTY = {0};

    // CLASS IMPLEMENTATION ****************************************************

    WaferMap::WaferMap()
       : Object( OBJ_WAFER, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_WAFER );
    }

    //--------------------------------------------------------------------------
    WaferMap::WaferMap( const Object& the_ot )
       : Object( OBJ_WAFER, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_WAFER );

              utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( WaferMap * ) &the_ot ) ).HD );

        if( ohd.EO.IsLocal )
        {
           UTL_ErrorTrace trace( "WaferMap::WaferMap( const Object& )" );
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                            "Invalid Parameter: The pass in object is local.",
                            NULL, __FILE__, __LINE__ );
           return;
        }

        // Directly assign in the constructor
        // This is safe and required for lazy lookup
        hd = ohd;

        hd.EO.TypeUL = false;
        // Set the type locked to OBJ_WAFER
        // CheckHandle will make sure the type matches when the lookup is 
        // finally completed
        hd.EO.Type   = OBJ_WAFER;

        utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_WAFER,
                                                                the_ot );
    }

    //--------------------------------------------------------------------------
    WaferMap::WaferMap( const WaferMap& the_ot )
       : Object( OBJ_WAFER, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_WAFER );

              utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

        if( ohd.EO.IsLocal )
        {
           UTL_ErrorTrace trace( "WaferMap::WaferMap( const WaferMap& )" );
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                            "Invalid Parameter: The pass in object is local.",
                            NULL, __FILE__, __LINE__ );
           return;
        }

        // Directly assign in the constructor
        // This is safe and required for lazy lookup
        hd = ohd;

        hd.EO.TypeUL = false;
        // Set the type locked to OBJ_WAFER
        // CheckHandle will make sure the type matches when the lookup is 
        // finally completed
        hd.EO.Type   = OBJ_WAFER;

        utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_WAFER,
                                                                 the_ot );
    }

    //--------------------------------------------------------------------------
    WaferMap::WaferMap(const MagicVar & ot)
        : Object(OBJ_WAFER,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_WAFER );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const WaferMap *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_WAFER );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

    //--------------------------------------------------------------------------
    WaferMap::WaferMap( const StringS& the_name )
       : Object( OBJ_WAFER, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_WAFER );
        utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
    }

    //--------------------------------------------------------------------------
    WaferMap::WaferMap( const char* the_name )
       : Object( OBJ_WAFER, 0 )
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_WAFER );
        utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
    }

    //--------------------------------------------------------------------------
    WaferMap::~WaferMap()
    { UTL_TRACE_OBJECTS_NONCONST();
    }

    //--------------------------------------------------------------------------
    WaferMap& WaferMap::operator=( const Object& the_ot )
    { UTL_TRACE_OBJECTS_NONCONST();
              utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( WaferMap * ) &the_ot ) ).HD );

        if( hd.EO.IsLocal || ohd.EO.IsLocal )
        {
           UTL_ErrorTrace trace( "WaferMap::operator=( const Object& )" );
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                            "Invalid Parameter: One of the object is local.",
                            NULL, __FILE__, __LINE__ );
           return( *this );
        }

        const bool isBasic = hd.EO.IsBasic;
        const bool typeUL  = hd.EO.TypeUL;

        // Clear the BaseSymbol pointer
        // If the assignment fails, the object should be UTL_VOID
        hd.EO.PtrIndex = 0;

        utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_WAFER,
                                                               the_ot );

        // Safe to to a direct assignment here because if the object was
        // invalid and not a lazy lookup, the above CheckHandle would have thrown
        hd = ohd;

        hd.EO.IsBasic = isBasic;
        hd.EO.TypeUL  = typeUL;
        hd.EO.Type    = OBJ_WAFER;
        return( *this );
    }

    //--------------------------------------------------------------------------
    WaferMap& WaferMap::operator=( const WaferMap& the_ot )
    { UTL_TRACE_OBJECTS_NONCONST();
              utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

        if( hd.EO.IsLocal || ohd.EO.IsLocal )
        {
           UTL_ErrorTrace trace( "WaferMap::operator=( const WaferMap& )" );
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                            "Invalid Parameter: One of the object is local.",
                            NULL, __FILE__, __LINE__ );
           return( *this );
        }

        const bool isBasic = hd.EO.IsBasic;
        const bool typeUL  = hd.EO.TypeUL;

        // Clear the BaseSymbol pointer
        // If the assignment fails, the object should be UTL_VOID
        hd.EO.PtrIndex = 0;

        utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_WAFER,
                                                                      the_ot );

        // Safe to to a direct assignment here because if the object was
        // invalid and not a lazy lookup, the above CheckHandle would have thrown
        hd = ohd;

        hd.EO.IsBasic = isBasic;
        hd.EO.TypeUL  = typeUL;
        hd.EO.Type    = OBJ_WAFER;
        return( *this );
    }

    //--------------------------------------------------------------------------
    WaferMap WaferMap::Find( const StringS& the_name )
    { UTL_TRACE_OBJECTS_NONCONST();
        return(( WaferMap )Object::Find(( const char* )the_name, OBJ_WAFER ));
    }

    //--------------------------------------------------------------------------
    WaferMap WaferMap::Find( const char* the_name )
    { UTL_TRACE_OBJECTS_NONCONST();
        return(( WaferMap )Object::Find( the_name, OBJ_WAFER ));
    }

   //---------------------------------------------------------------------------
   const FloatS WaferMap::GetWaferSize () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetWaferSize()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      Expr *ee = wd -> GetDiamterExpr();
      if (ee != NULL)
      {
         double value = ee -> GetValue();
         if (value != TR_NO_FLOAT)
         {
            FloatS ret = value;
            const char *units = ee -> GetUnit();
            if (units != NULL)
               ret.SetUnits(units);
            return ret;
         }
      }
      return UTL_VOID;
   }

   //---------------------------------------------------------------------------
   const StringS WaferMap::GetSubstrateType () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetSubstrateType()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      const char *type = wd -> GetSubstrateType();
      if (type != NULL)
          return type;
      return UTL_VOID;
   }

   //---------------------------------------------------------------------------
   const FloatS WaferMap::GetDieHeight () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetDieHeight()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      Expr *ee = wd -> GetDieYExpr();
      if (ee != NULL)
      {
         double value = ee -> GetValue();
         if (value != TR_NO_FLOAT)
         {
            FloatS ret = value;
            const char *units = ee -> GetUnit();
            if (units != NULL)
               ret.SetUnits(units);
            return ret;
         }
      }
      return UTL_VOID;
   }

   const FloatS WaferMap::GetWaferHeight () const
   {
       return GetDieHeight();
   }

   //---------------------------------------------------------------------------
   const FloatS WaferMap::GetDieWidth () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetDieWidth()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      Expr *ee = wd -> GetDieXExpr();
      if (ee != NULL)
      {
         double value = ee -> GetValue();
         if (value != TR_NO_FLOAT)
         {
            FloatS ret = value;
            const char *units = ee -> GetUnit();
            if (units != NULL)
               ret.SetUnits(units);
            return ret;
         }
      }
      return UTL_VOID;
   }

   const FloatS WaferMap::GetWaferWidth () const
   {
       return GetDieWidth();
   }

   //---------------------------------------------------------------------------

   const UnsignedS WaferMap::GetNumberDieY() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetNumberDieY()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      Expr *ee = wd -> GetNumYDieExpr();
      if (ee != NULL)
      {
          int value = ee -> GetIntValue();
          if (value != TR_NO_INT)
              return UnsignedS(value);
      }
      return UTL_VOID;
   }
      
   //---------------------------------------------------------------------------
   const UnsignedS WaferMap::GetNumberDieX() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetNumberDieX()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      Expr *ee = wd -> GetNumXDieExpr();
      if (ee != NULL)
      {
          int value = ee -> GetIntValue();
          if (value != TR_NO_INT)
              return UnsignedS(value);
      }
      return UTL_VOID;
   }

   //---------------------------------------------------------------------------
   const StringS WaferMap::GetOriginLocation () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetOriginLocation()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      const char *origin = wd -> GetOriginLocation();
      if (origin != NULL)
          return origin;
      return UTL_VOID;
   }

   //---------------------------------------------------------------------------
   const WaferDirectionS WaferMap::GetOrientation () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetOrientation()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return WAFER_DIR_NONE;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      ev_wfr_Direction orientation = wd -> Orientation();
      switch(orientation)
      {
          case Left:			return WAFER_DIR_LEFT;
          case Right:			return WAFER_DIR_RIGHT;
          case Top:			return WAFER_DIR_TOP;
          case Bottom:			return WAFER_DIR_BOTTOM;
          case Undefined_direction:
          default:
             break;
      }
      return WAFER_DIR_NONE;
   }

   //---------------------------------------------------------------------------
   const IntS WaferMap::GetFirstDieXCoord () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetFirstDieXCoord()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      return wd -> XCoord1stDie();
   }

   //---------------------------------------------------------------------------
   const IntS WaferMap::GetFirstDieYCoord () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetFirstDieYCoord()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      return wd -> YCoord1stDie();
   }

   //---------------------------------------------------------------------------
   const IntS WaferMap::GetFirstDieXPosition () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetFirstDieXPosition()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      return wd -> XPosition1stDie();
   }

   //---------------------------------------------------------------------------
   const IntS WaferMap::GetFirstDieYPosition () const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetFirstDieYPosition()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      return wd -> YPosition1stDie();
   }

   //---------------------------------------------------------------------------
   int WaferMap::GetNumberOfXPoints() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetNumberOfXPoints()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      Expr* ee = wd->GetDiamterExpr();
      double diameter = ( ee ? ee->GetValue() : 0 );
      ee = wd->GetDieXExpr();
      double x_length = ( ee ? ee->GetValue() : 0 );
      if(( diameter > 0 ) && ( x_length > 0 ))
         return (int)( diameter/x_length );
      return 0;
   }

   //---------------------------------------------------------------------------
   WaferDirectionS WaferMap::GetXDirection() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetXDirection()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return WAFER_DIR_NONE;
      }
      const EVO_WaferDescriptor* wd = (const EVO_WaferDescriptor*)ptr;
      WAFER_DIRECTION wdir = WAFER_DIR_NONE;
      switch( wd->IncreasingXDirection() )
      {
         case Left:   wdir = WAFER_DIR_LEFT;   break;
         case Right:  wdir = WAFER_DIR_RIGHT;  break;
         case Top:    wdir = WAFER_DIR_TOP;    break;
         case Bottom: wdir = WAFER_DIR_BOTTOM; break;
         default: break;
      }
      return wdir;
   }

   //---------------------------------------------------------------------------
   int WaferMap::GetNumberOfYPoints() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetNumberOfYPoints()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      EVO_WaferDescriptor* wd = (EVO_WaferDescriptor*)ptr;
      Expr* ee = wd->GetDiamterExpr();
      double diameter = ( ee ? ee->GetValue() : 0 );
      ee = wd->GetDieYExpr();
      double y_length = ( ee ? ee->GetValue() : 0 );
      if(( diameter > 0 ) && ( y_length > 0 ))
         return (int)( diameter/y_length );
      return 0;
   }

   //---------------------------------------------------------------------------
   WaferDirectionS WaferMap::GetYDirection() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetYDirection()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return WAFER_DIR_NONE;
      }
      const EVO_WaferDescriptor* wd = (const EVO_WaferDescriptor*)ptr;
      WAFER_DIRECTION wdir = WAFER_DIR_NONE;
      switch( wd->IncreasingYDirection() )
      {
         case Left:   wdir = WAFER_DIR_LEFT;   break;
         case Right:  wdir = WAFER_DIR_RIGHT;  break;
         case Top:    wdir = WAFER_DIR_TOP;    break;
         case Bottom: wdir = WAFER_DIR_BOTTOM; break;
         default: break;
      }
      return wdir;
   }

   //---------------------------------------------------------------------------
   int WaferMap::GetNumberOfTestedPoints() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetNumberOfTestedPoints()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      const EVO_WaferDescriptor* wd = (const EVO_WaferDescriptor*)ptr;
      return wd->GetNumTested();
   }

   //---------------------------------------------------------------------------
   int WaferMap::GetNumberOfPoints() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetNumberOfPoints()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }
      const EVO_WaferDescriptor* wd = (const EVO_WaferDescriptor*)ptr;
      return wd->GetNumPoints();
   }

   //---------------------------------------------------------------------------
   WaferPoint WaferMap::GetPoint( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetPoint( the_index )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }
      const EVO_WaferDescriptor* wd = (const EVO_WaferDescriptor*)ptr;
      int num = wd->GetNumPoints();
      if(( the_index < 0 ) || ( num < the_index ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: index, %d, is out of range "
                  "(0 - %d)", the_index, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }
      EVW_WaferPoint* wp = ( (EVO_WaferDescriptor*)wd )->GetPoint( the_index );
      if( wp )
      {
         WAFER_STATE ws = WAFER_NOT_TESTED;
         switch( wp->GetState() )
         {
            case EV_WaferNotest:
               break;
            case EV_WaferPass:
               ws = WAFER_DIE_PASSED;
               break;
            case EV_WaferFail:
               ws = WAFER_DIE_FAILED;
               break;
         }
         
         WaferPoint utl_wp = { wp->GetXCoord(), wp->GetYCoord(),
                                ws, SITE( wp->GetSite() ), wp->GetSerialN(),
                                wp->GetHWBin(), Bin( wp->GetSWBinName() )};
         return utl_wp;
      }
      return EMPTY;
   }

   //---------------------------------------------------------------------------
   WaferPoint WaferMap::GetPoint( int the_x, int the_y ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "WaferMap::GetPoint( the_index )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );

      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Invalid Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY;
      }
      const EVO_WaferDescriptor* wd = (const EVO_WaferDescriptor*)ptr;
      int               num = wd->GetNumPoints();
      EVW_WaferPoint* array = wd->GetPoints();
      int             index = -1;
      int                ii = 0;
      while(( index == -1 ) && ( ii < num ))
      {
         if( array[ii].CheckCoord( the_x, the_y ))
            index = ii;
         ++ii;
      }
      EVW_WaferPoint* wp = ( index >= 0 ? &array[index] : NULL );
      if( wp )
      {
         WAFER_STATE ws = WAFER_NOT_TESTED;
         switch( wp->GetState() )
         {
            case EV_WaferNotest:
               break;
            case EV_WaferPass:
               ws = WAFER_DIE_PASSED;
               break;
            case EV_WaferFail:
               ws = WAFER_DIE_FAILED;
               break;
         }
         
         WaferPoint utl_wp = { wp->GetXCoord(), wp->GetYCoord(),
                                ws, SITE( wp->GetSite() ), wp->GetSerialN(),
                                wp->GetHWBin(), Bin( wp->GetSWBinName() )
         };
         
         return utl_wp;
      }
      return EMPTY;
   }
} // namespace UTL
//==============================================================================
