#pragma once

#include "UnisonVars.h"
#include "UnisonDriversCommon.h"
#include "GlobalEnums.h"
#include "DatalogData.h"

namespace UTL
{
    /** @file
    @brief Defines @ref DIGITALAPIs "DIGITAL.*" driver enums and support structs */ 

    /** @defgroup DIGITAL_ENUMS Digital API Support Enums
    @{
    @ingroup DIGITALAPIs
    @par Driver Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of options or actions.
        
    @par Enum Typedefs
               
    The typedefs supply ready-made EnumS, EnumM, and EnumM1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #DIGITAL_DRV_MODE values to the my_mode argument.

    @code
IntS MyRoutine(DigitalDrvModeM my_mode)
{
    My code.   
}    
    @endcode
    */
    /** Digital pin minimum and maximum hardware constraints */
    enum DIGITAL_CONSTR {
        DIGITAL_CONSTR_VIL,                 /**< Drive low level (FloatS1D) */
        DIGITAL_CONSTR_VIH,                 /**< Drive high level (FloatS1D) */
        DIGITAL_CONSTR_VOH,                 /**< Comparator high level (FloatS1D) */
        DIGITAL_CONSTR_VOL,                 /**< Comparator low level (FloatS1D) */
        DIGITAL_CONSTR_IOH,                 /**< Output source current (FloatS1D) */
        DIGITAL_CONSTR_IOHR,                /**< Output source current high level range (FloatS1D) */
        DIGITAL_CONSTR_IOL,                 /**< Output sink current (FloatS1D) */
        DIGITAL_CONSTR_IOLR,                /**< Output source current low level range (FloatS1D) */
        DIGITAL_CONSTR_VREF,                /**< Reference voltage for the load (FloatS1D) */
        DIGITAL_CONSTR_VCH,                 /**< Transmission line high clamp level (FloatS1D) */
        DIGITAL_CONSTR_VCL,                 /**< Transmission line low clamp level (FloatS1D) */
        DIGITAL_CONSTR_RLV,                 /**< Resistive load value (FloatS1D) */
        DIGITAL_CONSTR_REG_SEND_WORD_SIZE,  /**< Register send word size (UnsignedS1D) */
        DIGITAL_CONSTR_DSP_SEND_WORD_SIZE,  /**< DSP send word size (UnsignedS1D) */
        DIGITAL_CONSTR_CAPTURE_WORD_SIZE,   /**< Capture word size (UnsignedS1D) */
        DIGITAL_CONSTR_CLV,                 /**< Capacitive load value (FloatS1D) */
        DIGITAL_CONSTR_VOH_HYSTERESIS,      /**< Comparator high hysteresis level (FloatS1D) */
        DIGITAL_CONSTR_VOL_HYSTERESIS       /**< Comparator low hysteresis level (FloatS1D) */
    };
    /** Digital built-in self-test status */
     enum DIGITAL_BIST_STATUS
    {
        DIGITAL_BIST_NONE,         /**< Indicates that the BIST data
                                    collection has not been done on the
                                    specific site. */
        DIGITAL_BIST_DONE,         /**< Indicates that the BIST data
                                    collection is complete and thus the
                                    Data is valid. */
        DIGITAL_BIST_TIMEOUT       /**< Indicates that the BIST data
                                    collection has timed out */
    };

    enum DIGITAL_SEND_TYPE
    {
        DIGITAL_SEND_PARALLEL,     /**< A parallel send */
        DIGITAL_SEND_SERIAL        /**< A serial send */
    };

    enum DIGITAL_CAPTURE_TYPE
    {
        DIGITAL_CAPTURE_PARALLEL,  /**< A parallel capture */
        DIGITAL_CAPTURE_SERIAL     /**< A serial capture */
    };

    enum DIGITAL_CMP_PATH
    {
        DIGITAL_CMP_VOL,           /**< Low comparator */
        DIGITAL_CMP_VOH            /**< High comparator */
    };

