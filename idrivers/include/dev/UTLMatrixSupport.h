#pragma once
/*************************************************************************\
 * (c) Copyright 2002-2018, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#include "UTLProperty.h"
#include "dev/UnisonGDTSupport.h"

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
  @brief Definitions shared between generic and physical MATRIX drivers. 
  @ingroup Drivers */

/// @cond DoNotDocument
const char *const MATRIX_NAME = "matrix";
/// @endcond

namespace UTL {

    /// MATRIX driver property IDs.
    /** For backwards compatability add new enums to the end of the list. */
    enum MATRIX_PR {
        MATRIX_PR_PATH_CONNECT,		// Write - Read property.
        MATRIX_PR_LEAF_OPEN_CLOSE,	// Write - Read property.
        MATRIX_PR_INITIALIZE,		// Write method with PinML and no parameter.
        MATRIX_PR_SET_CURRENT_PIN,	// Write method to set the information about current pin.
        MATRIX_PR_GET_PIN_GROUP,	// Read method to return the name of group of pins.
        MATRIX_GDT_PR_RELAYCLOSE,	// Write - Read property.
        MATRIX_GDT_PR_RELAYOPEN,	// Write property.
        MATRIX_PR_STATE			// Write - Read property. MX RLY shadow
    };

    /// MATRIX GDT property IDs.
    /** For backwards compatability add new enums to the end of the list. */
    enum MATRIX_GDT_PR
    {
        MATRIX_GDT_PR_CONNECT_PIN_A,
        MATRIX_GDT_PR_CONNECT_PIN_B,
        MATRIX_GDT_PR_CONNECT_PIN_C,
        MATRIX_GDT_PR_CONNECT_PIN_D,
        MATRIX_GDT_PR_CONNECT_PIN_ALT_A,
        MATRIX_GDT_PR_CONNECT_PIN_ALT_B,

        MATRIX_GDT_PR_CONNECTION_MODE,

        MATRIX_GDT_PR_FORCE_ONLY_STATE,
        MATRIX_GDT_PR_SENSE_ONLY_STATE,
        MATRIX_GDT_PR_LOSENSE_ONLY_STATE,

        MATRIX_GDT_OP_TRACKING_CONN,
        MATRIX_GDT_OP_FORCE_ONLY_CONN,
        MATRIX_GDT_OP_SENSE_ONLY_CONN,
        MATRIX_GDT_OP_LOSENSE_ONLY_CONN,

        MATRIX_GDT_OP_TRACKING_DISCONN,
        MATRIX_GDT_OP_FORCE_ONLY_DISCONN,
        MATRIX_GDT_OP_SENSE_ONLY_DISCONN,
        MATRIX_GDT_OP_LOSENSE_ONLY_DISCONN,

        MATRIX_GDT_PR_RELAY_CONNECT_MH,
        MATRIX_GDT_PR_RELAY_CONNECT_2_MH,
        MATRIX_GDT_PR_RELAY_CONNECT_A_MH,
        MATRIX_GDT_PR_RELAY_CONNECT_B_MH,
        MATRIX_GDT_PR_RELAY_CONNECT_C_MH,
        MATRIX_GDT_PR_RELAY_CONNECT_D_MH,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_MH,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_MH,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_MH,

        MATRIX_GDT_PR_RELAY_CONNECT_ML,
        MATRIX_GDT_PR_RELAY_CONNECT_2_ML,
        MATRIX_GDT_PR_RELAY_CONNECT_A_ML,
        MATRIX_GDT_PR_RELAY_CONNECT_B_ML,
        MATRIX_GDT_PR_RELAY_CONNECT_C_ML,
        MATRIX_GDT_PR_RELAY_CONNECT_D_ML,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_ML,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_ML,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_ML,

        MATRIX_GDT_PR_RELAY_CONNECT_DZ,
        MATRIX_GDT_PR_RELAY_CONNECT_A_DZ,
        MATRIX_GDT_PR_RELAY_CONNECT_B_DZ,
        MATRIX_GDT_PR_RELAY_CONNECT_C_DZ,
        MATRIX_GDT_PR_RELAY_CONNECT_D_DZ,

