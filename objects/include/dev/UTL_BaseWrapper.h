/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include <stdint.h>
#include "StringVars.h"

#ifndef EV_NS
#define EV_NS(s) (((s) != NULL) ? (s) : "(Null)")
#endif

#ifndef UTL_MAKE_MASK
#define UTL_MAKE_MASK(size) (~((~0U >> size) << size))
#else
#error UTL_MAKE_MASK is already defined
#endif

/// @file
/// @brief Defines @ref ModelSupport "Object Model Interface" object APIs 
/// @defgroup BaseModelSupport Base Model Support structure
/// @ingroup ModelSupport
/// @par Description
/// The Model Support API is provided to provide the driver developer with ability to integrate with the
/// Unison user model objects. The feature is provided as events that are sent to the physical drivers and
/// a set of APIs for the driver to use to interface with the use model objects. The events are implemented
/// as a set of physical driver properties that are called by the use model objects to do tasks such as 
/// allocate, resolve, load, and execute. Each use model object is supplied as an addition API beyond the
/// user level syntax called object access. The user level syntax is provided in the Unison release and is
/// used by the application users. The Model Support layer is provided in the 3rd party interface.
/// @{
// ***************************************************************************** 
// The UTLBaseWrapper class is used as the base class for any wrapper class in the
// Model support. The wrapper classes are used to give driver developers access to
// enVision objects but allows LTX-Credence to control the access and also allows
// us to isolate the enVision object include files away from the driver developer.
// ***************************************************************************** 
/// @brief Base class for Model Support objects that are extensions of Use Model objects.
/// @par
/// The UTLBaseWrapper class is designed as the base class for a lightweight class that can 
/// can be created from an unsigned int value. The unsigned int is typically supplied by the
/// Model Support object events. But most of the Object Access objects also supply the number
/// via the GetIdentifier method. The base class is not intended for direct use.

class UTLBaseWrapper {
    public:
/// @cond DoNotProcess
        enum WrapperType {
            INVALID_OBJ,                        // No object defined
            WFTNAME,                            // EV_WFTNameId object
            GCELL,                              // EVP_GCell object
            GWID,                               // EVP_Gwid object
	    SPARE_000,                          // Spare
	    WFC_COMP_CELL2,                     // Extended version of WFCompiler Composite Cell (WFC_COMP_CELL)
            CCELL,                              // Used by UTLLevels support object
	    SPARE_002,                          // Spare
            PAT_LABEL,                          // EV_Plid object
            BURST_LDR,                          // UTL_BurstLoader object
            PATTERN,                            // TIPattern object
	    SPARE_003,                          // Spare
            TRANSLATION,                        // Translation object
            PIN_TYPE,                           // EVO_PinType object
            WF_CAPTURE,                         // Waveform capture object.
            CALIBRATION,                        // EVO_Calibration object
            SYNC,                               // EVO_SyncReference object
	    SPARE_004,                          // Spare
	    SPARE_005,                          // Spare
            PATTERN_WORK_SPACE,                 // WSVectorDataStorage object
	    SPARE_006,                          // Spare
	    SPARE_007,                          // Spare
	    SPARE_008,                          // Spare
	    TIMING_RESOLVER,                    // UTL_TimingResolver object
            FLOW_NODE,                          // UTL_FlowNode object
            DIGITAL_SETUP,                      // UTLDigitalSetupSupport object
            NAMESPACE,                          // NameSpace object
            SRC_PATLV,                          // Source pattern object
            INTSR_PATLV,                        // Instrument Specific pattern object
            ALIAS_MAP,                          // UNO_AliasMap object
            BURST_EXEC,                         // UTL_GenBurstExec object
            WFC_PIN_MODE,                       // WFCompiler PinMode info
            WFC_COMP_CELL,                      // WFCompiler Composite Cell
            WFC_WFT_GROUP,                      // WFCompiler Group by WaveformTable
            WFC_COMP,                           // WFCompiler class
            PATTERN_VECTOR_ID,                  // Pattern VectorId object
            PATTERN_SELECT_ID,                  // EVP_PSELID object 
            PATTERN_DIRECTION_ID,               // EVP_IdDir  object 
            DOMAIN_GWID_ID,                     // UTLDomainGWidSupport
            DOMAIN_PSEL_ID,                     // UTLDomainPatSelIdSupport
            DOMAIN_DIR_ID,                      // UTLDomainDirIdSupport
            PINLIST_ID,                         // UTLPinListIdSupport
            NUM_OBJS
        };
/// @endcond

