#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/** @file
    @brief PDADD Application Library */


#include "Unison.h"

/// A name space to differentiate between vendors
namespace LTXC {
  /// PDADD driver API set
  class PdAdd
  {
  public:
    PdAdd(void);

    /** @addtogroup PDADDSoftware
    @{ 
    The PDADD provides additional instrument specific syntax to the Pixel IDrivers (PD1 and PD2). The Pixel is used
    to test Flat Panel Driver devices.

    To use these APIs in an ApplicationLibrary, 
    -# The ApplicationLibrary object needs to set the include path to include the directory containing the header file: <br>
    "<release>/$ARCH_NAME/plugins/generic/required/pdadd/<revision, e.g. '1.0'>/include"
    -# The ApplicationLibrary source code needs to have "#include <PixelAdd.h>"
    
    To stay locked to a specific version of the plugin as newer versions get installed, the 
    TestTool > Services > Set Qualified OS menu can be used to select the current OS as the one to 
    be used when loading the program from the Launcher.
    */     
    /** @par Synopsis
    
        - PDADD.SetVoh(Pins, VohLevel)
    
        @par Description
        
        The SetVoh method is used to set the functional compare high level for the specified pins. 
        - Pins - Pins to write levels to.
        - VohLevel - Floating point value between:
            - VMeasureRange <= 10V:   -10V to 10V    (PD1, PD2 10V range)
            - VMeasureRange > 10V:      0V to 20V    (PD2 20V range)
            This value should be written after setting up the voltage measure range on the PD2 so the correct range is used.
        
        @sa
        - SetVol() - set Vol level
        - SetVohVol() - set voth Voh and Vol level
        */
    static void SetVoh   (const PinML& Pins, const FloatM& Voh);

    /** @par Synopsis
    
        - PDADD.SetVol(Pins, VolLevel)
    
        @par Description
        
        The SetVol method is used to set the functional compare low level for the specified pins. 
        - Pins - Pins to write levels to.
        - VolLevel - Floating point value between:
            - VMeasureRange <= 10V:   -10V to 10V    (PD1, PD2 10V range)
            - VMeasureRange > 10V:      0V to 20V    (PD2 20V range)
            This value should be written after setting up the voltage measure range on the PD2 so the correct range is used.
        
        @sa
        - SetVoh() - set Voh level
        - SetVohVol() - set voth Voh and Vol level
        */
    static void SetVol   (const PinML& Pins, const FloatM& Vol);

    /** @par Synopsis
    
        - PDADD.SetVohVol(Pins, VohLevel, VolLevel)
    
        @par Description
        
        The SetVohVol method is used to set the functional compare high and low level for the specified pins. 
        - Pins - Pins to write levels to.
        - VoHLevel - Floating point value between:
            - VMeasureRange <= 10V:   -10V to 10V    (PD1, PD2 10V range)
            - VMeasureRange > 10V:      0V to 20V    (PD2 20V range)
            This value should be written after setting up the voltage measure range on the PD2 so the correct range is used.
        - VolLevel - Floating point value between:
            - VMeasureRange <= 10V:   -10V to 10V    (PD1, PD2 10V range)
            - VMeasureRange > 10V:      0V to 20V    (PD2 20V range)
            This value should be written after setting up the voltage measure range on the PD2 so the correct range is used.
        
        @sa
        - SetVoh() - set Voh level
        - SetVol() - set Vol level
        */
    static void SetVohVol(const PinML& Pins, const FloatM& Voh, const FloatM& Vol);

    /** @par Synopsis
    
        - Voh = PDADD.GetVoh(Pins)
    
        @par Description
        
        The GetVoh method is used to get the functional compare high level for the specified pins.
        - Pins - Pins to return values for.
        - Returned - Per pin floating point level value between -10V and 20V.
        
        @sa
        - SetVoh() - set Vol level
        - GetVol() - get Vol level
        */
    static FloatM1D GetVoh   (const PinML& Pins);

    /** @par Synopsis
    
        - Vol = PDADD.GetVol(Pins)
    
        @par Description
        
        The GetVol method is used to get the functional compare low level for the specified pins.
        - Pins - Pins to return values for.
        - Returned - Per pin floating point level value between -10V and 20V.
        
        @sa
        - SetVol() - set Vol level
        - GetVoh() - get Vol level
        */
    static FloatM1D GetVol   (const PinML& Pins);

