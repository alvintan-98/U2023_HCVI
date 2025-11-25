//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// generic cbit driver header file - apps

#pragma once

#include "UnisonVars.h"

namespace UTL {

// UTL_CBIT provides the API for the user
// All functions in this class must be declared as static
// No data members are allowed in this class

/** @file
@brief Defines @ref CBITAPIs "CBIT.*" driver API calls */
/** @defgroup CBITAPIs CBIT
@ingroup Drivers

@par Description

This section describes statements for control of various CBIT pins.

@anchor CBITsupport        
@par Supported Platforms and CBIT Instruments

There are CBIT APIs defined in the Unison language for use in the 
Diamond<sub>X</sub>, DxV and X-Series test systems. The following
table gives the supported hardware.

@starttable
  @startrow
     @header{ CBITs }
     @stackheaderOVICBIT
     @stackheaderHCOVICBIT
     @stackheaderFXCBIT
     @stackheaderSDUCBIT
     @stackheaderPMVIxCBIT
     @stackheaderDPS1xCBIT
     @stackheaderHPRFDICBIT
  @endrow
  @startrow
   @cell{ Diamond<sub>X</sub> }
     @emptycell
     @emptycell
     @emptycell
     @cell{ X }
     @cell{ X }
     @cell{ X }
     @emptycell
  @endrow
  @startrow
   @cell{ DxV }
     @emptycell
     @emptycell
     @emptycell
     @cell{ X }
     @cell{ X }
     @cell{ X }
     @emptycell
  @endrow
  @startrow
   @cell{ X-Series }
     @cell{ X }
     @cell{ X }
     @cell{ X }
     @emptycell
     @emptycell
     @emptycell
     @cell{ X }
  @endrow
@endtable
*/

/** @brief Class for @ref CBITAPIs "CBIT.*" driver API calls */
class UTL_CBIT {

public:
    /** @defgroup CBIT_CONTROL Control 
    @{
    @ingroup CBITAPIs
    */
    /**
    @par Synopsis
    
    - CBIT.Open (Pins);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement opens the CBITs identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    @par Examples
    @code
    CBIT.Open (MyPins);
    @endcode
    @par See also
    - Close() - Closes CBITs.
    - Set() - Sets CBITs from a list or a bit mask.
    - GetBooleanStatus() - Obtains the status of CBITs as a boolean array.
    - GetUnsignedStatus() - Obtains the status of CBITs as a bit mask.
    - ReadBooleanStatus() - Read-back the effective status of CBITs as a boolean array.
    - ReadUnsignedStatus() - Read-back the effective status of CBITs as a bit mask.
    */
    static void Open(const PinML& Pins);

    /**
    @par Synopsis
    
    - CBIT.Close (Pins);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement closes the CBITs identified by the given pins.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    @par Examples
    @code
    CBIT.Close (MyPins);
    @endcode
    @par See also
    - Open() - Opens CBITs.
    - Set() - Sets CBITs from a list or a bit mask.
    - GetBooleanStatus() - Obtains the status of CBITs as a boolean array.
    - GetUnsignedStatus() - Obtains the status of CBITs as a bit mask.
    - ReadBooleanStatus() - Read-back the effective status of CBITs as a boolean array.
    - ReadUnsignedStatus() - Read-back the effective status of CBITs as a bit mask.
    */
    static void Close(const PinML& Pins);

