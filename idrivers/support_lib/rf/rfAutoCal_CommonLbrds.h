#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu, Incorporated                             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
// This provides the common RFAutoCal loadboard definitions
//------------------------------------------------------------------------------------
// derived rf_lb_main.h
//------------------------------------------------------------------------------------
#include "rf_lb_main.h"
#include "rfAutoCal_Info.h"
#include "rfAutoCal_Factors.h"
#include "rfAutoCal_RsPowerMeter.h"
#include "rf32AutoCal_Dio.h"
#include "rf32AutoCal_Enr.h"
#include "rf32AutoCal_EnrSparams.h"
#include "rf32AutoCal_Source.h"
#include "rf32AutoCal_Switches.h"

// DEBUG code which allows for independent (non-AutoCal) Loadboard & Vector Standards to seamlessly integrate into our Cal & Verify Routines
//  Define to allow testing of non-standard AutoCal with Vector 2-Port
//  Just follow the same naming conventions for port pairs and Verify will use the *s2p files 
//    in the LB_INFO_DEBUG_PATH directory "/tmp/RF32AUTOLB_DEBUG/" in rfAutoCal_CommonLbrds.cpp 
//  Change loadboard in the Cal or Verify routines to "Optional" in DCV xml file
//#define VECTOR2_DEBUG // DO NOT DELETE

namespace RFS
{
    //-----------------------------------------------------------------------------
    class RF32AutoCal_Base : public LB_MAIN {
        RF32AutoCal_DIO        _dio;
        AutoCal_Factors        _factors;
        RF32AutoCal_ENR        _enrs;
        RF32AutoCal_EnrSparams _enrSparams;
        AutoCal_Info           _info;
        RS_NrpzPowerMeter      _meter;
        RF32AutoCal_Source     _source; 
        RF32AutoCal_Switches   _switches; 

        void _forceCompileErrorIfNotDefined() {}
        void _close();
    public:
        RF32AutoCal_Base();
        ~RF32AutoCal_Base();

        LB_DIO            &DIO()        { return _dio; }
        LB_FACTORS        &Factors()    { return _factors; }
        LB_ENR            &Enrs()       { return _enrs; }
        LB_ENRSPARAMETERS &ENRSParams() { return _enrSparams; }
        LB_INFO           &Info()       { return _info; }
        LB_METER          &Meter()      { return _meter; }
        LB_SOURCE         &Source()     { return _source; }
        LB_SWITCHES       &Switches()   { return _switches; }
        int MeterID(int port);
        UTL::RF_AUTOCAL_TYPE Type()     { return UTL::RF_AUTOCAL_32; }

        RF32AutoCal_Base(const RF32AutoCal_Base&) = delete; // No copies
        RF32AutoCal_Base &operator=(const RF32AutoCal_Base&) = delete; // No assignment
    };  

    class RF32AutoCal_8G_Lbrd : public RF32AutoCal_Base {
    public:
        RF32AutoCal_8G_Lbrd();
        ~RF32AutoCal_8G_Lbrd();
        RF32AutoCal_8G_Lbrd(const RF32AutoCal_8G_Lbrd&) = delete; // No copies
        RF32AutoCal_8G_Lbrd &operator=(const RF32AutoCal_8G_Lbrd&) = delete; // No assignment
    };  

    class RF32AutoCal_15G_Lbrd : public RF32AutoCal_Base {
    public:
        RF32AutoCal_15G_Lbrd();
        ~RF32AutoCal_15G_Lbrd();
        RF32AutoCal_15G_Lbrd(const RF32AutoCal_15G_Lbrd&) = delete; // No copies
        RF32AutoCal_15G_Lbrd &operator=(const RF32AutoCal_15G_Lbrd&) = delete; // No assignment
    };  

    class RF32AutoCal_18G_Lbrd : public RF32AutoCal_Base {
    public:
        RF32AutoCal_18G_Lbrd();
        ~RF32AutoCal_18G_Lbrd();
        RF32AutoCal_18G_Lbrd(const RF32AutoCal_18G_Lbrd&) = delete; // No copies
        RF32AutoCal_18G_Lbrd &operator=(const RF32AutoCal_18G_Lbrd&) = delete; // No assignment
    };

