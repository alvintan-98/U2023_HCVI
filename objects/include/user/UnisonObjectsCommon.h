////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      UnisonObjectsCommon.h
// Created:     Jan 25, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/01/25       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonEnums.h"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

// UTL namespace
namespace UTL
{
    // ENUM DECLARATIONS *******************************************************
    /** @file
    @brief Defines @ref ObjectEnums "Digital Object Enums" */
	/**
   	    @defgroup ObjectEnums Object Access Support Enums & Structs
        @{
	    @ingroup Object_Access
    @par Object Support Enums

    These enumerations allow the code to restrict the user to a fixed
    list of options or actions.
        
    @par Enum Typedefs
               
    The typedefs supply ready-made EnumS, EnumM, EnumM1D, and EnumS1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #EDGE_EVENT values to the my_event argument.

    @code
IntS MyRoutine(EdgeEventM my_event)
{
    
    @endcode
	*/
	/** Available digital pin actions on an edge event */
    enum EDGE_EVENT
    {
        EDGE_NOACTION,            ///< No action on edge.
        EDGE_DRIVE_DATA,          ///< Drive to data.
        EDGE_DRIVE_DATANOT,       ///< Drive to invert of data.
        EDGE_DRIVE_LOW,           ///< Drive low.
        EDGE_DRIVE_HIGH,          ///< Drive high.
        EDGE_DRIVE_PREVIOUS,      ///< Drive to previous state.
        EDGE_DRIVE_OFF,           ///< Drive off.
        EDGE_DRIVE_DATA2,         ///< Drive to data2.
        EDGE_DRIVE_DATA2NOT,      ///< Drive to invert of data2.
        EDGE_DRIVE_DATA3,         ///< Drive to data3.
        EDGE_STROBE_DATA,         ///< Edge strobe data.
        EDGE_STROBE_DATA_H,       ///< Edge strobe data, hold calibration.
        EDGE_STROBE_LOW,          ///< Edge strobe low
        EDGE_STROBE_LOW_H,        ///< Edge strobe low, hold calibration.
        EDGE_STROBE_HIGH,         ///< Edge strobe high
        EDGE_STROBE_HIGH_H,       ///< Edge strobe high, hold calibration.
        EDGE_STROBE_FLOAT,        ///< Edge strobe float.
        EDGE_STROBE_VALID,        ///< Edge strobe valid.
        EDGE_STROBE_DATA2,        ///< Edge strobe data2.
        EDGE_STROBE_DATA3,        ///< Edge strobe data3.
        EDGE_WIN_DATA,            ///< Open window data.
        EDGE_WIN_LOW,             ///< Open window low.
        EDGE_WIN_HIGH,            ///< Open window high.
        EDGE_WIN_FLOAT,           ///< Open window float.
        EDGE_WIN_VALID,           ///< Open window valid.
        EDGE_WIN_DATA2,           ///< Open window data2.
        EDGE_WIN_CLOSE            ///< Close window.
    };

	/** Available mask locations on a spec parameter */
    enum PARAM_MASK_TYPE
    {
        PARAM_MIN,                ///< Min mask slot.
        PARAM_TYP,                ///< Typical mask slot.
        PARAM_MAX,                ///< Max mask slot.
        PARAM_SELECTED,           ///< Selected slot.
        PARAM_MEAS,               ///< Meas mask slot.
        PARAM_NO_MASK_TYPE        ///< Parameter mask not selected
    };

    //--------------------------------------------------------------------------
    typedef EnumS<EDGE_EVENT>            EdgeEventS;
    typedef EnumM<EDGE_EVENT>            EdgeEventM;
    typedef EnumS1D<EDGE_EVENT>          EdgeEventS1D;
    typedef EnumM1D<EDGE_EVENT>          EdgeEventM1D;

    typedef EnumS<PARAM_MASK_TYPE>       ParamMaskTypeS;
    typedef EnumM<PARAM_MASK_TYPE>       ParamMaskTypeM;
    /** @} */

    // STRUCTURE DECLARATIONS **************************************************
	/**
   	    @defgroup ObjectEnums Object Access Support Enums & Structs
        @{
	    @ingroup Object_Access
	*/
	/** @brief Digital pin waveform row information */
    struct WaveformRowInfo
    {
          int          Identifier;       ///< WaveformRow identifier number.
          StringS      Tag;              ///< WaveformRow name.
          PinML        Pins;             ///< Pins assigned to WaveformRow.
          StringS      Alias;            ///< Alias characters separated by comma.
          EdgeEventS1D DriveEvents;      ///< Array of edge events for drive, of type #EDGE_EVENT.
          FloatM1D     DriveTiming;      ///< Array of timing values for drive.
          EdgeEventS1D CompareEvents;    ///< Array of edge events for compare, of type #EDGE_EVENT.
          FloatM1D     CompareTiming;    ///< Array of timing values for compare.
    };
    /** @} */
} // namespace UTL

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