    enum DIGITAL_TRIGGER_MODE
    {
        DIGITAL_TRIGGER_EDGE,      /**< Generate a fixed-duration trigger pulse
                                        per input edge. */
        DIGITAL_TRIGGER_PULSE,     /**< Let input pulses go on Sync Bus unchanged. */
        DIGITAL_TRIGGER_LATCH      /**< Generate a fixed-duration trigger pulse
                                        upon the first input edge only. */
    };

    enum DIGITAL_CONNECT_PATH
    {
        DIGITAL_DCL_TO_DUT,        /**< DUT connected to DCL */
        DIGITAL_ABUS_TO_DUT,       /**< DUT connected to Analog Bus line 1 or 3 */
        DIGITAL_ALL_PATHS,         /**< All digital paths (disconnected) */
        DIGITAL_LIN_DCL_TO_DUT,    /**< DUT connected to LIN DCL path */
        DIGITAL_CAN_DCL_TO_DUT     /**< DUT connected to CAN DCL path */
    };

    enum DIGITAL_DRV_MODE
    {
        DIGITAL_DRV_MODE_PATTERN,  /**< Driver under pattern control */
        DIGITAL_DRV_MODE_LOW,      /**< Driver always low */
        DIGITAL_DRV_MODE_HIGH,     /**< Driver always high */
        DIGITAL_DRV_MODE_OFF,      /**< Driver always off. */
        DIGITAL_DRV_MODE_ON        /**< Driver always on. */
    };

    enum DIGITAL_CMP_MODE
    {
        DIGITAL_CMP_MODE_PATTERN,  /**< Compare under pattern control */
        DIGITAL_CMP_MODE_MASK,      /**< All fails disabled */
        DIGITAL_CMP_MODE_ACTIVE,   /**< Only active fails enabled */
        DIGITAL_CMP_MODE_FLOAT     /**< Only float fails enable  */
    };

    enum DIGITAL_DIFF_MODE
    {
        DIGITAL_DIFF_NONE,         /**< The pin is in not in differential mode. */
        DIGITAL_DIFF_INPUT,        /**< Pin is a differential DUT input. */
        DIGITAL_DIFF_OUTPUT,       /**< Pin is a differential DUT output. */
        DIGITAL_DIFF_BIDIRECT      /**< Pin is a differential bidirectional pin. */
    };

    enum DIGITAL_DRV_STATE
    {
        DIGITAL_DRV_STATE_OFF,     /**< Driver currently off */
        DIGITAL_DRV_STATE_LOW,     /**< Driver currently low */
        DIGITAL_DRV_STATE_HIGH,    /**< Driver currently high. */
    };

    enum DIGITAL_CMP_STATE
    {
        DIGITAL_CMP_STATE_LOW,     /**< Comparator currently low */
        DIGITAL_CMP_STATE_HIGH,    /**< Comparator currently high */
        DIGITAL_CMP_STATE_FLOAT,    /**< Comparators indicate a float level. */
        DIGITAL_CMP_STATE_REVERSE,   /**< indicates that the input 
                                         signal is above the Voh level and below the Vol level, 
                                         which only happens when Voh is programmed below Vol. */
        DIGITAL_CMP_STATE_UNKNOWN    /**< On DPIN96 only, both high and low can be reported by the hardware if a transition occurs at the 
                                          time of the read, true comparator state is unknown. */
    };

    enum DIGITAL_PATTERN_STATUS
    {
        DIGITAL_PATTERN_IDLE,      /**< No pattern is being executed. */
        DIGITAL_PATTERN_RUNNING,   /**< A non- keep-alive pattern is running. */
        DIGITAL_PATTERN_KAP        /**< A keep-alive pattern is running. */
    };

    enum DIGITAL_COUNTER
    {
        DIGITAL_CYCLE_COUNTER,          /**< Cycle counter */
        DIGITAL_INHIBIT_CYCLE_COUNTER,  /**< Cycle counter of inhibit cycles */
        DIGITAL_FAIL_COUNTER,           /**< Fail counter */
        DIGITAL_COUNTER_CA,             /**< CA counter */
        DIGITAL_COUNTER_CB,             /**< CB counter */
        DIGITAL_COUNTER_CC,             /**< CC counter */
        DIGITAL_COUNTER_CD              /**< CD counter */
    };