    /** @par Synopsis
    
        - status = PDADD.AllocatePattern(PatternName, Pins, Size)
    
        @par Description
        
        The AllocatePattern method is used to allocate space in the functional pattern memory. The AllocatePattern action is required before load or execution of the pattern.
        - PatternName - Name of the pattern. Can be anything but must be unique within the test program. This method will fault if the PatternName is already allocated.
        - Pins - Will determine which Pixel boards the pattern will be allocated on. Driver always uses LoadedSites to determine this.
        - Size - Number of functional pattern vectors to allocate space for.
        - Returned -
            - true - Pattern memory had sufficient contiguous space to make allocation on the specifed Pins.
            - false - Pattern failed to allocate sufficent contiguous space on one or multiple of the boards.
        
        @sa
        - DeallocatePattern - Deallocate memory space
        - LoadPattern - Load pattern into memory space
        */
    static bool AllocatePattern(const StringS& PatternName, const PinML& Pins, const IntS& Size);

    /** @par Synopsis
    
        - bool = PDADD.AllocatePattern(PatternNames, Pins, Sizes)
    
        @par Description
        
        The AllocatePattern method is used to allocate a composite set of patterns the functional pattern memory. Th AllocatePattern action is required before load or execution of the pattern.
        - PatternName - Name of the patterns in order they will be allocated. Each can be anything but must be unique within the test program and must match the name used for loading the pattern memory. This method will fault if the size of this parameter is not the same as the size of the Sizes parameter. This method will also fault if the PatternName is already allocated.
        - Pins - Will determine which Pixel boards the pattern will be allocated on. Driver always uses LoadedSites to determine this.
        - Sizes - Number of functional pattern vectors to allocate space for each PatternName.
        - Returned -
        - true - Pattern memory had sufficient contiguous space to make allocation on the specifed Pins.
        - false - Pattern failed to allocate sufficent contiguous space on one or multiple of the boards.
        
        @sa
        - DeallocatePattern - Deallocate memory space
        - LoadPattern - Load pattern into memory space
        */
    static bool AllocatePattern(const StringS1D& PatternNames, const PinML& Pins, const IntS1D& Sizes);

    /** @par Synopsis
    
        - PDADD.DeallocatePattern(PatternName);
    
        @par Description
        
        The DeallocatePattern method is used to release pattern memory allocation. This method must be called for every pattern in a composite to free the composite memory.
        - PatternName - Name of the pattern. This method will NOT fault if the PatternName has not been allocated.
        
        @sa
        - AllocatePattern - Allocate pattern memory space
        - LoadPattern - Load pattern into memory space
        */
    static void DeallocatePattern(const StringS& PatternName);

    /** @par Synopsis
    
        - PDADD.LoadPattern(PatternName, Pins, PatternInfo)
    
        @par Description
        
        The LoadPattern method is used to load the allocated functional compare pattern into the Pixel memory. 
        - PatternName - Name of the pattern. Can be anything but must be unique within the test program and must match the name used for allocating the pattern memory. This method will fault if the PatternName has not been allocated.
        - Pins - Pattern information will be in the order of these pins. Driver always loads pattern on all LoadedSites.
        - PatternInfo - Array of unsigned int [ pins ][ vectors]. This method will fault if the pins dimension size does not equal the number of pins in Pins parameter or if the vectors dimension size does not match the allocated size of the PatternName.
           - 0 - Mask compare.
           - 1 - Compare low.
           - 2 - Compare midband.
           - 3 - Compare high.
        
        @sa
        - AllocatePattern - Allocate pattern memory space
        - DeallocatePattern - Deallocate memory space
        */
    static void LoadPattern(const StringS& PatternName, const PinML& Pins, const UnsignedS2D& PatternData);

    /** @par Synopsis
    
        - PDADD.EnablePattern(PatternName, Pins)
    
        @par Description
        
        The EnablePattern method will enable the specified Pattern for execution. To execute a composite specify the first pattern to execute. This needs to be called each time before starting execution of the DIGITAL pattern that sequences the Pixel measurements.
        - PatternName - Name of the pattern or UTL_VOID to disable pattern execution. This method will fault if the PatternName is a string and has not been allocated.
        - Pins - Care pins for the pattern for the execution.  All loaded pattern pins that are not part of this pin group will be masked.  If UTL_VOID is sepecified, the care pins will be reset to all loaded pattern pins.
        
        @sa
        - AllocatePattern - Allocate pattern memory space
        - DeallocatePattern - Deallocate memory space
        */
    static void EnablePattern(const StringS& PatternName, const PinML& Pins=UTL_VOID);