    /**
    @par Synopsis
    
    - CBIT.Set (Pins, List);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedML List }
         @cell{ I }
         @cell{ A list of indices of pins to close }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    @newline
    - CBIT.Set (Pins, RefPins);
      
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ PinML RefPins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
    @newline
    - CBIT.Set (Pins, %Mask);
      
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM %Mask }
         @cell{ I }
         @cell{ A bit mask indicating CBITs to open or close }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    The first statement closes the specified CBIT pins whose indices
    are given in the <i>List</i> argument and opens the rest of the specified pins.<br>
    The second statement closes the CBIT pins of the first pin group
    that are included in the reference group and opens the remaining pins of the
    first pin group. Note that the reference group may contain pins which are not
    included in the first one and these pins will not be acted upon.<br>
    The third statement closes the specified CBIT pins for which
    there is a 1 in the bit mask and opens those for which the mask holds a zero.
    The first pin in the list corresponds to the MSB of the mask and the last pin -
    to the LSB.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ RefPins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ List }
         @cell{ A list of indices indicating which pins to be closed. }
      @endrow
      @startrow
         @cell{ %Mask }
         @cell{ A bit mask where a 1 indicates a CBIT to be closed and a zero indicates a CBIT to be opened. The LSB corresponds to the last pin. If the length of the pin list is greater than the size of Unsigned\, a fault will be generated. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An invalid pin index is passed or the length of the pin list is greater than
    the mask size.
    @par Examples
    @code
    CBIT.Set(AllPins, PinsToClose);
    CBIT.Set(AllPins, 0xf0f0b);
    @endcode
    @par See also
    - Open() - Opens CBITs.
    - Close() - Closes CBITs.
    - GetBooleanStatus() - Obtains the status of CBITs as a boolean array.
    - GetUnsignedStatus() - Obtains the status of CBITs as a bit mask.
    - ReadBooleanStatus() - Read-back the effective status of CBITs as a boolean array.
    - ReadUnsignedStatus() - Read-back the effective status of CBITs as a bit mask.
    */
    static void Set(const PinML& Pins, const UnsignedML& List);
    /** See @ref Set() */
    static void Set(const PinML& Pins, const PinML& RefPins);
    /** See @ref Set() */
    static void Set(const PinML& Pins, const UnsignedM& Mask);
    /** @} */

    /** @defgroup CBIT_OUTSTATUS Output Status
    @{
    @ingroup CBITAPIs
    @par Description
    This section describes statements for obtaining the output status of CBIT pins.
    */
    /**
    @par Synopsis
    
    - Status = CBIT.GetBooleanStatus(Pins);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ BoolM1D }
         @cell{ O }
         @cell{ Boolean status where true indicates that the CBIT is closed }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement returns the open/close status of the specified
    CBIT pins as an array of boolean values. This should not be confused with a
    read-back of bidirectional CBITs.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A multi-site boolean status per pin where true indicates that the CBIT is closed. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    @par Examples
    @code
    BoolM1D
    Status = CBIT.GetBooleanStatus (MyPins);
    if (Status == true)
     // All pins of MyPins are closed.
    @endcode
    @par See also
    - Open() - Opens CBITs.
    - Set() - Sets CBITs from a list or a bit mask.
    - Close() - Closes CBITs.
    - GetUnsignedStatus() - Obtains the status of CBITs as a bit mask.
    - ReadBooleanStatus() - Read-back the effective status of CBITs as a boolean array.
    - ReadUnsignedStatus() - Read-back the effective status of CBITs as a bit mask.
    */
    static BoolM1D GetBooleanStatus(const PinML& Pins);
    /** See @ref GetBooleanStatus() */
    static BoolM GetBooleanStatus(const PinM& Pin);
    /**
    @par Synopsis
    
    - Status = CBIT.GetUnsignedStatus(Pins);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ UnsignedM }
         @cell{ O }
         @cell{ An Unsigned value whose bits indicate closed or open CBITs }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement returns the open/close status of the specified
    CBIT pins as an unsigned bit mask. This should not be confused with a read-back
    of bidirectional CBITs.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ An unsigned bit-mask where a 1 indicates that the corresponding CBIT is closed and a zero that it is open. The LSB corresponds to the last pin. If the length of the pin list is greater than the size of Unsigned\, a fault will be generated. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - The length of the pin list is greater than the size of the Unsigned type.
    @par Examples
    @code
    UnsignedM Status = CBIT.GetUnsignedStatus (MyPins);
    if (Status == 0)
     // All pins of MyPins are open.
    @endcode
    @par See also
    - Open() - Opens CBITs.
    - Set() - Sets CBITs from a list or a bit mask.
    - Close() - Closes CBITs.
    - GetBooleanStatus() - Obtains the status of CBITs as a boolean array.
    - ReadBooleanStatus() - Read-back the effective status of CBITs as a boolean array.
    - ReadUnsignedStatus() - Read-back the effective status of CBITs as a bit mask.
    */
    static UnsignedM GetUnsignedStatus(const PinML& Pins);
    /** @} */