    enum DIGITAL_SEARCH_STATUS
    {
        DIGITAL_SEARCH_SUCCESSFUL,                 /**< Search successful */
        DIGITAL_SEARCH_NO_TRANSITION_FAIL,         /**< No transition during search, all pins fail */
        DIGITAL_SEARCH_NO_TRANSITION_PASS,         /**< No transition during search, all pins pass */
        DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS, /**< No fail-to-pass transition during search */
        DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL  /**< No pass-to-fail transition during search */
    };

    enum DIGITAL_SEARCH_ALGORITHM
    {
        DIGITAL_SEARCH_BINARY,               /**< A binary search */
        DIGITAL_SEARCH_LINEAR,               /**< A linear search */
        DIGITAL_SEARCH_BINARY_LINEAR,        /**< A coarse binary / fine linear search */
        DIGITAL_SEARCH_LINEAR_LINEAR,        /**< A coarse linear / fine linear search */
        DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL,  /**< A linear search for a pass-to-fail transition */
        DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS   /**< A linear search for a fail-to-pass transition */
    };

    enum DIGITAL_MEMORY_RESULT
    {
        DIGITAL_MEM_PASS,           /**< Indicates the test passed and there
                                     were no failing memory locations. */
        DIGITAL_MEM_FAIL,           /**< Indicates that there were failures in
                                     the memory. */
        DIGITAL_MEM_REPAIRABLE,     /**< Indicates that redundancy was
                                     defined and the result is a repairable
                                     memory. */
        DIGITAL_MEM_NON_REPAIRABLE, /**< Indicates that redundancy was
                                     defined and the result is a non
                                     repairable memory. */
        DIGITAL_MEM_DEAD,           /**< Indicates that the memory failed all
                                     positions. */
        DIGITAL_MEM_TIMEOUT         /**<  Timeout occurred during execution. */
    };

    enum DIGITAL_SEND_SWITCH_MODE
    {
        DIGITAL_SEND_SWITCH_START, /**< Start a send upon a START
                                    microinstruction. */
        DIGITAL_SEND_SWITCH_NEXT,  /**< Start a send with the very next NEXT
                                    microinstruction. */
        DIGITAL_SEND_SWITCH_LAST   /**< Start a send after the end of the current
                                    send. */
    };

    enum DIGITAL_PACK_MODE
    {
        DIGITAL_PACK_BY_PINS,      /**< Pack cycle information inside of pin
                                    information in a single 1D array. The
                                    cycle data will be formatted MSB to
                                    LSB representing ascending cycles. */

        DIGITAL_PACK_BY_CYCLE      /**< Pack pin information inside of cycle
                                    information in a single 1D array. The
                                    pin information will be formatted in
                                    MSB to LSB representing ascending
                                    index into the specified pin group. */
    };

    enum DIGITAL_MARKER_TYPE
    {
        DIGITAL_DRV_T1,            /**< Drive T1 marker */
        DIGITAL_DRV_T2,            /**< Drive T2 marker */
        DIGITAL_DRV_T3,            /**< Drive T3 marker */
        DIGITAL_DRV_T4,            /**< Drive T4 marker */
        DIGITAL_CMP_T1,            /**< Compare T1 marker */
        DIGITAL_CMP_T2,            /**< Compare T2 marker */
        DIGITAL_CMP_T3,            /**< Compare T3 marker */
        DIGITAL_CMP_T4             /**< Compare T4 marker */
    };

/// @cond DoNotProcess
    enum DIGITAL_LEVELS_TASK {
        DIGITAL_TASK_VIH,
        DIGITAL_TASK_VIL,
        DIGITAL_TASK_VIHVIL,
        DIGITAL_TASK_VOH,
        DIGITAL_TASK_VOL,
        DIGITAL_TASK_VOHVOL,
        DIGITAL_TASK_IOH,
        DIGITAL_TASK_IOL,
        DIGITAL_TASK_VREF,
        DIGITAL_TASK_IOHIOL,
        DIGITAL_TASK_VCH,
        DIGITAL_TASK_VCL,
        DIGITAL_TASK_VCHVCL,
        DIGITAL_TASK_RLV,
        DIGITAL_TASK_VREF_INITIALIZE,
        DIGITAL_TASK_CLV
    };
/// @endcond

/// @cond DoNotProcess
    enum BURST_TASK {
        TASK_PAT_WAIT = 1,              /**< Tasks associated with DIGITAL_PR_PB_PAT_TASK property */
        TASK_PAT_WAIT_RES,
        TASK_PAT_SET_JSRI,
        TASK_PAT_ABORT,
        TASK_PAT_EXEC_LAST
    };
/// @endcond

