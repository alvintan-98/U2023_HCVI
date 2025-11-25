////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  PatternSetup.cpp
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <tester_config.h>         // defined EVc_MAX_TG_MARKERS
#include <etic/EVe_PWTSupport.hxx> // defined EVe_WFCHandleMask
#include <PatSetup.hxx>
#include <UTLErrorHandler.hxx>
#include "PatternGroup.hxx"

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <dev/PinSupport.h>
#include <BasicVarInterface.h>
#include "UTL_GenBurstExec.h"
#include "UTL_ModelInterface.h"
#include "UnisonDriver.h"

// *****************************************************************************

PinmodeMuxS GetPinmodeMuxS( evPM_pin_mux_t mux )
{
   switch( mux )
   {
      case EVPM_MuxNone:    return PMMUX_NONE;
      case EVPM_MuxDualPin: return PMMUX_DUAL;
      case EVPM_MuxQuadPin: return PMMUX_QUAD;
//     EVPM_MuxAssisted            /* full mux mode controled by user in the pattern   */
      default:
         break;
   }
   return PMMUX_NOT_DEFINED;
}

PinmodeDiffS GetPinmodeDiffS( evPM_pin_diff_t diff )
{
   switch( diff )
   {
      case EVPM_DiffNorm:     return PMDIF_NONE;
      case EVPM_DiffIn:       return PMDIF_IN;
      case EVPM_DiffOut:      return PMDIF_OUT;
      case EVPM_DiffBidirect: return PMDIF_BIDIRECT;
      break;
      default:
         break;
   }
   return PMDIF_NOT_DEFINED;
}

PinmodeDriveS GetPinmodeDriveS( evPM_pin_drive_t drive )
{
   switch( drive )
   {
      case EVPM_DriveNorm:             return PMDRV_PATTERN;
      case EVPM_DriveLow:              return PMDRV_LOW;
      case EVPM_DriveHigh:             return PMDRV_HIGH;
      case EVPM_DriveOff:              return PMDRV_OFF;
      case EVPM_DriveOn:               return PMDRV_ON;
      default:
         break;
   }
   return PMDRV_NOT_DEFINED;
}

PinmodeCompareS GetPinmodeCompareS( evPM_pin_compare_t cmp )
{
   switch( cmp )
   {
      case EVPM_CompareNorm:        return PMCMP_PATTERN;
      case EVPM_CompareMask:        return PMCMP_MASK;
      case EVPM_SourceSyncDDR:      return PMCMP_SRC_SYNC;
      default:
         break;
   }
   return PMCMP_NOT_DEFINED;
}

PinmodeLoadS GetPinmodeLoadS( evPM_pin_termination_t term )
{
   switch( term )
   {
      case EVPM_TerminationActiveLoad: return PMLD_ACTIVE_LOAD;
      case EVPM_TerminationLoadOff:    return PMLD_OFF;
      case EVPM_TerminationVTT:        return PMLD_VTT;
      case EVPM_TerminationHVTT:       return PMLD_HVTT;
      case EVPM_TerminationRLV:        return PMLD_RLOAD;
      default:
         break;
   }
   return PMLD_NOT_DEFINED;
}

PinmodeClockS GetPinmodeClockS( evPM_pin_clock_source clock )
{
   switch( clock )
   {
      case EVPM_T0_Clock:     return PMCLK_T0;
      case EVPM_C0_Slave:     return PMCLK_C0_SYNC;
      case EVPM_C0_FreeRun:   return PMCLK_C0_ASYNC;
      case EVPM_C1_Slave:     return PMCLK_C1_SYNC;
      case EVPM_C1_FreeRun:   return PMCLK_C1_ASYNC;
      case EVPM_C2_Slave:     return PMCLK_C2_SYNC;
      case EVPM_C2_FreeRun:   return PMCLK_C2_ASYNC;
      case EVPM_C3_Slave:     return PMCLK_C3_SYNC;
      case EVPM_C3_FreeRun:   return PMCLK_C3_ASYNC;
      default:
         break;
   }
   return PMCLK_NOT_DEFINED;
}

static inline bool hasMTD(int numDomains) { return (numDomains > 1); }

// UTL namespace ***************************************************************
namespace UTL
{
   // CONSTANT DECLARATION ****************************************************


   // GLOBAL VARIABLE DECLARATION *********************************************

   static TimingInfo       EMPTY_TIMING = TimingInfo();
   static PinModeInfo      EMPTY_PINMODE = PinModeInfo();

   // CLASS IMPLEMENTATION ****************************************************

