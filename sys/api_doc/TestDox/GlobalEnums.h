////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      GlobalEnums.h
// Created:     Aug 20, 2007
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2007/08/20       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(GLOBALENUMS_H)
#define GLOBALENUMS_H

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

// ENUM DECLARATIONS ***********************************************************
// UTL NAMESPACE
namespace UTL
{
    /** @file
    @brief Defines @ref GlobalEnums "Global Enums", including #TM_RESULT */
    /**
    @defgroup GlobalEnums Global Enums
    @{ */
    enum TM_RESULT
    {
        TM_PASS,                   ///< Test passed.
        TM_FAIL,                   ///< Test failed.
        TM_NOTEST,                 ///< Test was not executed.
        TM_PARAM_FAIL,             ///< Parameter check failed.
        TM_REPAIRABLE,             ///< Repairable memory result
        TM_TIMEOUT                 ///< Timeout occurred during execution.
    };

    enum CONNECT_STATE
    {
        CONNECT_OFF,               ///< A connection is not present. 
        CONNECT_ON                 ///< A connection is present.
    };

    enum COLLECT_MODE
    {
        COLLECT_RESET,             ///< Reset a container before adding to it.
        COLLECT_ACCUMULATE         ///< Preserves the contents of a container to
                                   ///< accumulate additional data
    };

    enum WORD_ORIENTATION
    {
        WORD_MSB_FIRST,            ///< A word will be transmitted MSB first
        WORD_LSB_FIRST             ///< A word will be transmitted LSB first
    };

    enum EDGE_TYPE
    {
        EDGE_RISING,               ///< Rising edge
        EDGE_FALLING               ///< Falling edge
    };

	enum MEASURE_METHOD
    {
        MEASURE_PARALLEL,          ///< Parallel measure
        MEASURE_SERIAL             ///< Serial measure
    };

    enum OPTIMIZATION_METHOD
    {
        OPTIMIZE_FOR_SPEED,        ///< Optimize the method for speed
        OPTIMIZE_FOR_ACCURACY      ///< Optimize the method for accuracy
    };

    enum ERR_CODE
    {
        ERR_INVALID_PIN,           ///< blah blah
        ERR_PARAMETER_OUT_OF_RANGE ///<  blah blah blah blah
    }
    //--------------------------------------------------------------------------
    // Temporary for now -- Global Structured Types
    typedef EnumS<TM_RESULT>                 TMResultS;
    typedef EnumM<TM_RESULT>                 TMResultM;
    typedef EnumS1D<TM_RESULT>               TMResultS1D;
    typedef EnumM1D<TM_RESULT>               TMResultM1D;

    typedef EnumS<CONNECT_STATE>             ConnectStateS;
    typedef EnumM<CONNECT_STATE>             ConnectStateM;
    typedef EnumM1D<CONNECT_STATE>           ConnectStateM1D;

    typedef EnumS<COLLECT_MODE>              CollectModeS;
    typedef EnumM<COLLECT_MODE>              CollectModeM;

    typedef EnumS<WORD_ORIENTATION>          WordOrientationS;

    typedef EnumS<EDGE_TYPE>                 EdgeTypeS;
    typedef EnumM<EDGE_TYPE>                 EdgeTypeM;
    typedef EnumM1D<EDGE_TYPE>               EdgeTypeM1D;

    typedef EnumS<MEASURE_METHOD>       	 MeasureMethodS;
    typedef EnumS<OPTIMIZATION_METHOD>       OptimizationMethodS;
    /** @} */
    
    class EnumStuff {
    public:     
    /**
    @par Synopsis

    result = AddMe(a, b);
    @par Description
            
    Adds two numbers and returns the sum.
    @param[in] a 1<sup>st</sup> operand.
    @param[in] b 2<sup>nd</sup> operand.
    @return      Sum of a + b.       
            
    */
	FloatS AddMe(FloatS a, FloatS b);   
        
    }

}

//------------------------------------------------------------------------------

#endif // GLOBALENUMS_H