        MATRIX_GDT_PR_RELAY_CONNECT,
        MATRIX_GDT_PR_RELAY_CONNECT_A,
        MATRIX_GDT_PR_RELAY_CONNECT_B,
        MATRIX_GDT_PR_RELAY_CONNECT_C,
        MATRIX_GDT_PR_RELAY_CONNECT_D,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_A,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_B,

        MATRIX_GDT_PR_RELAY_CONNECT_HF,
        MATRIX_GDT_PR_RELAY_CONNECT_A_HF,
        MATRIX_GDT_PR_RELAY_CONNECT_B_HF,
        MATRIX_GDT_PR_RELAY_CONNECT_C_HF,
        MATRIX_GDT_PR_RELAY_CONNECT_D_HF,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HF,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HF,

        MATRIX_GDT_PR_RELAY_CONNECT_LF,
        MATRIX_GDT_PR_RELAY_CONNECT_A_LF,
        MATRIX_GDT_PR_RELAY_CONNECT_B_LF,
        MATRIX_GDT_PR_RELAY_CONNECT_C_LF,
        MATRIX_GDT_PR_RELAY_CONNECT_D_LF,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LF,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LF,

        MATRIX_GDT_PR_RELAY_CONNECT_HS,
        MATRIX_GDT_PR_RELAY_CONNECT_A_HS,
        MATRIX_GDT_PR_RELAY_CONNECT_B_HS,
        MATRIX_GDT_PR_RELAY_CONNECT_C_HS,
        MATRIX_GDT_PR_RELAY_CONNECT_D_HS,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HS,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HS,

        MATRIX_GDT_PR_RELAY_CONNECT_LS,
        MATRIX_GDT_PR_RELAY_CONNECT_A_LS,
        MATRIX_GDT_PR_RELAY_CONNECT_B_LS,
        MATRIX_GDT_PR_RELAY_CONNECT_C_LS,
        MATRIX_GDT_PR_RELAY_CONNECT_D_LS,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LS,
        MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LS,

        MATRIX_GDT_PR_CONNECT_PIN_A_LF,
        MATRIX_GDT_PR_CONNECT_PIN_B_LF,
        MATRIX_GDT_PR_CONNECT_PIN_C_LF,
        MATRIX_GDT_PR_CONNECT_PIN_D_LF,
        MATRIX_GDT_PR_CONNECT_PIN_ALT_A_LF,
        MATRIX_GDT_PR_CONNECT_PIN_ALT_B_LF,
        
        MATRIX_GDT_PR_RELAY_CONNECT_HF_VI,
        MATRIX_GDT_PR_RELAY_CONNECT_LS_WR,
        
        MATRIX_GDT_PR_CONNECT_PIN_A_MH,
        MATRIX_GDT_PR_CONNECT_PIN_B_MH,
        MATRIX_GDT_PR_CONNECT_PIN_C_MH,
        MATRIX_GDT_PR_CONNECT_PIN_D_MH,
        MATRIX_GDT_PR_CONNECT_PIN_ALT_A_MH,
        MATRIX_GDT_PR_CONNECT_PIN_ALT_B_MH,
        
        MATRIX_GDT_PR_CONNECT_PIN_A_ML,
        MATRIX_GDT_PR_CONNECT_PIN_B_ML,
        MATRIX_GDT_PR_CONNECT_PIN_C_ML,
        MATRIX_GDT_PR_CONNECT_PIN_D_ML,
        MATRIX_GDT_PR_CONNECT_PIN_ALT_A_ML,
        MATRIX_GDT_PR_CONNECT_PIN_ALT_B_ML,
        
        MATRIX_GDT_PR_RELAY_CONNECT_HG,
        MATRIX_GDT_PR_RELAY_CONNECT_HG_VI
    };

    enum MATRIX_GDT_RELAY_ID {
    MATRIX_GDT_RELAY_ID_NONE = 0, // Special case for no selection.

    MATRIX_GDT_RELAY_ID_A_DZ, MATRIX_GDT_RELAY_ID_B_DZ, MATRIX_GDT_RELAY_ID_C_DZ, MATRIX_GDT_RELAY_ID_D_DZ,