   PatternSetup::PatternSetup()
      : Object( OBJ_PATTERN_SETUP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN_SETUP );
   }

   //--------------------------------------------------------------------------
   PatternSetup::PatternSetup( const Object& the_ot )
      : Object( OBJ_PATTERN_SETUP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN_SETUP );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( PatternSetup * ) &the_ot ) ).HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "PatternSetup::PatternSetup( const Object& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_PATTERN_SETUP
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_PATTERN_SETUP;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_PATTERN_SETUP,
                                                              the_ot );
   }

   //--------------------------------------------------------------------------
   PatternSetup::PatternSetup( const PatternSetup& the_ot )
      : Object( OBJ_PATTERN_SETUP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN_SETUP );

      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "PatternSetup::PatternSetup( const PatternSetup& )" );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                          "Invalid Parameter: The pass in object is local.",
                          NULL, __FILE__, __LINE__ );
         return;
      }

      // Directly assign in the constructor
      // This is safe and required for lazy lookup
      hd = ohd;

      hd.EO.TypeUL = false;
      // Set the type locked to OBJ_PATTERN_SETUP
      // CheckHandle will make sure the type matches when the lookup is 
      // finally completed
      hd.EO.Type   = OBJ_PATTERN_SETUP;

      utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_PATTERN_SETUP,
                                                              the_ot );
   }

    //--------------------------------------------------------------------------
    PatternSetup::PatternSetup(const MagicVar & ot)
        : Object(OBJ_PATTERN_SETUP,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN_SETUP );

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const PatternSetup *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN_SETUP );
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

   //--------------------------------------------------------------------------
   PatternSetup::PatternSetup( const StringS& the_name )
      : Object( OBJ_PATTERN_SETUP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN_SETUP );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   PatternSetup::PatternSetup( const char* the_name )
      : Object( OBJ_PATTERN_SETUP, 0 )
   { UTL_TRACE_OBJECTS_NONCONST();
      HD = utl_ObjHdr::DerivedGetEO( OBJ_PATTERN_SETUP );
      utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
   }

   //--------------------------------------------------------------------------
   PatternSetup::~PatternSetup()
   { UTL_TRACE_OBJECTS_NONCONST();
   }

   //--------------------------------------------------------------------------
   PatternSetup& PatternSetup::operator=( const Object& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( PatternSetup * ) &the_ot ) ).HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "PatternSetup::operator=( const Object& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_PATTERN_SETUP,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_PATTERN_SETUP;
      return( *this );
   }

   //--------------------------------------------------------------------------
   PatternSetup& PatternSetup::operator=( const PatternSetup& the_ot )
   { UTL_TRACE_OBJECTS_NONCONST();
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

      if( hd.EO.IsLocal || ohd.EO.IsLocal )
      {
         UTL_ErrorTrace trace( "PatternSetup::operator=( const PatternSetup& )" );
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

      utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_PATTERN_SETUP,
                                                             the_ot );

      // Safe to to a direct assignment here because if the object was
      // invalid and not a lazy lookup, the above CheckHandle would have thrown
      hd = ohd;

      hd.EO.IsBasic = isBasic;
      hd.EO.TypeUL  = typeUL;
      hd.EO.Type    = OBJ_PATTERN_SETUP;
      return( *this );
   }

   //--------------------------------------------------------------------------
   PatternSetup PatternSetup::Find( const StringS& the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( PatternSetup )Object::Find(( const char* )the_name, OBJ_PATTERN_SETUP ));
   }

   //--------------------------------------------------------------------------
   PatternSetup PatternSetup::Find( const char* the_name )
   { UTL_TRACE_OBJECTS_NONCONST();
      return(( PatternSetup )Object::Find( the_name, OBJ_PATTERN_SETUP ));
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetIdentifier( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetIdentifier()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }
      if (ptr -> GetType() == EV_PAT_SETUP)
         return (((const EVO_PatSetup *)ptr) -> GetPatSetupId());

      return -1;
   } // PatternSetup::GetIdentifier ()

   //--------------------------------------------------------------------------
   const PinML PatternSetup::GetPatternPins( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetPatternPins()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (ptr -> GetType() == EV_PAT_SETUP)
          return UTL_GetPinMLFromPgid(((const EVO_PatSetup *)ptr) -> GetPatSetupPgid());

      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   void PatternSetup::SetActivePins( const PinML& the_pins )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "PatternSetup::SetActivePins( const PinML& )" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }
      if (!(UTL_PROPERTY_MANAGER::GetProgramRunning()))UTL_ValidateTestPins(the_pins);
      int pgid = (the_pins.Valid()) ? UTL_GetPgidFromPinML(the_pins) : -1;
      if (ptr -> GetType() == EV_PAT_SETUP) {
         EVO_PatSetup *setup = (EVO_PatSetup *)ptr;
         if (setup)
             setup -> MaskUntestedPins(pgid);
      }
   }

   //--------------------------------------------------------------------------
   void PatternSetup::ReloadPinmodes( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "PatternSetup::ReloadPinmodes()" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      if (ptr -> GetType() == EV_PAT_SETUP)
         ( (EVO_PatSetup*)ptr )->RestorePatSetupPinMode();
   }

   //--------------------------------------------------------------------------
   void PatternSetup::Restore( void )
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "PatternSetup::Restore()" );
      utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return;
      }

      if (ptr -> GetType() == EV_PAT_SETUP)
         ( (EVO_PatSetup*)ptr )->Restore();
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetNumberOfPatternBurst( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetNumberOfPatternBurst()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      if (ptr -> GetType() == EV_PAT_SETUP)
        return ((EVO_PatSetup *)ptr) -> GetNumPatternBursts();
      return 0;
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetPatternBurstIndex(const PatternBurst &burst) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetPatternBurstIndex()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return -1;
      }
      if (ptr -> GetType() == EV_PAT_SETUP)
      {
          EVO_PatSetup* pm = (EVO_PatSetup*)ptr;
          StringS st = burst.GetName();
          int numBurst = pm->GetNumPatternBursts();
          for (int index = 0; index < numBurst; ++index) {
              StringS stIndex = GetName() + "." + pm->GetPatternBurstName(index);
              if (st == stIndex)
                  return index;
          }
      }
      return -1;
   }

   //--------------------------------------------------------------------------
   const StringS PatternSetup::GetLastPatternBurst( void ) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "PatternSetup::GetLastPatternBurst()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      if (ptr -> GetType() == EV_PAT_SETUP)
      {
         UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
         if (bman != NULL)
         {
             UTL_PatternBurstExec* activeExec = bman -> GetActiveExec();    // get the last executed BurstExec
             if (activeExec != NULL)
             {
                return (activeExec -> GetExecStr());
             }
         }
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------

   const PatternBurst PatternSetup::GetPatternBurst( int the_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetPatternBurst( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }
      if (ptr -> GetType() == EV_PAT_SETUP)
      {
          StringS burstName( ((EVO_PatSetup*)ptr)->GetName());
          burstName += ".";
          burstName += ((EVO_PatSetup*)ptr)->GetPatternBurstName(the_index);
          PatternBurst burst(burstName);
          return burst;
      }

      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   FloatS PatternSetup::GetMasterClockValue( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetMasterClockValue()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
      ev_type type = ptr->GetType();
      if( type == EV_PAT_SETUP )
      {
         EV_Clocking* clk = ( (EVO_PatSetup*)ptr )->GetClockingControl();
         Expr* ee = ( clk ? clk->ObtainResolvedBasePerExpr() : NULL );
         if( ee )
         {
            FloatS ret(MC.GetMasterClock(int64(ee -> GetValueConst() + 0.5)));
            ret.SetUnits("Hz");
            return ret;
         }
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   FloatS PatternSetup::GetMasterPeriodValue( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetMasterPeriodValue()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return UTL_VOID;
      }

      const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
      ev_type type = ptr->GetType();
      if( type == EV_PAT_SETUP )
      {
         EV_Clocking* clk = ( (EVO_PatSetup*)ptr )->GetClockingControl();
         Expr* ee = ( clk ? clk->ObtainResolvedBasePerExpr() : NULL );
         if( ee )
         {
            FloatS ret(1.0 / MC.GetMasterClock(int64(ee -> GetValueConst() + 0.5)));
            ret.SetUnits("s");
            return ret;
         }
      }
      return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetNumberOfWFTRefs( void ) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "PatternSetup::GetNumberOfWFTRefs()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      ev_type type = ptr->GetType();
      if( type == EV_PAT_SETUP )
         return( (const EVO_PatSetup*)ptr )->GetNumWaveformRefs();
      return 0;
   }

   //--------------------------------------------------------------------------
   TimingInfo PatternSetup::GetTimingInfo( int the_index ) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "PatternSetup::GetTimingInfo( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY_TIMING;
      }

      int num = GetNumberOfWFTRefs();
      if(( the_index < 0 ) || ( num <= the_index ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: index, %d, is out of range "
                  "(0 - %d)", the_index, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return EMPTY_TIMING;
      }

      const ev_SiteInfo& sites = EV_CURTP->GetActiveSites();
      ev_type type = ptr->GetType();
      if( type == EV_PAT_SETUP )
      {
         /*const*/ EVO_PatSetup* obj = (/*const*/ EVO_PatSetup* )ptr;
         TimingInfo ts;
         ts.WFTRefName = obj->GetWaveformRef(the_index);

         int num = obj->GetNumWaveformTables(the_index);
         ts.WFTables.Resize( num );
         for( int ii = 0; ii < num; ++ii )
         {
             ts.WFTables[ii] = obj->GetWaveformTable (the_index, ii);
         }

         const EV_Clocking* clk   = obj->GetClockingControl();
         if( clk )
         {
            ts.PrimaryPeriod = clk->GetClockPrimaryPeriod( Clocking::T0, the_index );

            const Expr* ee = clk->GetClockUserExpr( Clocking::T0, the_index );
            if( ee )
               ExprToBasicVar( *ee, ts.Period, sites, NULL );

            ee = clk->GetClockActualPeriodExpr( Clocking::T0, the_index );
            if( ee )
               ExprToBasicVar( *ee, ts.ActualPeriod, sites, NULL );            

            ee = clk->GetClockErrorPeriodExpr( Clocking::T0, the_index );
            if( ee )
               ExprToBasicVar( *ee, ts.PeriodError, sites, NULL );
            return ts;
         }
      }
      return EMPTY_TIMING;
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetNumberOfPinmodes( void ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetNumberOfPinmodes()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      ev_type type = ptr->GetType();
      if( type == EV_PAT_SETUP )
         return ( (const EVO_PatSetup*)ptr )->GetNumPinModesRows();
      return 0;
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetNumberOfSubPinmodes( int the_index ) const
   { UTL_TRACE_OBJECTS_NONCONST();
      UTL_ErrorTrace trace( "PatternSetup::GetNumberOfSubPinmodes()" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      int num = GetNumberOfPinmodes();
      if(( the_index < 0 ) || ( num <= the_index ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: index, %d, is out of range "
                  "(0 - %d)", the_index, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return 0;
      }

      ev_type type = ptr->GetType();
      if( type == EV_PAT_SETUP )
         return ( (const EVO_PatSetup*)ptr )->GetNumPinModesSubRows( the_index );
      return 0;
   }

   //--------------------------------------------------------------------------
   PinModeInfo PatternSetup::GetPinmodeInfo( int the_index, int sub_index ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetPinmodeInfo( int )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY_PINMODE;
      }

      int num = GetNumberOfPinmodes();
      if(( the_index < 0 ) || ( num <= the_index ))
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: index, %d, is out of range "
                  "(0 - %d)", the_index, num );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return EMPTY_PINMODE;
      }

      num = GetNumberOfSubPinmodes(the_index);
      if(( sub_index < -1 ) || ( num <= sub_index )) // -1 is valid
      {
         char temp[256];
         sprintf( temp, "Invalid Parameter: subindex, %d, is out of range "
                  "(0 - %d) for index %d", sub_index, num, the_index );
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, temp, NULL,
                          __FILE__, __LINE__ );
         return EMPTY_PINMODE;
      }
      
      const EVM_PinModesRow* row = NULL;
      ev_type type = ptr->GetType();
      if( type == EV_PAT_SETUP )
         row = ( (const EVO_PatSetup*)ptr )->GetPinModesRow( the_index, sub_index );
      if( row )
      {
         PinModeInfo pinmode;
         pinmode.Pins      = UTL_GetPinMLFromPgid( row->GetPgid() );
//         PinmodeDirectionS dirS = GetPinmodeDirectionS( row->GetDirection() );
//         pinmode.Direction = dirS;
         pinmode.Mux       = GetPinmodeMuxS( row->GetMux() );
         pinmode.Diff      = GetPinmodeDiffS( row->GetDiff() );
         pinmode.Drive     = GetPinmodeDriveS( row->GetDrive() );
         pinmode.Compare   = GetPinmodeCompareS( row->GetCompare() );
         pinmode.Load      = GetPinmodeLoadS( row->GetTermination() );
         pinmode.Clock     = GetPinmodeClockS( row->GetClockSource() );
         return pinmode;
      }
      return EMPTY_PINMODE;
   }

   //--------------------------------------------------------------------------
   PinModeInfo PatternSetup::GetPinmodeInfo( const PinML& the_pin ) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace( "PatternSetup::GetPinmodeInfo( const PinML& )" );
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
      if( ptr == NULL )
      {
         UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
                          __FILE__, __LINE__ );
         return EMPTY_PINMODE;
      }

      if( !the_pin.Valid() )
      {
         UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Pin Parameter",
                          NULL, __FILE__, __LINE__ );
         return EMPTY_PINMODE;
      }

      const EVM_PinModes*    pmc  = NULL;
      const EVM_PinModesRow* row  = NULL;
      ev_type                type = ptr->GetType();
      if( type == EV_PAT_SETUP )
      {
         pmc = ( (const EVO_PatSetup*)ptr )->GetPinModesControl();
         int index = 0, subrow_index = 0;
         row = ( pmc ) ? pmc->FindSubRow( UTL_GetPgidFromPinML( the_pin ), index, subrow_index ) : NULL;
      }
      if( row )
      {
         PinModeInfo pinmode;
         pinmode.Pins      = UTL_GetPinMLFromPgid( row->GetPgid() );
//         PinmodeDirectionS dirS = GetPinmodeDirectionS( row->GetDirection() );
//         pinmode.Direction = dirS;
         pinmode.Mux       = GetPinmodeMuxS( row->GetMux() );
         pinmode.Diff      = GetPinmodeDiffS( row->GetDiff() );
         pinmode.Drive     = GetPinmodeDriveS( row->GetDrive() );
         pinmode.Compare   = GetPinmodeCompareS( row->GetCompare() );
         pinmode.Load      = GetPinmodeLoadS( row->GetTermination() );
         pinmode.Clock     = GetPinmodeClockS( row->GetClockSource() );
         return pinmode;
      }
      return EMPTY_PINMODE;
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetNumberOfInstrumentRows() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("PatternSetup::GetNumberOfInstrumentRows()");
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
         return 0;
      }

      ev_type type = ptr->GetType();
      if (type == EV_PAT_SETUP)
         return ((const EVO_PatSetup*)ptr)->GetNumInstrumentRows();
      return 0;
   }

   //--------------------------------------------------------------------------
   InstrumentRowInfo PatternSetup::GetInstrumentRowInfo(int index) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("PatternSetup::GetInstrumentRowInfo(int)");
      InstrumentRowInfo instrRow = { UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                     UTL_VOID, UTL_VOID, UTL_VOID };
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
         return instrRow;
      }

      int num = GetNumberOfInstrumentRows();
      if (index < 0 || index >= num) {
         char temp[256];
         sprintf(temp, "Invalid Parameter: index, %d, is out of range "
                 "(0 - %d)", index, num );
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, temp, NULL, __FILE__, __LINE__);
         return instrRow;
      }

      const ev_SiteInfo &sites = EV_CURTP->GetActiveSites();
      ev_type type = ptr->GetType();
      if (type == EV_PAT_SETUP) {
         const EVO_PatSetup *obj = (const EVO_PatSetup *)ptr;
         instrRow.PrimaryPeriod = obj->GetInstrumentRowCellBool(index, EV_IR_PRIMARY);

         const Expr *ee = obj->GetInstrumentRowCellExpr(index, EV_IR_PINS);
         if (ee) instrRow.InstrumentPins = UTL_GetPinMLFromPgid(ee->GetPgid());

         ee = obj->GetInstrumentRowCellExpr(index, EV_IR_T0_USER);
         if (ee) ExprToBasicVar(*ee, instrRow.UserValue, sites, NULL);

         ee = obj->GetInstrumentRowCellExpr(index, EV_IR_T0_ACTUAL_PERIOD);
         if (ee) ExprToBasicVar(*ee, instrRow.ActualPeriod, sites, NULL);

         ee = obj->GetInstrumentRowCellExpr(index, EV_IR_T0_ERROR_PERIOD);
         if (ee) ExprToBasicVar(*ee, instrRow.PeriodError, sites, NULL);

         ee = obj->GetInstrumentRowCellExpr(index, EV_IR_T0_ACTUAL_FREQ);
         if (ee) ExprToBasicVar(*ee, instrRow.ActualFrequency, sites, NULL);

         ee = obj->GetInstrumentRowCellExpr(index, EV_IR_T0_ERROR_FREQ);
         if (ee) ExprToBasicVar(*ee, instrRow.FrequencyError, sites, NULL);
      }

      return instrRow;
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetNumberOfSyncRefRows() const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("PatternSetup::GetNumberOfSyncRefRows()");
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
         return 0;
      }

      ev_type type = ptr->GetType();
      if (type == EV_PAT_SETUP)
         return ((const EVO_PatSetup *)ptr)->GetNumSyncTimeSets();

      return 0;
   }

   //--------------------------------------------------------------------------
   SyncRefInfo PatternSetup::GetSyncRefInfo(int index) const
   { UTL_TRACE_OBJECTS_CONST();
      UTL_ErrorTrace trace("PatternSetup::GetSyncRefInfo(int)");
      SyncRefInfo syncRef = { UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                              UTL_VOID, UTL_VOID, UTL_VOID };
      const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
      const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
      if (!ptr) {
         UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
         return syncRef;
      }

      int num = GetNumberOfSyncRefRows();
      if (index < 0 || index >= num) {
         char temp[256];
         sprintf(temp, "Invalid Parameter: index, %d, is out of range "
                 "(0 - %d)", index, num );
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, temp, NULL, __FILE__, __LINE__);
         return syncRef;
      }

      const ev_SiteInfo &sites = EV_CURTP->GetActiveSites();
      ev_type type = ptr->GetType();
      if (type == EV_PAT_SETUP) {
         const EVO_PatSetup *obj = (const EVO_PatSetup *)ptr;
         const EV_Clocking  *clk = obj->GetClockingControl();
         if (clk) {
            const char *name = clk->GetSyncTimeSetName(index);
            if (name) syncRef.Name = name;

            syncRef.PrimaryPeriod = clk->GetA0PrimaryPeriod(index);

            const Expr *ee = clk->GetA0UserExpr(index);
            if (ee) ExprToBasicVar(*ee, syncRef.UserValue, sites, NULL);

            ee = clk->GetA0ActualPeriodExpr(index);
            if (ee) ExprToBasicVar(*ee, syncRef.ActualPeriod, sites, NULL);

            ee = clk->GetA0ErrorPeriodExpr(index);
            if (ee) ExprToBasicVar(*ee, syncRef.PeriodError, sites, NULL);

            ee = clk->GetA0ActualFreqExpr(index);
            if (ee) ExprToBasicVar(*ee, syncRef.ActualFrequency, sites, NULL);

            ee = clk->GetA0ErrorFreqExpr(index);
            if (ee) ExprToBasicVar(*ee, syncRef.FrequencyError, sites, NULL);
         }
      }

      return syncRef;
   }
   
   //------------------------------------------------------------------------------

   int PatternSetup::FindPatternIndex ( const Pattern & pat) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace( "PatternSetup::FindPatternIndex( const Pattern& )" );
       const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
       BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (ptr != NULL)
       {
           EVO_PatSetup * pm = (EVO_PatSetup*)ptr;
           if (pat.Valid())
           {
               StringS st = pat.GetName();
               int numPat = pm->GetNumPatternListRows();
               for (int index = 0; index < numPat; ++index) {
                   StringS stIndex = pm->GetPatternListRowObjectName(index);
                   if (st == stIndex)
                       return index;
               }
           }
           return -1;
       }
       // Help! Invalid object exception
       UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
       return -1;
   }

   //------------------------------------------------------------------------------
   int PatternSetup::FindPatternIndex ( const StringS & name) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace( "PatternSetup::FindPatternIndex( const StringS& )" );
       if (name.Length() > 0)
       {
           const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
           BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
           if (ptr != NULL)
           {
               ::EVO_PatSetup * pm = (::EVO_PatSetup*)ptr;

               int numPat = pm->GetNumPatternListRows();
               for (int index = 0; index < numPat; ++index) {
                   StringS stIndex = pm->GetPatternListRowObjectName(index);
                   if (name == stIndex)
                       return index;
               }
           }
           return -1;
       }
       // Help! Invalid object exception
       UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
       return -1;
   }

   //------------------------------------------------------------------------------
   int PatternSetup::GetNumberOfPatterns () const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace( "PatternSetup::GetNumberOfPatterns()" );
       const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
       BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (ptr != NULL)
       {
           ::EVO_PatSetup * pm = (::EVO_PatSetup*)ptr;
           return pm->GetNumPatternListRows();
       }
       // Help! Invalid object exception
       UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
               __FILE__, __LINE__ );
       return 0;
   }

   //------------------------------------------------------------------------------
   PatternInfo PatternSetup::GetPatternInfo ( int row ) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace( "PatternSetup::GetPatternInfo( int )" );
       PatternInfo ret = {0};
       const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
       BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (ptr != NULL)
       {
           EVO_PatSetup * pm = (EVO_PatSetup*)ptr;
           if ((row >= 0) && (row < pm->GetNumPatternListRows()))
           {
               ::Expr *temp = NULL;
               const char *tmpStr = NULL;
               ret.Name = pm->GetPatternListRowObjectName(row);

               ret.PatternNamespace = pm->GetNamespace();

               ret.FileName = pm->GetPatternListRowSourceFile(row);

               ret.SourcePath = pm->GetPatternListRowSourcePath(row);

               ret.BinaryPath = pm->GetPatternListRowBinaryPath(row);

               return ret;
           }
           // Help! Invalid parameter exception
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                   __FILE__, __LINE__ );
           return ret;
       }
       // Help! Invalid object exception
       UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
               __FILE__, __LINE__ );
       return ret;
   }
   
   //------------------------------------------------------------------------------
   int PatternSetup::GetNumberOfVariations ( int row ) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace( "PatternSetup::GetNumberOfVariations( int )" );
       const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
       BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (ptr != NULL)
       {
           EVO_PatSetup * pm = (EVO_PatSetup*)ptr;
           if ((row >= 0) && (row < pm->GetNumPatternListRows()))
           {
               return pm->GetNumPatternListSubRows(row);
           }
           // Help! Invalid parameter exception
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                   __FILE__, __LINE__ );
           return 0;
       }
       // Help! Invalid object exception
       UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
               __FILE__, __LINE__ );
       return 0;
   }

   //------------------------------------------------------------------------------
   PatternInfo PatternSetup::GetPatternVariationInfo ( int row, int sub_row ) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace( "PatternSetup::GetPatternVariationInfo( int, int )" );
       PatternInfo ret = {0};
       const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
       BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (ptr != NULL)
       {
           EVO_PatSetup * pm = (EVO_PatSetup*)ptr;
           if ((row >= 0) && (row < pm->GetNumPatternListRows())
               && (sub_row >= 0) && (sub_row < pm->GetNumPatternListSubRows(row)))
           {
               ::Expr *temp = NULL;
               const char *tmpStr = NULL;
               ret.Name = pm->GetPatternListRowObjectName(row);

               ret.PatternNamespace = pm->GetNamespace();

               ret.FileName = pm->GetPatternListRowSourceFile(row, sub_row);

               ret.SourcePath = pm->GetPatternListRowSourcePath(row, sub_row);

               ret.BinaryPath = pm->GetPatternListRowBinaryPath(row, sub_row);

               return ret;
           }
           // Help! Invalid parameter exception
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", NULL,
                   __FILE__, __LINE__ );
           return ret;
       }
       // Help! Invalid object exception
       UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Object", NULL,
               __FILE__, __LINE__ );
       return ret;
   }
   
   //--------------------------------------------------------------------------
   StringS PatternSetup::GetNamespace() const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetNamespace()");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__ );
           return 0;
       }

       ev_type type = ptr->GetType();
       if (type == EV_PAT_SETUP)
           return ((const EVO_PatSetup*)ptr)->GetNamespace();
       return "";
   }

   //--------------------------------------------------------------------------
   StringS PatternSetup::GetFormatSet() const // deprecated
   { UTL_TRACE_OBJECTS_NONCONST();
       return "";
   }

   //--------------------------------------------------------------------------
   StringS PatternSetup::GetFormatSet( const PinML& pins ) const // deprecated
   { UTL_TRACE_OBJECTS_NONCONST();
       return "";
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetPeriodRatio() const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetPeriodRatio()");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return 0;
       }

       // return first domain group's period ratio
       const EVO_PatSetup *psetup = static_cast<const EVO_PatSetup *>(ptr);
       return (hasMTD(psetup->GetNumDomains()) ? psetup->GetPeriodRatio(0) : 1);
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetNumberOfDomains() const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetNumberOfDomains()");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return 0;
       }

       const EVO_PatSetup *psetup = static_cast<const EVO_PatSetup *>(ptr);
       return (hasMTD(psetup->GetNumDomains()) ? psetup->GetNumDomains() : 1);
   }

   //--------------------------------------------------------------------------
   const StringS PatternSetup::GetDomainName(int DomainIndex) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetDomainName(int)");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return UTL_VOID;
       }

       const EVO_PatSetup *psetup     = static_cast<const EVO_PatSetup *>(ptr);
       int                 numDomains = psetup->GetNumDomains();
       if (!hasMTD(numDomains))
           return "";

       if (DomainIndex < 0 || DomainIndex >= numDomains) {
           char buf[256];
           snprintf(buf, 256, "Invalid Parameter: DomainIndex, %d, is out of range "
                    "(0 - %d)", DomainIndex, numDomains - 1);
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
           return UTL_VOID;
       }

       return psetup->GetDomainName(DomainIndex);
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetDomainRatio(int DomainIndex) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetDomainRatio(int)");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return 0;
       }

       const EVO_PatSetup *psetup     = static_cast<const EVO_PatSetup *>(ptr);
       int                 numDomains = psetup->GetNumDomains();
       if (!hasMTD(numDomains))
           return 1;

       if (DomainIndex < 0 || DomainIndex >= numDomains) {
           char buf[256];
           snprintf(buf, 256, "Invalid Parameter: DomainIndex, %d, is out of range "
                    "(0 - %d)", DomainIndex, numDomains - 1);
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
           return 0;
       }

       return psetup->GetDomainRatio(DomainIndex);
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetNumberOfDataRatios(int DomainIndex) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetNumberOfDataRatios(int)");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return 0;
       }

       const EVO_PatSetup *psetup     = static_cast<const EVO_PatSetup *>(ptr);
       int                 numDomains = psetup->GetNumDomains();
       if (!hasMTD(numDomains))
           return 1;

       if (DomainIndex < 0 || DomainIndex >= numDomains) {
           char buf[256];
           snprintf(buf, 256, "Invalid Parameter: DomainIndex, %d, is out of range "
                    "(0 - %d)", DomainIndex, numDomains - 1);
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
           return 0;
       }

       return psetup->GetNumDataRatio(DomainIndex);
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetDataRatio(int DomainIndex, int DataRatioIndex) const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetDataRatio(int, int)");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return 0;
       }

       const EVO_PatSetup *psetup     = static_cast<const EVO_PatSetup *>(ptr);
       int                 numDomains = psetup->GetNumDomains();
       if (DomainIndex < 0 || DomainIndex >= numDomains) {
           char buf[256];
           snprintf(buf, 256, "Invalid Parameter: DomainIndex, %d, is out of range "
                    "(0 - %d)", DomainIndex, numDomains - 1);
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
           return 0;
       }

       int numRatios = psetup->GetNumDataRatio(DomainIndex);
       if (DataRatioIndex < 0 || DataRatioIndex >= numRatios) {
           char buf[256];
           snprintf(buf, 256, "Invalid Parameter: DataRatioIndex, %d, is out of range "
                    "(0 - %d)", DataRatioIndex, numRatios - 1);
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
           return 0;
       }

       return psetup->GetDataRatio(DomainIndex, DataRatioIndex);
   }

   //--------------------------------------------------------------------------
   const StringS PatternSetup::GetReferenceDomainName() const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetReferenceDomainName()");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return UTL_VOID;
       }

       const EVO_PatSetup *psetup     = static_cast<const EVO_PatSetup *>(ptr);
       int                 numDomains = psetup->GetNumDomains();
       if (!hasMTD(numDomains))
           return "";

       const EV_Clocking *clocking = psetup->GetClockingControl();
       if (clocking) {
          int domainIdx = clocking->GetReferenceDomainIndex();
          if (domainIdx >= 0) // valid
              return psetup->GetDomainName(domainIdx);
       }

       return UTL_VOID;
   }

   //--------------------------------------------------------------------------
   int PatternSetup::GetReferenceDataRatio() const
   { UTL_TRACE_OBJECTS_NONCONST();
       UTL_ErrorTrace trace("PatternSetup::GetReferenceDataRatio()");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr(HD);
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return 0;
       }

       const EVO_PatSetup *psetup     = static_cast<const EVO_PatSetup *>(ptr);
       int                 numDomains = psetup->GetNumDomains();
       if (!hasMTD(numDomains))
           return 1;

       const EV_Clocking *clocking = psetup->GetClockingControl();
       return (clocking ? clocking->GetReferenceDataRatio() : 0);
   }

   //--------------------------------------------------------------------------
   const PinML PatternSetup::GetPatternPins(const StringS DomainName) const
   { UTL_TRACE_OBJECTS_CONST();
       UTL_ErrorTrace trace("PatternSetup::GetPatternPins()");
       const utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
       const BaseSymbol* ptr = utl_ObjectAccessor::instance().GetSymbol( hd );
       if (!ptr) {
           UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", NULL, __FILE__, __LINE__);
           return UTL_VOID;
       }

       const EVO_PatSetup *psetup     = static_cast<const EVO_PatSetup *>(ptr);
       int                 numDomains = psetup->GetNumDomains();
       if (!hasMTD(numDomains)) // return all PatSetup pins if not MTD
           return UTL_GetPinMLFromPgid(psetup->GetPatSetupPgid());

       // search domain name
       const char *domain     = DomainName;
       int         domainIdx  = 0;
       for ( ; domainIdx < numDomains; ++domainIdx) {
           const char *name = psetup->GetDomainName(domainIdx);
           if (name && strcmp(name, domain) == 0) // found
               break;
       }

       if (domainIdx == numDomains) { // not found
           char buf[256];
           snprintf(buf, 256, "Invalid Parameter: DomainName, %s, is not defined", domain);
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
           return UTL_VOID;
       }

       // get pattern group
       EVP_PatternGroup *patgrp = psetup->GetCpgid().GetPatternGroup();
       if (!patgrp)
           return UTL_VOID;

       // build domain pin list
       PinML pins;
       int   numRatios = patgrp->GetNumDataRatios(domainIdx);
       for (int ratioIdx = 0; ratioIdx < numRatios; ++ratioIdx)
           pins += patgrp->GetDataRatioPinML(domainIdx,
                                             patgrp->GetDataRatio(domainIdx, ratioIdx));

       return pins;
   }

} // namespace UTL
//==============================================================================
