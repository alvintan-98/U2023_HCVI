/*************************************************************************\
* (c) Copyright 2002-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// generic matrix driver - apps

#include "UnisonDriver.h"
#include "matrix.h"
#include <vector>
#include <fstream>

static const char *MATRIX_VERSION = BUILD_ID;

#define	READ_ONLY						false
#define	WRITEABLE						true
#define	NO_UNITS						NULL
#define	UTL_GDT_SYNTAX( func, pins ) 	func( pins )

namespace UTL {
  UTL_MATRIX MATRIX; // useless since all methods are static be still define for completeness
}
extern MATRIX_DRIVER* MATRIXDriver;

//--------------------------------------------------------------------------------------------------------------------------
// MATRIX_DRIVER Class
//--------------------------------------------------------------------------------------------------------------------------

// store a copy of property manager here
static UTL_PROPERTY_MANAGER *matrixPropertyManager;
static UTL_PROPERTY_MANAGER *VIPropMan;
static UTL_PROPERTY_MANAGER *TMUPropMan;
static UTL_DELAY_MANAGER    *DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

// constructor creates single object
MATRIX_DRIVER::MATRIX_DRIVER()
: UTL_DRIVER( MATRIX_NAME, MATRIX_VERSION, UTL_DRIVER_TYPE_GENERIC_APPS ) {
}

void MATRIX_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
	  UTL_DRIVER::Initialize( driver_mode );

	// register property names
    // parameters are:    id(enum)            name          units  type(internal/external)     value type
    RegisterPropertyName( MATRIX_PR_PATH_CONNECT, "Path_connect", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );
    RegisterPropertyName( MATRIX_PR_LEAF_OPEN_CLOSE, "Leaf_OpenClose", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );
    RegisterPropertyName( MATRIX_PR_INITIALIZE, "Initialize", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName( MATRIX_PR_SET_CURRENT_PIN, "Set_Current_Pin", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_S1D);
    RegisterPropertyName( MATRIX_PR_GET_PIN_GROUP, "Get_Pin_Group", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( MATRIX_GDT_PR_RELAYCLOSE, "Relay_Close", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( MATRIX_GDT_PR_RELAYOPEN, "Relay_Open", "",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( MATRIX_PR_STATE, "Connect_State", "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );

  // DCV Dispatcher
  //<F2>RegisterPropertyName(MATRIX_PR_DCV_DISPATCH, "3rd party diag dispatch for MATRIX", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // save the property manager for future use
    matrixPropertyManager = MATRIXDriver->GetPropertyManager();
    VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
    TMUPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(TMU_NAME);
}


//--------------------------------------------------------------------------------------------------------------------------
// Create the GDT properties and a single GDT panel that will be common to all physical drivers for the MATRIX instruments.
//--------------------------------------------------------------------------------------------------------------------------
int MATRIX_GDT_Instrument::Initialize ()	
{
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_A,     		new UTL_GDT_PROPERTY("Connect Pin A",     		GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin A"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_B,     		new UTL_GDT_PROPERTY("Connect Pin B",     		GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin B"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_C,     		new UTL_GDT_PROPERTY("Connect Pin C",     		GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin C"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_D,     		new UTL_GDT_PROPERTY("Connect Pin D",     		GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin D"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_ALT_A, 		new UTL_GDT_PROPERTY("Connect Pin Alt A", 		GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin AltA"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_ALT_B, 		new UTL_GDT_PROPERTY("Connect Pin Alt B", 		GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin AltB"));
    
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_A_LF,     	new UTL_GDT_PROPERTY("Connect Pin A LF",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin A LF"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_B_LF,     	new UTL_GDT_PROPERTY("Connect Pin B LF",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin B LF"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_C_LF,     	new UTL_GDT_PROPERTY("Connect Pin C LF",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin C LF"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_D_LF,     	new UTL_GDT_PROPERTY("Connect Pin D LF",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin D LF"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_ALT_A_LF, 	new UTL_GDT_PROPERTY("Connect Pin Alt A LF", 	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin AltA LF"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_ALT_B_LF, 	new UTL_GDT_PROPERTY("Connect Pin Alt B LF", 	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin AltB LF"));

    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_A_MH,      new UTL_GDT_PROPERTY("Connect Pin A MH",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin A MH"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_B_MH,      new UTL_GDT_PROPERTY("Connect Pin B MH",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin B MH"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_C_MH,      new UTL_GDT_PROPERTY("Connect Pin C MH",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin C MH"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_D_MH,      new UTL_GDT_PROPERTY("Connect Pin D MH",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin D MH"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_ALT_A_MH,  new UTL_GDT_PROPERTY("Connect Pin Alt A MH",  GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin Alt A MH"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_ALT_B_MH,  new UTL_GDT_PROPERTY("Connect Pin Alt B MH",  GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin Alt B MH"));

    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_A_ML,      new UTL_GDT_PROPERTY("Connect Pin A ML",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin A ML"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_B_ML,      new UTL_GDT_PROPERTY("Connect Pin B ML",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin B ML"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_C_ML,      new UTL_GDT_PROPERTY("Connect Pin C ML",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin C ML"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_D_ML,      new UTL_GDT_PROPERTY("Connect Pin D ML",     	GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin D ML"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_ALT_A_ML,  new UTL_GDT_PROPERTY("Connect Pin Alt A ML",  GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin Alt A ML"));
    RegisterProperty(MATRIX_GDT_PR_CONNECT_PIN_ALT_B_ML,  new UTL_GDT_PROPERTY("Connect Pin Alt B ML",  GDT_PROPERTY_TYPE_STRING, 	NULL, 	READ_ONLY, 		"Connect pin Alt B ML"));

    RegisterProperty(MATRIX_GDT_PR_CONNECTION_MODE,			new UTL_GDT_PROPERTY("Sense Tracks Force",		GDT_PROPERTY_TYPE_BOOLEAN,	NULL,	true,	    "Sense relays Tracks Force"));

    RegisterProperty(MATRIX_GDT_PR_FORCE_ONLY_STATE,       	new UTL_GDT_PROPERTY("Force Only LED",         	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Force Only Connection State"));
    RegisterProperty(MATRIX_GDT_PR_SENSE_ONLY_STATE,       	new UTL_GDT_PROPERTY("Sense Only LED",         	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Sense Only Connection State"));
    RegisterProperty(MATRIX_GDT_PR_LOSENSE_ONLY_STATE,     	new UTL_GDT_PROPERTY("LO Sense Only LED",      	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Lo Sense Only Connection State"));

    RegisterOperation(MATRIX_GDT_OP_TRACKING_CONN,       	new UTL_GDT_OPERATION("Conn Tracking") );
    RegisterOperation(MATRIX_GDT_OP_FORCE_ONLY_CONN,       	new UTL_GDT_OPERATION("Conn Force Only") );
    RegisterOperation(MATRIX_GDT_OP_SENSE_ONLY_CONN,       	new UTL_GDT_OPERATION("Conn Sense Only") );
    RegisterOperation(MATRIX_GDT_OP_LOSENSE_ONLY_CONN,     	new UTL_GDT_OPERATION("Conn LO Sense Only") );

    RegisterOperation(MATRIX_GDT_OP_TRACKING_DISCONN,       new UTL_GDT_OPERATION("Disconn Tracking") );
    RegisterOperation(MATRIX_GDT_OP_FORCE_ONLY_DISCONN,     new UTL_GDT_OPERATION("Disconn Force Only") );
    RegisterOperation(MATRIX_GDT_OP_SENSE_ONLY_DISCONN,     new UTL_GDT_OPERATION("Disconn Sense Only") );
    RegisterOperation(MATRIX_GDT_OP_LOSENSE_ONLY_DISCONN,   new UTL_GDT_OPERATION("Disconn LO Sense Only") );

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_MH,       	new UTL_GDT_PROPERTY("Relay Connect MH",       	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Relay Connection"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_2_MH,     	new UTL_GDT_PROPERTY("Relay Connect 2 MH",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Relay Connection Alt 2"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_A_MH,     	new UTL_GDT_PROPERTY("Relay Connect A MH",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection A"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_B_MH,     	new UTL_GDT_PROPERTY("Relay Connect B MH",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection B"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_C_MH,     	new UTL_GDT_PROPERTY("Relay Connect C MH",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection C"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_D_MH,     	new UTL_GDT_PROPERTY("Relay Connect D MH",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection D"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_MH,   	new UTL_GDT_PROPERTY("Relay Connect Alt MH",   	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection Alt"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_MH, 	new UTL_GDT_PROPERTY("Relay Connect Alt A MH", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltA"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_MH, 	new UTL_GDT_PROPERTY("Relay Connect Alt B MH", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltB"));

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ML,       	new UTL_GDT_PROPERTY("Relay Connect ML",       	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Relay Connection"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_2_ML,     	new UTL_GDT_PROPERTY("Relay Connect 2 ML",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Relay Connection Alt 2"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_A_ML,     	new UTL_GDT_PROPERTY("Relay Connect A ML",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection A"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_B_ML,     	new UTL_GDT_PROPERTY("Relay Connect B ML",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection B"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_C_ML,     	new UTL_GDT_PROPERTY("Relay Connect C ML",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection C"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_D_ML,     	new UTL_GDT_PROPERTY("Relay Connect D ML",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection D"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_ML,   	new UTL_GDT_PROPERTY("Relay Connect Alt ML",   	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection Alt"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_ML, 	new UTL_GDT_PROPERTY("Relay Connect Alt A ML", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltA"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_ML, 	new UTL_GDT_PROPERTY("Relay Connect Alt B ML", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltB"));

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_DZ,       	new UTL_GDT_PROPERTY("Relay Connect DZ",       	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection DZ"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_A_DZ,     	new UTL_GDT_PROPERTY("Relay Connect A DZ",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection A DZ"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_B_DZ,     	new UTL_GDT_PROPERTY("Relay Connect B DZ",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection B DZ"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_C_DZ,     	new UTL_GDT_PROPERTY("Relay Connect C DZ",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection C DZ"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_D_DZ,     	new UTL_GDT_PROPERTY("Relay Connect D DZ",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection D DZ"));

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT,       	new UTL_GDT_PROPERTY("Relay Connect",       	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Relay Connection"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_A,    	 	new UTL_GDT_PROPERTY("Relay Connect A",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection A"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_B,     	new UTL_GDT_PROPERTY("Relay Connect B",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection B"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_C,     	new UTL_GDT_PROPERTY("Relay Connect C",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection C"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_D,     	new UTL_GDT_PROPERTY("Relay Connect D",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection D"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT,   	new UTL_GDT_PROPERTY("Relay Connect Alt",   	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection Alt"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A, 	new UTL_GDT_PROPERTY("Relay Connect Alt A", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltA"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B, 	new UTL_GDT_PROPERTY("Relay Connect Alt B", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltB"));

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_HF,       	new UTL_GDT_PROPERTY("Relay Connect HF",       	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Relay Connection"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_HF_VI,     new UTL_GDT_PROPERTY("Relay Connect HF VI",    	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "DUT Force")); // match VI_GDT_PR_CONNECT_DUT_FORCE_RELAY tool tip
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_A_HF,     	new UTL_GDT_PROPERTY("Relay Connect A HF",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection A"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_B_HF,     	new UTL_GDT_PROPERTY("Relay Connect B HF",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection B"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_C_HF,     	new UTL_GDT_PROPERTY("Relay Connect C HF",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection C"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_D_HF,     	new UTL_GDT_PROPERTY("Relay Connect D HF",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection D"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HF, 	new UTL_GDT_PROPERTY("Relay Connect Alt A HF", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltA"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HF, 	new UTL_GDT_PROPERTY("Relay Connect Alt B HF", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltB"));

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_LF,       	new UTL_GDT_PROPERTY("Relay Connect LF",       	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Relay Connection"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_A_LF,     	new UTL_GDT_PROPERTY("Relay Connect A LF",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection A"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_B_LF,     	new UTL_GDT_PROPERTY("Relay Connect B LF",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection B"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_C_LF,     	new UTL_GDT_PROPERTY("Relay Connect C LF",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection C"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_D_LF,     	new UTL_GDT_PROPERTY("Relay Connect D LF",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection D"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LF, 	new UTL_GDT_PROPERTY("Relay Connect Alt A LF", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltA"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LF, 	new UTL_GDT_PROPERTY("Relay Connect Alt B LF", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltB"));

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_HS,       	new UTL_GDT_PROPERTY("Relay Connect HS",       	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "DUT High Sense")); // match VI_GDT_PR_CONNECT_DUT_HIGH_SENSE_RELAY tool tip
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_A_HS,     	new UTL_GDT_PROPERTY("Relay Connect A HS",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection A"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_B_HS,     	new UTL_GDT_PROPERTY("Relay Connect B HS",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection B"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_C_HS,     	new UTL_GDT_PROPERTY("Relay Connect C HS",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection C"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_D_HS,     	new UTL_GDT_PROPERTY("Relay Connect D HS",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection D"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HS, 	new UTL_GDT_PROPERTY("Relay Connect Alt A HS", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltA"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HS, 	new UTL_GDT_PROPERTY("Relay Connect Alt B HS", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltB"));

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_LS,       	new UTL_GDT_PROPERTY("Relay Connect LS",       	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "DZ")); // match VI_GDT_PR_CONNECT_DZ_RELAY tool tip
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_LS_WR,    	new UTL_GDT_PROPERTY("Relay Connect LS WR",     GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_A_LS,     	new UTL_GDT_PROPERTY("Relay Connect A LS",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection A"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_B_LS,     	new UTL_GDT_PROPERTY("Relay Connect B LS",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection B"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_C_LS,     	new UTL_GDT_PROPERTY("Relay Connect C LS",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection C"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_D_LS,     	new UTL_GDT_PROPERTY("Relay Connect D LS",     	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection D"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LS, 	new UTL_GDT_PROPERTY("Relay Connect Alt A LS", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltA"));
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LS, 	new UTL_GDT_PROPERTY("Relay Connect Alt B LS", 	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Relay Connection AltB"));

    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_HG,        new UTL_GDT_PROPERTY("Relay Connect HG",    	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Guard Open or Driven")); // match VI_GDT_PR_GUARD_FORCE_RELAY tool tip
    RegisterProperty(MATRIX_GDT_PR_RELAY_CONNECT_HG_VI,     new UTL_GDT_PROPERTY("Relay Connect HG VI",    	GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Guard Open or Driven")); // match VI_GDT_PR_GUARD_FORCE_RELAY tool tip

    // Call the InitializeSpecific method to create any panels and enumerations.
    InitializeSpecific();

    return 0;
}

//--------------------------------------------------------------------------------------------------------------------------
// Create the panel that will be common to all physical drivers for the MATRIX instruments.
//
// NOTE: Normally, each physical instrument would derive from MATRIX_GDT_Instrument and override this method to create the
//       GDT panels specific to that physical driver.  However, that won't be done for the MATRIX as the panel is common
//       to all physical drivers.
//--------------------------------------------------------------------------------------------------------------------------
void MATRIX_GDT_Instrument::InitializeSpecific ()	
{
	// Register the GDT panel for all MATRIX physical instruments 
	RegisterPanel( MATRIX_NAME, MATRIX_GDT_PANEL_MAIN, new UTL_GDT_PANEL("Main MATRIX Panel", "matrix.xml", "MATRIX", GetHardwareType()));
}

//--------------------------------------------------------------------------------------------------------------------------
// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such 
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data 
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return 
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index 
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each 
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type 
// and its XML respectively and only then the corresponding instrument APIs should be called.
//--------------------------------------------------------------------------------------------------------------------------

void _myitoa(char *buf, unsigned int val) { // Need fastest possible conversion
  unsigned int i(val), cnt;
  for (cnt = 1;i / 10;cnt++,i /= 10);
  buf[cnt--] = '\0';
  for (;val / 10;cnt--,val /= 10) {
    buf[cnt] = (val % 10) + '0';
  }
  buf[cnt] = val + '0';
}

void MATRIX_GDT_Instrument::UpdateGdtState(UTL::SITE site, const UTL::PinML &pins, int GDT_id, UTL::MATRIX_GDT_RELAY_ID RlyId,
										   const UTL::MatrixGDTRelayID2D &rlyState) {
    if (PropertyExists(GDT_id)) {
        BoolM1D status(pins.GetNumPins(), false);
    	for (int i = 0; i < pins.GetNumPins(); ++i) {
    		if(rlyState[site][i][RlyId - 1] == RlyId)
			{
    			status[site][i] = true;
			}
    	}
        SetPropertyValueBoolM1D(GDT_id, pins, status);
    }
}

void MATRIX_GDT_Instrument::GetProperties (const PinML& pins)
{
	std::vector<StringM1D> chanPinsNames;
	utl_IPinML internalPins = UTL_GetInternalPinML(pins);
	for (utl_IPinMLIter iter = internalPins.Begin(); !iter.End(); iter++)
	{
		// Combine current name and instance to pass them to matrix property.
		UTL::StringS resName = (*iter).GetResourceName();
		int instance = (*iter).GetInstance();
		char buffer[20];
		_myitoa(buffer, instance);
		UTL::StringS strInstance = buffer;
		UTL::StringS1D strValue(2);
		strValue[0] = strInstance;
		strValue[1] = resName;
	    matrixPropertyManager->WriteProperty(MATRIX_PR_SET_CURRENT_PIN, strValue);
	    // Get information about pin group.
	    PinML strctPins;
	    UTL::StringS1D strctNames;
	    UTL::UTL_MATRIX_GET_PIN_GROUP_STRUCT strctValues(strctPins, strctNames);
	    strctValues.PinsNames = strctValues.PinsNames.Erase();
	    matrixPropertyManager->GetProperty(MATRIX_PR_GET_PIN_GROUP, pins, strctValues);

#if 0
		std::cout << "  resName : " << resName << std::endl;
#endif

	    int iNameIndex = 0;
		UTL::RWStringS1DIter itName = strctValues.PinsNames.Begin();
		for (; !itName.End(); ++itName, ++iNameIndex )
	    {
	    	if(chanPinsNames.size() <= iNameIndex)
	    	{
	    		StringM1D strNames(1);
	    		strNames.SetValue(strNames.GetSize() - 1, StringM(*itName));
	    		chanPinsNames.push_back(strNames);
	    	}
	    	else
	    	{
	    		chanPinsNames[iNameIndex].Resize( chanPinsNames[iNameIndex].GetSize() + 1 );
	    		chanPinsNames[iNameIndex].SetValue(chanPinsNames[iNameIndex].GetSize() - 1, StringM(*itName));
	    	}
	    }
	}

    // Pins -------------------------------------------------------------------
	int	npins  = pins.GetNumPins();
	int iIndex = 0;
    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_A))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_A, pins, chanPinsNames[iIndex]);
			++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_B))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_B, pins, chanPinsNames[iIndex]);
		++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_C))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_C, pins, chanPinsNames[iIndex]);
		++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_D))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_D, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_ALT_A))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_ALT_A, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_ALT_B))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_ALT_B, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_A_LF))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_A_LF, pins, chanPinsNames[iIndex]);
			++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_B_LF))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_B_LF, pins, chanPinsNames[iIndex]);
		++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_C_LF))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_C_LF, pins, chanPinsNames[iIndex]);
		++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_D_LF))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_D_LF, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_ALT_A_LF))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_ALT_A_LF, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_ALT_B_LF))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_ALT_B_LF, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }
//-------------------------------------
    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_A_MH))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_A_MH, pins, chanPinsNames[iIndex]);
			++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_B_MH))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_B_MH, pins, chanPinsNames[iIndex]);
		++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_C_MH))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_C_MH, pins, chanPinsNames[iIndex]);
		++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_D_MH))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_D_MH, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_ALT_A_MH))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_ALT_A_MH, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_ALT_B_MH))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_ALT_B_MH, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }
    
    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_A_ML))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_A_ML, pins, chanPinsNames[iIndex]);
			++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_B_ML))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_B_ML, pins, chanPinsNames[iIndex]);
		++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_C_ML))
    {
    	if (chanPinsNames.size() > iIndex )
			SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_C_ML, pins, chanPinsNames[iIndex]);
		++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_D_ML))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_D_ML, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_ALT_A_ML))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_ALT_A_ML, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }

    if (PropertyExists (MATRIX_GDT_PR_CONNECT_PIN_ALT_B_ML))
    {
    	if (chanPinsNames.size() > iIndex )
    		SetPropertyValueStringM1D (MATRIX_GDT_PR_CONNECT_PIN_ALT_B_ML, pins, chanPinsNames[iIndex]);
        ++iIndex;
    }
//-------------------------------------
    // Get relays connection state.
    UTL::MatrixGDTRelayID2D relayTable(pins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    MATRIX_CONNECT_MODE connectionMode = MATRIX_MODE_TRACKING;
    if (PropertyExists (MATRIX_GDT_PR_CONNECTION_MODE))
    {
      bool ConnModeVal = GetPropertyValueBoolS(MATRIX_GDT_PR_CONNECTION_MODE, *(pins.Begin()));
      if (ConnModeVal)
      {
        connectionMode = MATRIX_MODE_TRACKING;
      }
      else
      {
        connectionMode = MATRIX_MODE_FORCE_ONLY;
      }
    }
    
    UTL::UTL_MATRIX_RELAY_STATE_STRUCT relayStateStruct(relayTable, connectionMode);
    matrixPropertyManager->GetProperty(MATRIX_GDT_PR_RELAYCLOSE, pins, relayStateStruct);
    SITE site = SITE_1;

    // Get connection mode states.
    if (PropertyExists (MATRIX_GDT_PR_FORCE_ONLY_STATE))
    {
        BoolM1D status(pins.GetNumPins(), false);
		ConnectStateM1D	foConnState   = UTL::MATRIX.GetConnectState( pins, MATRIX_MODE_FORCE_ONLY );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int idx = 0; idx < npins; idx++)
			{
				if ( foConnState[ *siter ][ idx ] == CONNECT_ON )
				{
					status[site][idx] = true;
				}
			}
		}
        SetPropertyValueBoolM1D(MATRIX_GDT_PR_FORCE_ONLY_STATE, pins, status);
    }

    if (PropertyExists (MATRIX_GDT_PR_SENSE_ONLY_STATE))
    {
        BoolM1D status(pins.GetNumPins(), false);
		ConnectStateM1D	soConnState   = UTL::MATRIX.GetConnectState( pins, MATRIX_MODE_SENSE_ONLY );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int idx = 0; idx < npins; idx++)
			{
				if ( soConnState[ *siter ][ idx ] == CONNECT_ON )
				{
					status[site][idx] = true;
				}
			}
		}
        SetPropertyValueBoolM1D(MATRIX_GDT_PR_SENSE_ONLY_STATE, pins, status);
    }

    if (PropertyExists (MATRIX_GDT_PR_LOSENSE_ONLY_STATE))
    {
        BoolM1D status(pins.GetNumPins(), false);
		ConnectStateM1D	losoConnState = UTL::MATRIX.GetConnectState( pins, MATRIX_MODE_LOSENSE_ONLY );
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			for (int idx = 0; idx < npins; idx++)
			{
				if ( losoConnState[ *siter ][ idx ] == CONNECT_ON )
				{
					status[site][idx] = true;
				}
			}
		}
        SetPropertyValueBoolM1D(MATRIX_GDT_PR_LOSENSE_ONLY_STATE, pins, status);
    }

    // Relays -----------------------------------------------------------------
    //open previously closed matrix relays
    BoolM1D open_status(pins.GetNumPins(), false);

    // Open DZ relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_DZ))   
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_DZ, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_DZ)) 
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A_DZ, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_B_DZ)) 
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_B_DZ, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_C_DZ)) 
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_C_DZ, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_D_DZ)) 
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_D_DZ, pins, open_status);}

    // Open global connect relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_B))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_B, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_C))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_C, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_D))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_D, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT))  
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B, pins, open_status);}

    // Open HF connect relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HF))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HF_VI))   
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HF_VI, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_HF))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A_HF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_B_HF))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_B_HF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_C_HF))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_C_HF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_D_HF))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_D_HF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HF))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HF))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HF, pins, open_status);}

    // Open HG connect relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HG))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HG, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HG_VI))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HG_VI, pins, open_status);}

    // Open LF connect relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_LF))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_LF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_LF))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A_LF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_B_LF))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_B_LF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_C_LF))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_C_LF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_D_LF))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_D_LF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LF))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LF, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LF))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LF, pins, open_status);}

    // Open HS connect relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HS))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_HS))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A_HS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_B_HS))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_B_HS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_C_HS))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_C_HS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_D_HS))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_D_HS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HS))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HS))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HS, pins, open_status);}

    // Open LS connect relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_LS))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_LS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_LS_WR))   
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_LS_WR, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_LS))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A_LS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_B_LS))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_B_LS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_C_LS))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_C_LS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_D_LS))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_D_LS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LS))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LS, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LS))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LS, pins, open_status);}

    // Open MH connect relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_MH))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_MH, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_2_MH))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_2_MH, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_MH))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A_MH, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_B_MH))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_B_MH, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_C_MH))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_C_MH, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_D_MH))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_D_MH, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_MH))  
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_MH, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_MH))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_MH, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_MH))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_MH, pins, open_status);}

    // Open ML connect relays
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ML))      
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ML, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_2_ML))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_2_ML, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_ML))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A_ML, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_B_ML))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_B_ML, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_C_ML))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_C_ML, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_D_ML))    
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_D_ML, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_ML))  
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_ML, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_ML))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_ML, pins, open_status);}
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_ML))
		{SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_ML, pins, open_status);}

    bool  is_VI_Exist (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HF_VI));

    Sites actSites = ActiveSites;
    Sites viewable = TestProg.GetViewableSites();
    for (SiteIter siter = viewable.Begin(); !siter.End(); ++siter)
	{
    	RunTime.SetActiveSites(*siter);
		site = *siter;
		if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_DZ)) {
			BoolM1D status(pins.GetNumPins(), false);
			for (int i = 0; i < pins.GetNumPins(); ++i) {
    		if((relayStateStruct.RelaysId[site][i][MATRIX_GDT_RELAY_ID_A_DZ - 1] == MATRIX_GDT_RELAY_ID_A_DZ) ||
    		   (relayStateStruct.RelaysId[site][i][MATRIX_GDT_RELAY_ID_B_DZ - 1] == MATRIX_GDT_RELAY_ID_B_DZ) ||
    		   (relayStateStruct.RelaysId[site][i][MATRIX_GDT_RELAY_ID_C_DZ - 1] == MATRIX_GDT_RELAY_ID_C_DZ) ||
    		   (relayStateStruct.RelaysId[site][i][MATRIX_GDT_RELAY_ID_D_DZ - 1] == MATRIX_GDT_RELAY_ID_D_DZ))
				{
					status[site][i] = true;
				}
			}
			SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_DZ, pins, status);
		}

		// Update DZ state.
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_DZ,   MATRIX_GDT_RELAY_ID_DZ,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_A_DZ, MATRIX_GDT_RELAY_ID_A_DZ, relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_B_DZ, MATRIX_GDT_RELAY_ID_B_DZ, relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_C_DZ, MATRIX_GDT_RELAY_ID_C_DZ, relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_D_DZ, MATRIX_GDT_RELAY_ID_D_DZ, relayTable);

		// Update global connect state.
    if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT)) {
			BoolM1D status(npins, false);
      
      TMUConnectPathM1D TMUConnectPath = TMUConnectPathM1D(npins);
      TMUPropMan->GetProperty(TMU_PR_CONNECT_PATH, pins, TMUConnectPath);
      
			for (int i = 0; i < npins; ++i) {
				if (TMUConnectPath[*siter][i] == TMU_DIRECT_TO_DUT || TMUConnectPath[*siter][i] == TMU_BUFFERED_TO_DUT)
				{
					status[site][i] = true;
				}
			}
      SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT, pins, status);
    }
		//UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT,      MATRIX_GDT_RELAY_ID_Y_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_A,    MATRIX_GDT_RELAY_ID_A_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_B,    MATRIX_GDT_RELAY_ID_B_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_C,    MATRIX_GDT_RELAY_ID_C_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_D,    MATRIX_GDT_RELAY_ID_D_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT,  MATRIX_GDT_RELAY_ID_X_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A,MATRIX_GDT_RELAY_ID_ALTA_HF,relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B,MATRIX_GDT_RELAY_ID_ALTB_HF,relayTable);

		// Update HF connect state.
		if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HF_VI)) {
			BoolM1D status(npins, false);
      
      VIConnectPathM1D viConnectPath = VIConnectPathM1D(npins);
      VIPropMan->GetProperty(VI_PR_CONNECT_PATH, pins, viConnectPath);
      
      VIConnectModeM1D viConnectHSMode = VIConnectModeM1D(npins);
      VIPropMan->GetProperty(VI_PR_HS_CONNECT_MODE, pins, viConnectHSMode);
      
			for (int i = 0; i < npins; ++i) {
				if ((viConnectPath[*siter][i] == VI_TO_DUT) &&
				   (viConnectHSMode[*siter][i] == VI_MODE_REMOTE || viConnectHSMode[*siter][i] == VI_MODE_LOCAL))
				{
					status[site][i] = true;
				}
			}
			SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HF_VI, pins, status);
            if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HG)) {
                SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HG, pins, status);
            }
            if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HG_VI)) {
                SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HG_VI, pins, status);
            }
		}

		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_HF,      MATRIX_GDT_RELAY_ID_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_A_HF,    MATRIX_GDT_RELAY_ID_A_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_B_HF,    MATRIX_GDT_RELAY_ID_B_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_C_HF,    MATRIX_GDT_RELAY_ID_C_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_D_HF,    MATRIX_GDT_RELAY_ID_D_HF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HF,MATRIX_GDT_RELAY_ID_ALTA_HF,relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HF,MATRIX_GDT_RELAY_ID_ALTB_HF,relayTable);

		// Update LF connect state.
		if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_LF)) {
			if (is_VI_Exist) {
				BoolM1D status(pins.GetNumPins(), false);
				
				VIConnectPathM1D viConnectPath = VIConnectPathM1D(npins);
				VIPropMan->GetProperty(VI_PR_CONNECT_PATH, pins, viConnectPath);
			
				VIConnectModeM1D viConnectHSMode = VIConnectModeM1D(npins);
				VIPropMan->GetProperty(VI_PR_HS_CONNECT_MODE, pins, viConnectHSMode);
			
				for (int i = 0; i < npins; ++i) {
							if ((viConnectPath[*siter][i] == VI_TO_DUT) &&
								(viConnectHSMode[*siter][i] == VI_MODE_REMOTE || viConnectHSMode[*siter][i] == VI_MODE_LOCAL))
							{
								status[site][i] = true;
							}
						}
						SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_LF, pins, status);
			}
			else {
				UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_LF,      MATRIX_GDT_RELAY_ID_LF,   relayTable);
			}
		}

		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_A_LF,    MATRIX_GDT_RELAY_ID_A_LF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_B_LF,    MATRIX_GDT_RELAY_ID_B_LF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_C_LF,    MATRIX_GDT_RELAY_ID_C_LF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_D_LF,    MATRIX_GDT_RELAY_ID_D_LF,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LF,MATRIX_GDT_RELAY_ID_ALTA_LF,relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LF,MATRIX_GDT_RELAY_ID_ALTB_LF,relayTable);

		// Update HS connect state.
		if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_HS)) {
			if (is_VI_Exist) {
				BoolM1D status(pins.GetNumPins(), false);
        
				VIConnectPathM1D viConnectPath = VIConnectPathM1D(npins);
				VIPropMan->GetProperty(VI_PR_CONNECT_PATH, pins, viConnectPath);
			
				VIConnectModeM1D viConnectHSMode = VIConnectModeM1D(npins);
				VIPropMan->GetProperty(VI_PR_HS_CONNECT_MODE, pins, viConnectHSMode);
			
				for (int i = 0; i < npins; ++i) {
							if ((viConnectPath[*siter][i] == VI_TO_DUT) &&
								(viConnectHSMode[*siter][i] == VI_MODE_REMOTE || viConnectHSMode[*siter][i] == VI_MODE_VM))
							{
								status[site][i] = true;
							}
						}
						SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_HS, pins, status);
			}
			else {
				UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_HS,      MATRIX_GDT_RELAY_ID_HS,   relayTable);
			}
		}

		if ( GetHardwareType() == UTL_DRIVER_MANAGER::GetDriverManager()->GetHardwareType( "VI1" ) ) {
			if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_HS)) {
				BoolM1D status(pins.GetNumPins(), false);

				for (int i = 0; i < pins.GetNumPins(); ++i) {
					if(relayTable[site][i][MATRIX_GDT_RELAY_ID_A_HS - 1] == MATRIX_GDT_RELAY_ID_A_HS)
					{
						status[site][i] = true;
					}
					else if(relayTable[site][i][MATRIX_GDT_RELAY_ID_ALTA_HS - 1] == MATRIX_GDT_RELAY_ID_ALTA_HS)
					{
						status[site][i] = true;
					}
				}
				SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_A_HS, pins, status);
			}
		} else UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_A_HS,    MATRIX_GDT_RELAY_ID_A_HS,   relayTable);

		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_B_HS,    MATRIX_GDT_RELAY_ID_B_HS,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_C_HS,    MATRIX_GDT_RELAY_ID_C_HS,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_D_HS,    MATRIX_GDT_RELAY_ID_D_HS,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HS,MATRIX_GDT_RELAY_ID_ALTA_HS,relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HS,MATRIX_GDT_RELAY_ID_ALTB_HS,relayTable);

		// Update LS connect state.
		if ( PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_LS) || PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_LS_WR) ) 
		{
			if (is_VI_Exist) 
			{
				BoolM1D status(pins.GetNumPins(), false);
        
				VIConnectModeM1D viConnectLSMode = VIConnectModeM1D(npins);
				VIPropMan->GetProperty(VI_PR_LS_CONNECT_MODE, pins, viConnectLSMode);
        
				for (int i = 0; i < npins; ++i) 
				{
					if ((viConnectLSMode[*siter][i]) == VI_MODE_REMOTE)
					{
						status[site][i] = true;
					}
				}
				if ( PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_LS) ) 
				SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_LS, pins, status);
				if ( PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_LS_WR) ) 
				{
					SetPropertyValueBoolM1D(MATRIX_GDT_PR_RELAY_CONNECT_LS_WR, pins, status);
				}
			}
			else {
				UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_LS,      MATRIX_GDT_RELAY_ID_LS,   relayTable);
			}
		}

		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_A_LS,    MATRIX_GDT_RELAY_ID_A_LS,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_B_LS,    MATRIX_GDT_RELAY_ID_B_LS,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_C_LS,    MATRIX_GDT_RELAY_ID_C_LS,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_D_LS,    MATRIX_GDT_RELAY_ID_D_LS,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LS,MATRIX_GDT_RELAY_ID_ALTA_LS,relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LS,MATRIX_GDT_RELAY_ID_ALTB_LS,relayTable);

		// Update MH connect state.
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_MH,      MATRIX_GDT_RELAY_ID_MH,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_2_MH,    MATRIX_GDT_RELAY_ID_X_MH,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_A_MH,    MATRIX_GDT_RELAY_ID_A_MH,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_B_MH,    MATRIX_GDT_RELAY_ID_B_MH,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_C_MH,    MATRIX_GDT_RELAY_ID_C_MH,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_D_MH,    MATRIX_GDT_RELAY_ID_D_MH,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_MH,  MATRIX_GDT_RELAY_ID_Y_MH,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_MH,MATRIX_GDT_RELAY_ID_ALTA_MH,relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_MH,MATRIX_GDT_RELAY_ID_ALTB_MH,relayTable);

		// Update ML connect state.
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ML,      MATRIX_GDT_RELAY_ID_ML,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_2_ML,    MATRIX_GDT_RELAY_ID_X_ML,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_A_ML,    MATRIX_GDT_RELAY_ID_A_ML,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_B_ML,    MATRIX_GDT_RELAY_ID_B_ML,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_C_ML,    MATRIX_GDT_RELAY_ID_C_ML,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_D_ML,    MATRIX_GDT_RELAY_ID_D_ML,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_ML,  MATRIX_GDT_RELAY_ID_Y_ML,   relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_ML,MATRIX_GDT_RELAY_ID_ALTA_ML,relayTable);
		UpdateGdtState(site, pins, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_ML,MATRIX_GDT_RELAY_ID_ALTB_ML,relayTable);
	}
    RunTime.SetActiveSites(actSites);
}

//--------------------------------------------------------------------------------------------------------------------------
// This method's purpose is to find properties which are related with the ones which are not applied yet and modify them 
// in the GDT. This method does not interact with the hardware.
// NOTE: This method is called for one channel at a time.
//--------------------------------------------------------------------------------------------------------------------------
void MATRIX_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// No MATRIX GDT property relations required
}

//--------------------------------------------------------------------------------------------------------------------------
// This method reads the values of each GDT property (if it exists) and then writes or generates syntax for any changed
// properties if, and only if, the corresponding property in the generic MATRIX driver also exists.
// NOTE: This method is called for one channel at a time and the input status is not included because it cannot be changed.
//--------------------------------------------------------------------------------------------------------------------------

//	for now, make UTL_GDT_SYNTAX a no op until actual implementation gets done
//
#define		UTL_GDT_SYNTAX0( func ) 				func(  )
#define		UTL_GDT_SYNTAX1( func, a ) 				func( a )
#define		UTL_GDT_SYNTAX2( func, a, b ) 			func( a, b )
#define		UTL_GDT_SYNTAX3( func, a, b, c ) 		func( a, b, c )
#define		UTL_GDT_SYNTAX4( func, a, b, c, d ) 	func( a, b, c, d )
#define		UTL_GDT_SYNTAX5( func, a, b, c, d, e ) 	func( a, b, c, d, e )

bool MATRIX_GDT_Instrument::UpdateRelayChange(UTL::SITE site, const UTL::PinM &pin, int GDT_id, UTL::MATRIX_GDT_RELAY_ID RlyId, 
											  UTL::MatrixGDTRelayID2D &openRlys, UTL::MatrixGDTRelayID2D &closeRlys) {
	if (PropertyExists(GDT_id) && PropertyHasNewValue(GDT_id, pin)) {
		BoolS   relayStatus = GetPropertyValueBoolS(GDT_id, pin);
		if (relayStatus) openRlys[site][0][RlyId - 1] = RlyId;
		else            closeRlys[site][0][RlyId - 1] = RlyId;
		return true;
	}
	return false;
}

void MATRIX_GDT_Instrument::ApplyProperties (const PinM& pin)
{
    PinML   pins(pin);
    UTL::MatrixGDTRelayID2D closeTable(pins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    UTL::MatrixGDTRelayID2D  openTable(pins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
    MATRIX_CONNECT_MODE connectionMode = MATRIX_MODE_TRACKING;
    if (PropertyExists (MATRIX_GDT_PR_CONNECTION_MODE))
    {
      bool ConnModeVal = GetPropertyValueBoolS(MATRIX_GDT_PR_CONNECTION_MODE, *(pins.Begin()));
      if (ConnModeVal)
      {
        connectionMode = MATRIX_MODE_TRACKING;
      }
      else
      {
        connectionMode = MATRIX_MODE_FORCE_ONLY;
      }
    }

    // Relays -----------------------------------------------------------------
    SITE site = SITE_1;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		site = *siter;

		// Handle DZ 
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_A_DZ, MATRIX_GDT_RELAY_ID_A_DZ, closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_B_DZ, MATRIX_GDT_RELAY_ID_B_DZ, closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_C_DZ, MATRIX_GDT_RELAY_ID_C_DZ, closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_D_DZ, MATRIX_GDT_RELAY_ID_D_DZ, closeTable, openTable);

		// Handle global connect;
		//UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT,      MATRIX_GDT_RELAY_ID_Y_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_A,    MATRIX_GDT_RELAY_ID_A_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_B,    MATRIX_GDT_RELAY_ID_B_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_C,    MATRIX_GDT_RELAY_ID_C_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_D,    MATRIX_GDT_RELAY_ID_D_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT,  MATRIX_GDT_RELAY_ID_X_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A,MATRIX_GDT_RELAY_ID_ALTA_HF,closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B,MATRIX_GDT_RELAY_ID_ALTB_HF,closeTable, openTable);

		// Handle HF connect;
	  //UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_HF,      MATRIX_GDT_RELAY_ID_X_HF,   closeTable, openTable);
	  //UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_HF_VI,   MATRIX_GDT_RELAY_ID_X_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_A_HF,    MATRIX_GDT_RELAY_ID_A_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_B_HF,    MATRIX_GDT_RELAY_ID_B_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_C_HF,    MATRIX_GDT_RELAY_ID_C_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_D_HF,    MATRIX_GDT_RELAY_ID_D_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HF,MATRIX_GDT_RELAY_ID_ALTA_HF,closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HF,MATRIX_GDT_RELAY_ID_ALTB_HF,closeTable, openTable);

		// Handle LF connect;
	  //UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_LF,      MATRIX_GDT_RELAY_ID_X_LF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_A_LF,    MATRIX_GDT_RELAY_ID_A_LF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_B_LF,    MATRIX_GDT_RELAY_ID_B_LF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_C_LF,    MATRIX_GDT_RELAY_ID_C_LF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_D_LF,    MATRIX_GDT_RELAY_ID_D_LF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LF,MATRIX_GDT_RELAY_ID_ALTA_LF,closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LF,MATRIX_GDT_RELAY_ID_ALTB_LF,closeTable, openTable);

		// Handle HS connect;
	  //UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_HS,      MATRIX_GDT_RELAY_ID_X_HS,   closeTable, openTable);
#if 0
		if ( GetHardwareType() == UTL_DRIVER_MANAGER::GetDriverManager()->GetHardwareType( "VI1" ) ) {
			if (PropertyExists(MATRIX_GDT_PR_RELAY_CONNECT_A_HS) && PropertyHasNewValue(MATRIX_GDT_PR_RELAY_CONNECT_A_HS, pin)) {
				BoolS   relayStatus  = GetPropertyValueBoolS(MATRIX_GDT_PR_RELAY_CONNECT_A_HS, 		pin);
						relayStatus |= GetPropertyValueBoolS(MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HS, 	pin);
				if (relayStatus) openTable [site][0][MATRIX_GDT_RELAY_ID_A_HS - 1] = MATRIX_GDT_RELAY_ID_A_HS;
				else             closeTable[site][0][MATRIX_GDT_RELAY_ID_A_HS - 1] = MATRIX_GDT_RELAY_ID_A_HS;
			}
		}
		else 
#endif
			UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_A_HS,    MATRIX_GDT_RELAY_ID_A_HS,   closeTable, openTable);

		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_B_HS,    MATRIX_GDT_RELAY_ID_B_HS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_C_HS,    MATRIX_GDT_RELAY_ID_C_HS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_D_HS,    MATRIX_GDT_RELAY_ID_D_HS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_HS,MATRIX_GDT_RELAY_ID_ALTA_HS,closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_HS,MATRIX_GDT_RELAY_ID_ALTB_HS,closeTable, openTable);

		// Handle LS connect;
	  //UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_LS,      MATRIX_GDT_RELAY_ID_X_LS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_LS_WR,   MATRIX_GDT_RELAY_ID_X_LS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_A_LS,    MATRIX_GDT_RELAY_ID_A_LS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_B_LS,    MATRIX_GDT_RELAY_ID_B_LS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_C_LS,    MATRIX_GDT_RELAY_ID_C_LS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_D_LS,    MATRIX_GDT_RELAY_ID_D_LS,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_LS,MATRIX_GDT_RELAY_ID_ALTA_LS,closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_LS,MATRIX_GDT_RELAY_ID_ALTB_LS,closeTable, openTable);

		// Handle MH connect;
		//UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_MH,      MATRIX_GDT_RELAY_ID_X_HF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_2_MH,    MATRIX_GDT_RELAY_ID_X_MH,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_A_MH,    MATRIX_GDT_RELAY_ID_A_MH,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_B_MH,    MATRIX_GDT_RELAY_ID_B_MH,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_C_MH,    MATRIX_GDT_RELAY_ID_C_MH,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_D_MH,    MATRIX_GDT_RELAY_ID_D_MH,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_MH,  MATRIX_GDT_RELAY_ID_Y_MH,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_MH,MATRIX_GDT_RELAY_ID_ALTA_MH,closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_MH,MATRIX_GDT_RELAY_ID_ALTB_MH,closeTable, openTable);

		// Handle ML connect;
		//UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ML,      MATRIX_GDT_RELAY_ID_X_LF,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_2_ML,    MATRIX_GDT_RELAY_ID_X_ML,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_A_ML,    MATRIX_GDT_RELAY_ID_A_ML,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_B_ML,    MATRIX_GDT_RELAY_ID_B_ML,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_C_ML,    MATRIX_GDT_RELAY_ID_C_ML,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_D_ML,    MATRIX_GDT_RELAY_ID_D_ML,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_ML,  MATRIX_GDT_RELAY_ID_Y_ML,   closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_A_ML,MATRIX_GDT_RELAY_ID_ALTA_ML,closeTable, openTable);
		UpdateRelayChange(site, pin, MATRIX_GDT_PR_RELAY_CONNECT_ALT_B_ML,MATRIX_GDT_RELAY_ID_ALTB_ML,closeTable, openTable);
	}

    UTL::UTL_MATRIX_RELAY_STATE_STRUCT openRelays (openTable, connectionMode);
    UTL::UTL_MATRIX_RELAY_STATE_STRUCT closeRelays(closeTable, connectionMode);
    matrixPropertyManager->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pins, openRelays);
    matrixPropertyManager->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pins, closeRelays);
}

//--------------------------------------------------------------------------------------------------------------------------
// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams 
// and those are hardware type specific.
//--------------------------------------------------------------------------------------------------------------------------
void MATRIX_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
	switch (operation)
	{
		//	general GDT operations
		//
		case	MATRIX_GDT_OP_TRACKING_CONN :
		{
			UTL::MATRIX.Connect( pins, MATRIX_MODE_TRACKING );
			break;
		}
		case	MATRIX_GDT_OP_FORCE_ONLY_CONN :
		{
			UTL::MATRIX.Connect( pins, MATRIX_MODE_FORCE_ONLY );
			break;
		}
		case	MATRIX_GDT_OP_SENSE_ONLY_CONN :
		{
			UTL::MATRIX.Connect( pins, MATRIX_MODE_SENSE_ONLY );
			break;
		}
		case	MATRIX_GDT_OP_LOSENSE_ONLY_CONN :
		{
			UTL::MATRIX.Connect( pins, MATRIX_MODE_LOSENSE_ONLY );
			break;
		}
		case	MATRIX_GDT_OP_TRACKING_DISCONN :
		{
			UTL::MATRIX.Disconnect( pins, false, MATRIX_MODE_TRACKING );
			break;
		}
		case	MATRIX_GDT_OP_FORCE_ONLY_DISCONN :
		{
			UTL::MATRIX.Disconnect( pins, false, MATRIX_MODE_FORCE_ONLY );
			break;
		}
		case	MATRIX_GDT_OP_SENSE_ONLY_DISCONN :
		{
			UTL::MATRIX.Disconnect( pins, false, MATRIX_MODE_SENSE_ONLY );
			break;
		}
		case	MATRIX_GDT_OP_LOSENSE_ONLY_DISCONN :
		{
			UTL::MATRIX.Disconnect( pins, false, MATRIX_MODE_LOSENSE_ONLY );
			break;
		}
	}

}

//-----------------------------------------------------------------------------
// UTL_MATRIX methods - Matrix API
//-----------------------------------------------------------------------------

void UTL_MATRIX::Connect(const PinML& Pins, const PinML& matrixPins, bool overlayFlag, const MatrixConnectModeM &mode) 
{
    IDRIVER_TRACE();
    const MatrixConnectModeM1D cModeM1D(Pins.GetNumPins(), mode);
    ConnectStateM1D stateM1D (Pins.GetNumPins(), overlayFlag ? CONNECT_ON : CONNECT_OFF);
    UTL_MATRIX_PATH_CONNECT_STRUCT value(matrixPins, cModeM1D, stateM1D);

    matrixPropertyManager->WriteProperty(MATRIX_PR_PATH_CONNECT, Pins, value);
}

void UTL_MATRIX::Connect(const PinML& Pins, const MatrixConnectModeM &mode)
{
    IDRIVER_TRACE();
    const PinML nullPin;
    const MatrixConnectModeM1D cModeM1D(Pins.GetNumPins(), mode);
    ConnectStateM1D stateM1D (Pins.GetNumPins(), CONNECT_ON);
    UTL_MATRIX_PATH_CONNECT_STRUCT value(nullPin, cModeM1D, stateM1D);
    
    matrixPropertyManager->WriteProperty(MATRIX_PR_LEAF_OPEN_CLOSE, Pins, value);
}

void UTL_MATRIX::Disconnect(const PinML& Pins, bool clean, const MatrixConnectModeM &mode)
{
    IDRIVER_TRACE();
    if(clean)
        matrixPropertyManager->WriteProperty(MATRIX_PR_INITIALIZE, Pins, 1);
    else {
        const PinML nullPin;
        const MatrixConnectModeM1D cModeM1D(Pins.GetNumPins(), mode);
        ConnectStateM1D stateM1D (Pins.GetNumPins(), CONNECT_OFF);
        UTL_MATRIX_PATH_CONNECT_STRUCT value(nullPin, cModeM1D, stateM1D);

        matrixPropertyManager->WriteProperty(MATRIX_PR_LEAF_OPEN_CLOSE, Pins, value);
    }
}

ConnectStateM UTL_MATRIX::GetConnectState(const PinM& Pin, const PinM& matrixPin, const MatrixConnectModeM &mode)
{
    IDRIVER_TRACE();
    const PinML tmpAPin(matrixPin);
    const MatrixConnectModeM1D cModeM1D(1, mode);
    ConnectStateM1D connectStateM1D(1);
    UTL_MATRIX_PATH_CONNECT_STRUCT value(tmpAPin, cModeM1D, connectStateM1D);
    DelayManager->WaitForSystem();//

    matrixPropertyManager->GetProperty(MATRIX_PR_PATH_CONNECT, Pin, value);

    return value.State[0];
}

ConnectStateM1D UTL_MATRIX::GetConnectState(const PinML& Pins, const PinML& matrixPins, const MatrixConnectModeM &mode)
{
    IDRIVER_TRACE();
    const MatrixConnectModeM1D cModeM1D(Pins.GetNumPins(), mode);
    ConnectStateM1D connectStateM1D(Pins.GetNumPins());
    UTL_MATRIX_PATH_CONNECT_STRUCT value(matrixPins, cModeM1D, connectStateM1D);
    DelayManager->WaitForSystem();//

    matrixPropertyManager->GetProperty(MATRIX_PR_PATH_CONNECT, Pins, value);

    return value.State;
}

ConnectStateM UTL_MATRIX::GetConnectState(const PinM& Pin, const MatrixConnectModeM &mode)
{
    IDRIVER_TRACE();
    const PinML nullPin;
    const MatrixConnectModeM1D cModeM1D(1, mode);
    ConnectStateM1D connectStateM1D(1);
    UTL_MATRIX_PATH_CONNECT_STRUCT value(nullPin, cModeM1D, connectStateM1D);
    DelayManager->WaitForSystem();//

    matrixPropertyManager->GetProperty(MATRIX_PR_LEAF_OPEN_CLOSE, Pin, value);

    return value.State[0];
}

ConnectStateM1D UTL_MATRIX::GetConnectState(const PinML& Pins, const MatrixConnectModeM &mode)
{
    IDRIVER_TRACE();
    const PinML nullPin;
    const MatrixConnectModeM1D cModeM1D(Pins.GetNumPins(), mode);
    ConnectStateM1D connectStateM1D(Pins.GetNumPins());
    UTL_MATRIX_PATH_CONNECT_STRUCT value(nullPin, cModeM1D, connectStateM1D);
    DelayManager->WaitForSystem();//

    matrixPropertyManager->GetProperty(MATRIX_PR_LEAF_OPEN_CLOSE, Pins, value);

    return value.State;
}

