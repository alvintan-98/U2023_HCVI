////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Levels.h
// Created: Tuesday August 14, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/14       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "UnisonDriversCommon.h"

// CONSTANT DECLARATION ********************************************************
    
namespace UTL
{



// ENUM DECLARATIONS ***********************************************************
    enum LEVELS_COL_TYPE
    {
      DIGITAL_COLUMN,            /*Digital pin setup.*/
      SEQ_POWER_COLUMN,          /*Sequenced power setup.*/
      DCTEST_COLUMN,             /*DC test setup.*/
      VI_COLUMN,                 /*VI setup.*/
      SERDES_COLUMN,             /*Serdes pin setup.*/
      DIGITAL_CAL_COLUMN,        /*Digital calibration setup.*/
      INVALID_COLUMN = -1,       /*Designation for an invalid type*/
    };

    //--------------------------------------------------------------------------
    typedef EnumS<LEVELS_COL_TYPE>       LevelsColTypeS;
    typedef EnumM<LEVELS_COL_TYPE>       LevelsColTypeM;

// STRUCT DECLARATIONS *********************************************************
   struct LevelsDigitalInfo
   {
     StringS Name;        /*Name or title of column.*/
     PinML   Pins;        /*Pins assigned to column.*/
     FloatM  Vil;         /*DVL value.*/
     FloatM  Vih;         /*DVH value.*/
     FloatM  Vol;         /*CVL value.*/
     FloatM  Voh;         /*CVH value.*/
     FloatM  Voc;         /*Differential common mode.*/
     FloatM  Iol;         /*ISRC value.*/
     FloatM  Ioh;         /*ISNK value.*/
     FloatM  Vref;        /*Load voltage reference value.*/
     FloatM  ClampLo;     /*TCL value.*/
     FloatM  ClampHi;     /*TCH value.*/
   };

   //---------------------------------------------------------------------------
   struct LevelsVIInfo
   {
     StringS       Name;         /*Name or title of column.*/
     PinML         Pins;         /*Pins assigned to column.*/
     VIForceTypeS  Force;     FloatM        ForceValue;   /*Force value.*/
     FloatM        ForceRange;   /*Force range.*/
     VIMeasureTypeS  Meas;     FloatM        MeasureRange; /*Measure range.*/
     FloatM        LowClamp;     /*Low protection value.*/
     FloatM        HighClamp;    /*High protection value.*/
     FloatM        Delay;        /*Settling delay.*/
   };

   //---------------------------------------------------------------------------
   struct LevelsDCTestInfo
   // DCTest Levels - note that these are cached, not applied to the hardware; see #UTL_DCTEST.Setup().
   {
     StringS         Name;            /*Name or title of column.*/
     PinML           Pins;            /*Pins assigned to column.*/
     VIForceTypeS    Force;     FloatM          ForceValue;      /*Force value.*/
     FloatM          ForceRange;      /*Force range.*/
     VIMeasureTypeS  Meas;     FloatM          MeasureRange;    /*Measure range.*/
     FloatM          LowClamp;        /*Low protection value.*/
     FloatM          HighClamp;       /*High protection value.*/
     FloatM          LowLimit;        /*Low test limit.*/
     FloatM          HighLimit;       /*High test limit.*/
   };

   //---------------------------------------------------------------------------
   struct LevelsSeqPowerInfo
   {
     StringS Name;                    /*Name or title of column.*/
     PinML   Pins;                    /*Pins assigned to column.*/
     FloatM  PowerSupply;             /*Force voltage value.*/
     FloatM  StepSize;                /*Voltage value per sequence step.*/
     FloatM  StepDelay;               /*Delay per sequence step.*/
     FloatS  Delay;                   /*Delay after sequence.*/
   };

   //---------------------------------------------------------------------------
   struct LevelsSerdesInfo
   {
     StringS Name;                    /*Name or title of column.*/
     PinML   Pins;                    /*Pins assigned to column.*/
     FloatM  Vswing;                  /*Voltage swing value.*/
     FloatM  Vil;                     /*DVL value.*/
     FloatM  Vih;                     /*DVH value.*/
     FloatM  Vob;                     /*VOB value.*/
     FloatM  Vod;                     /*VOD value.*/
     FloatM  Vcom;                    /*Differential common mode value.*/
     FloatM  Vref;                    /*Load voltage reference value.*/
     FloatM  Emphasis;                /*Emphasis value.*/
     FloatM  Equalization;            /*Equalization value.*/
   };

   //---------------------------------------------------------------------------
   struct LevelsDigitalCalInfo
   {
     StringS       Name;        /*Name or title of column.*/
     PinML         Pins;        /*Pins assigned to column.*/
     FloatM        VrefVih;     /*Vref to Vih transition point.*/
     FloatM        VrefVil;     /*Vref to Vil transition point.*/
     FloatM        VihVref;     /*Vih to Vref transition point.*/
     FloatM        VilVref;     /*Vil to Vref transition point.*/
     FloatM        VilVih;      /*Vil to Vih transition point.*/
     FloatM        VihVil;      /*Vih to Vil transition point.*/
   };

// CLASS DECLARATION ***********************************************************
    class Levels : public Object
    {
        public:

            Levels();
            Levels( const Object & );
            Levels( const Levels & );
            explicit Levels( const MagicVar & );
            Levels( const StringS & );
            Levels( const char * );
            ~Levels();

            Levels & operator= ( const Object & );
            Levels & operator= ( const Levels & );
            OA_INHERIT_ASSIGN(Object);

    
            static Levels Find( const StringS & ); // finds an object by name
            static Levels Find( const char * );    // finds an object by name


            int FindColumn ( const StringS & );
            int FindColumn ( const PinML & );


            int GetNumberOfColumns ();


            BoolS GetRuntimeVariant ();
            BoolS GetRuntimeVariant ( const int );


            LevelsColTypeS GetColumnType ( const int );


            LevelsDigitalInfo GetDigitalInfo ( const int );


            LevelsSeqPowerInfo GetSequencedPowerInfo ( const int );


            LevelsDCTestInfo GetDCTestInfo ( const int );


            LevelsVIInfo GetVIInfo ( const int );


            LevelsSerdesInfo GetSerdesInfo ( const int );


            LevelsDigitalCalInfo GetDigitalCalInfo ( const int );


            void Execute ();


            void ExecuteInReverse ();
    
        private:
    };

} // namespace UTL
//------------------------------------------------------------------------------

