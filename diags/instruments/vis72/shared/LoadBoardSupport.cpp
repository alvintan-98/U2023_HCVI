/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     LoadBoardSupport.cpp
/// \brief    Handles the control of the Loadboard as well as the loadmodules for
//            ganging.
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include "stdio.h"

#include "LoadBoardSupport.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;


namespace
{
    SDUCBITmasking allSDUCBITPINS;
    SDUCBITmasking allLoadsExceptGang;
    SDUCBITmasking allGangLoads;
    SDUCBITmasking allCapacitors;
    SDUCBITmasking allGangCapacitors;
    SDUCBITmasking test;
    SDUCBITmasking dmmSDUCBITPINS;
    SDUCBITmasking breakerPins;

    double const DNP = 100e6;
    double const NONE = 200e6;
    double const ERROR = 300e6;

    /* status of all the cbits, 0 = HiZ, 1 = closed */
    BoolM1D cbitsIndex( 128,false );

    PinML allSDUpins = UTL_VOID;
}

using namespace LTXC::Cosmos;


/**
 * Constructor
 */
LoadBoardSupport::LoadBoardSupport()
{

}

/**
 * Destructor
 */
LoadBoardSupport::~LoadBoardSupport()
{

}



/**
 * Connecting DUT to ICL. When channel select is other then
 * VIS72_TESTDIB_Channel_Select_ICL_None, then all 8 channels which are
 * connected to J1 are connected to the selected ICL-load.
 *
 * @param chan channel select all 8 at once or none
 * @param res select the load resistor (can be ored together )
 * @param cap select the load capacitor (can be ored together )
 */
void LoadBoardSupport::connect_ICL_Load(    const VIS72_TESTDIB_Channel_Select_ICL chan,
                        const VIS72_TESTDIB_ICL_Resistor res,
                        const VIS72_TESTDIB_ICL_Capacitor cap )
{
    BoolS1D indexMask( 128, false);

    /* disconnect all loads */
    disable_cbits( allLoadsExceptGang );
    disable_cbits( allCapacitors );

    /* connect resistor */
    if( VIS72_TESTDIB_ICL_R_0R      == ( VIS72_TESTDIB_ICL_R_0R     & res ) ) { indexMask[ 5 ] = true; }
    if( VIS72_TESTDIB_ICL_R_800R    == ( VIS72_TESTDIB_ICL_R_800R   & res ) ) { indexMask[ 6 ] = true; }
    if( VIS72_TESTDIB_ICL_R_12R     == ( VIS72_TESTDIB_ICL_R_12R    & res ) ) { indexMask[ 7 ] = true; }
    if( VIS72_TESTDIB_ICL_R_2R5     == ( VIS72_TESTDIB_ICL_R_2R5    & res ) ) { indexMask[ 8 ] = true; }
    if( VIS72_TESTDIB_ICL_R_25R     == ( VIS72_TESTDIB_ICL_R_25R    & res ) ) { indexMask[ 9 ] = true; }

    /* connect capacitor */
    if( VIS72_TESTDIB_ICL_C_100uF   == ( VIS72_TESTDIB_ICL_C_100uF  & cap ) ) { indexMask[ 10 ] = true; }
    if( VIS72_TESTDIB_ICL_C_1uF     == ( VIS72_TESTDIB_ICL_C_1uF    & cap ) ) { indexMask[ 11 ] = true; }
    if( VIS72_TESTDIB_ICL_C_100nF   == ( VIS72_TESTDIB_ICL_C_100nF  & cap ) ) { indexMask[ 12 ] = true; }

    /* enable bits*/
    enable_cbits( indexMask );

    /*clear mask*/
    indexMask = false;

    /* connect dut to Load*/
    if( VIS72_TESTDIB_Channel_Select_ICL_None != chan )
    {
        indexMask[ 13 ] = true;
    }

    /* enable bits*/
    enable_cbits( indexMask );
}

/**
 * Connecting DMM to ICL. mode options
 * <BR>-    VIS72_TESTDIB_DMM_ICL_None      - do not connect the DMM
 * <BR>-    VIS72_TESTDIB_DMM_ICL_4_Wire_Resistance - resistance measuring with DMM
 * <BR>-    VIS72_TESTDIB_DMM_ICL_DCVoltage_Meas    - voltage measuring with DMM
 * <BR>-    VIS72_TESTDIB_DMM_ICL_Low_Resistance_Meas - voltage measuring for measuring resistance with external PS
 *
 * @param chan make a selection of a single channel
 * @param mode measurementmode (voltage/resistance/resistance with external PS )
 * @return pass/fail
 */
