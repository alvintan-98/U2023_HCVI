#pragma once

/*************************************************************************\
* (c) Copyright 2018, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: SD_PpmuUtil.h
//
// Purpose: Utility functions for use by HSI2x PPMU diags.
//
// History:
//   10/03/2018 H. Moghadam     Created
//
//////////////////////////////////////////////////////////////////////////

#include <vector>
#include "config/phx_hsi1x/SV3D_RegDefinition.h" //to remove SV3D namespace compiler error for now
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h" ///#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"  //HSI2x register defs
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource

// Forward declarations of classes and typedefs used in the header file.  The
// idea is to avoid dependencies on other header files whenever possible.

namespace UTL {
  class FloatS1D;
};
class utl_IPinML;

namespace LTXC {
  namespace Core {
    class Register;
  };
};

// Utility functions intended for use by HSI2x PPMU diags.

class PpmuDcvUtil {
public:

  // Connections for cal resistor low side force and sense.
  // There are 4 ways to connect 2 relays:
  //       Force Low to Vref/2 and Sense Low floating
  //       Force Low to Vref/2 and Sense Low to board cal bus LS
  //       Force Low to board cal bus LF and Sense Low floating
  //       Force Low to board cal bus LF and Sense Low to board cal bus LS
  enum PpmuResistorLowConnections {
    BD_CAL_LF_GND_AND_BD_CAL_LS,     // 0 0
    RESISTOR_LOW_DEFAULT = BD_CAL_LF_GND_AND_BD_CAL_LS,
    BD_CAL_LF_GND_AND_SENSE_FLOAT,   // 0 1
    VREF2_AND_BD_CAL_LS,             // 1 0
    VREF2_AND_SENSE_FLOAT            // 1 1
  };

  enum PpmuResistorHighConnections {
    CAL_RESISTOR_MIN_INDEX,
    CAL_RESISTOR_100000_OHM = CAL_RESISTOR_MIN_INDEX,
    CAL_RESISTOR_100K_OHM = CAL_RESISTOR_100000_OHM,
    CAL_RESISTOR_10000_OHM,
    CAL_RESISTOR_10K_OHM = CAL_RESISTOR_10000_OHM,
    CAL_RESISTOR_1000_OHM,
    CAL_RESISTOR_1K_OHM = CAL_RESISTOR_1000_OHM,
    CAL_RESISTOR_100_OHM,
    CAL_RESISTOR_10_OHM,
    CAL_RESISTOR_MAX_INDEX,
    CAL_RESISTOR_DISCONNECT = CAL_RESISTOR_MAX_INDEX
  };

  enum HSI2xCalBusConnections {
    // These enum values correspond to the bit values (with write enable mask)
    // for the CPIN::CALBUS register
    CAL_BUS_DISCONNECT =
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_G_WE   | 0) |
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_HF_WE  | 0) |
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_HS_WE  | 0) |
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_LF_WE  | 0) |
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_LS_WE  | 0),

    CAL_BUS_CONNECT    =
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_G_WE   |
       LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_G )    |
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_HF_WE  |
       LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_HF)    |
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_HS_WE  |
       LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_HS)    |
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_LF_WE  |
       LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_LF)    |
      (LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_LS_WE  |
       LTXC::PHX_HSI2x::SEG0::CPIN::CALBUS_LS)
    };

  enum PpmuPpmuConnections {
    // These enum values correspond to the bit values (with write enable mask)
    // for the CAL_SWITCH_CTL register
    PPMU_DISCONNECT, ///=
      ///(LTXC::PHX_HSI2x::SEG1::HS2::CAL_SWITCH_CTL_BD_CHF_WE | 0) |
      ///(LTXC::PHX_HSI2x::SEG1::HS2::CAL_SWITCH_CTL_BD_CHS_WE | 0),

    PPMU_CONNECT,    ///=
      ///(LTXC::PHX_HSI2x::SEG1::HS2::CAL_SWITCH_CTL_BD_CHF_WE |
      ///LTXC::PHX_HSI2x::SEG1::HS2::CAL_SWITCH_CTL_BD_CHF)   |
      ///(LTXC::PHX_HSI2x::SEG1::HS2::CAL_SWITCH_CTL_BD_CHS_WE |
      ///LTXC::PHX_HSI2x::SEG1::HS2::CAL_SWITCH_CTL_BD_CHS)
    };

  enum PpmuPpmuInternalConnections {
    // These enum values correspond to bit fields (with write enable mask)
    // for the PE_CEN_MON_CTL registers.  These switches are one (pair) per
    // PE.
    PPMU_DISCONNECT_EF_AND_ES =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_EF_EF_WE | 0) |
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_ES_ES_WE | 0),
    PPMU_DISCONNECT_EF =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_EF_EF_WE | 0),
    PPMU_DISCONNECT_ES =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_ES_ES_WE | 0),

    PPMU_CONNECT_EF_AND_ES =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_EF_EF_WE  |
       LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_EF_EF)    |
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_ES_ES_WE  |
       LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_ES_ES),
    PPMU_CONNECT_EF =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_EF_EF_WE  |
       LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_EF_EF),
    PPMU_CONNECT_ES =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_ES_ES_WE  |
       LTXC::PHX_HSI2x::SEG1::HS2::PE_CEN_MON_CTL_CON_INT_ES_ES),

    // These enum values correspond to bit fields (with write enable mask)
    // for the PE_CH_DIAG register.  These switches are one (pair) per pin.
    PPMU_DISCONNECT_INT_EF_AND_ES =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_ES_WE | 0) |
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_EF_WE | 0),
    PPMU_DISCONNECT_INT_EF =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_EF_WE | 0),
    PPMU_DISCONNECT_INT_ES =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_ES_WE | 0),

    PPMU_CONNECT_INT_EF_AND_ES =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_ES_WE |
       LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_ES)   |
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_EF_WE |
       LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_EF),
    PPMU_CONNECT_INT_EF =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_EF_WE |
       LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_EF),
    PPMU_CONNECT_INT_ES =
      (LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_ES_WE |
       LTXC::PHX_HSI2x::SEG1::HS2::PE_CH_DIAG_CON_PMU_INT_ES),
  };
                
  enum PpmuIRanges {
    IRANGE0_4uA = 1,
    IRANGE0_40uA,
    IRANGE0_400uA,
    IRANGE0_4mA,
    IRANGE0_25mA,
  };

  //Initialize ADC inputs and open relays
  // ARGS:
  //   pins
  //     specifies pins to be initialized.
  //     Multiple pins on the same board (slot) will be ignored.
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  bool init(utl_IPinML pins);

  // Connect one of the HSI2x on-board cal resistors to the HSI2x 
  // on-board cal bus using a 4-wire connection.
  // ARGS:
  //   pins
  //     specifies which HSI2x board the resistor is on.  The connection
  //     will be made for all boards (slots) represented in the pin list.
  //     Multiple pins on the same board (slot) will be ignored.
  //
  //     specifies which resistor to connect (or disconnect).  This connects
  //     the resistor high side to the on-board cal bus.  The low-side
  //     connection is controlled by the next parameter.
  //   connectLow
  //     Connects the resistor Low Force and Low Sense pins to one of four
  //     possible states, as shown in enum PpmuResistorLowConnections.
  //     resistor to the board cal bus.
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  // DESIGN DOC REFERENCES:
  //   HSI2x Resistor Cal and Verify (6.3, 7.3)
  //   Vref/2 Voltage Measurement (5.2)
  bool connectResistorToCalBus(utl_IPinML pins, PpmuResistorHighConnections r,
    PpmuResistorLowConnections connectLow);

  // This function connects the HSI2x board cal bus to the backplane cal
  // bus.  All 5 wires are closed (or opened) with a single register write
  // to hardware.  Control of individual relays is not provided here.
  // ARGS:
  //   pins
  //     specifies which HSI2x board to connect to the cal bus.  The
  //     connection will be made for all boards (slots) represented in the
  //     pin list.  Multiple pins on the same board (slot) will be ignored.
  //   state
  //     Per the enum, one of
  //       CAL_BUS_DISCONNECT
  //       CAL_BUS_CONNECT
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  // DESIGN DOC REFERENCES:
  //   All examples in ADC transfer cal.
  bool connectCalBusToBackplane(utl_IPinML pins, HSI2xCalBusConnections state);

  // This function connects the PPMU / ADC block to the HSI2x board cal
  // bus.  There are 7 PPMU / ADC blocks on each HSI2x board.  This
  // function connects one or more of them to the board-level cal bus.
  // Open/close control is provided for the PEx_CAL_HF and PEx_CAL_HS lines;
  // the low-sense wire is always connected.
  // The following switches / relays (register names and bit fields) are
  // controlled by this method:
  //     CAL_SWITCH_CTL/BD_CHF
  //     CAL_SWITCH_CTL/BD_CHS
  //     PE_CEN_MON_CTL/CON_INT_EF_EF
  //     PE_CEN_MON_CTL/CON_INT_ES_ES
  // ARGS:
  //   pins
  //     select which PPMU and ADC(s) to connect.  There is one PPMU / ADC
  //     block for each 12 pins.  Multiple pins in the same block will be
  //     ignored.  The connection will be made for all boards (slots)
  //     represented in the pin list.
  //   state
  //     Per the enum definition, one of:
  //       PPMU_DISCONNECT
  //       PPMU_CONNECT
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  // DESIGN DOC REFERENCES:
  //   ADC Vmeas, Cal Resistor Meas, (5.1, 5.3)
  //   ADC Voltage Meas (6.1, 7.1)
  bool connectPpmutoCalBus(utl_IPinML pins, PpmuPpmuConnections state);

  // This function connects the PPMU internal Force and Sense lines (one
  // force and sense per pin) to the PE chip PPMU force sense lines (one
  // force and sense per PE chip).
  // There are 7 PPMU / ADC blocks on each HSI2x board.
  // The following switches / relays (register names and bit fields) are
  // controlled by this method:
  //     PE_CH_DIAG/CON_PMU_INT_EF
  //     PE_CH_DIAG/CON_PMU_INT_ES
  // ARGS:
  //   pins
  //     select which PPMU internal bus to connect.  There are 12 PPMUs per
  //     PE chip, so all input pins are relevant for this method.
  //   state
  //     Per the enum definition, one of:
  //       PPMU_DISCONNECT_INT_EF_AND_ES
  //       PPMU_DISCONNECT_INT_EF
  //       PPMU_DISCONNECT_INT_ES
  //       PPMU_CONNECT_INT_EF_AND_ES
  //       PPMU_CONNECT_INT_EF
  //       PPMU_CONNECT_INT_ES
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  // DESIGN DOC REFERENCES:
  //   ADC Vmeas, Cal Resistor Meas, (5.1, 5.3)
  //   ADC Voltage Meas (6.1, 7.1)
  bool connectPpmuInternaltoPpmuBus(utl_IPinML pins, PpmuPpmuInternalConnections state);

  // This function connects the PPMU CalBus Force and Sense lines to the
  // PE CalBus force sense lines (one force and sense per PE chip).
  // There are 7 PPMU / ADC blocks on each HSI2x board.
  // The following switches / relays (register names and bit fields) are
  // controlled by this method:
  //     PE_CEN_MON_CTL/CON_INT_EF_EF
  //     PE_CEN_MON_CTL/CON_INT_ES_ES
  // ARGS:
  //   pins
  //     select which PPMU/PE bus to connect.  There is one instance per PEIC.
  //   state
  //     Per the enum definition, one of:
  //       PPMU_DISCONNECT_EF_AND_ES
  //       PPMU_DISCONNECT_EF
  //       PPMU_DISCONNECT_ES
  //       PPMU_CONNECT_EF_AND_ES
  //       PPMU_CONNECT_EF
  //       PPMU_CONNECT_ES
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  bool connectPpmuBustoPeCalBus(utl_IPinML pins, PpmuPpmuInternalConnections state);

  // This util function does the setup, trigger, and data collection for an
  // ADC voltage measurement.  It sets the MV relay in the ADC block.  It
  // sets up the ADC range, and connects the ADC input relays to the PPMU /
  // ADC bus.  Sample interval delay is set at board init; none of our use
  // cases require changing it.  The function returns an average value, as
  // computed by the HS2 FPGA.  It leaves the switch configuration as-is
  // after measurement, to facilitate debugging at a breakpoint.
  // ARGS:
  //   pins
  //     select which ADC(s) will make a measurement.  There is one ADC for
  //     each 12 pins.  Specifying more than one pin on the same PE is
  //     considered an error.
  //   numSamples
  //     How many ADC measurements to make and save for later readback.
  //     1 <= numSamples <= 1024, because 1024 is the HS2 FPGA limit.
  //     The sample count is the same for each selected ADC.
  //   results
  //     ADC measurement data will be returned in this SV.  When
  //     all measurements are complete, the size of the array will equal
  //     the number of pins in the pin list.
  //   simValue
  //     Value(s) to be returned when running in simulation.  Must be the
  //     same size as the "pins" array.
  //   measDelay
  //     user supplied delay (in second) for settling time before measurement.
  //   relayControlActive
  //     'true' enables writing of ADC relays.'false' places the burden of
  //      ADC relay setup on the user.
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  // DESIGN DOC REFERENCES:
  //   ADC Voltage Measure (5.1, 6.1, 7.1)
  void readADCVoltageMeasure(
    utl_IPinML pins,
    unsigned numSamples,
    UTL::FloatS1D& results,
    UTL::FloatS1D  simValue,
    double settlingDelay = 0.0,
    bool relayControlActive = true,
    int writePE_CEN_MON = -1,
    int writePE_CH_DIAG = -1,
    int writePE_CH_MON = -1,
    bool useRealCal = true);
  void readADCVoltageMeasureAndMaxMin(
    utl_IPinML pins,
    int numSamples,
    UTL::FloatS1D& results,
    UTL::FloatS1D  simValue,
    UTL::FloatS1D& maxSample,
    UTL::FloatS1D& minSample,
    double settlingDelay = 0.0,
    bool relayControlActive = true,
    int writePE_CH_MON = -1,
    bool useRealCal = true);

  // This util function does the setup, trigger, and data collection for an
  // ADC current measurement.  It sets the MI relay in the ADC block.  It
  // sets up the ADC gain, and connects the ADC input relays to the PPMU /
  // ADC bus.  Sample interval delay is set at board init; none of our use
  // cases require changing it.  The function returns an average value, as
  // computed by the HS2 FPGA.  It leaves the switch configuration as-is
  // after measurement, to facilitate debugging at a breakpoint.
  // ARGS:
  //   pins
  //     select which ADC(s) will make a measurement.  There is one ADC for
  //     each 12 pins.  Specifying more than one pin on the same PE is
  //     considered an error.
  //   numSamples
  //     How many ADC measurements to make and save for later readback.
  //     1 <= numSamples <= 1024, because 1024 is the HS2 FPGA limit.
  //     The sample count is the same for each selected ADC.
  //   results
  //     ADC measurement data will be returned in this SV.  When
  //     all measurements are complete, the size of the array will equal
  //     the number of pins in the pin list.
  //   simValue
  //     Value(s) to be returned when running in simulation.  Must be the
  //     same size as the "pins" array.
  //   measDelay
  //     user supplied delay (in second) for settling time before measurement.
  //   relayControlActive
  //     'true' enables writing of ADC relays.'false' places the burden of
  //      ADC relay setup on the user.
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  void readADCCurrentMeasure(
    utl_IPinML pins,
    unsigned numSamples,
    UTL::FloatS1D& results,
    UTL::FloatS1D  simValue,
    PpmuIRanges Irange,
    double settlingDelay = 0.0,
    int writePE_CEN_MON = -1,
    int writePE_CH_DIAG = -1,
    int writePE_CH_MON = -1,
    bool useRealCal = true);

  // This util function is used to cleanup after readAdcMeasure() function above.
  // It will reset the ADC input relay to the PPMU Aux-Mon state (system default).
  // If not used, all subsequent calls to the ppmu measure driver will fail.
  // ARGS:
  //   pins
  //     ADC input relay is one per 12 pins or one per ADC/PE block.
  // RETURN:
  //       true for success.
  bool resetAdcInput(utl_IPinML pins);

  // This function takes a resistor enum constant (a name), and returns the
  // nominal (ideal) resistor value.  It does not read or write the
  // hardware.
  // ARGS:
  //       rname
  //         resistor enum value (name).
  // RETURN:
  //   A resistor value, or
  //   -1 in case of an unknown / out-of-range resistor name.
  // DESIGN DOC REFERENCES:
  //   ADC Voltage Measure (5.1, 6.1, 7.1)
  double nominalResistorValue(PpmuResistorHighConnections rname);

  // Returns the bit weight of ADC readings in hardware.  The purpose of
  // this function is to translate strings from the XDB header file into an
  // easy to use floating-point format.
  // This function does not read or write the hardware.
  // ARGS:
  //       none
  // RETURN:
  //   LSB bit weight for ADC voltage readings (e.g. 2.4E-06 volts)
  // DESIGN DOC REFERENCES:
  double getAdcLsbWeight(void);

  virtual ~PpmuDcvUtil();
  static PpmuDcvUtil *getInstance();

  // This function returns the number of user channels per HSI2x board.
  // Since that number has changed from time to time during the development
  // phase, this function gets that number from the instrument config
  // driver, rather than defining it locally in this class.
  // ARGS:
  //       none
  // RETURN:
  //   number of channels per HSI2x board.
  // DESIGN DOC REFERENCES:
  //   TBD
  unsigned int getNumPpmuChannelsPerBoard(void);

  // This function is similar to getNumPpmuChannelsPerBoard (above), but
  // also includes non-channel-oriented resources, if any (for instance,
  // additioinal bus segments).
  // ARGS:
  //       slot - tester slot for any valid HSI2x board in the system
  // RETURN:
  //   number of resources per HSI2x board.
  // DESIGN DOC REFERENCES:
  //   TBD
  unsigned int getNumPpmuResourcesPerBoard(unsigned int slot);

  // This function returns the total number of installed HSI2x user
  // channels; in other words, the number of installed boards times number
  // of channels per board.  It counts only user channels.
  // ARGS:
  //       none
  // RETURN:
  //   number of installed HSI2x channels in the tester.
  // DESIGN DOC REFERENCES:
  //   TBD
  unsigned int getNumPpmuChannelsPerSystem(void);

  // This function returns true if hardware is busy, false if not busy.
  // ARGS:
  //   pins
  // RETURN:
  //   true or false
  // DESIGN DOC REFERENCES:
  //   for internal use by the diag utils.
  bool checkLevelsBusy(const utl_IPinML &pins, double delay = 0.0);

  // This function returns true if hardware is busy, false if not busy.
  // ARGS:
  //       rsrc
  // RETURN:
  //   true or false
  // DESIGN DOC REFERENCES:
  //   for internal use by the diag utils.
  bool checkLevelsBusy(const LTXC::Core::Resource &rsrc, double delay = 0.0);
  bool waitForMeasure(const LTXC::Core::Resource &rsrc, double timeout); // timeout second
  bool waitForMeasure(utl_IPinML const & pins, double timeout); // timeout second
  void setDutsafe(utl_IPinML const & iPins, bool state); // true for turn on, false for turn off
  void outputDutsafe(utl_IPinML const & iPins, std::string const & msg);

private:
  // Disallow copies, and allow only the getInstance member function to
  // create the singleton instance.
  PpmuDcvUtil()  {};
  PpmuDcvUtil(const PpmuDcvUtil&);
  PpmuDcvUtil & operator=(const PpmuDcvUtil&);
};