    class RF32AutoCal_18G_v21_Lbrd : public RF32AutoCal_Base {
    public:
        RF32AutoCal_18G_v21_Lbrd();
        ~RF32AutoCal_18G_v21_Lbrd();
        RF32AutoCal_18G_v21_Lbrd(const RF32AutoCal_18G_v21_Lbrd&) = delete; // No copies
        RF32AutoCal_18G_v21_Lbrd &operator=(const RF32AutoCal_18G_v21_Lbrd&) = delete; // No assignment
    };

    //PORTEXP Auto Cal - different RF Port to J switch mapping, and ports used are RF33-64, everything else same as RF32ALB  
    class PORTEXPAutoCal_Base : public LB_MAIN {
    
        // components below same as RF32ALB
        RF32AutoCal_DIO          _dio;
        AutoCal_Factors          _factors;
        RF32AutoCal_ENR          _enrs;
        RF32AutoCal_EnrSparams   _enrSparams;
        AutoCal_Info             _info;
        RS_NrpzPowerMeter        _meter;

        // custom for PORTEXP
        NoOpAutocal_Source       _source;
        PORTEXPAutoCal_Switches  _switches;

        void _forceCompileErrorIfNotDefined() {}
        void _close();
    public:
        PORTEXPAutoCal_Base();
        ~PORTEXPAutoCal_Base();

        LB_DIO            &DIO()        { return _dio; }
        LB_FACTORS        &Factors()    { return _factors; }
        LB_ENR            &Enrs()       { return _enrs; }
        LB_ENRSPARAMETERS &ENRSParams() { return _enrSparams; }
        LB_INFO           &Info()       { return _info; }
        LB_METER          &Meter()      { return _meter; }
        LB_SOURCE         &Source()     { return _source; }
        LB_SWITCHES       &Switches()   { return _switches; }
        int MeterID(int port);
        UTL::RF_AUTOCAL_TYPE Type()     { return UTL::RF_AUTOCAL_32; }

        PORTEXPAutoCal_Base(const PORTEXPAutoCal_Base&) = delete; // No copies
        PORTEXPAutoCal_Base &operator=(const PORTEXPAutoCal_Base&) = delete; // No assignment
    };
    
    class PORTEXPAutoCal_v21 : public PORTEXPAutoCal_Base {
    public:
        PORTEXPAutoCal_v21();
        ~PORTEXPAutoCal_v21();
        PORTEXPAutoCal_v21(const PORTEXPAutoCal_v21&) = delete; // No copies
        PORTEXPAutoCal_v21 &operator=(const PORTEXPAutoCal_v21&) = delete; // No assignment
    };

    class RF32AutoCal_DEBUG : public LB_MAIN {

        AutoCal_Factors        _factors;
        AutoCal_Info           _info;

        void _forceCompileErrorIfNotDefined() {}
        void _close();
    public:
        RF32AutoCal_DEBUG();
        ~RF32AutoCal_DEBUG();

        LB_FACTORS        &Factors()    { return _factors; }
        LB_INFO           &Info()       { return _info; }
        UTL::RF_AUTOCAL_TYPE Type()     { return UTL::RF_AUTOCAL_32; }

        RF32AutoCal_DEBUG(const RF32AutoCal_DEBUG&) = delete; // No copies
        RF32AutoCal_DEBUG &operator=(const RF32AutoCal_DEBUG&) = delete; // No assignment
    };  

    //-------------------------------------------------------------------------------------
    class RFCalLbrd_Manual : public LB_MAIN {
        AutoCal_Factors _factors;
        AutoCal_Info    _info;
        void _forceCompileErrorIfNotDefined() {}
        void _close();
    public:
        RFCalLbrd_Manual();
        ~RFCalLbrd_Manual();

        LB_FACTORS        &Factors()    { return _factors; }
        LB_INFO           &Info()       { return _info; }
        UTL::RF_AUTOCAL_TYPE Type()     { return UTL::RF_AUTOCAL_MANUAL; }

        RFCalLbrd_Manual(const RFCalLbrd_Manual&) = delete;
        RFCalLbrd_Manual &operator=(const RFCalLbrd_Manual&) = delete;
    };
  
    class RFCalMeterNoise8_30G : public RFCalLbrd_Manual {
        RS_NrpzPowerMeter _meter;
        void _close();
    public:
        RFCalMeterNoise8_30G();
        ~RFCalMeterNoise8_30G();

        LB_METER &Meter() { return _meter; }

        RFCalMeterNoise8_30G(const RFCalMeterNoise8_30G&) = delete;
        RFCalMeterNoise8_30G &operator=(const RFCalMeterNoise8_30G&) = delete;
    };
}