    MATRIX_GDT_RELAY_ID_A_HF, MATRIX_GDT_RELAY_ID_B_HF, MATRIX_GDT_RELAY_ID_C_HF, MATRIX_GDT_RELAY_ID_D_HF,
    MATRIX_GDT_RELAY_ID_ALTA_HF, MATRIX_GDT_RELAY_ID_ALTB_HF, MATRIX_GDT_RELAY_ID_X_HF, MATRIX_GDT_RELAY_ID_Y_HF,
    MATRIX_GDT_RELAY_ID_A_LF, MATRIX_GDT_RELAY_ID_B_LF, MATRIX_GDT_RELAY_ID_C_LF, MATRIX_GDT_RELAY_ID_D_LF,
    MATRIX_GDT_RELAY_ID_ALTA_LF, MATRIX_GDT_RELAY_ID_ALTB_LF, MATRIX_GDT_RELAY_ID_X_LF, MATRIX_GDT_RELAY_ID_Y_LF,
    MATRIX_GDT_RELAY_ID_A_HS, MATRIX_GDT_RELAY_ID_B_HS, MATRIX_GDT_RELAY_ID_C_HS, MATRIX_GDT_RELAY_ID_D_HS,
    MATRIX_GDT_RELAY_ID_ALTA_HS, MATRIX_GDT_RELAY_ID_ALTB_HS, MATRIX_GDT_RELAY_ID_X_HS, MATRIX_GDT_RELAY_ID_Y_HS,
    MATRIX_GDT_RELAY_ID_A_LS, MATRIX_GDT_RELAY_ID_B_LS, MATRIX_GDT_RELAY_ID_C_LS, MATRIX_GDT_RELAY_ID_D_LS,
    MATRIX_GDT_RELAY_ID_ALTA_LS, MATRIX_GDT_RELAY_ID_ALTB_LS, MATRIX_GDT_RELAY_ID_X_LS, MATRIX_GDT_RELAY_ID_Y_LS,
    MATRIX_GDT_RELAY_ID_A_MH, MATRIX_GDT_RELAY_ID_B_MH, MATRIX_GDT_RELAY_ID_C_MH, MATRIX_GDT_RELAY_ID_D_MH,
    MATRIX_GDT_RELAY_ID_ALTA_MH, MATRIX_GDT_RELAY_ID_ALTB_MH, MATRIX_GDT_RELAY_ID_X_MH, MATRIX_GDT_RELAY_ID_Y_MH,
    MATRIX_GDT_RELAY_ID_A_ML, MATRIX_GDT_RELAY_ID_B_ML, MATRIX_GDT_RELAY_ID_C_ML, MATRIX_GDT_RELAY_ID_D_ML,
    MATRIX_GDT_RELAY_ID_ALTA_ML, MATRIX_GDT_RELAY_ID_ALTB_ML, MATRIX_GDT_RELAY_ID_X_ML, MATRIX_GDT_RELAY_ID_Y_ML,
    MATRIX_GDT_RELAY_ID_HF, //instrument relays
    MATRIX_GDT_RELAY_ID_LF,
    MATRIX_GDT_RELAY_ID_HS,
    MATRIX_GDT_RELAY_ID_LS,
    MATRIX_GDT_RELAY_ID_MH,
    MATRIX_GDT_RELAY_ID_ML,
    MATRIX_GDT_RELAY_ID_DZ,
    MATRIX_GDT_RELAY_ID_MAX
    };

    typedef EnumM2D<MATRIX_GDT_RELAY_ID> MatrixGDTRelayID2D;

    /// A structure for passing to the MATRIX_PR_PATH_CONNECT property.
    struct UTL_MATRIX_PATH_CONNECT_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// matrix pins
        const PinML&                      Pins;
        /// Connect state (ON/OFF)
        const MatrixConnectModeM1D&       Mode;

        /// Connect state (ON/OFF)
        ConnectStateM1D&                  State;