    //----------------------------------------------------------------------------------------------------------------------------

    typedef EnumS<DIGITAL_BIST_STATUS>       DigitalBISTStatusS;
    typedef EnumM<DIGITAL_BIST_STATUS>       DigitalBISTStatusM;

    typedef EnumS<DIGITAL_SEND_TYPE>         DigitalSendTypeS;

    typedef EnumS<DIGITAL_CAPTURE_TYPE>      DigitalCaptureTypeS;

    typedef EnumS<DIGITAL_CMP_PATH>          DigitalCmpPathS;
    typedef EnumM<DIGITAL_CMP_PATH>          DigitalCmpPathM;

    typedef EnumM1D<DIGITAL_CMP_PATH>        DigitalCmpPathM1D;

    typedef EnumS<DIGITAL_TRIGGER_MODE>      DigitalTriggerModeS;

    typedef EnumS<DIGITAL_CONNECT_PATH>      DigitalConnectPathS;
    typedef EnumM<DIGITAL_CONNECT_PATH>      DigitalConnectPathM;
    typedef EnumM1D<DIGITAL_CONNECT_PATH>    DigitalConnectPathM1D;

    typedef EnumS<DIGITAL_DRV_MODE>          DigitalDrvModeS;
    typedef EnumM<DIGITAL_DRV_MODE>          DigitalDrvModeM;
    typedef EnumM1D<DIGITAL_DRV_MODE>        DigitalDrvModeM1D;

    typedef EnumS<DIGITAL_CMP_MODE>          DigitalCmpModeS;
    typedef EnumM<DIGITAL_CMP_MODE>          DigitalCmpModeM;
    typedef EnumM1D<DIGITAL_CMP_MODE>        DigitalCmpModeM1D;

    typedef EnumS<DIGITAL_DIFF_MODE>         DigitalDiffModeS;
    typedef EnumM<DIGITAL_DIFF_MODE>         DigitalDiffModeM;
    typedef EnumM1D<DIGITAL_DIFF_MODE>       DigitalDiffModeM1D;

    typedef EnumS<DIGITAL_DRV_STATE>         DigitalDrvStateS;
    typedef EnumM<DIGITAL_DRV_STATE>         DigitalDrvStateM;
    typedef EnumM1D<DIGITAL_DRV_STATE>       DigitalDrvStateM1D;

    typedef EnumS<DIGITAL_CMP_STATE>         DigitalCmpStateS;
    typedef EnumM<DIGITAL_CMP_STATE>         DigitalCmpStateM;
    typedef EnumM1D<DIGITAL_CMP_STATE>       DigitalCmpStateM1D;

    typedef EnumS<DIGITAL_PATTERN_STATUS>    DigitalPatternStatusS;
    typedef EnumM<DIGITAL_PATTERN_STATUS>    DigitalPatternStatusM;
    typedef ArrayOfEnumM<DIGITAL_PATTERN_STATUS>  ArrayOfDigitalPatternStatusM;

    typedef EnumS<DIGITAL_COUNTER>           DigitalCounterS;

    typedef EnumS<DIGITAL_SEARCH_STATUS>     DigitalSearchStatusS;
    typedef EnumM<DIGITAL_SEARCH_STATUS>     DigitalSearchStatusM;

