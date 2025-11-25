#pragma once

/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_DiagUtil.h
//
// Purpose: Utility functions for use by PD diags.
//
// History:
//   10/13/2014 Anthony T. Created
//
//////////////////////////////////////////////////////////////////////////

#include <vector>
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"  //PD1 register defs
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource

// Forward declarations of classes and typedefs used in the header file.  The
// idea is to avoid dependencies on other header files whenever possible.

namespace UTL {
    class FloatS1D;
    class PinML;
};
class utl_IPinML;

namespace LTXC {
namespace Core {
        class Register;
};
};

const int FIRST_THCTL_SLOT  = 30;
const int SECOND_THCTL_SLOT = 62;

double const PD_VRANGE_10V = 10.0;
double const PD_VRANGE_20V = 20.0;

// Utility functions intended for use by PD diags.


class PDDcvUtil {
public:

    //static const unsigned int PD_MAX_ADC_SAMPLES = 1024;
    static const unsigned int PD_MAX_PINS_PER_SLOT = 320;

    enum PDCalBusConnections {
        // These enum values correspond to the bit values (with write enable mask)
        // for the CPIN::CALBUS register
        CAL_BUS_DISCONNECT =
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_G_WE   | 0) |
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_HF_WE  | 0) |
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_HS_WE  | 0) |
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_LF_WE  | 0) |
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_LS_WE  | 0),

        CAL_BUS_CONNECT    =
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_G_WE   | LTXC::PHX_PD1::SEG0::CPIN::CALBUS_G )    |
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_HF_WE  | LTXC::PHX_PD1::SEG0::CPIN::CALBUS_HF)    |
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_HS_WE  | LTXC::PHX_PD1::SEG0::CPIN::CALBUS_HS)    |
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_LF_WE  | LTXC::PHX_PD1::SEG0::CPIN::CALBUS_LF)    |
            (LTXC::PHX_PD1::SEG0::CPIN::CALBUS_LS_WE  | LTXC::PHX_PD1::SEG0::CPIN::CALBUS_LS)
    };

    enum PDDacConnections {
        // These enum values correspond to the bit values (with write enable mask)
        // for the CPSW_ST0 register
        DAC_DISCONNECT =
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE | 0) |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_LK_BD_CAL_HS_WE | 0),

        CONTINUITY_DAC_CONNECT    =
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE | 
             LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_OS_BD_CAL_HS),

        LEAKAGE_DAC_CONNECT    =
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_LK_BD_CAL_HS_WE | 
             LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_LK_BD_CAL_HS),
    };

    enum PDHvDacConnections {
        // These enum values correspond to the bit values (with write enable mask)
        // for the CPSW_ST0 register
        HV_DAC_DISCONNECT =
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST3_CDACHVOUT0_WE | 
             LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST3_CDACHVOUT1_WE |
             LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST3_CDACHVOUT2_WE |
             LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST3_CDACHVOUT3_WE),

        CONTINUITY_HV_DAC_CONNECT    =
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST3_CDACHVOUT0_WE | 
             LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST3_CDACHVOUT0),
    };

    enum PDVcomConnections {
        // These enum values correspond to the bit values (with write enable mask)
        // for the CPSW_ST0 register
        VCOM_DISCONNECT =
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM0_BD_CAL_HS_WE | 0) |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM1_BD_CAL_HS_WE | 0) |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM2_BD_CAL_HS_WE | 0) |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM3_BD_CAL_HS_WE | 0) |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_LK_BD_CAL_HS_WE | 0),

        VCOM_CONNECT    =
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM0_BD_CAL_HS_WE | 
             0)   |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM1_BD_CAL_HS_WE | 
             0)   |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM2_BD_CAL_HS_WE | 
             0)   |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM3_BD_CAL_HS_WE | 
             LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VCOM3_BD_CAL_HS)   |
            (LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_LK_BD_CAL_HS_WE |
             LTXC::PHX_PD1::SEG1::PDIG::CPSW_ST0_VFDAC_LK_BD_CAL_HS),
    };

    // This function connects the PD board cal bus to the backplane cal
    // bus.  All 5 wires are closed (or opened) with a single register write
    // to hardware.  Control of individual relays is not provided here.
    // ARGS:
    //       pins  
    //         specifies which PD board to connect to the cal bus.  The
    //         connection will be made for all boards (slots) represented in the
    //         pin list.  Multiple pins on the same board (slot) will be ignored.
    //   state
    //     Per the enum, one of
    //       CAL_BUS_DISCONNECT
    //       CAL_BUS_CONNECT
    // RETURN:
    //   true for success, false for failure.
    //   Error conditions are reported via UTL_ReportError.
    // DESIGN DOC REFERENCES:
    //   All examples in ADC transfer cal.
    bool connectCalBusToBackplane(utl_IPinML pins, PDCalBusConnections state);

    // This function connects the DAC block to the PD board cal
    // bus.  There are two DACs (DAC0 and DAC1) on each PD board.  This
    // function connects one or more of them to the board-level cal bus.
    // Open/close control is provided for the VFDAC_OS_BD_CAL_HS and VFDAC_LK_BD_CAL_HS lines;
    // the low-sense wire is always connected.
    // The following switches / relays (register names and bit fields) are
    // controlled by this method:
    //     CPSW_ST0/VFDAC_OS_BD_CAL_HS
    //     CPSW_ST0/VFDAC_LK_BD_CAL_HS
    // ARGS:
    //       pins  
    //         select which DAC(s) to connect.  There is one DAC 
    //         block for each 320 pins.  Multiple pins in the same block will be
    //         ignored.  The connection will be made for all boards (slots)
    //         represented in the pin list.
    //   state
    //     Per the enum definition, one of:
    //       DAC_DISCONNECT
    //       CONTINUITY_DAC_CONNECT
    //       LEAKAGE_DAC_CONNECT
    // RETURN:
    //   true for success, false for failure.
    //   Error conditions are reported via UTL_ReportError.
    // DESIGN DOC REFERENCES:
    //   TBD
    bool connectDactoCalBus(utl_IPinML pins, PDDacConnections state);

    // This function connects the DAC block to the PD2 board cal
    // bus.  This function connects High Voltage DAC (DAC2) to the board-level cal bus.
    // Open/close control is provided for the CPSW_ST3_CDACHVOUT0 lines;
    // the low-sense wire is always connected.
    // The following switches / relays (register names and bit fields) are
    // controlled by this method:
    //     CPSW_ST3/CPSW_ST3_CDACHVOUT0
    // ARGS:
    //       pins  
    //         select DAC2 to connect.  There is one DAC 
    //         block for each 320 pins.  Multiple pins in the same block will be
    //         ignored.  The connection will be made for all boards (slots)
    //         represented in the pin list.
    //   state
    //     Per the enum definition, one of:
    //       HV_DAC_DISCONNECT
    //       CONTINUITY_HV_DAC_CONNECT
    // RETURN:
    //   true for success, false for failure.
    //   Error conditions are reported via UTL_ReportError.
    // DESIGN DOC REFERENCES:
    //   TBD
    bool connectHvDactoCalBus(utl_IPinML pins, PDHvDacConnections state);

    // This function connects the Vcom block to the PD board cal
    // bus.
    // function connects one or more of them to the board-level cal bus.
    // Open/close control is provided for the VCOM0_BD_CAL_HS,
    // VCOM1_BD_CAL_HS, VCOM2_BD_CAL_HS, and VCOM3_BD_CAL_HS lines;
    // the low-sense wire is always connected.
    // The following switches / relays (register names and bit fields) are
    // controlled by this method:
    //     CPSW_ST0/VCOM0_BD_CAL_HS
    //     CPSW_ST0/VCOM1_BD_CAL_HS
    //     CPSW_ST0/VCOM2_BD_CAL_HS
    //     CPSW_ST0/VCOM3_BD_CAL_HS
    // ARGS:
    //       pins  
    //         select which DAC(s) to connect.  There is one DAC 
    //         block for each 320 pins.  Multiple pins in the same block will be
    //         ignored.  The connection will be made for all boards (slots)
    //         represented in the pin list.
    //   state
    //     Per the enum definition, one of:
    //       VCOM_DISCONNECT
    //       VCOM_CONNECT
    // RETURN:
    //   true for success, false for failure.
    //   Error conditions are reported via UTL_ReportError.
    // DESIGN DOC REFERENCES:
    //   TBD
    bool connectVcomtoCalBus(utl_IPinML pins, PDVcomConnections state);

    virtual ~PDDcvUtil();
    static PDDcvUtil *getInstance();

    static void GetPinMLFromIPinMLForPdx(
        const utl_IPinML & iPins,
        UTL::PinML & pd1Pins,
        UTL::PinML & pd2Pins
    );

    static void GetHighSampleRatePinML(
        const utl_IPinML & iPins,
        LTXC::Core::Resource const & pdPinMode160Rsrcs,
        UTL::PinML & highSampleRatePins
    );

    static void ConnectAdcCal(utl_IPinML pins, bool isHighVoltage, bool connState);
    static void ConnectAdcVrf(utl_IPinML pins, bool connState);

    static void ConnectToDut(utl_IPinML pins, bool connState);
    static void ConnectCpswChsw(utl_IPinML pins, bool connState);

private:
    // Disallow copies, and allow only the getInstance member function to
    // create the singleton instance.
    PDDcvUtil()  {};
    PDDcvUtil(const PDDcvUtil&);
    PDDcvUtil & operator=(const PDDcvUtil&);
};