    /** @par Synopsis
    
        - Result = PDADD.GetPatternResult(SimulatedValue)
    
        @par Description
        
        The GetPatternResult method is used to get the pass / fail result of the last pattern execution specified by EnablePattern.
        - SimulatedValue - This value will be returned when running in simulate mode.
        - Returned - TM_PASS, TM_FAIL, or TM_NOTEST if execution is not enabled.
        
        @sa
        - EnablePattern - Enable execution of pattern.
        - ReadDatalogStates - Get pin states of execution log.
        */
    static TMResultM GetPatternResult(const TMResultM& SimulatedValue = TM_PASS);

    /** @par Synopsis
    
        - PDADD.ReadDatalogStates(Pins, Offset, States)
    
        @par Description
        
        The ReadDatalogStates method will return the state of the functional compare of the first failing vector. This is provided for debug and datalog support.
        - Pins - Returned information will be in the order of these pins. 
        - Offset - Returned per site offset from start of pattern or number of compare vectors for pass. In the case of a passing pattern, this field will reflect the offset of the last executed vector.
        - States - Returned array of states. Bits 0:1 are valid only when bit 4 is set high.
            - Bits [ 0 : 1 ]
                - 00: Value was below Voh and above Vol (midband)
                - 01: Value was below Voh and below Vol (low)
                - 10: Value was above Voh and above Vol (high)
                - 11: Value was above Voh and below Vol (reverse midband)
            - Bits [ 4 : 4 ]
                -  0: Value matched compare memory or mask was valid (pass)
                -  1: Value did not match compare memory (fail)
        
        @sa
        - GetPatternResult - Read result of last execution.
        - EnablePattern - Enable execution of pattern.
        - ReadDatalogString - Read datalog string of last execution.
        */
    static void ReadDatalogStates(const PinML& Pins, UnsignedM& Offset, UnsignedM1D &States, const UnsignedM1D& SimulateValue);

    /** @par Synopsis
    
        - PDADD.ReadDatalogString(Pins, Offset, Datalog)
    
        @par Description
        
        The GetDatalogString method will return a standard datalog string representing the last pattern execution. This is provided for datalog support.
        - Pins - Returned information will be in the order of these pins. 
        - Offset - Returned per site offset from start of pattern or number of compare vectors executed for pass.
        - Datalog - Returned string representing pass / fail for the failing vector. Will return all pass characters in simulate mode.
            - F - Indicates a fail on the pin at this index.
            - . - Indcates a pass or mask on the pin at this index.
        
        @sa
        - GetPatternResult - Read result of last execution.
        - EnablePattern - Enable execution of pattern.
        - ReadDatalogStates - Read pin states of last execution.
        */
    static void ReadDatalogString(const PinML& Pins, UnsignedM& Offset, StringM& Datalog);

    /** @par Synopsis
    
        - PDADD.ReadFailCounter(Pins, Value, SimulatedValue)
    
        @par Description
        
        The ReadFailCounter method will return the value of the per pin fail counters for the specified pins.
        - Pins - Returned information will be in the order of these pins. 
        - Value - Returned per pin fail counter values representing the number of measurment cycles each pin failed.
        - SimulatedValue - This value will be returned in the Value parameter when running in simulate mode.
        
        @sa
        - GetPatternResult - Read result of last execution.
        - EnablePattern - Enable execution of pattern.
        - ReadDatalogString - Read datalog string of last execution.
        - ReadDatalogStates - Read pin states of last execution.
        */
    static void ReadFailCounter(const PinML& Pins, UnsignedM1D& Value, const UnsignedM1D& SimulatedValue);

    /** @par Synopsis
    
        - ExecCount = PDADD.ReadExecCount(Pins)
    
        @par Description
        
        The ReadExecCount method will return the number functional pattern vectors of the last execution. This is supplied for debug.
        - Pins - Identifies which boards to collect the information from.
        - Returned - Per site vector execution count. This will zero if there is no pattern execution enabled.
        
        @sa
        - GetPatternResult - Read result of last execution.
        - EnablePattern - Enable execution of pattern.
        */
    static UnsignedM ReadExecCount(const PinML& Pins);
    
    /** @} */

  };
  extern PdAdd PDADD; ///< Global PdAdd instance
}