    /** @defgroup CBIT_INSTATUS Input Status
    @{
    @ingroup CBITAPIs
    @par Description
    This section describes statements for reading the status of CBIT pins using the sense line of the CBIT pins.
    */
    /**
    @par Synopsis
    
    - CBIT.ReadBooleanStatus (Pins, Status, SimulatedValue);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ BoolM1D Status }
         @cell{ O }
         @cell{ The to be returned boolean status where true indicates that the CBIT is effectively closed }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ BoolM1D SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement returns the open/close status of the specified
    CBIT pins as an array of boolean values pins using the sense line of the CBIT
    pins. This is a read-back of bidirectional CBITs.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Status }
         @cell{ The to be returned multi-site boolean status per pin where true indicates that the CBIT is effectively closed. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @cell{ A simulated value. In simulator mode this value is returned back as a status result if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated result. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    When this statement is
    used to monitor the state of the specified CBIT pins as a relay driver, some
    utility supply (SDUR5V) must be turned on to supply a pull up voltage. If the utility
    supply is off and there is no external circuitry that biases the line, the read-back
    is invalid.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    @par Examples
    @code
    BoolM1D SimulatedValue(MyPins.GetNumPins(), false);
    BoolM1D Status(MyPins.GetNumPins(), false);
    CBIT.ReadBooleanStatus(MyPins, Status, SimulatedValue);
    if (Status == true)
     // All pins of MyPins are effectively closed.
    @endcode
    @par See also
    - Open() - Opens CBITs.
    - Set() - Sets CBITs from a list or a bit mask.
    - Close() - Closes CBITs.
    - GetBooleanStatus() - Obtains the status of CBITs as a boolean array.
    - GetUnsignedStatus() - Obtains the status of CBITs as a bit mask.
    - ReadUnsignedStatus() - Read-back the effective status of CBITs as a bit mask.
    */
    static void ReadBooleanStatus(PinML const &pins, BoolM1D &status, BoolM1D simValue);
    /** See @ref ReadBooleanStatus() */
    static void ReadBooleanStatus(PinM const &pin, BoolM &status, BoolM simValue);

    /**
    @par Synopsis
    
    - CBIT.ReadUnsignedStatus (Pins, Status, SimulatedValue);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
         @stackheaderOVICBIT
         @stackheaderHCOVICBIT
         @stackheaderFXCBIT
         @stackheaderSDUCBIT
         @stackheaderPMVIxCBIT
         @stackheaderDPS1xCBIT
         @stackheaderHPRFDICBIT
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Valid CBIT pins }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM Status}
         @cell{ O }
         @cell{ The to be returned Unsigned value whose bits indicate effective closed or open CBITs }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
      @startrow
         @cell{ UnsignedM SimulatedValue }
         @cell{ I }
         @cell{ A simulated value }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
      @endrow
    @endtable
     
    @par Description

    This statement returns the open/close status of the specified
    CBIT pins as an unsigned bit mask using the sense line of the CBIT pins. This
    is a read-back of bidirectional CBITs.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins\, pin groups or combinations of the applicable tester resources. }
      @endrow
      @startrow
         @cell{ Status }
         @cell{ The to be returned unsigned bit-mask where a 1 indicates that the corresponding CBIT is effectively closed and a zero that it is effectively open. The LSB corresponds to the last pin. If the length of the pin list is greater than the size of Unsigned\, a fault will be generated. }
      @endrow
      @startrow
         @cell{ SimulatedValue }
         @cell{ A simulated value. In simulator mode this value is returned back as a status result if it's not overridden by an active simulator database. If #UTL_VOID is passed\, the instrument drivers will be called to produce a simulated result. }
      @endrow
    @endtable
     
    @par Context
    Not context dependent.
    @par Restrictions
    When this statement is
    used to monitor the state of the specified CBIT pins as a relay driver, some
    utility supply (SDUR5V) must be turned on to supply a pull up voltage. If the utility
    supply is off and there is no external circuitry that biases the line, the read-back
    is invalid.
    @par Errors
    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - The length of the pin list is greater than the size of the Unsigned type.
    @par Examples
    @code
    UnsignedM Status;
    CBIT.ReadUnsignedStatus (MyPins, Status, 0);
    if (Status == 0)
     // All pins of MyPins are effectively open.
    @endcode
    @par See also
    - Open() - Opens CBITs.
    - Set() - Sets CBITs from a list or a bit mask.
    - Close() - Closes CBITs.
    - GetBooleanStatus() - Obtains the status of CBITs as a boolean array.
    - GetUnsignedStatus() - Obtains the status of CBITs as a bit mask.
    - ReadBooleanStatus() - Read-back the effective status of CBITs as a boolean array.
    */
    static void ReadUnsignedStatus(PinML const &pins, UnsignedM &status, UnsignedM simValue);
    /** @} */

};

// single object of this type is declared in cbit.cpp
extern UTL_CBIT CBIT;       /**< Instantiated class for @ref CBITAPIs "CBIT.*" driver API calls */

} // namespace UTL