        /// Constructor - saves the values
        UTL_MATRIX_PATH_CONNECT_STRUCT
        (
             const PinML&                  pins,
             const MatrixConnectModeM1D&   mode,
             ConnectStateM1D&              state
        ) 
        : Pins(pins), Mode(mode), State(state)
            { }
    };

    struct UTL_MATRIX_RELAY_STATE_STRUCT : public UTL_GENERIC_STRUCT
    {
    	MatrixGDTRelayID2D&		RelaysId;
    	MATRIX_CONNECT_MODE&	Mode;

    	UTL_MATRIX_RELAY_STATE_STRUCT(MatrixGDTRelayID2D &relaysId, MATRIX_CONNECT_MODE &mode)
    	: RelaysId(relaysId), Mode(mode)
    	{}
    };

    struct UTL_MATRIX_GET_PIN_GROUP_STRUCT : public UTL_GENERIC_STRUCT
    {
    	PinML&					Pins;
    	UTL::StringS1D&			PinsNames;

    	UTL_MATRIX_GET_PIN_GROUP_STRUCT(PinML &pins, UTL::StringS1D &pinsNames)
    	: Pins(pins), PinsNames(pinsNames)
    	{}
    };
    enum MATRIX_PATH
    {
    	NO_MATRIX_PATH = 0,
    	MATRIX_PATH_A_HF = 1,			//0
    	MATRIX_PATH_B_HF = 2,			//1
    	MATRIX_PATH_C_HF = 4,			//2
    	MATRIX_PATH_D_HF = 8,			//3
    	MATRIX_PATH_ALTA_HF = 16,		//4
    	MATRIX_PATH_ALTB_HF = 32,		//5
    	MATRIX_PATH_A_LF = 64,			//6
    	MATRIX_PATH_B_LF = 128,			//7
    	MATRIX_PATH_C_LF = 256,			//8
    	MATRIX_PATH_D_LF = 512,			//9
    	MATRIX_PATH_ALTA_LF = 1024,		//10
    	MATRIX_PATH_ALTB_LF = 2048,		//11
    	MATRIX_PATH_A_HS = 4096,		//12
    	MATRIX_PATH_B_HS = 8192,		//13
    	MATRIX_PATH_C_HS = 16384,		//14
    	MATRIX_PATH_D_HS = 32768,		//15
    	MATRIX_PATH_ALTA_HS = 65536,		//16
    	MATRIX_PATH_ALTB_HS = 131072,		//17
    	MATRIX_PATH_A_LS = 262144,		//18
    	MATRIX_PATH_B_LS = 524288,		//19
    	MATRIX_PATH_C_LS = 1048576,		//20
    	MATRIX_PATH_D_LS = 2097152,		//21
    	MATRIX_PATH_ALTA_LS = 4194304,		//22
    	MATRIX_PATH_ALTB_LS = 8388608		//23

    };
    /// GDT class for use in MATRIX drivers 
    class MATRIX_GDT_Instrument : public UTL_GDT_INSTRUMENT
    {
        public:

            /// Constructor
            MATRIX_GDT_Instrument(int hw_type) : UTL_GDT_INSTRUMENT("MATRIX", hw_type)
                { }

            ~MATRIX_GDT_Instrument()
                { }

            /// Initializes the GDT properties;
            int	 Initialize();	

            /// Loads the enumerations and the panel XMLs. 
            /** Must be implemented in derived classes. */
            virtual void InitializeSpecific();	

            /// Updates the GDT properties from the hardware.
            void GetProperties(const PinML& pins);

            /// Checks for interrelated GDT properties upon user interaction.
            void CheckProperties(const PinM&  pin);

            /// Updates the hardware from the GDT properties.
            void ApplyProperties(const PinM&  pin);

            /// Executes a GDT operation.
            void DoOperation(const PinML& pins, int operation);
	protected:
			void UpdateGdtState   (UTL::SITE, const UTL::PinML&, int, MATRIX_GDT_RELAY_ID, const MatrixGDTRelayID2D&);
			bool UpdateRelayChange(UTL::SITE, const UTL::PinM&,  int, MATRIX_GDT_RELAY_ID, MatrixGDTRelayID2D &close, MatrixGDTRelayID2D &open);
	private: // Disallow copies of any kind
			MATRIX_GDT_Instrument(const MATRIX_GDT_Instrument&);
			MATRIX_GDT_Instrument &operator=(const MATRIX_GDT_Instrument&);
    };

    /// MATRIX GDT pannels.
    enum MATRIX_GDT_PANEL
    {
        /// Main MATRIX GDT panel
        MATRIX_GDT_PANEL_MAIN
    };

}