    typedef EnumS<DIGITAL_SEARCH_ALGORITHM>  DigitalSearchAlgorithmS;

    typedef EnumS<DIGITAL_MEMORY_RESULT>     DigitalMemoryResultS;
    typedef EnumM<DIGITAL_MEMORY_RESULT>     DigitalMemoryResultM;
    
    typedef EnumS<DIGITAL_SEND_SWITCH_MODE>  DigitalSendSwitchModeS;

    typedef EnumS<DIGITAL_PACK_MODE>         DigitalPackModeS;

    typedef EnumS<DIGITAL_MARKER_TYPE>       DigitalMarkerTypeS;
    typedef EnumM<DIGITAL_MARKER_TYPE>       DigitalMarkerTypeM;

  /** @} */
    //----------------------------------------------------------------------------------------------------------------------------

    /** @defgroup DIGITAL_STRUCTS Digital API Support Structs
    @{
    @ingroup DIGITALAPIs
    @par Description
    This section describes statements for control of all digital pins.
    */

    /** @brief Struct for DIGITAL.* marker info */
    struct DigitalMarkerInfoStruct
       /** All times on all markers. */
    {                                    
        DigitalEdgeEventM1D Events; /**< Edge events indexed by the #DIGITAL_MARKER_TYPE enumeration. */ 
        FloatM1D Times;             /**< Marker times indexed by the #DIGITAL_MARKER_TYPE enumeration. */                                   
    };


    /** @brief Struct for DIGITAL.* pattern fail result data */
    struct DigitalPackedFailsStruct
       /** Pattern fail result data. */
    {
        UnsignedM1D Data;           /**< Packed data representing the specified pins and cycles. */                                                                                                                
        UnsignedM DataWordSize;     /**< A number of UnsignedS values representing one data element.
                                         The total length of the data will be equal to this value 
                                         times the number of elements (pins or cycles). */    
        UnsignedM CycleCount;       /**< Number of cycles collected */
        UnsignedM1D FailCycles;     /**< Cycle counts of each fail location of the data in the same 
                                         order. */
    };

    /** @brief Struct for array of DIGITAL.* pattern fail result data */
    struct DigitalPackedFailsStructArray
       /** Pattern fail result data. */
    {
        ArrayOfUnsignedM1D Data;           /**< Packed data representing the specified pins and cycles. */
        ArrayOfUnsignedM DataWordSize;     /**< A number of UnsignedS values representing one data element.
                                                The total length of the data will be equal to this value
                                                times the number of elements (pins or cycles). */
        ArrayOfUnsignedM CycleCount;       /**< Number of cycles captured */
        ArrayOfUnsignedM1D FailCycles;     /**< Cycle counts of each fail location of the data in the same
                                                order. */
        ArrayOfStringS DomainNames;        /**< Domain name for each index of the array. Will be empty
                                                if the context is not configured for Multiple Time Domains. */
        ArrayOfIntS DataRatio;             /**< Data Ratio for each index of the array. */
    };

    /** @brief Struct for DIGITAL.* BIST data */
    struct DigitalBISTDataStruct
    {
        UnsignedM1D Data;           /**< Variable to stuff data read from BIST controller into. The 
                                         number of bits per site can be determined from the variable 
                                         size once it is stuffed. */
        DigitalBISTStatusM Stat;    /**< Status of collection */
    };

    /** @brief Struct for DIGITAL.* send data */
    struct DigitalSendInfoStruct
    {
        DigitalSendTypeS Type;              /**< Send type (parallel or serial) */
        PinML Pins;                         /**< Pins for which the capture is defined */
        StringS SendRef;                    /**< The name of the SendRef associated to a send definition */
        StringS GroupName;                  /**< The name of the group associated to a send definition */
        UnsignedS WordCount;                /**< The number of words in the send */
        UnsignedS WordSize;                 /**< Number of bits in the send word */
        WordOrientationS WordOrientation;   /**< Send word orientation (MSB or LSB first) */
    };