	/// Error type enumeration used for DisplayError() API
	enum ErrorType {
	    Advisory,				///< Just show the string and let them suppress it
	    Warning,				///< Make sure they see the warning but continue
	    Critical,				///< Will abort execution and reset
	    YesNo				///< Ask a question and get a bool (true for yes, false for no) back
	};

/// @cond DoNotProcess
	static const unsigned int InvalidID = 0xFFFFFFFF;
	static const unsigned int InvalidPin = 0x3FFFF;
	static const unsigned int InvalidSlice = 0x3FF;
	union UTLBaseID {
	    int64_t Word;
	    struct {
		unsigned int ID;
		WrapperType Type   :	8;	// object type
		unsigned int Pin   :   14;	// optional DUT pin number - up to 16383
                unsigned int Slice :   10;	// optional Slice index - up to 1023
	    };
	    UTLBaseID(int64_t word) : Word(word)
	    {
	    }
	    UTLBaseID(const WrapperType type, const unsigned int id, int pin = InvalidPin, int slice = InvalidSlice) : ID(id), Type(type), Pin(pin), Slice(slice)
	    {
	    }
	};
/// @endcond

	~UTLBaseWrapper()
	{
	    ID.Word = InvalidID;
	}

	UTLBaseWrapper &operator = (const UTLBaseWrapper &ot)
	{
	    UTLBaseID temp(ot.ID.Word);
	    if (temp.Type == ID.Type)
	    	ID.Word = ot.ID.Word;
	    else {
		ID.ID = InvalidID;
		ID.Pin = InvalidPin & UTL_MAKE_MASK(14);
		ID.Slice = InvalidSlice;
	    }
	    return *this;
	}
	UTLBaseWrapper &operator = (int64_t word)
	{
	    UTLBaseID temp(word);
	    if (temp.Type == ID.Type)
	    	ID.Word = word;
	    else {
		ID.ID = InvalidID;
		ID.Pin = InvalidPin & UTL_MAKE_MASK(14);
		ID.Slice = InvalidSlice;
	    }
	    return *this;
	}

	operator unsigned int() const
	{
	    return ID.ID;
	}
	bool Valid() const
	{
	    return ((ID.Type > INVALID_OBJ) && (ID.Type < NUM_OBJS) && (ID.ID < InvalidID)) ? true : false;
	}
	void SetID(const unsigned int id)
	{
	     ID.ID = id;
	}
	const unsigned int GetID() const
	{
	     return ID.ID;
	}
	void SetPin(const int pin)
	{
	     ID.Pin = (pin >= 0) ? pin : InvalidPin;
	}
	const unsigned int GetPin() const
	{
	     return ID.Pin;
	}
	void SetSlice(const int slice)
	{
	     ID.Slice = (slice >= 0) ? slice : InvalidSlice;
	}
	const unsigned int GetSlice() const
	{
	     return ID.Slice;
	}

	static bool DisplayError(int hw_type, ErrorType err_type, const UTL::StringS &message);
	static bool DisplayError(int hw_type, ErrorType err_type, const UTL::StringS &message, const UTL::PinML &pins);
    private:
	UTLBaseID ID;
	UTLBaseWrapper();			// Make it illegal
    protected:
	UTLBaseWrapper(WrapperType type) : ID(type, InvalidID)
	{
	}
	UTLBaseWrapper(WrapperType type, unsigned int id) : ID(type, id)
	{
	}
	UTLBaseWrapper(WrapperType type, unsigned int id, int pin) : ID(type, id, pin)
	{
	}
	UTLBaseWrapper(const UTLBaseWrapper &ot) : ID(ot.ID.Word)
	{
	}
};
/// @}

