#pragma once

/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "LoadBoardSupport.h"

class VIS72_IDDQ_WITH_GANG
{
    public:
        double MI_RANGE_1;
        double MI_RANGE_1_MIN;
        double MI_RANGE_2;
        double FV_RANGE_1;
        double TEST_VOLTAGE;
        int gang;
        VIS72_TESTDIB_Gang_Resistor res;
        VIS72_TESTDIB_Module_Variant mod;
        VI_COMPENSATION_TYPE compensation;
 VIS72_IDDQ_WITH_GANG( double MI_RANGE_1, double MI_RANGE_1_MIN, double MI_RANGE_2, double FV_RANGE_1, double TEST_VOLTAGE, int gang, VIS72_TESTDIB_Gang_Resistor res, VIS72_TESTDIB_Module_Variant mod, VI_COMPENSATION_TYPE compensation )
        : MI_RANGE_1( MI_RANGE_1 ),
          MI_RANGE_1_MIN( MI_RANGE_1_MIN ),
          MI_RANGE_2( MI_RANGE_2 ),
          FV_RANGE_1( FV_RANGE_1 ),
          TEST_VOLTAGE( TEST_VOLTAGE ),
          gang( gang ),
          res( res ),
          mod( mod ),
          compensation( compensation ){}    
};


class CURRENT_CLAMP
{
public:
    double MI_RANGE;
    double CURRENT_LOW;
    double FV_RANGE;
    double TEST_VOLTAGE;
    VIS72_TESTDIB_Gang_Resistor res;
    VIS72_TESTDIB_Module_Variant mod;
    VIS72_TESTDIB_Gang_Capacitor cap;
    VI_COMPENSATION_TYPE compensation;
    CURRENT_CLAMP( double MI_RANGE, double CURRENT_LOW, double FV_RANGE, double TEST_VOLTAGE, VIS72_TESTDIB_Gang_Resistor res, VIS72_TESTDIB_Module_Variant mod, VIS72_TESTDIB_Gang_Capacitor cap, VI_COMPENSATION_TYPE compensation )
        : MI_RANGE( MI_RANGE ),
          CURRENT_LOW( CURRENT_LOW ),
          FV_RANGE( FV_RANGE ),
          TEST_VOLTAGE( TEST_VOLTAGE ),
          res( res ),
          mod( mod ),
          cap( cap ),
          compensation( compensation ){}    
};

class LOAD_CHANGE
{
public:
    double MI_RANGE;
    double CURRENT_LOW;
    double FV_RANGE;
    double TEST_VOLTAGE;
    VIS72_TESTDIB_Gang_Resistor res1;
    VIS72_TESTDIB_Gang_Resistor res2;
    VIS72_TESTDIB_Module_Variant mod;
    VIS72_TESTDIB_Gang_Capacitor cap;
    VI_COMPENSATION_TYPE compensation;
    LOAD_CHANGE( double MI_RANGE, double CURRENT_LOW, double FV_RANGE, double TEST_VOLTAGE, VIS72_TESTDIB_Gang_Resistor res1, VIS72_TESTDIB_Gang_Resistor res2, VIS72_TESTDIB_Module_Variant mod, VIS72_TESTDIB_Gang_Capacitor cap, VI_COMPENSATION_TYPE compensation )
        : MI_RANGE( MI_RANGE ),
          CURRENT_LOW( CURRENT_LOW ),
          FV_RANGE( FV_RANGE ),
          TEST_VOLTAGE( TEST_VOLTAGE ),
          res1( res1 ),
          res2( res2 ),
          mod( mod ),
          cap( cap ),
          compensation( compensation ){}    
};

class PCL_CURRENT_RANGE
{
    public:
        double SI_RANGE_1;
        double SI_RANGE_2;
        double FV_RANGE_1;
        double FV_RANGE_2;
        double current_1;
        double current_2;
        double cap;

        PCL_CURRENT_RANGE( double SI_RANGE_1, double SI_RANGE_2, double FV_RANGE_1, double FV_RANGE_2, double current_1, double current_2, double cap )
            : SI_RANGE_1( SI_RANGE_1 ),
              SI_RANGE_2( SI_RANGE_2 ),
              FV_RANGE_1( FV_RANGE_1 ),
              FV_RANGE_2( FV_RANGE_2 ),
              current_1( current_1 ),
              current_2( current_2 ),
              cap( cap ){}    
};

class PCL_SETTLING
{
public:
    double SI_RANGE;
    double FV_RANGE;
    double VLOAD;
    VIS72_TESTDIB_PCL_Resistor res;
    double cap;
    double current_1;
    double current_2;
    PCL_SETTLING( double SI_RANGE, double FV_RANGE, double VLOAD, VIS72_TESTDIB_PCL_Resistor res, double cap, double current_1, double current_2 )
        : SI_RANGE( SI_RANGE ),
          FV_RANGE( FV_RANGE ),
          VLOAD( VLOAD ),
          res( res ),
          cap( cap ),
          current_1( current_1 ),
          current_2( current_2 ){}    
};

class CLAMP_OSCILLATION
{
    public:
        double vOut;
        double rShort;
        double iClamp;
        CLAMP_OSCILLATION( double vOut, double rShort, double iClamp )
                :vOut(vOut ),
                rShort( rShort ),
                iClamp(iClamp ){}
};

class vis72_Dynamic_Specifications : public vis72_taskbase
{
public:
    vis72_Dynamic_Specifications() {};
    virtual ~vis72_Dynamic_Specifications() {};

    
    virtual LTXC::DCVAPI::DiagStatus RunTask();
  private:
    static void getDpsFVLoadChange( std::vector<LOAD_CHANGE> &ranges );
    static void getIddqChange( std::vector<VIS72_IDDQ_WITH_GANG> &ranges );
    static void getCurrentClampChange( std::vector<CURRENT_CLAMP> &ranges );
    static void getPCLCurrentChange( std::vector<PCL_SETTLING> &ranges );
    static void getPCLDutOnOff( std::vector<PCL_SETTLING> &ranges );
    static void getOscillationClamp( std::vector<CLAMP_OSCILLATION> &ranges );
    static void getPCLCurrentRangeChange( std::vector<PCL_CURRENT_RANGE> &ranges );
};