    /** @brief Struct for DIGITAL.* capture data */
    struct DigitalCaptureInfoStruct
    {
        DigitalCaptureTypeS Type;           /**< Capture type (parallel or serial) */
        PinML Pins;                         /**< Pins for which the capture is defined */
        StringS CaptureRef;                 /**< The name of the CaptureRef associated to a capture definition */
        UnsignedS MaxWords;                 /**< Maximum number of words in the capture */
        UnsignedS WordSize;                 /**< Number of bits in the capture word */
        WordOrientationS WordOrientation;   /**< Device word orientation (MSB or LSB first) */
    };

    /** @brief Struct for DIGITAL.* SyncRef info */
    struct DigitalSyncRefInfoStruct
    {
        DigitalSyncRefInfoStruct()
        {
            TriggerPin = UTL_VOID;
            TriggerCmpPath = DIGITAL_CMP_VOH;
            TriggerEdgeType = EDGE_RISING;
            TriggerMode = DIGITAL_TRIGGER_PULSE;
            ClockPin = UTL_VOID;
            ClockCmpPath = DIGITAL_CMP_VOH;
            ClockEdgeType = EDGE_RISING;
        }

        PinM TriggerPin;                    /**< Trigger pin */
        DigitalCmpPathS TriggerCmpPath;     /**< Comparator path for the trigger */
        EdgeTypeS TriggerEdgeType;          /**< Trigger edge polarity */
        DigitalTriggerModeS TriggerMode;    /**< Trigger mode */
        PinM ClockPin;                      /**< Clock pin */
        DigitalCmpPathS ClockCmpPath;       /**< Comparator path for the clock */
        EdgeTypeS ClockEdgeType;            /**< Clock edge polarity */
    };

    /** @brief Struct for DIGITAL.* pattern burst modes */
    struct DigitalBurstModes {
                                            // The following are a set of initializers that will reset the other fields to UTL_VOID.
                                            // Exceptions can be done by calling the closest initializer and then directly assigning
                                            // the remaining fields.
        DigitalBurstModes();
        DigitalBurstModes(const IntS &ignore_count);
        DigitalBurstModes(const DigitalCollectModeS &collect_mode, const IntS &collect_size);
        DigitalBurstModes(const IntS &ignore_count, const DigitalCollectModeS &collect_mode, const IntS &collect_size);

        IntS IgnoreCount;                   /**< @brief Ignore from start of burst until this cycle count */
                                            /**< @details Optional integer cycle count to inhibit fails from the beginning of 
                                                    the pattern burst. The hardware will inhibit failures up 
                                                    to and including the defined cycle count. Setting this 
                                                    value to negative one will indicate to the driver to use 
                                                    the PatternBurst definition. Setting this value to zero 
                                                    will disable the circuit from ignoring failures. On Multiple
                                                    Time Domain executions this count is expected to represent the
                                                    Reference Domain and DataRatio. */
        DigitalCollectModeS CollectMode;    /**< @brief User defined collection mode, will be merged with datalog control as needed */
                                            /**< @details Optional user defined functional data collection mode.
                                                  - DIGITAL_COLLECT_PATTERN - collect only the information that will be returned from the GetPatternInfo() method in the DigitalPatternInfoStruct.
                                                  - DIGITAL_COLLECT_PIN_FAILS - collect the GetPatternInfo record information and also pin information for failing pins. The pin information is returned from the GetPatternPinInfo() method in the DigitalPatternPinStruct.
                                                  - DIGITAL_COLLECT_ALL_PINS - collect the GetPatternInfo record and also pin information for all pins in the pattern. The pin information is returned from the GetPatternPinInfo() method in the DigitalPatternPinStruct.

                                                    This parameter and CollectSize must both be set to be able to collect pattern data. */
        IntS CollectSize;                   /**< @brief Number of failing cycles to collect, will be merged with datalog control as needed */
                                            /**< @details An integer defining the maximum number of failing cycles to 
                                                    collect information on. This parameter and CollectMode must both be 
                                                    set to be able to collect pattern data. 
                                                    The driver will collect up to the defined number of failures. */
    };
  /** @} */

}