bool LoadBoardSupport::connect_DMM_to_Icl( const VIS72_TESTDIB_Channel_Select_ICL chan,
                        const VIS72_TESTDIB_ICL_Resistor res,
                        const VIS72_TESTDIB_DMM_ICL_Measurement_Mode mode )
{
    BoolS1D indexMask( 128, false);
    bool succes = true;
    /*disconnect DMM*/
    disable_cbits( dmmSDUCBITPINS );

    /*Connect the DMM to the specific channel */
    switch( chan )
    {
        case VIS72_TESTDIB_Channel_Select_ICL_0_8_16_24_32_40_48_56_64 : {  indexMask[ 126 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_ICL_1_9_17_25_33_41_49_57_65 : {  indexMask[ 123 ] = true;
                                                                            indexMask[ 126 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_ICL_2_10_18_26_34_42_50_58_66: {  indexMask[ 124 ] = true;
                                                                            indexMask[ 126 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_ICL_3_11_19_27_35_43_51_59_67: {  indexMask[ 123 ] = true;
                                                                            indexMask[ 124 ] = true;
                                                                            indexMask[ 126 ] = true; break; }
        case VIS72_TESTDIB_Channel_Select_ICL_4_12_20_28_36_44_52_60_68: {  indexMask[ 125 ] = true;
                                                                            indexMask[ 126 ] = true; break; }
        case VIS72_TESTDIB_Channel_Select_ICL_5_13_21_29_37_45_53_61_69: {  indexMask[ 123 ] = true;
                                                                            indexMask[ 125 ] = true;
                                                                            indexMask[ 126 ] = true; break; }
        case VIS72_TESTDIB_Channel_Select_ICL_6_14_22_30_38_46_54_62_70: {  indexMask[ 124 ] = true;
                                                                            indexMask[ 125 ] = true;
                                                                            indexMask[ 126 ] = true; break; }
        case VIS72_TESTDIB_Channel_Select_ICL_7_15_23_31_39_47_55_63_71: {  indexMask[ 123 ] = true;
                                                                            indexMask[ 124 ] = true;
                                                                            indexMask[ 125 ] = true;
                                                                            indexMask[ 126 ] = true; break; }
        default: succes = false; disable_cbits( allSDUCBITPINS ); break;
    }

    enable_cbits( indexMask );
    /*clear mask*/
    indexMask = false;

    /* connect the DMM terminals to the right  connection on the board */
    switch( mode )
    {
        case VIS72_TESTDIB_DMM_ICL_FORCE_TO_FORCE:
        {
            // special case for when the force of the DPS must be switched to the force of the DMM,
            // this is similar to the 4-wire measurement except that the loads may not be disconnect!
            
            /* now connect the HIS/LOS of the load to the LOS/HIS of DMM, and connect HIF/LOF of DMM to HIF load (LOF load is not present,
            but LOF DMM and LOF Load should be connected to GND */
            indexMask[ 2 ] = true;
            /* connect the DMM_LOF_EXT to the ground of the board (ICL resistors also have one side to the ground )*/
            indexMask[ 3 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_ICL_4_Wire_Resistance:
        {
            /* when doing a 4 wire resistance measurement, the DPS channels must be disconnected from the load
            otherwise DPS and DMM are driving against each other */
            disable_cbits( allLoadsExceptGang );
            /* now connect the HIS/LOS of the load to the LOS/HIS of DMM, and connect HIF/LOF of DMM to HIF load (LOF load is not present,
            but LOF DMM and LOF Load should be connected to GND */
            indexMask[ 2 ] = true;
            /* connect the DMM_LOF_EXT to the ground of the board (ICL resistors also have one side to the ground )*/
            indexMask[ 3 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_ICL_DCVoltage_Meas:
        {
            /* only connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            indexMask[ 4 ] = true;
            /* connect the DMM_LOF_EXT to the ground of the board (ICL resistors also have one side to the ground )*/
            break;
        }
        case VIS72_TESTDIB_DMM_ICL_Low_Resistance_Meas:
        {
            /* connect the DMM_MI_Ext to the HIF of the load */
            indexMask[ 1 ] = true;
            /*connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            indexMask[ 4 ] = true;
            /* connect the DMM_LOF_EXT to the ground of the board (ICL resistors also have one side to the ground )*/
            indexMask[ 3 ] = true;
            break;
        }
        default:
        {
            /*disconnect all pins, not a valid selection is made */
            disable_cbits( allSDUCBITPINS );
            succes = false;
            break;
        }
    }

    enable_cbits( indexMask );

    /* clear masker */
    indexMask = false;

    /* now connect load when doing a resistance measurement*/
    if( VIS72_TESTDIB_DMM_ICL_DCVoltage_Meas != mode )
    {
        switch( res )
        {
            case VIS72_TESTDIB_ICL_R_0R:        { indexMask[ 5 ] = true; break; }
            case VIS72_TESTDIB_ICL_R_800R:      { indexMask[ 6 ] = true; break; }
            case VIS72_TESTDIB_ICL_R_12R:       { indexMask[ 7 ] = true; break; }
            case VIS72_TESTDIB_ICL_R_2R5:       { indexMask[ 8 ] = true; break; }
            case VIS72_TESTDIB_ICL_R_25R:       { indexMask[ 9 ] = true; break; }
        }
        enable_cbits( indexMask );
    }

    return succes;
}


/**
 * Connecting DMM to PCL. mode options
 * <BR>-    VIS72_TESTDIB_DMM_PCL_None      - do not connect the DMM
 * <BR>-    VIS72_TESTDIB_DMM_PCL_4_Wire_Resistance - resistance measuring with DMM
 * <BR>-    VIS72_TESTDIB_DMM_PCL_DCVoltage_Meas    - voltage measuring with DMM
 * <BR>-    VIS72_TESTDIB_DMM_PCL_Low_Resistance_Meas - voltage measuring for measuring resistance with external PS
 *
 * @param res select a single resistor
 * @param mode measurementmode (voltage/resistance/resistance with external PS )
 * @return pass/fail
 */
bool LoadBoardSupport::connect_DMM_to_Pcl( const VIS72_TESTDIB_PCL_Resistor res,
                      const VIS72_TESTDIB_DMM_PCL_Measurement_Mode mode )
{
    bool succes = true;


    BoolS1D indexMask( 128, false);
    /*disconnect DMM*/
    disable_cbits( dmmSDUCBITPINS );

    /*connect the board-connections to the right terminals of the DMM */
    switch( mode )
    {
        case VIS72_TESTDIB_DMM_PCL_4_Wire_Resistance :
        {
            /* when doing a 4 wire resistance measurement, the DPS channels must be disconnected from the load */
            disable_cbits( allLoadsExceptGang );
            /* now connect the HIS/LOS of the load to the LOS/HIS of DMM, and connect HIF/LOF of DMM to HIF load */
            indexMask[ 2 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_PCL_DCVoltage_Meas :
        {
            /* only connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            indexMask[ 4 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_PCL_Low_Resistance_Meas :
        {
            /* connect the DMM_MI_Ext to the HIF of the load */
            indexMask[ 1 ] = true;

            /*connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            indexMask[ 4 ] = true;
            break;
        }
        default:
        {
            /*disconnect all pins, not a valid selection is made */
            disable_cbits( allSDUCBITPINS );
            succes = false;
            break;
        }
    }
    /* connect the relays and switches to the DMM */
    indexMask[ 52 ] = true;

    enable_cbits( indexMask );

    /*clear mask*/
    indexMask = false;

    switch( res )
    {
        case VIS72_TESTDIB_PCL_R_0R25   :   indexMask[ 32 ] = true; break;
        case VIS72_TESTDIB_PCL_R_0R5    :   indexMask[ 33 ] = true; break;
        case VIS72_TESTDIB_PCL_R_1R     :   indexMask[ 34 ] = true; break;
        case VIS72_TESTDIB_PCL_R_2R     :   indexMask[ 35 ] = true; break;
        case VIS72_TESTDIB_PCL_R_4R     :   indexMask[ 36 ] = true; break;
        case VIS72_TESTDIB_PCL_R_8R     :   indexMask[ 37 ] = true; break;
        case VIS72_TESTDIB_PCL_R_16R    :   indexMask[ 38 ] = true; break;
        case VIS72_TESTDIB_PCL_R_40R    :   indexMask[ 39 ] = true; break;
        case VIS72_TESTDIB_PCL_R_20R    :   indexMask[ 40 ] = true; break;
        case VIS72_TESTDIB_PCL_R_10R    :   indexMask[ 41 ] = true; break;
        case VIS72_TESTDIB_PCL_R_12R5   :   indexMask[ 42 ] = true; break;
        case VIS72_TESTDIB_PCL_R_6R25   :   indexMask[ 43 ] = true; break;
        case VIS72_TESTDIB_PCL_R_3R125  :   indexMask[ 44 ] = true; break;
        case VIS72_TESTDIB_PCL_R_2R5    :   indexMask[ 45 ] = true; break;
        case VIS72_TESTDIB_PCL_R_1R25   :   indexMask[ 46 ] = true; break;
        case VIS72_TESTDIB_PCL_R_0R625  :   indexMask[ 47 ] = true; break;
        default: succes = false; break;
    }
    enable_cbits( indexMask );

    return succes;
}

/**
 * Connecting external powersupply to PCL PowerSupply options
 * <BR>- VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_None
 * <BR>- VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoGND_LOFtoLoad
 * <BR>- VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoLoad_LOFtoGND
 *
 * @param mode connection-mode of external powersupply
 * @return pass/fail
 */
bool LoadBoardSupport::connect_PowerSupply_to_Pcl( const VIS72_TESTDIB_POWERSUPPLY_PCL_Mode mode )
{
    bool succes = true;
    BoolS1D indexMask( 128, false);

    disable_cbits( breakerPins );

    switch( mode )
    {
        case VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoGND_LOFtoLoad  :
        {
            indexMask[ 53 ] = true;
            break;
        }
        case VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoLoad_LOFtoGND  :
        {
            indexMask[ 54 ] = true;
            break;
        }
        default: succes = false; break;
    }

    enable_cbits( indexMask );

    //close-time of the relais-contacts
    TIME.Wait( RELAY_CLOSE_TIME );
    
    return succes;
}

/**
 * Connect PCL Load
 *
 * @param chan channel select all 8 at once or none
 * @param res select the load resistor (can be ored together )
 */
bool LoadBoardSupport::connect_PCL_Load(    const VIS72_TESTDIB_Channel_Select_PCL chan,
                                        const VIS72_TESTDIB_PCL_Resistor res )
{
    BoolS1D indexMask( 128, false);

    bool succes = true;
    
    connect_Breaker( false );
    /* disconnect all other loads */
    disable_cbits( allLoadsExceptGang );
    disable_cbits( allCapacitors );

    /* connect resistor */
    if( VIS72_TESTDIB_PCL_R_0R      == ( VIS72_TESTDIB_PCL_R_0R     & res ) )   indexMask[ 15 ] = true;
    if( VIS72_TESTDIB_PCL_R_0R25    == ( VIS72_TESTDIB_PCL_R_0R25   & res ) )   indexMask[ 16 ] = true;
    if( VIS72_TESTDIB_PCL_R_0R5     == ( VIS72_TESTDIB_PCL_R_0R5    & res ) )   indexMask[ 17 ] = true;
    if( VIS72_TESTDIB_PCL_R_1R      == ( VIS72_TESTDIB_PCL_R_1R     & res ) )   indexMask[ 18 ] = true;
    if( VIS72_TESTDIB_PCL_R_2R      == ( VIS72_TESTDIB_PCL_R_2R     & res ) )   indexMask[ 19 ] = true;
    if( VIS72_TESTDIB_PCL_R_4R      == ( VIS72_TESTDIB_PCL_R_4R     & res ) )   indexMask[ 20 ] = true;
    if( VIS72_TESTDIB_PCL_R_8R      == ( VIS72_TESTDIB_PCL_R_8R     & res ) )   indexMask[ 21 ] = true;
    if( VIS72_TESTDIB_PCL_R_16R     == ( VIS72_TESTDIB_PCL_R_16R    & res ) )   indexMask[ 22 ] = true;
    if( VIS72_TESTDIB_PCL_R_40R     == ( VIS72_TESTDIB_PCL_R_40R    & res ) )   indexMask[ 23 ] = true;
    if( VIS72_TESTDIB_PCL_R_20R     == ( VIS72_TESTDIB_PCL_R_20R    & res ) )   indexMask[ 24 ] = true;
    if( VIS72_TESTDIB_PCL_R_10R     == ( VIS72_TESTDIB_PCL_R_10R    & res ) )   indexMask[ 25 ] = true;
    if( VIS72_TESTDIB_PCL_R_12R5    == ( VIS72_TESTDIB_PCL_R_12R5   & res ) )   indexMask[ 26 ] = true;
    if( VIS72_TESTDIB_PCL_R_6R25    == ( VIS72_TESTDIB_PCL_R_6R25   & res ) )   indexMask[ 27 ] = true;
    if( VIS72_TESTDIB_PCL_R_3R125   == ( VIS72_TESTDIB_PCL_R_3R125  & res ) )   indexMask[ 28 ] = true;
    if( VIS72_TESTDIB_PCL_R_2R5     == ( VIS72_TESTDIB_PCL_R_2R5    & res ) )   indexMask[ 29 ] = true;
    if( VIS72_TESTDIB_PCL_R_1R25    == ( VIS72_TESTDIB_PCL_R_1R25   & res ) )   indexMask[ 30 ] = true;
    if( VIS72_TESTDIB_PCL_R_0R625   == ( VIS72_TESTDIB_PCL_R_0R625  & res ) )   indexMask[ 31 ] = true;

    /* enable bits*/
    enable_cbits( indexMask );
        /*clear mask*/
    indexMask = false;

    /* connect the channel to test */
    switch( chan )
    {
        case VIS72_TESTDIB_Channel_Select_PCL_None :    { /*do nothing*/; break; }
        case VIS72_TESTDIB_Channel_Select_PCL_0 :       { indexMask[ 48 ] = true; break; }
        case VIS72_TESTDIB_Channel_Select_PCL_1 :       { indexMask[ 49 ] = true; break; }
        case VIS72_TESTDIB_Channel_Select_PCL_8 :       { indexMask[ 50 ] = true; break; }
        case VIS72_TESTDIB_Channel_Select_PCL_9 :       { indexMask[ 51 ] = true; break; }
        case VIS72_TESTDIB_Channel_Select_PCL_All :     { indexMask[ 48 ] = true; 
                                                          indexMask[ 49 ] = true;
                                                          indexMask[ 50 ] = true;
                                                          indexMask[ 51 ] = true; break; }
        default: succes = false; break;
    }

    /* enable bits*/
    enable_cbits( indexMask );
    
    //close-time of the relais-contacts
    TIME.Wait( RELAY_CLOSE_TIME );
    return succes;
}

/**
 * Connecting breaker
 *
 * @param connect true is connect, false is disconnect
 */
void LoadBoardSupport::connect_Breaker( bool connect )
{
    if( connect )
    {
        set_cbit( 56 );
    }
    else
    {
        clear_cbit( 56 );
    }
}

/**
 * Connecting MI Load
 *
 * @param chan select one of the 16 channels
 * @param res select the resistors (can be ored together )
 * @param cap select the capacitor (can be ored together )
 * @return pass/fail
 */
bool LoadBoardSupport::connect_MI_Load( const VIS72_TESTDIB_Channel_Select_MI chan,
                        const VIS72_TESTDIB_MI_Resistor res,
                        const VIS72_TESTDIB_MI_Capacitor cap,
                        const bool with_disconnect_loads_before_connect )
{
    bool succes = true;
    BoolS1D indexMask( 128, false);

    if( with_disconnect_loads_before_connect)
    {
        disable_cbits( allLoadsExceptGang );
        disable_cbits( allCapacitors );
    }

    switch( chan )
    {
        case VIS72_TESTDIB_Channel_Select_MI_None:  {   disable_cbits( allLoadsExceptGang ); break; }
        case VIS72_TESTDIB_Channel_Select_MI_0:     {   indexMask[ 81 ] = true; break;    }
        case VIS72_TESTDIB_Channel_Select_MI_1:     {   indexMask[ 77 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_2:     {   indexMask[ 78 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_3:     {   indexMask[ 77 ] = true;
                                                        indexMask[ 78 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_4:     {   indexMask[ 79 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_5:     {   indexMask[ 77 ] = true;
                                                        indexMask[ 79 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_6:     {   indexMask[ 78 ] = true;
                                                        indexMask[ 79 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_7:     {   indexMask[ 77 ] = true;
                                                        indexMask[ 78 ] = true;
                                                        indexMask[ 79 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_8:     {   indexMask[ 80 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_9:     {   indexMask[ 80 ] = true;
                                                        indexMask[ 77 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_10:    {   indexMask[ 80 ] = true;
                                                        indexMask[ 78 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_11:    {   indexMask[ 77 ] = true;
                                                        indexMask[ 78 ] = true;
                                                        indexMask[ 80 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_12:    {   indexMask[ 79 ] = true;
                                                        indexMask[ 80 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_13:    {   indexMask[ 77 ] = true;
                                                        indexMask[ 79 ] = true;
                                                        indexMask[ 80 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_14:    {   indexMask[ 78 ] = true;
                                                        indexMask[ 79 ] = true;
                                                        indexMask[ 80 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        case VIS72_TESTDIB_Channel_Select_MI_15:    {   indexMask[ 77 ] = true;
                                                        indexMask[ 78 ] = true;
                                                        indexMask[ 79 ] = true;
                                                        indexMask[ 80 ] = true;
                                                        indexMask[ 81 ] = true; break;  }
        default:                                    { 
                                                        succes = false; 
                                                        disable_cbits( allLoadsExceptGang );                                 
                                                        break;      }
    }

    enable_cbits( indexMask );
    /*clear mask*/
    indexMask = false;


    /* connect resistor */
    if( VIS72_TESTDIB_MI_R_0R       == ( VIS72_TESTDIB_MI_R_0R          & res ) ) { indexMask[ 57 ] = true; }
    if( VIS72_TESTDIB_MI_R_800R     == ( VIS72_TESTDIB_MI_R_800R        & res ) ) { indexMask[ 58 ] = true; }
    if( VIS72_TESTDIB_MI_R_400R     == ( VIS72_TESTDIB_MI_R_400R        & res ) ) { indexMask[ 59 ] = true; }
    if( VIS72_TESTDIB_MI_R_200R     == ( VIS72_TESTDIB_MI_R_200R        & res ) ) { indexMask[ 60 ] = true; }
    if( VIS72_TESTDIB_MI_R_100R_10W == ( VIS72_TESTDIB_MI_R_100R_10W    & res ) ) { indexMask[ 61 ] = true; }
    if( VIS72_TESTDIB_MI_R_50R      == ( VIS72_TESTDIB_MI_R_50R         & res ) ) { indexMask[ 62 ] = true; }
    if( VIS72_TESTDIB_MI_R_100R     == ( VIS72_TESTDIB_MI_R_100R        & res ) ) { indexMask[ 63 ] = true; }
    if( VIS72_TESTDIB_MI_R_25R      == ( VIS72_TESTDIB_MI_R_25R         & res ) ) { indexMask[ 64 ] = true; }
    if( VIS72_TESTDIB_MI_R_12R5     == ( VIS72_TESTDIB_MI_R_12R5        & res ) ) { indexMask[ 65 ] = true; }
    if( VIS72_TESTDIB_MI_R_6R2      == ( VIS72_TESTDIB_MI_R_6R2         & res ) ) { indexMask[ 66 ] = true; }
    if( VIS72_TESTDIB_MI_R_8K2      == ( VIS72_TESTDIB_MI_R_8K2         & res ) ) { indexMask[ 67 ] = true; }
    if( VIS72_TESTDIB_MI_R_1K       == ( VIS72_TESTDIB_MI_R_1K          & res ) ) { indexMask[ 68 ] = true; }
    if( VIS72_TESTDIB_MI_R_82K      == ( VIS72_TESTDIB_MI_R_82K         & res ) ) { indexMask[ 69 ] = true; }
    if( VIS72_TESTDIB_MI_R_10K      == ( VIS72_TESTDIB_MI_R_10K         & res ) ) { indexMask[ 70 ] = true; }
    if( VIS72_TESTDIB_MI_R_820K     == ( VIS72_TESTDIB_MI_R_820K        & res ) ) { indexMask[ 71 ] = true; }
    if( VIS72_TESTDIB_MI_R_100K     == ( VIS72_TESTDIB_MI_R_100K        & res ) ) { indexMask[ 72 ] = true; }
    if( VIS72_TESTDIB_MI_R_3M9      == ( VIS72_TESTDIB_MI_R_3M9         & res ) ) { indexMask[ 73 ] = true; }
    if( VIS72_TESTDIB_MI_R_500K     == ( VIS72_TESTDIB_MI_R_500K        & res ) ) { indexMask[ 74 ] = true; }

    /* connect capacitor */
    if( VIS72_TESTDIB_MI_C_10n      == ( VIS72_TESTDIB_MI_C_10n         & cap ) ) { indexMask[ 14 ] = true; }
    if( VIS72_TESTDIB_MI_C_100n     == ( VIS72_TESTDIB_MI_C_100n        & cap ) ) { indexMask[ 122 ] = true; }

    enable_cbits( indexMask );

    return succes;
}

/**
 * Connecting DMM to MI. mode options
 * <BR>-    VIS72_TESTDIB_DMM_MI_None       - do not connect the DMM
 * <BR>-    VIS72_TESTDIB_DMM_MI_4_Wire_Resistance  - resistance measuring with DMM
 * <BR>-    VIS72_TESTDIB_DMM_MI_DCVoltage_Meas - voltage measuring with DMM
 * <BR>-    VIS72_TESTDIB_DMM_MI_Low_Resistance_Meas - voltage measuring for measuring resistance with external PS
 *
 * @param res select a single resistor
 * @param mode measurementmode (voltage/resistance/resistance with external PS )
 * @return pass/fail
 */
bool LoadBoardSupport::connect_DMM_to_MI(  const VIS72_TESTDIB_MI_Resistor res,
                     const VIS72_TESTDIB_DMM_MI_Measurement_Mode mode )
{
    bool succes = true;
    BoolS1D indexMask( 128, false);
    /* disconnect dmm from other loads */
    disable_cbits( dmmSDUCBITPINS );

    /* connect DMM to load */
    indexMask[ 75 ] = true;

    switch( mode )
    {
        case VIS72_TESTDIB_DMM_MI_4_Wire_Resistance:
        {
            /*disconnect all loads */
            disable_cbits( allLoadsExceptGang );
            /* WAIT */

            /* now connect the HIS/LOS of the load to the LOS/HIS of DMM, and connect HIF/LOF of DMM to HIF/LOF(GND) of load */
            indexMask[ 2 ] = true;
            /* connect the DMM_LOF_EXT to the ground of the board (ICL resistors also have one side to the ground )*/
            indexMask[ 3 ] = true;

            break;
        }
        case VIS72_TESTDIB_DMM_MI_DCVoltage_Meas:
        {

            /* only connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            indexMask[ 4 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_MI_DCVoltage_Meas_LOS_Measurement:
        {
            //special measurement whereby the DMM measures the voltage between the HIS and the ground of the hawk-testdib.
            //this is to verify the right functionality of the LOS-test whereby the LOS is raised by an external PS.
            //to check if the HIS is also going upwards the voltage needs to be measured.
            /* only connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            /* now connect the HIS/LOS of the load to the LOS/HIS of DMM, and connect HIF/LOF of DMM to HIF/LOF(GND) of load */
            indexMask[ 2 ] = true;
            /* connect the DMM_LOF_EXT to the ground of the board (ICL resistors also have one side to the ground )*/
            indexMask[ 3 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_MI_Low_Resistance_Meas:
        {
            /*disconnect all loads */
            disable_cbits( allLoadsExceptGang );
            /* connect the DMM_MI_Ext to the HIF of the load */
            indexMask[ 1 ] = true;
            /* connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            indexMask[ 4 ] = true;
            /* connect the DMM_LOF_EXT to the ground of the board (ICL resistors also have one side to the ground )*/
            indexMask[ 3 ] = true;
            break;
        }

        default: succes = false; disable_cbits( allSDUCBITPINS );
    }

    enable_cbits( indexMask );
    /*clear mask*/
    indexMask = false;


    if(( VIS72_TESTDIB_DMM_MI_4_Wire_Resistance == mode ) || ( VIS72_TESTDIB_DMM_MI_Low_Resistance_Meas == mode ))
    {
        switch( res )
        {
            case VIS72_TESTDIB_MI_R_None:   disable_cbits( allLoadsExceptGang ); break;
            case VIS72_TESTDIB_MI_R_0R:         indexMask[ 57 ] = true;  break;
            case VIS72_TESTDIB_MI_R_800R:       indexMask[ 58 ] = true;  break;
            case VIS72_TESTDIB_MI_R_400R:       indexMask[ 59 ] = true;  break;
            case VIS72_TESTDIB_MI_R_200R:       indexMask[ 60 ] = true;  break;
            case VIS72_TESTDIB_MI_R_100R_10W:   indexMask[ 61 ] = true;  break;
            case VIS72_TESTDIB_MI_R_50R:        indexMask[ 62 ] = true;  break;
            case VIS72_TESTDIB_MI_R_100R:       indexMask[ 63 ] = true;  break;
            case VIS72_TESTDIB_MI_R_25R:        indexMask[ 64 ] = true;  break;
            case VIS72_TESTDIB_MI_R_12R5:       indexMask[ 65 ] = true;  break;
            case VIS72_TESTDIB_MI_R_6R2:        indexMask[ 66 ] = true;  break;
            case VIS72_TESTDIB_MI_R_8K2:        indexMask[ 67 ] = true;  break;
            case VIS72_TESTDIB_MI_R_1K:         indexMask[ 68 ] = true;  break;
            case VIS72_TESTDIB_MI_R_82K:        indexMask[ 69 ] = true;  break;
            case VIS72_TESTDIB_MI_R_10K:        indexMask[ 70 ] = true;  break;
            case VIS72_TESTDIB_MI_R_820K:       indexMask[ 71 ] = true;  break;
            case VIS72_TESTDIB_MI_R_100K:       indexMask[ 72 ] = true;  break;
            case VIS72_TESTDIB_MI_R_3M9:        indexMask[ 73 ] = true;  break;
            case VIS72_TESTDIB_MI_R_500K:       indexMask[ 74 ] = true;  break;
            default: succes = false; disable_cbits( allSDUCBITPINS ); break;
        }
    }

    enable_cbits( indexMask );

    return succes;
}

/**
 * calculate the resistorValue
 * @param res select a single resistor
 * @return value of resistor
 */
void LoadBoardSupport::retrievePclResValue( const VIS72_TESTDIB_PCL_Resistor res, resistorStruct &x )
{
    switch( res )
    {
        case VIS72_TESTDIB_PCL_R_None:       {   x.resistorValue = NONE;        x.current = NONE;   break; }
        case VIS72_TESTDIB_PCL_R_0R:         {   x.resistorValue = 0.0;         x.current = 4.0;    break; }
        case VIS72_TESTDIB_PCL_R_0R25:       {   x.resistorValue = 0.25;        x.current = 4.0;    break; }
        case VIS72_TESTDIB_PCL_R_0R5:        {   x.resistorValue = 0.5;         x.current = 4.0;    break; }
        case VIS72_TESTDIB_PCL_R_1R:         {   x.resistorValue = 1.0;         x.current = 1.0;    break; }
        case VIS72_TESTDIB_PCL_R_2R:         {   x.resistorValue = 2.0;         x.current = 1.0;    break; }
        case VIS72_TESTDIB_PCL_R_4R:         {   x.resistorValue = 4.0;         x.current = 1.0;    break; }
        case VIS72_TESTDIB_PCL_R_8R:         {   x.resistorValue = 8.0;         x.current = 1.0;    break; }
        case VIS72_TESTDIB_PCL_R_16R:        {   x.resistorValue = 16.0;        x.current = 1.0;    break; }
        case VIS72_TESTDIB_PCL_R_40R:        {   x.resistorValue = 40.0;        x.current = 0.2;    break; }
        case VIS72_TESTDIB_PCL_R_20R:        {   x.resistorValue = 20.0;        x.current = 0.4;    break; }
        case VIS72_TESTDIB_PCL_R_10R:        {   x.resistorValue = 10.0;        x.current = 0.8;    break; }
        case VIS72_TESTDIB_PCL_R_12R5:       {   x.resistorValue = 12.5;        x.current = 0.2;    break; }
        case VIS72_TESTDIB_PCL_R_6R25:       {   x.resistorValue = 6.25;        x.current = 0.4;    break; }
        case VIS72_TESTDIB_PCL_R_3R125:      {   x.resistorValue = 3.125;       x.current = 0.8;    break; }
        case VIS72_TESTDIB_PCL_R_2R5:        {   x.resistorValue = 2.5;         x.current = 1.0;    break; }
        case VIS72_TESTDIB_PCL_R_1R25:       {   x.resistorValue = 1.25;        x.current = 2.0;    break; }
        case VIS72_TESTDIB_PCL_R_0R625:      {   x.resistorValue = 0.625;       x.current = 4.0;    break; }
        default: { x.resistorValue = ERROR; break; }
    }
}


/**
 * calculate the resistorValue
 * @param res select a single resistor
 * @return value of resistor
 */
void LoadBoardSupport::retrieveMiResValue( const VIS72_TESTDIB_MI_Resistor res, resistorStruct &x )
{
    switch( res )
    {
        case VIS72_TESTDIB_MI_R_None:           {   x.resistorValue = NONE;     x.current = NONE;   break; }
        case VIS72_TESTDIB_MI_R_0R:             {   x.resistorValue = 0.0;      x.current = 0.4;    break; }
        case VIS72_TESTDIB_MI_R_800R:           {   x.resistorValue = 800.0;    x.current = 0.025;  break; }
        case VIS72_TESTDIB_MI_R_400R:           {   x.resistorValue = 400.0;    x.current = 0.05;   break; }
        case VIS72_TESTDIB_MI_R_200R:           {   x.resistorValue = 200.0;    x.current = 0.1;    break; }
        case VIS72_TESTDIB_MI_R_100R_10W:       {   x.resistorValue = 100.0;    x.current = 0.2;    break; }
        case VIS72_TESTDIB_MI_R_50R:            {   x.resistorValue = 50.0;     x.current = 0.4;    break; }
        case VIS72_TESTDIB_MI_R_100R:           {   x.resistorValue = 100.0;    x.current = 0.025;  break; }
        case VIS72_TESTDIB_MI_R_25R:            {   x.resistorValue = 25.0;     x.current = 0.1;    break; }
        case VIS72_TESTDIB_MI_R_12R5:           {   x.resistorValue = 12.5;     x.current = 0.2;    break; }
        case VIS72_TESTDIB_MI_R_6R2:            {   x.resistorValue = 6.2;      x.current = 0.4;    break; }
        case VIS72_TESTDIB_MI_R_8K2:            {   x.resistorValue = 8.2e3;    x.current = 2.5e-3; break; }
        case VIS72_TESTDIB_MI_R_1K:             {   x.resistorValue = 1.0e3;    x.current = 2.5e-3; break; }
        case VIS72_TESTDIB_MI_R_82K:            {   x.resistorValue = 82.0e3;   x.current = 250e-6; break; }
        case VIS72_TESTDIB_MI_R_10K:            {   x.resistorValue = 10.0e3;   x.current = 250e-6; break; }
        case VIS72_TESTDIB_MI_R_820K:           {   x.resistorValue = 820.0e3;  x.current = 25e-6;  break; }
        case VIS72_TESTDIB_MI_R_100K:           {   x.resistorValue = 100.0e3;  x.current = 25e-6;  break; }
        case VIS72_TESTDIB_MI_R_3M9:            {   x.resistorValue = 3.9e6;    x.current = 5e-6;   break; }
        case VIS72_TESTDIB_MI_R_500K:           {   x.resistorValue = 500.0e3;  x.current = 5e-6;   break; }
        default: { x.resistorValue = ERROR; x.current = ERROR; break; }
    }
}


/**
 * calculate the resistorValue
 * @param res select a single resistor
 * @return value of resistor
 */
double LoadBoardSupport::retrieveIclResValue( const VIS72_TESTDIB_ICL_Resistor res, resistorStruct &x )
{
    double resistorValue = 0;

    switch( res )
    {
        case VIS72_TESTDIB_ICL_R_None:      {   x.resistorValue = NONE;   x.current = NONE;     break; }
        case VIS72_TESTDIB_ICL_R_0R:        {   x.resistorValue = 0.0;    x.current = 1.0;      break; }
        case VIS72_TESTDIB_ICL_R_800R:      {   x.resistorValue = 800.0;  x.current = 0.025;    break; } // 0.158 ampere ( 4x 200R series 5Watt)
        case VIS72_TESTDIB_ICL_R_12R:       {   x.resistorValue = 12.0;   x.current = 0.5;      break; } //0.7 ampere 10R + 2R 0.7^2*10=5W
        case VIS72_TESTDIB_ICL_R_2R5:       {   x.resistorValue = 2.5;    x.current = 1.0;      break; } //1.414 ampere 2.5R  (5R//5R =2*5W )
        case VIS72_TESTDIB_ICL_R_25R:       {   x.resistorValue = 25.0;   x.current = 0.1;      break; } //0.13 ampere  0.25Watt 15Ohm
        default: { resistorValue = ERROR; break; }
    }
    return resistorValue;
}

/**
 * calculate the resistorValue
 * @param cap select a single capacitor
 * @return value of capacitor
 */
double LoadBoardSupport::retrieveGangCapValue( const VIS72_TESTDIB_Gang_Capacitor cap )
{
    double value = 0;
    switch( cap )
    {
        case VIS72_TESTDIB_Gang_C_None:     { value = 10e-20; break; }       
        case VIS72_TESTDIB_Gang_C_1nF:      { value = 1e-9; break; }      
        case VIS72_TESTDIB_Gang_C_10nF:     { value = 10e-9; break; }      
        case VIS72_TESTDIB_Gang_C_100nF:    { value = 100e-9; break; }      
        case VIS72_TESTDIB_Gang_C_1uF:      { value = 1e-6; break; }      
        case VIS72_TESTDIB_Gang_C_10uF:     { value = 10e-6; break; }      
        case VIS72_TESTDIB_Gang_C_100uF:    { value = 100e-6; break; }      
        case VIS72_TESTDIB_Gang_C_330uF:    { value = 330e-6; break; }      
        case VIS72_TESTDIB_Gang_C_470uF:    { value = 470e-6; break; }     
        case VIS72_TESTDIB_Gang_C_820uF_DNF:{ value = 820e-6; break; }  
        case VIS72_TESTDIB_Gang_C_1640uF_DNF: { value = 1640e-6; break; }
        default: {std::cout << "not a valid option given" << std::endl; break;}
    }
    return value;
}
            
/**
 * calculate the resistorValue
 * @param res select a single resistor
 * @param var module variant
 * @return value of resistor
 */
void LoadBoardSupport::retrieveGangResValue( const VIS72_TESTDIB_Module_Variant var,
                                        const VIS72_TESTDIB_Gang_Resistor res,
                                        resistorStruct &x )
{
    //bool succes = true;
    
    switch( var )
    {
        case VIS72_TESTDIB_Module_1:
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_None:       {   x.resistorValue = NONE;     x.current = NONE;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R:         {   x.resistorValue = 0.0;      x.current = 16.0;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_2R5:        {   x.resistorValue = 2.5;      x.current = 1.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R:         {   x.resistorValue = 1.0;      x.current = 2.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R625:      {   x.resistorValue = 0.625;    x.current = 4.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R3125:     {   x.resistorValue = 0.3125;   x.current = 8.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R156:      {   x.resistorValue = 0.156;    x.current = 16.0;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R077:      {   x.resistorValue = 0.077;    x.current = 16.0;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R:        {   x.resistorValue = 12.0;     x.current = 0.1;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_6R:         {   x.resistorValue = 6.0;      x.current = 0.2;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_3R:         {   x.resistorValue = 3.0;      x.current = 0.4;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5:        {   x.resistorValue = 1.5;      x.current = 0.8;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R75:       {   x.resistorValue = 0.75;     x.current = 1.6;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_DNP:        {   x.resistorValue = DNP;      x.current = DNP;        break; }
                default: { x.resistorValue = ERROR; break; }
            }
        break;
        }
        case VIS72_TESTDIB_Module_2:
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_None:       {   x.resistorValue = NONE;     x.current = NONE;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R:         {   x.resistorValue = 0.0;      x.current = 8.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_12R:        {   x.resistorValue = 12.0;     x.current = 0.5;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88:       {   x.resistorValue = 5.88;     x.current = 1.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R03:       {   x.resistorValue = 3.03;     x.current = 2.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_1R49:       {   x.resistorValue = 1.49;     x.current = 4.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R757:      {   x.resistorValue = 0.757;    x.current = 8.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R375:      {   x.resistorValue = 0.375;    x.current = 8.0;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R:        {   x.resistorValue = 60.0;     x.current = 0.05;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_30R:        {   x.resistorValue = 30.0;     x.current = 0.1;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_15R:        {   x.resistorValue = 15.0;     x.current = 0.2;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_7R5:        {   x.resistorValue = 7.5;      x.current = 0.4;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R75:       {   x.resistorValue = 3.75;     x.current = 0.8;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_DNP:        {   x.resistorValue = DNP;      x.current = DNP;        break; }
                default: { x.resistorValue = ERROR; break; }
            }
        break;
        }
        case VIS72_TESTDIB_Module_3:
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_None:       {   x.resistorValue = NONE;     x.current = NONE;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_0R:         {   x.resistorValue = 0.0;      x.current = 0.4;        break;  }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_800R:       {   x.resistorValue = 800.0;    x.current = 0.025;      break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R:       {   x.resistorValue = 400.0;    x.current = 0.05;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_200R:       {   x.resistorValue = 200.0;    x.current = 0.1;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_100R:       {   x.resistorValue = 100.0;    x.current = 0.2;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_50R:         {   x.resistorValue = 50.0;      x.current = 0.4;        break;  }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_25R:        {   x.resistorValue = 25.0;     x.current = 0.4;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9:        {   x.resistorValue = 3.9e3;    x.current = 2.5e-3;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_2K:         {   x.resistorValue = 2.0e3;    x.current = 5.0e-3;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_1K:         {   x.resistorValue = 1.0e3;    x.current = 10.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_500R:       {   x.resistorValue = 500.0;    x.current = 20.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_250R:       {   x.resistorValue = 250.0;    x.current = 40.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_DNP:        {   x.resistorValue = DNP;      x.current = DNP;        break;  }
                default: { x.resistorValue = ERROR; break; }
            }
        break;
        }
        case VIS72_TESTDIB_Module_4:
        {
            switch( res )
            {
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_None:        {   x.resistorValue = NONE;     x.current = NONE;       break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_0R:          {   x.resistorValue = 0.0;      x.current = 0.4;        break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A:       {   x.resistorValue = 39.0e3;   x.current = 250.0-6;    break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A:      {   x.resistorValue = 390.0e3;  x.current = 25.0e-6;    break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A:       {   x.resistorValue = 3.9e6;    x.current = 2.5e-6;     break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M:         {   x.resistorValue = 20.0e6;   x.current = 0.5e-6;     break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B:       {   x.resistorValue = 3.9e3;    x.current = 2.5e-3;     break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K:         {   x.resistorValue = 39.0e3;   x.current = 250.0e-6;   break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_B:      {   x.resistorValue = 390.0e3;  x.current = 25.0e-6;    break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95:        {   x.resistorValue = 1.95e6;   x.current = 5.0e-6;     break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_8K2:         {   x.resistorValue = 8.2e3;    x.current = 2.5e-3;     break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_82K:         {   x.resistorValue = 82.0e3;   x.current = 250.0e-6;   break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_820K:        {   x.resistorValue = 820.0e3;  x.current = 25.0e-6;    break; }
               case VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_B:       {   x.resistorValue = 3.9e6;    x.current = 5.0e-6;     break; }
               default: { x.resistorValue = ERROR; break; }
            }
        break;
        }
        case VIS72_TESTDIB_Module_5:
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_None:       {   x.resistorValue = NONE;     x.current = NONE;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_0R:         {   x.resistorValue = 0.0;      x.current = 0.4;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_100R:       {   x.resistorValue = 100.0;    x.current = 0.025;      break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R:        {   x.resistorValue = 50.0;     x.current = 0.05;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_25R:        {   x.resistorValue = 25.0;     x.current = 0.1;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_12R5:       {   x.resistorValue = 12.5;     x.current = 0.2;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_6R14:       {   x.resistorValue = 6.14;     x.current = 0.4;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_3R11:       {   x.resistorValue = 3.11;     x.current = 0.4;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_500R:       {   x.resistorValue = 500.0;    x.current = 2.5e-3;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_250R:       {   x.resistorValue = 250.0;    x.current = 5.0e-3;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_1K4:        {   x.resistorValue = 1.4e3;    x.current = 10.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_624R:       {   x.resistorValue = 624.0;    x.current = 20.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_330R:       {   x.resistorValue = 330.0;    x.current = 40.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_DNP:        {   x.resistorValue = DNP;      x.current = DNP;        break; }
                default: { x.resistorValue = ERROR; break; }
            }
            break;
        }
        case VIS72_TESTDIB_Module_6:
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_None:       {   x.resistorValue = NONE;        x.current = NONE;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_0R:         {   x.resistorValue = 0.0;      x.current = 2.5e-3;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_1K:         {   x.resistorValue = 1.0e3;      x.current = 2.5e-3;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_10K:        {   x.resistorValue = 10.0e3;     x.current = 250.0e-6;   break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_100K:       {   x.resistorValue = 100.0e3;  x.current = 25.0e-6;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_A:     {   x.resistorValue = 500.0e3;  x.current = 5.0e-6;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_510R:       {   x.resistorValue = 510.0;      x.current = 2.5e-3;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_A:       {   x.resistorValue = 5.0e3;      x.current = 250.0e-6;   break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_A:      {   x.resistorValue = 50.0e3;     x.current = 25.0e-6;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_250K:       {   x.resistorValue = 250.0e3;  x.current = 5.0e-6;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_B:       {   x.resistorValue = 5.0e3;      x.current = 250.0e-6;   break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_B:      {   x.resistorValue = 50.0e3;     x.current = 25.0e-6;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_B:     {   x.resistorValue = 500.0e3;  x.current = 2.5e-6;     break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_2M5:        {   x.resistorValue = 2.5e6;      x.current = 0.5e-6;     break; }
                default: { x.resistorValue = ERROR; break; }
            }
        break;
        }
        case VIS72_TESTDIB_Module_7:
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_None:       {   x.resistorValue = NONE;       x.current = NONE;       break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R:         {   x.resistorValue = 0.0;        x.current = 1.6;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_25R:        {   x.resistorValue = 25.0;       x.current = 0.1;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5:       {   x.resistorValue = 12.5;       x.current = 0.2;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_6R22:       {   x.resistorValue = 6.22;       x.current = 0.4;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_3R11:       {   x.resistorValue = 3.11;       x.current = 0.8;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_1R56:       {   x.resistorValue = 1.56;       x.current = 1.6;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R77:       {   x.resistorValue = 0.77;       x.current = 1.6;        break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R:       {   x.resistorValue = 120.0;      x.current = 10.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_60R:        {   x.resistorValue = 60.0;       x.current = 20.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_30R:        {   x.resistorValue = 30.0;       x.current = 40.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_15R:        {   x.resistorValue = 15.0;       x.current = 80.0e-3;    break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_7R8:        {   x.resistorValue = 7.8;        x.current = 160.0e-3;   break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_DNP:        {   x.resistorValue = DNP;        x.current = DNP;        break; }
                default: { x.resistorValue = ERROR; break; }
            }
        break;
        }

        default:
        {
            //succes = false;
        break;
        }
    }
}

bool LoadBoardSupport::connect_MOD_Short( bool connect, const VIS72_TESTDIB_Module_Variant &mod  )
{
    bool succes = true;
 
    switch( mod )
    {
        case VIS72_TESTDIB_Module_1:
        case VIS72_TESTDIB_Module_2:
        case VIS72_TESTDIB_Module_3:
        case VIS72_TESTDIB_Module_4:
        {
            if( connect )
            {
                set_cbit( 92 );
            }
            else
            {
                clear_cbit( 92 );
            }
            break;
        }
        case VIS72_TESTDIB_Module_5:
        case VIS72_TESTDIB_Module_6:
        case VIS72_TESTDIB_Module_7:
        {
            if( connect )
            {
                clear_cbit( 92 );
            }
            else
            {
                set_cbit( 92 );
            }
            break;
        }
        default:
        {
            std::cout << "not a module installed " << std::endl;
            break;
        }
    }
    return succes;
}
    
/**
 * Connect one or all channels to one or more resistors/capacitors
 * when parameter with_disconnect_loads_before_connect is false, channels cannot be modified!
 * and therefore the current connected channels stays connected or disconnected.
 *
 * @param var select the gangmodule variant
 * @param chan select the channels to connect
 * @param res select the resistor which needs to be connected, when resistor is none, then all resistors are disconnected
 * @param cap select the capacitor which needs to be connected, when cap is none, then all the capacitors are disconnected
 * @param with_disconnect_loads_before_connect is default true, and when true disconnects all the loads before connecting a new one,
 * <BR>- only when this parameter is true, another channel can be selected. The channels are not modified when false
 * @param mode measurementmode (voltage/resistance/resistance with external PS )
 * @param keep_capacitor_connected parameter which determines if the capacitors needs to be disconnected or must stay connected
 * @return pass/fail
 */
bool LoadBoardSupport::connect_MOD_Load(    const VIS72_TESTDIB_Module_Variant var,
                        const VIS72_TESTDIB_Channel_Select_Module chan,
                        const VIS72_TESTDIB_Gang_Resistor res,
                        const VIS72_TESTDIB_Gang_Capacitor cap,
                        const bool with_disconnect_loads_before_connect,
                        const bool keep_capacitor_connected )
{
    bool succes = true;
    BoolS1D indexMask( 128, false);
    /* disconnect dmm from other loads */
    
    if( with_disconnect_loads_before_connect )
    {
        disable_cbits( allLoadsExceptGang );
        disableAllGangLoadsAndGangCapacitors( var, keep_capacitor_connected );
        disable_cbits( allCapacitors );

        /*clear mask*/
        indexMask = false;

        /* connect channel(s) */
        if( VIS72_TESTDIB_Channel_Select_Mod_None   == (    VIS72_TESTDIB_Channel_Select_Mod_None   & chan ) ) {   ; }
        if( VIS72_TESTDIB_Channel_Select_Mod_0      == (    VIS72_TESTDIB_Channel_Select_Mod_0      & chan ) ) {    indexMask[ 105 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_1      == (    VIS72_TESTDIB_Channel_Select_Mod_1      & chan ) ) {    indexMask[ 106 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_2      == (    VIS72_TESTDIB_Channel_Select_Mod_2      & chan ) ) {    indexMask[ 107 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_3      == (    VIS72_TESTDIB_Channel_Select_Mod_3      & chan ) ) {    indexMask[ 108 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_4      == (    VIS72_TESTDIB_Channel_Select_Mod_4      & chan ) ) {    indexMask[ 109 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_5      == (    VIS72_TESTDIB_Channel_Select_Mod_5      & chan ) ) {    indexMask[ 110 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_6      == (    VIS72_TESTDIB_Channel_Select_Mod_6      & chan ) ) {    indexMask[ 111 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_7      == (    VIS72_TESTDIB_Channel_Select_Mod_7      & chan ) ) {    indexMask[ 112 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_8      == (    VIS72_TESTDIB_Channel_Select_Mod_8      & chan ) ) {    indexMask[ 113 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_9      == (    VIS72_TESTDIB_Channel_Select_Mod_9      & chan ) ) {    indexMask[ 114 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_10     == (    VIS72_TESTDIB_Channel_Select_Mod_10     & chan ) ) {    indexMask[ 115 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_11     == (    VIS72_TESTDIB_Channel_Select_Mod_11     & chan ) ) {    indexMask[ 116 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_12     == (    VIS72_TESTDIB_Channel_Select_Mod_12     & chan ) ) {    indexMask[ 117 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_13     == (    VIS72_TESTDIB_Channel_Select_Mod_13     & chan ) ) {    indexMask[ 118 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_14     == (    VIS72_TESTDIB_Channel_Select_Mod_14     & chan ) ) {    indexMask[ 119 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_15     == (    VIS72_TESTDIB_Channel_Select_Mod_15     & chan ) ) {    indexMask[ 120 ] = true; }
        if( VIS72_TESTDIB_Channel_Select_Mod_All    == (    VIS72_TESTDIB_Channel_Select_Mod_All    & chan ) ) {    indexMask[ 105 ] = true; 
                                                                                                                    indexMask[ 106 ] = true;
                                                                                                                    indexMask[ 107 ] = true; 
                                                                                                                    indexMask[ 108 ] = true;
                                                                                                                    indexMask[ 109 ] = true;
                                                                                                                    indexMask[ 110 ] = true; 
                                                                                                                    indexMask[ 111 ] = true;
                                                                                                                    indexMask[ 112 ] = true;
                                                                                                                    indexMask[ 113 ] = true; 
                                                                                                                    indexMask[ 114 ] = true;
                                                                                                                    indexMask[ 115 ] = true;
                                                                                                                    indexMask[ 116 ] = true; 
                                                                                                                    indexMask[ 117 ] = true;
                                                                                                                    indexMask[ 118 ] = true;
                                                                                                                    indexMask[ 119 ] = true; 
                                                                                                                    indexMask[ 120 ] = true; }                                                                                                                  

        enable_cbits( indexMask );
        indexMask = false;
    }
    
    switch( var )
    {
        case VIS72_TESTDIB_Module_1:
        {
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_None     == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_None            & res ) ) { ; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R       == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R              & res ) ) { indexMask[ 92  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_2R5      == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_2R5             & res ) ) { indexMask[ 93  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R       == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R              & res ) ) { indexMask[ 94  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R625    == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R625           & res ) ) { indexMask[ 95  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R3125   == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R3125          & res ) ) { indexMask[ 96  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R156    == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R156           & res ) ) { indexMask[ 97  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R077    == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R077           & res ) ) { indexMask[ 98  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R      == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R             & res ) ) { indexMask[ 99  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_6R       == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_6R              & res ) ) { indexMask[ 100 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_3R       == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_3R              & res ) ) { indexMask[ 101 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5      == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5             & res ) ) { indexMask[ 102 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R75     == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R75            & res ) ) { indexMask[ 103 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant1_R_DNP      == ( VIS72_TESTDIB_Gang_Resistor_Variant1_R_DNP             & res ) ) { indexMask[ 104 ] = true; }
        break;
        }
        case VIS72_TESTDIB_Module_2:
        {
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_None     == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_None            & res ) ) { ; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R       == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R              & res ) ) { indexMask[ 92  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_12R      == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_12R             & res ) ) { indexMask[ 93  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88     == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88            & res ) ) { indexMask[ 94  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R03     == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R03            & res ) ) { indexMask[ 95  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_1R49     == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_1R49            & res ) ) { indexMask[ 96  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R757    == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R757           & res ) ) { indexMask[ 97  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R375    == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R375           & res ) ) { indexMask[ 98  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R      == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R             & res ) ) { indexMask[ 99  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_30R      == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_30R             & res ) ) { indexMask[ 100 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_15R      == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_15R             & res ) ) { indexMask[ 101 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_7R5      == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_7R5             & res ) ) { indexMask[ 102 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R75     == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R75            & res ) ) { indexMask[ 103 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant2_R_DNP      == ( VIS72_TESTDIB_Gang_Resistor_Variant2_R_DNP             & res ) ) { indexMask[ 104 ] = true; }
        break;
        }
        case VIS72_TESTDIB_Module_3:
        {
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_None     == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_None            & res ) ) { ; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_0R       == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_0R              & res ) ) { indexMask[ 92  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_800R     == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_800R            & res ) ) { indexMask[ 93  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R     == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R            & res ) ) { indexMask[ 94  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_200R     == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_200R            & res ) ) { indexMask[ 95  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_100R     == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_100R            & res ) ) { indexMask[ 96  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_50R      == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_50R             & res ) ) { indexMask[ 97  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_25R      == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_25R             & res ) ) { indexMask[ 98  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9      == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9             & res ) ) { indexMask[ 99  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_2K       == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_2K              & res ) ) { indexMask[ 100 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_1K       == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_1K              & res ) ) { indexMask[ 101 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_500R     == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_500R            & res ) ) { indexMask[ 102 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_250R     == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_250R            & res ) ) { indexMask[ 103 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant3_R_DNP      == ( VIS72_TESTDIB_Gang_Resistor_Variant3_R_DNP             & res ) ) { indexMask[ 104 ] = true; }
        break;
        }
        case VIS72_TESTDIB_Module_4:
        {
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_None         == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_None        & res ) ) { ; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_0R           == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_0R          & res ) ) { indexMask[ 92  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A        == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A       & res ) ) { indexMask[ 93  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A       == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A      & res ) ) { indexMask[ 94  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A        == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A       & res ) ) { indexMask[ 95  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M          == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M         & res ) ) { indexMask[ 96  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B        == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B       & res ) ) { indexMask[ 97  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K          == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K         & res ) ) { indexMask[ 98  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_B       == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_B      & res ) ) { indexMask[ 99  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95         == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95        & res ) ) { indexMask[ 100 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_8K2          == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_8K2         & res ) ) { indexMask[ 101 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_82K          == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_82K         & res ) ) { indexMask[ 102 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_820K         == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_820K        & res ) ) { indexMask[ 103 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_B        == ( VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_B       & res ) ) { indexMask[ 104 ] = true; }
        break;
        }
        case VIS72_TESTDIB_Module_5:
        {
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_None     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_None            & res ) ) { ; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_0R       == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_0R              & res ) ) { indexMask[ 92  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_100R     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_100R            & res ) ) { indexMask[ 93  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R      == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R             & res ) ) { indexMask[ 94  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_25R      == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_25R             & res ) ) { indexMask[ 95  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_12R5     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_12R5            & res ) ) { indexMask[ 96  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_6R14     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_6R14            & res ) ) { indexMask[ 97  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_3R11     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_3R11            & res ) ) { indexMask[ 98  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_500R     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_500R            & res ) ) { indexMask[ 99  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_250R     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_250R            & res ) ) { indexMask[ 100 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_1K4      == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_1K4             & res ) ) { indexMask[ 101 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_624R     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_624R            & res ) ) { indexMask[ 102 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_330R     == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_330R            & res ) ) { indexMask[ 103 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant5_R_DNP      == ( VIS72_TESTDIB_Gang_Resistor_Variant5_R_DNP             & res ) ) { indexMask[ 104 ] = true; }
        break;
        }
        case VIS72_TESTDIB_Module_6:
        {
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_None     == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_None            & res ) ) { ; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_0R       == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_0R              & res ) ) { indexMask[ 92  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_1K       == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_1K              & res ) ) { indexMask[ 93  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_10K      == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_10K             & res ) ) { indexMask[ 94  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_100K     == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_100K            & res ) ) { indexMask[ 95  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_A   == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_A          & res ) ) { indexMask[ 96  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_510R     == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_510R            & res ) ) { indexMask[ 97  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_A     == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_A            & res ) ) { indexMask[ 98  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_A    == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_A           & res ) ) { indexMask[ 99  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_250K     == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_250K            & res ) ) { indexMask[ 100 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_B     == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_B            & res ) ) { indexMask[ 101 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_B    == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_B           & res ) ) { indexMask[ 102 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_B   == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_B          & res ) ) { indexMask[ 103 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant6_R_2M5      == ( VIS72_TESTDIB_Gang_Resistor_Variant6_R_2M5             & res ) ) { indexMask[ 104 ] = true; }
        break;
        }
        case VIS72_TESTDIB_Module_7:
        {
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_None     == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_None            & res ) ) { ; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R       == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R              & res ) ) { indexMask[ 92  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_25R      == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_25R             & res ) ) { indexMask[ 93  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5     == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5            & res ) ) { indexMask[ 94  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_6R22     == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_6R22            & res ) ) { indexMask[ 95  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_3R11     == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_3R11            & res ) ) { indexMask[ 96  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_1R56     == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_1R56            & res ) ) { indexMask[ 97  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R77     == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R77            & res ) ) { indexMask[ 98  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R     == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R            & res ) ) { indexMask[ 99  ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_60R      == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_60R             & res ) ) { indexMask[ 100 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_30R      == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_30R             & res ) ) { indexMask[ 101 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_15R      == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_15R             & res ) ) { indexMask[ 102 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_7R8      == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_7R8             & res ) ) { indexMask[ 103 ] = true; }
            if( VIS72_TESTDIB_Gang_Resistor_Variant7_R_DNP      == ( VIS72_TESTDIB_Gang_Resistor_Variant7_R_DNP             & res ) ) { indexMask[ 104 ] = true; }
        break;
        }
        default:
        {
            succes = false;
        break;
        }
    }
  

    
    /* connect capacitor */
    if( VIS72_TESTDIB_Gang_C_None           == ( VIS72_TESTDIB_Gang_C_None          & cap ) ) { ; }
    if( VIS72_TESTDIB_Gang_C_1nF            == ( VIS72_TESTDIB_Gang_C_1nF           & cap ) ) { indexMask[ 82 ] = true; }
    if( VIS72_TESTDIB_Gang_C_10nF           == ( VIS72_TESTDIB_Gang_C_10nF          & cap ) ) { indexMask[ 83 ] = true; }
    if( VIS72_TESTDIB_Gang_C_100nF          == ( VIS72_TESTDIB_Gang_C_100nF         & cap ) ) { indexMask[ 84 ] = true; }
    if( VIS72_TESTDIB_Gang_C_1uF            == ( VIS72_TESTDIB_Gang_C_1uF           & cap ) ) { indexMask[ 85 ] = true; }
    if( VIS72_TESTDIB_Gang_C_10uF           == ( VIS72_TESTDIB_Gang_C_10uF          & cap ) ) { indexMask[ 86 ] = true; }
    if( VIS72_TESTDIB_Gang_C_100uF          == ( VIS72_TESTDIB_Gang_C_100uF         & cap ) ) { indexMask[ 87 ] = true; }
    if( VIS72_TESTDIB_Gang_C_330uF          == ( VIS72_TESTDIB_Gang_C_330uF         & cap ) ) { indexMask[ 88 ] = true; }
    if( VIS72_TESTDIB_Gang_C_470uF          == ( VIS72_TESTDIB_Gang_C_470uF         & cap ) ) { indexMask[ 89 ] = true; }
    if( VIS72_TESTDIB_Gang_C_820uF_DNF      == ( VIS72_TESTDIB_Gang_C_820uF_DNF     & cap ) ) { indexMask[ 90 ] = true; }
    if( VIS72_TESTDIB_Gang_C_1640uF_DNF     == ( VIS72_TESTDIB_Gang_C_1640uF_DNF    & cap ) ) { indexMask[ 91 ] = true; }

    connectGangCbits( indexMask, var, true );

    indexMask = false;

    if( 0x0 ==  res )
    {
        indexMask[ 92  ]  = true;
        indexMask[ 93  ]  = true;
        indexMask[ 94  ]  = true;
        indexMask[ 95  ]  = true;
        indexMask[ 96  ]  = true;
        indexMask[ 97  ]  = true;
        indexMask[ 98  ]  = true;
        indexMask[ 99  ]  = true;
        indexMask[ 100 ]  = true;
        indexMask[ 101 ]  = true;
        indexMask[ 102 ]  = true;
        indexMask[ 103 ]  = true;
        indexMask[ 104 ]  = true;
        
        connectGangCbits( indexMask, var, false );
        
        indexMask = false;
    }

    return succes;
}

/**
 * Connecting DMM to Module. mode options
 * <BR>-    VIS72_TESTDIB_DMM_MOD_None      - do not connect the DMM
 * <BR>-    VIS72_TESTDIB_DMM_MOD_4_Wire_Resistance - resistance measuring with DMM
 * <BR>-    VIS72_TESTDIB_DMM_MOD_DCVoltage_Meas    - voltage measuring with DMM
 * <BR>-    VIS72_TESTDIB_DMM_MOD_Low_Resistance_Meas - voltage measuring for measuring resistance with external PS
 *
 * @param var select the variant of the hardware-module
 * @param mode measurementmode (voltage/resistance/resistance with external PS )
 * @param res select a single resistor
 * @return pass/fail
 */
bool LoadBoardSupport::connect_DMM_to_Module(   const VIS72_TESTDIB_Module_Variant var,
                            const VIS72_TESTDIB_Gang_Resistor res,
                            const VIS72_TESTDIB_DMM_Mod_Measurement_Mode mode )
{
    bool succes = true;
    BoolS1D indexMask( 128, false);

    if( (VIS72_TESTDIB_DMM_MOD_4_Wire_Resistance == mode ) || ( VIS72_TESTDIB_DMM_MOD_Low_Resistance_Meas == mode ) )
    {
        /* first disconnect all loads */
        disable_cbits( allLoadsExceptGang );
        disableAllGangLoadsAndGangCapacitors( var );
        disable_cbits( allCapacitors );

        if( VIS72_TESTDIB_Module_1 == var )
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_None    :   {   ; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R      :   {   indexMask[ 92   ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_2R5     :   {   indexMask[ 93   ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R      :   {   indexMask[ 94   ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R625   :   {   indexMask[ 95   ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R3125  :   {   indexMask[ 96   ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R156   :   {   indexMask[ 97   ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R077   :   {   indexMask[ 98   ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R     :   {   indexMask[ 99   ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_6R      :   {   indexMask[ 100 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_3R      :   {   indexMask[ 101 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5     :   {   indexMask[ 102 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R75    :   {   indexMask[ 103 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant1_R_DNP     :   {   indexMask[ 104 ] = true; break; }
                default: succes = false;
            }
        }
        else
        if( VIS72_TESTDIB_Module_2 == var )
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_None    :   {   ; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R      :   {   indexMask[ 92  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_12R     :   {   indexMask[ 93  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88    :   {   indexMask[ 94  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R03    :   {   indexMask[ 95  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_1R49    :   {   indexMask[ 96  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R757   :   {   indexMask[ 97  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R375   :   {   indexMask[ 98  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R     :   {   indexMask[ 99  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_30R     :   {   indexMask[ 100 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_15R     :   {   indexMask[ 101 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_7R5     :   {   indexMask[ 102 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R75    :   {   indexMask[ 103 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant2_R_DNP     :   {   indexMask[ 104 ] = true; break; }
                default: succes = false;
            }
        }
        else
        if( VIS72_TESTDIB_Module_3 == var )
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_None    :    {  ; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_0R      :    {  indexMask[ 92  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_800R    :    {  indexMask[ 93  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R    :    {  indexMask[ 94  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_200R    :    {  indexMask[ 95  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_100R    :    {  indexMask[ 96  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_50R      :    {  indexMask[ 97  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_25R     :    {  indexMask[ 98  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9     :    {  indexMask[ 99  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_2K      :    {  indexMask[ 100 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_1K      :    {  indexMask[ 101 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_500R    :    {  indexMask[ 102 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_250R    :    {  indexMask[ 103 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant3_R_DNP     :    {  indexMask[ 104 ] = true; break; }
                default: succes = false;
            }
        }
        else
        if( VIS72_TESTDIB_Module_4 == var )
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_None    :   {   ; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_0R      :   {   indexMask[ 92  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A   :   {   indexMask[ 93  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A  :   {   indexMask[ 94  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_A   :   {   indexMask[ 95  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M     :   {   indexMask[ 96  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B   :   {   indexMask[ 97  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K     :   {   indexMask[ 98  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_B  :   {   indexMask[ 99  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95    :   {   indexMask[ 100 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_8K2     :   {   indexMask[ 101 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_82K     :   {   indexMask[ 102 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_820K    :   {   indexMask[ 103 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_B   :   {   indexMask[ 104 ] = true; break; }
                default: succes = false;
            }
        }
        else
        if( VIS72_TESTDIB_Module_5 == var )
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_None    :   {   ; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_0R      :   {   indexMask[ 92  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_100R    :   {   indexMask[ 93  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R     :   {   indexMask[ 94  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_25R     :   {   indexMask[ 95  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_12R5    :   {   indexMask[ 96  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_6R14    :   {   indexMask[ 97  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_3R11    :   {   indexMask[ 98  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_500R    :   {   indexMask[ 99  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_250R    :   {   indexMask[ 100 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_1K4     :   {   indexMask[ 101 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_624R    :   {   indexMask[ 102 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_330R    :   {   indexMask[ 103 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant5_R_DNP     :   {   indexMask[ 104 ] = true; break; }
                default: succes = false;
            }
        }
        else
        if( VIS72_TESTDIB_Module_6 == var )
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_None    :  {  ; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_0R      :  {  indexMask[ 92  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_1K      :  {  indexMask[ 93  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_10K     :  {  indexMask[ 94  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_100K    :  {  indexMask[ 95  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_A  :  {  indexMask[ 96  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_510R    :  {  indexMask[ 97  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_A    :  {  indexMask[ 98  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_A   :  {  indexMask[ 99  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_250K    :  {  indexMask[ 100 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_5K_B    :  {  indexMask[ 101 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_50K_B   :  {  indexMask[ 102 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_500K_B  :  {  indexMask[ 103 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant6_R_2M5     :  {  indexMask[ 104 ] = true; break; }
                default: succes = false;
            }
        }
        else
        if( VIS72_TESTDIB_Module_7 == var )
        {
            switch( res )
            {
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_None    :  {    ; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R      :  {    indexMask[ 92  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_25R     :  {    indexMask[ 93  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5    :  {    indexMask[ 94  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_6R22    :  {    indexMask[ 95  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_3R11    :  {    indexMask[ 96  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_1R56    :  {    indexMask[ 97  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R77    :  {    indexMask[ 98  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R    :  {    indexMask[ 99  ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_60R     :  {    indexMask[ 100 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_30R     :  {    indexMask[ 101 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_15R     :  {    indexMask[ 102 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_7R8     :  {    indexMask[ 103 ] = true; break; }
                case VIS72_TESTDIB_Gang_Resistor_Variant7_R_DNP     :  {    indexMask[ 104 ] = true; break; }
                default: succes = false;
            }
        }
    }

    connectGangCbits( indexMask, var, true );
    /*clear mask*/
    indexMask = false;

    switch( mode )
    {
        case VIS72_TESTDIB_DMM_MOD_4_Wire_Resistance :
        {
            /* now connect the HIS/LOS of the load to the LOS/HIS of DMM, and connect HIF/LOF of DMM to HIF load */
            indexMask[ 2 ] = true;
            indexMask[ 121 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_MOD_DCVoltage_Meas :
        {
            /* only connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            indexMask[ 4 ] = true;
            indexMask[ 121 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_MI_Low_Resistance_Meas :
        {
            /* only connect the HIS/LOS of the load to the HIF/LOF of the DMM for DCvoltage measuring */
            indexMask[ 4 ] = true;
            indexMask[ 121 ] = true;
            break;
        }
        case VIS72_TESTDIB_DMM_MOD_None :
        {
            /* disconnect all dmm lines */
            disable_cbits( dmmSDUCBITPINS );
            succes = false;
            break;
        }
    }
    
#ifdef LOADBOARD_DEBUG   
    std::cout << "indexMask " << indexMask << std::endl;
#endif   
    enable_cbits( indexMask );

    return succes;
}

/**
 * Connecting external DPS to Los of the MI
 *
 * @param connect true is connect, false is disconnect
 */
void LoadBoardSupport::connect_EX_DPS_to_LOS_MI( bool connect )
{
    BoolS1D indexMask( 128, false);

    if( true == connect )
    {
       indexMask[ 76 ] = true;
    }
    else
    {
        indexMask[ 76 ] = false;
    }

    enable_cbits( indexMask );
}

void LoadBoardSupport::disableAllGangLoadsAndGangCapacitors( void )
{
    //first retrieve the variant 
    switch( LoadBoardSupport().retreiveGangModuleVariant())
    {
        case 1:
        case 2:
        case 3:
        case 4:
        {
#ifdef LOADBOARD_DEBUG   
            std::cout << "positive variant"  << std::endl;
#endif
            disable_cbits( allGangLoads );
            disable_cbits( allGangCapacitors );
            break;
        }
        case 5:
        case 6:
        case 7:
        {
#ifdef LOADBOARD_DEBUG   
            std::cout << "negative variant"  << std::endl;
#endif
            enable_cbits( allGangLoads );
            enable_cbits( allGangCapacitors );
            break;
        }
        default:
        {
            std::cout << "not a module installed " << std::endl;
            break;
        }
    }
}

void LoadBoardSupport::connectGangCbits( const BoolS1D indexMask, const VIS72_TESTDIB_Module_Variant &mod, const bool connect  )
{
    switch( mod )
    {
        case VIS72_TESTDIB_Module_1:
        case VIS72_TESTDIB_Module_2:
        case VIS72_TESTDIB_Module_3:
        case VIS72_TESTDIB_Module_4:
        {
            if( connect )
            {
#ifdef LOADBOARD_DEBUG   
                std::cout << "enable bits for a positive gangLoad" << std::endl;
#endif
                enable_cbits( indexMask );
            }
            else
            {
#ifdef LOADBOARD_DEBUG   
                std::cout << "disable bits for a positive gangLoad" << std::endl;
#endif
                disable_cbits( indexMask );
            }
            break;
        }
        case VIS72_TESTDIB_Module_5:
        case VIS72_TESTDIB_Module_6:
        case VIS72_TESTDIB_Module_7:
        {
            if( connect )
            {
#ifdef LOADBOARD_DEBUG   
                std::cout << "enable bits for a negative gangLoad" << std::endl;
#endif                
                disable_cbits( indexMask );
            }
            else
            {
#ifdef LOADBOARD_DEBUG   
                std::cout << "disable bits for a negative gangLoad" << std::endl;
#endif                
                enable_cbits( indexMask );
            }
            break;
        }
        default:
        {
            std::cout << "not a module installed " << std::endl;
            break;
        }
    }
}

void LoadBoardSupport::disableAllGangLoadsAndGangCapacitors( const VIS72_TESTDIB_Module_Variant &mod, const bool keep_capacitor_connected )
{
    //first retrieve the variant 
    switch( mod )
    {
        case VIS72_TESTDIB_Module_1:
        case VIS72_TESTDIB_Module_2:
        case VIS72_TESTDIB_Module_3:
        case VIS72_TESTDIB_Module_4:
        {
#ifdef LOADBOARD_DEBUG   
            std::cout << "disable allGangLoads " << std::endl;
#endif
            disable_cbits( allGangLoads );
            if( false == keep_capacitor_connected )
            {
                disable_cbits( allGangCapacitors );
            }
            break;
        }
        case VIS72_TESTDIB_Module_5:
        case VIS72_TESTDIB_Module_6:
        case VIS72_TESTDIB_Module_7:
        {
#ifdef LOADBOARD_DEBUG   
            std::cout << "enable allGangLoads " << std::endl;
#endif
            enable_cbits( allGangLoads );
            if( false == keep_capacitor_connected )
            {
                enable_cbits( allGangCapacitors );
            }
            break;
        }
        default:
        {
            std::cout << "not a module installed " << std::endl;
            break;
        }
    }
}

void LoadBoardSupport::disconnect_DMM_and_all_Loads( void )
{
    disable_cbits( allLoadsExceptGang );
    disableAllGangLoadsAndGangCapacitors();
    disable_cbits( allCapacitors );
    disable_cbits( dmmSDUCBITPINS );
}
/**
 * Disables all CBITS which bit in the mask is set to 1
 *
 * @param mask a struct with 128 bits split up over 4 int variables
 */
void LoadBoardSupport::disable_cbits( SDUCBITmasking mask )
{
    PinML disablePins = UTL_VOID;
    char nameBuf[ 100 ];

    int tempMask = 0;
    for( int i = 0; i < 4; i++ )
    {
        switch( i )
        {
            case 0 : tempMask = mask.mask1; break;
            case 1 : tempMask = mask.mask2; break;
            case 2 : tempMask = mask.mask3; break;
            case 3 : tempMask = mask.mask4; break;
            default: tempMask = 0; break;
        }
        if( 0 == tempMask)
        {
            continue;
        }
        for( int j = 0; j < 32; j++ )
        {
            int index = ( i * 32 ) + j;

            if( true == ( 0x01 & (tempMask >> j ) ) )
            {
                    std::ostringstream name;
                    name << "Slot0_CBIT_" << ( index + 1 );
                    std::string namestring =  name.str();
                    strcpy( nameBuf, namestring.c_str());
                    StringS pinName = nameBuf;
                    PinM tempPin( pinName );

                    disablePins += tempPin;
#ifdef LOADBOARD_DEBUG                    
                    std::cout << "off > " << tempPin << std::endl;
#endif
            }
            else
            {
                //do nothing
            }
        }
    }
    
#ifdef LOADBOARD_DEBUG 
    std::cout << "disablePins mask " << disablePins << std::endl;
#endif
    CBIT.Open( disablePins );

    //close-time of the relais-contacts
    TIME.Wait( RELAY_CLOSE_TIME );
}

/**
 * Disables all CBITS which bit in the mask is set to 1
 *
 * @param mask a struct with 128 bits split up over 4 int variables
 */
void LoadBoardSupport::enable_cbits( SDUCBITmasking mask )
{
    PinML enablePins = UTL_VOID;
    char nameBuf[ 100 ];
    int tempMask = 0;
    for( int i = 0; i < 4; i++ )
    {
        switch( i )
        {
            case 0 : tempMask = mask.mask1; break;
            case 1 : tempMask = mask.mask2; break;
            case 2 : tempMask = mask.mask3; break;
            case 3 : tempMask = mask.mask4; break;
            default: tempMask = 0; break;
        }
        if( 0 == tempMask)
        {
            continue;
        }
        for( int j = 0; j < 32; j++ )
        {
            int index = ( i * 32 ) + j;

            if( true == ( 0x01 & (tempMask >> j ) ) )
            {
                    std::ostringstream name;
                    name << "Slot0_CBIT_" << ( index + 1 );
                    std::string namestring =  name.str();
                    strcpy( nameBuf, namestring.c_str());
                    StringS pinName = nameBuf;
                    PinM tempPin( pinName );
                    enablePins += tempPin;
#ifdef LOADBOARD_DEBUG 
                    std::cout << "on > " << tempPin << std::endl;
#endif
            }
            else
            {
                //do nothing
            }
        }
    }
    
#ifdef LOADBOARD_DEBUG 
    std::cout << "enablePins mask " << enablePins << std::endl;
#endif
    CBIT.Close( enablePins );

    //close-time of the relais-contacts
    TIME.Wait( RELAY_CLOSE_TIME );
}

/**
 * Disables all CBITS which bit in the maskArray is set to true
 *
 * @param mask a bool array with 128 values
 */
void LoadBoardSupport::disable_cbits( BoolS1D mask )
{
    PinML disablePins = UTL_VOID;
    char nameBuf[ 100 ];

    for( int i = 0; i < mask.GetSize(); i++ )
    {
        if( true == mask[ i ] )
        {
            std::ostringstream name;
            name << "Slot0_CBIT_" << ( i + 1 );
            std::string namestring =  name.str();
            strcpy( nameBuf, namestring.c_str());
            StringS pinName = nameBuf;
            PinM tempPin( pinName );
#ifdef LOADBOARD_DEBUG 
            std::cout << "off > " << tempPin << std::endl;
#endif
            disablePins += tempPin;
        }
        else
        {
            //do nothing
        }
    }
#ifdef LOADBOARD_DEBUG 
    std::cout << "disablePins bool " << disablePins << std::endl;
#endif
   if( disablePins != UTL_VOID  )
   {
        CBIT.Open( disablePins );
   }

    //open-time of the relais-contacts
    TIME.Wait( RELAY_RELEASE_TIME );
}

UnsignedS LoadBoardSupport::retreiveGangModuleVariant( )
{
    SYSBusConfigInfoStruct Config;
    Config.ClockFrequency = 100e3;
    Config.SlaveID = 0x14; //IO-read
    Config.AddressLength = 0;
    UnsignedS busInstance = 0;

    SYS.ConfigDUTBus(SYS_BUS_I2C, busInstance, Config);
    UnsignedS Address = 0x00;

    UnsignedS IOstate;

    SYS.ReadDUTBus( SYS_BUS_I2C, busInstance, Address, IOstate ,IOstate);

    IOstate = IOstate ^ 0xFF;
    IOstate &= 0x0F;
#ifdef LOADBOARD_DEBUG 
    std::cout << "IOstate " << IOstate << std::endl;
#endif
    return IOstate;
}

bool LoadBoardSupport::retrieveGangResistorValues( double resValues[], int variant, bool real )
{
    bool succes = true;
    std::ostringstream searchStringStream;
    searchStringStream << "Module: " << variant;

    std::string line;
    std::string findString = searchStringStream.str();

    /* retrieve gangresistorValues */
    std::ifstream inFile;
    inFile.open( "GANGResistance.csv" );
    if( false == inFile.is_open() )
    {
        succes = false;
    }

    if (inFile.is_open())
     {
       while ( getline (inFile,line) )
       {
            std::size_t found = line.find(findString);
            /* when the line is found where the right variant is stored, break this while */
            if (found!=std::string::npos)
            {
                break;
            }
       }
       /* the next line contains text, discard this line */
       getline ( inFile, line );

       /* now the right line is found, store the resistorvalues to the variables */
       for( int i = 0; i < 12; i++ )
       {
           if( getline( inFile, line ))
           {
               std::size_t found = line.find(",");  
               if ( found != std::string::npos )
               {
                   std::string result;
                   if( real )
                   {
                        std::string result = line.substr( found + 1, std::string::npos );
                        resValues[ i ] = atof(result.c_str());
                   }
                   else
                   {
                        std::string result = line.substr( 0 , found );
                        resValues[ i ] = atof(result.c_str());  
                   }
               }
           }
       }
       inFile.close();
     }
    return succes;
}

void LoadBoardSupport::set_cbit( int index )
{
    PinML mypins = UTL_VOID;
    char nameBuf[ 100 ];

    std::ostringstream name;
    name << "Slot0_CBIT_" << ( index + 1 );
    std::string namestring =  name.str();
    std::strcpy( nameBuf, namestring.c_str());
    StringS pinName = nameBuf;
    PinM tempPin( pinName );
    mypins += tempPin;
    
#ifdef LOADBOARD_DEBUG 
    std::cout << "set_cbit " << mypins << std::endl;
#endif
    CBIT.Close( mypins );

    //close-time of the relais-contacts
    TIME.Wait( RELAY_CLOSE_TIME );

}

void LoadBoardSupport::clear_cbit( int index )
{
    PinML mypins = UTL_VOID;
    char nameBuf[ 100 ];

    std::ostringstream name;
    name << "Slot0_CBIT_" << ( index + 1 );
    std::string namestring =  name.str();
    strcpy( nameBuf, namestring.c_str());
    StringS pinName = nameBuf;
    PinM tempPin( pinName );
    mypins += tempPin;
    
#ifdef LOADBOARD_DEBUG 
    std::cout << "clear_cbit " << mypins << std::endl;
#endif
    CBIT.Open( mypins );

    //open-time of the relais-contacts
    TIME.Wait( RELAY_RELEASE_TIME );
}

void LoadBoardSupport::enable_cbits( BoolS1D mask )
{
    PinML enablePins = UTL_VOID;
    char nameBuf[ 100 ];

    for( int i = 0; i < mask.GetSize(); i++ )
    {
        if( true == mask[ i ] )
        {
            std::ostringstream name;
            name << "Slot0_CBIT_" << ( i + 1 );
            std::string namestring =  name.str();
            strcpy( nameBuf, namestring.c_str());
            StringS pinName = nameBuf;
            PinM tempPin( pinName );
#ifdef LOADBOARD_DEBUG 
                    std::cout << "on > " << tempPin << std::endl;
#endif
            enablePins += tempPin;
        }
        else
        {
            //do nothing
        }
    }
#ifdef LOADBOARD_DEBUG 
    std::cout << "enablePins bool " << enablePins << std::endl;
#endif

   if(  enablePins != UTL_VOID)
   {
        CBIT.Close( enablePins );
   }

    //close-time of the relais-contacts
    TIME.Wait( RELAY_CLOSE_TIME );
}

void LoadBoardSupport::init_VIS72_TESTDIB( )
{
    char nameBuf[ 100 ];

    /*make an empty pin, needed for initalizating the PinML's*/
    PinM emptyPin( "" );

    PinML SDUPins_Set0_31( emptyPin );
    PinML SDUPins_Set32_63( emptyPin );
    PinML SDUPins_Set64_95( emptyPin);
    PinML SDUPins_Set96_127( emptyPin );

    for( int i = 1; i < 129; i++ )
    {
        std::ostringstream name;
        name << "Slot0_CBIT_" << i;
        std::string namestring =  name.str();
        strcpy( nameBuf, namestring.c_str());
        StringS pinName = nameBuf;

        PinM tempPin( pinName );

        if( i < 33 )
        {
            SDUPins_Set0_31 += tempPin;
        }
        else
        if( i < 65)
        {
            SDUPins_Set32_63 += tempPin;
        }
        else
        if( i < 97)
        {
            SDUPins_Set64_95 += tempPin;
        }
        else
        {
            SDUPins_Set96_127 += tempPin;
        }
    }
    
#ifdef LOADBOARD_DEBUG   
    std::cout << SDUPins_Set0_31 << std::endl;
    std::cout << SDUPins_Set32_63 << std::endl;
    std::cout << SDUPins_Set64_95 << std::endl;
    std::cout << SDUPins_Set96_127 << std::endl;
#endif

    /* switch on powersupplys SDU*/

    PinM pwrPin1( "Slot0_P5V_1" );
    PinM pwrPin2( "Slot0_R5V_1" );
    PinM pwrPin3( "Slot0_P12V_1" );
    PinML pwrPins( pwrPin1 );
    pwrPins += pwrPin2;
    pwrPins += pwrPin3;
    SYS.EnableDUTPower( pwrPins );

    /* fill all the maskbits */
    allSDUCBITPINS.mask1 = 0xFFFFFFFF;
    allSDUCBITPINS.mask2 = 0xFFFFFFFF;
    allSDUCBITPINS.mask3 = 0xFFFFFFFF;
    allSDUCBITPINS.mask4 = 0xFFFFFFFF;

    test.mask1 = 0xA;
    test.mask2 = 0x0;
    test.mask3 = 0x0;
    test.mask4 = 0x0;

    allCapacitors.mask1 = 0x00005C00;
    allCapacitors.mask2 = 0x00000000;
    allCapacitors.mask3 = 0x00000000;
    allCapacitors.mask4 = 0x04000000;
    
    allLoadsExceptGang.mask1 = 0xFFFFA3E0;
    allLoadsExceptGang.mask2 = 0xFF000000;
    allLoadsExceptGang.mask3 = 0x000007FF;
    allLoadsExceptGang.mask4 = 0x00000000;
    
    allGangLoads.mask1 = 0x00000000;
    allGangLoads.mask2 = 0x00000000;
    allGangLoads.mask3 = 0xF0000000;
    allGangLoads.mask4 = 0x000001FF;
    
    allGangCapacitors.mask1 = 0x00000000;
    allGangCapacitors.mask2 = 0x00000000;
    allGangCapacitors.mask3 = 0x0FFC0000;
    allGangCapacitors.mask4 = 0x00000000;

    dmmSDUCBITPINS.mask1 = 0x0000001F;
    dmmSDUCBITPINS.mask2 = 0x0010FFFF;
    dmmSDUCBITPINS.mask3 = 0x00000800;
    dmmSDUCBITPINS.mask4 = 0x7A000000;

    breakerPins.mask1 = 0x00000000;
    breakerPins.mask2 = 0x01600000;
    breakerPins.mask3 = 0x00000000;
    breakerPins.mask4 = 0x00000000;
 
#ifdef LOADBOARD_DEBUG   
    std::cout << "disabling all cbits " << std::endl;
#endif
    disable_cbits( allSDUCBITPINS);

}
void LoadBoardSupport::getDpsIclampRecoveryTransient( std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD> &ranges )
{
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI0,          VIS72::VI::MIN_I_MI0,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_1M95,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_20M,     VIS72_TESTDIB_Module_4, "MI0",      "1M95",     "20M",     1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI1,          VIS72::VI::MIN_I_MI1,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Gang_Resistor_Variant4_R_3M9_B,   VIS72_TESTDIB_Module_4, "MI1",      "390K",     "3M9",     1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI2,          VIS72::VI::MIN_I_MI2,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Gang_Resistor_Variant4_R_390K_A,  VIS72_TESTDIB_Module_4, "MI2",      "3K9",      "390K" ,   1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI3,          VIS72::VI::MIN_I_MI3,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant4_R_3K9_B,   VIS72_TESTDIB_Gang_Resistor_Variant4_R_39K_A,   VIS72_TESTDIB_Module_4, "MI3",      "3M9",      "3K9",     1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_400R,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_3K9,     VIS72_TESTDIB_Module_3, "MI4",      "400R",     "3K9",     1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4,          VIS72::VI::MIN_I_MI4,       VIS72::VI::MAX_V_FV2,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant5_R_50R,     VIS72_TESTDIB_Gang_Resistor_Variant5_R_500R,    VIS72_TESTDIB_Module_5, "MI4",      "50R",      "500R" ,   1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_5R88,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_60R,     VIS72_TESTDIB_Module_2, "MI5",      "5R88",     "60R",     1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,     VIS72_TESTDIB_Gang_Resistor_Variant1_R_12R,     VIS72_TESTDIB_Module_1, "MI6",      "1R5",      "12R",     1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5,          VIS72::VI::MIN_I_MI5,       VIS72::VI::MAX_V_FV1,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, "MI5",      "12R5",     "120R" ,   1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6,          VIS72::VI::MIN_I_MI6,       VIS72::VI::MAX_V_FV0,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, "MI6",      "12R5",     "120R" ,   1   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4 * 2,      VIS72::VI::MIN_I_MI4 * 2,   VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_200R,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_2K,      VIS72_TESTDIB_Module_3, "MI4_G2",   "200R",     "20M",     2   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4 * 4,      VIS72::VI::MIN_I_MI4 * 4,   VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_100R,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_1K,      VIS72_TESTDIB_Module_3, "MI4_G4",   "100R",     "3M9",     4   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4 * 8,      VIS72::VI::MIN_I_MI4 * 8,   VIS72::VI::MAX_V_FV2,   4.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_25R,     VIS72_TESTDIB_Gang_Resistor_Variant3_R_250R,    VIS72_TESTDIB_Module_3, "MI4_G8",   "25R",      "390K",    8   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4 * 16,     VIS72::VI::MIN_I_MI4 * 16,  VIS72::VI::MAX_V_FV2,   8.0,    VIS72_TESTDIB_Gang_Resistor_Variant3_R_25R,     VIS72_TESTDIB_Gang_Resistor_Variant3_R_250R,    VIS72_TESTDIB_Module_3, "MI4_G16",  "25R",      "3K9",     16  ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4 * 2,      VIS72::VI::MIN_I_MI4 * 2,   VIS72::VI::MAX_V_FV2,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_25R,     VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, "MI4_G2",   "25R",      "120R",    2   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4 * 4,      VIS72::VI::MIN_I_MI4 * 4,   VIS72::VI::MAX_V_FV2,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_12R5,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_120R,    VIS72_TESTDIB_Module_7, "MI4_G4",   "12R5",     "120R",    4   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4 * 8,      VIS72::VI::MIN_I_MI4 * 8,   VIS72::VI::MAX_V_FV2,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_6R22,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_60R,     VIS72_TESTDIB_Module_7, "MI4_G8",   "6R22",     "60R",     8   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI4 * 16,     VIS72::VI::MIN_I_MI4 * 16,  VIS72::VI::MAX_V_FV2,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_3R11,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_30R,     VIS72_TESTDIB_Module_7, "MI4_G16",  "3R11",     "30R",     16  ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5 * 2,      VIS72::VI::MIN_I_MI5 * 2,   VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R03,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_30R,     VIS72_TESTDIB_Module_2, "MI5_G2",   "3R03",     "30R",     2   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5 * 4,      VIS72::VI::MIN_I_MI5 * 4,   VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_1R49,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_15R,     VIS72_TESTDIB_Module_2, "MI5_G4",   "1R49",     "15R",     4   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5 * 8,      VIS72::VI::MIN_I_MI5 * 8,   VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R75,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_7R5,     VIS72_TESTDIB_Module_2, "MI5_G8",   "3R75",     "7R5",     8   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5 * 16,     VIS72::VI::MIN_I_MI5 * 16,  VIS72::VI::MAX_V_FV1,   2.4,    VIS72_TESTDIB_Gang_Resistor_Variant2_R_0R375,   VIS72_TESTDIB_Gang_Resistor_Variant2_R_3R03,    VIS72_TESTDIB_Module_2, "MI5_G16",  "0R375",    "3R03",    16  ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5 * 2,      VIS72::VI::MIN_I_MI5 * 2,   VIS72::VI::MAX_V_FV1,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_6R22,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_60R,     VIS72_TESTDIB_Module_7, "MI5_G2",   "6R22",     "60R",     2   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5 * 4,      VIS72::VI::MIN_I_MI5 * 4,   VIS72::VI::MAX_V_FV1,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_3R11,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_30R,     VIS72_TESTDIB_Module_7, "MI5_G4",   "3R11",     "30R",     4   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5 * 8,      VIS72::VI::MIN_I_MI5 * 8,   VIS72::VI::MAX_V_FV1,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_1R56,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_15R,     VIS72_TESTDIB_Module_7, "MI5_G8",   "1R56",     "15R",     8   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI5 * 16,     VIS72::VI::MIN_I_MI5 * 16,  VIS72::VI::MAX_V_FV1,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R77,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_7R8,     VIS72_TESTDIB_Module_7, "MI5_G16",  "0R77",     "7R8",     16  ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6 * 2,      VIS72::VI::MIN_I_MI6 * 2,   VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R625,   VIS72_TESTDIB_Gang_Resistor_Variant1_R_6R,      VIS72_TESTDIB_Module_1, "MI6_G2",   "0R625",    "6R",      2   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6 * 4,      VIS72::VI::MIN_I_MI6 * 4,   VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R3125,  VIS72_TESTDIB_Gang_Resistor_Variant1_R_3R,      VIS72_TESTDIB_Module_1, "MI6_G4",   "0R3125",   "3R",      4   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6 * 8,      VIS72::VI::MIN_I_MI6 * 8,   VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R156,   VIS72_TESTDIB_Gang_Resistor_Variant1_R_1R5,     VIS72_TESTDIB_Module_1, "MI6_G8",   "0R156",    "1R5",     8   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6 * 16,     VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_V_FV0,   1.0,    VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R077,   VIS72_TESTDIB_Gang_Resistor_Variant1_R_0R75,    VIS72_TESTDIB_Module_1, "MI6_G16",  "0R077",    "0R75",    16  ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6 * 2,      VIS72::VI::MIN_I_MI6 * 2,   VIS72::VI::MAX_V_FV0,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_6R22,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_60R,     VIS72_TESTDIB_Module_7, "MI6_G2",   "6R22",     "60R",     2   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6 * 4,      VIS72::VI::MIN_I_MI6 * 4,   VIS72::VI::MAX_V_FV0,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_3R11,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_30R,     VIS72_TESTDIB_Module_7, "MI6_G4",   "3R11",     "30R",     4   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6 * 8,      VIS72::VI::MIN_I_MI6 * 8,   VIS72::VI::MAX_V_FV0,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_1R56,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_15R,     VIS72_TESTDIB_Module_7, "MI6_G8",   "1R56",     "15R",     8   ) );
    ranges.push_back( VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD( VIS72::VI::MAX_I_MI6 * 16,     VIS72::VI::MIN_I_MI6 * 16,  VIS72::VI::MAX_V_FV0,  -1.0,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_0R77,    VIS72_TESTDIB_Gang_Resistor_Variant7_R_7R8,     VIS72_TESTDIB_Module_7, "MI6_G16",  "0R77",     "7R8",     16  ) );
}
void LoadBoardSupport::getGangModuleVariant( std::vector<VIS72_GANG_MODULE_VARIANTS> &mod )
{
    mod.push_back( VIS72_GANG_MODULE_VARIANTS( VIS72_TESTDIB_Module_1, 1 ));
    mod.push_back( VIS72_GANG_MODULE_VARIANTS( VIS72_TESTDIB_Module_2, 2 ));
    mod.push_back( VIS72_GANG_MODULE_VARIANTS( VIS72_TESTDIB_Module_3, 3 ));
    mod.push_back( VIS72_GANG_MODULE_VARIANTS( VIS72_TESTDIB_Module_4, 4 ));
    mod.push_back( VIS72_GANG_MODULE_VARIANTS( VIS72_TESTDIB_Module_5, 5 ));
    mod.push_back( VIS72_GANG_MODULE_VARIANTS( VIS72_TESTDIB_Module_6, 6 ));
    mod.push_back( VIS72_GANG_MODULE_VARIANTS( VIS72_TESTDIB_Module_7, 7 ));
}

void LoadBoardSupport::getGangIRangesandAveraging( std::vector<VIS72_RESISTORS_IRANGES_GANGING> &ranges )
{
    //resistorsValue in Ohm,CurrentRange in A, MI averaging
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 500000.0,    501023.1,    -5e-6,      5e-6,      -2.5,   20.0,     10,   4,  VIS72_TESTDIB_Module_4     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 100000.0,    99943.5,     -25e-6,     25e-6,     -2.5,   20.0,     30,   4,  VIS72_TESTDIB_Module_4     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 10000.0,     10009.5,     -250e-6,    250e-6,    -2.5,   20.0,     15,   4,  VIS72_TESTDIB_Module_4     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 1000.0,      999.8,       -2.5e-3,    2.5e-3,    -2.5,   20.0,     10,   4,  VIS72_TESTDIB_Module_4     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 500000.0,    501023.1,    -5e-6,      5e-6,      -2.5,   20.0,     10,   6,  VIS72_TESTDIB_Module_6     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 100000.0,    99943.5,     -25e-6,     25e-6,     -2.5,   20.0,     30,   6,  VIS72_TESTDIB_Module_6     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 10000.0,     10009.5,     -250e-6,    250e-6,    -2.5,   20.0,     15,   6,  VIS72_TESTDIB_Module_6     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 1000.0,      999.8,       -2.5e-3,    2.5e-3,    -2.5,   20.0,     10,   6,  VIS72_TESTDIB_Module_6     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 100.0,       100.02,      -25e-3,     25e-3,     -2.5,   20.0,     30,   3,  VIS72_TESTDIB_Module_3     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 1.0,         1.00021,     -100e-3,    500e-3,    -2.5,   6.0,      15,   2,  VIS72_TESTDIB_Module_2     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 0.5,         0.500098,    -100e-3,    1000e-3,   -2.5,   2.5,      15,   1,  VIS72_TESTDIB_Module_1     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 100.0,       100.02,      -25e-3,     25e-3,     -2.5,   20.0,     30,   5,  VIS72_TESTDIB_Module_5     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 1.0,         1.00021,     -100e-3,    500e-3,    -2.5,   6.0,      15,   7,  VIS72_TESTDIB_Module_7     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_GANGING( 0.5,         0.500098,    -100e-3,    1000e-3,   -2.5,   2.5,      15,   7,  VIS72_TESTDIB_Module_7     ) );
}

double LoadBoardSupport::getGangCapacitorValue( VIS72_TESTDIB_Gang_Capacitor cap )
{
    double value;
    
    switch( cap )
    {
        case VIS72_TESTDIB_Gang_C_None:
        {
           value = 0;
           break;
        }
        case VIS72_TESTDIB_Gang_C_1640uF_DNF:
        {
           value = 1640e-6;
           break;
        }
        case VIS72_TESTDIB_Gang_C_820uF_DNF:
        {
           value = 820e-6;
           break;
        }
        case VIS72_TESTDIB_Gang_C_470uF:
        {
           value = 470e-6;
           break;
        }
        case VIS72_TESTDIB_Gang_C_330uF:
        {
           value = 330e-6;
           break;
        }
        case VIS72_TESTDIB_Gang_C_100uF:
        {
           value = 100e-6;
           break;
        }
        case VIS72_TESTDIB_Gang_C_10uF:
        {
           value = 10e-6;
           break;
        }
        case VIS72_TESTDIB_Gang_C_1uF:
        {
           value = 1e-6;
           break;
        }
        case VIS72_TESTDIB_Gang_C_100nF:
        {
           value = 100e-9;
           break;
        }
        case VIS72_TESTDIB_Gang_C_10nF:
        {
           value = 10e-9;
           break;
        }
        case VIS72_TESTDIB_Gang_C_1nF:
        {
           value = 1e-9;
           break;
        }
        default:
        {
            std::cout << "not a valid option was given " << std::endl;
            value = 0;
            break;
        }
    }
    
    return value;
}
            
void LoadBoardSupport::getCompensationSettings( std::vector<VI_COMPENSATION_TYPE> &ranges )
{
    ranges.push_back( VI_COMP_MIN_RISE_TIME );
    ranges.push_back( VI_COMP_MIN_SETTLING_TIME );
    ranges.push_back( VI_COMP_MIN_OVERSHOOT );
}

bool LoadBoardSupport::installGangModule( const VIS72_TESTDIB_Module_Variant &mod, const VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD &ranges )
{
    bool succes = true;
    int moduleIndex;
    
    switch( mod )
    {
        case VIS72_TESTDIB_Module_1:
        {
            moduleIndex = 1;
            break;
        }
        case VIS72_TESTDIB_Module_2:
        {
            moduleIndex = 2;
            break;
        }
        case VIS72_TESTDIB_Module_3:
        {
            moduleIndex = 3;
            break;
        }
        case VIS72_TESTDIB_Module_4:
        {
            moduleIndex = 4;
            break;
        }
        case VIS72_TESTDIB_Module_5:
        {
            moduleIndex = 5;
            break;
        }
        case VIS72_TESTDIB_Module_6:
        {
            moduleIndex = 6;
            break;
        }
        case VIS72_TESTDIB_Module_7:
        {
            moduleIndex = 7;
            break;
        }
        case VIS72_TESTDIB_Mod_None:
        {
            moduleIndex = 0;
            break;
        }
        default:
        {
            std::cout << "not a correct module option is given " << std::endl;
            break;
        }
    }
     /* disconnect all the relay's of the board, so the board is "clean"*/
    LoadBoardSupport().disconnect_DMM_and_all_Loads();

    if( VIS72_TESTDIB_Mod_None != mod )
    {
        if( moduleIndex < 5 )
        {
            std::cout << "place module for " <<  ranges.MI_RANGE / ranges.gang << " Ampere" << std::endl;
            std::cout << "this should be module variant " << moduleIndex << std::endl;
        }
        else
        {
            std::cout << "place module for " <<  ranges.CURRENT_LOW / ranges.gang << " Ampere" << std::endl;
            std::cout << "this should be module variant " << moduleIndex << std::endl;
        }
    }
    else
    {
        std::cout << "remove any gang module " << std::endl;
    } 

    DLOG::DLog( 0, 0, 0, 1, 1, 1, 1, DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_INT, "" );

    if( moduleIndex != LoadBoardSupport().retreiveGangModuleVariant() )
    {
        TIME.Wait( 5.0 ); 
        installGangModule( mod, ranges );
        succes = false;
    }   
    return succes;
}

bool LoadBoardSupport::installGangModule( const VIS72_RESISTORS_IRANGES_GANGING &ranges )
{
    bool succes = true;
    
     /* disconnect all the relay's of the board, so the board is "clean"*/
    LoadBoardSupport().disconnect_DMM_and_all_Loads();
    
    if( 0 != ranges.module )
    {
        if( ranges.module < 5 )
        {
            std::cout << "place module for " << ranges.currentHigh << " Ampere" << std::endl;
        }
        else
        {
            std::cout << "place module for " << ranges.currentLow << " Ampere" << std::endl;
        }
        std::cout << "this should be module variant " << ranges.module << std::endl;
    }
    else
    {
        std::cout << "remove any gang module " << std::endl;
    } 

    DLOG::DLog( 0, 0, 0, 1, 1, 1, 1, DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_INT, "" );

    if( ranges.module  != LoadBoardSupport().retreiveGangModuleVariant() )
    {
        succes = false;
    } 
    return succes;
}

VIS72_DCVTASK_SELECTION_MODE LoadBoardSupport::determineGangSelectionMode( int gang )
{
    VIS72_DCVTASK_SELECTION_MODE mode = SELECT_SERIAL;

    switch( gang )
    {
        case 1:
        {
            /* Select mode is Serial because DMM is used*/
            mode  = SELECT_SERIAL;
            break;
        }
        case 2:
        {
            /* Select mode is Serial because DMM is used*/
            mode = SELECT_GANG_2;
            break;
        }
        case 4:
        {
            /* Select mode is Serial because DMM is used*/
            mode = SELECT_GANG_4;
            break;
        }
        case 8:
        {
            /* Select mode is Serial because DMM is used*/
            mode = SELECT_GANG_8;
            break;
        }
        case 16:
        {
            /* Select mode is Serial because DMM is used*/
            mode = SELECT_GANG_16;
            break;
        }
        default:
        {
            /* Select mode is Serial because DMM is used*/
            mode = SELECT_SERIAL;
            break;
        }
    }
    return mode;
}
