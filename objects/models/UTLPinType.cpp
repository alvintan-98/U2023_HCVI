//
// UTLPinType.cpp - Create PinType constraints expression. 
//
//
//
#include <string>
#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include <dev/UTLDigitalSupport.h>
#include <dev/UTLViSupport.h>
#include <dev/UTLDspSupport.h>
#include <dev/UTLCbitSupport.h>
#include <dev/UTLSerdesSupport.h>
#include <dev/UTLSystem.h>
#include <dev/UTL_LevelsSupport.h>
#include "dev/UTLRFSupport.h"
#include "dev/UTLPropertyManager.h"

using namespace UTL;

// this means that the constraints needs to be specially processed..
static const int UTL_PROPERTY_UNKNOWN = -1;

// the struct to map the EVP_AllConstraint to propertyID.
struct UTL_CONSTRAINTS {
	EVP_AllConstraint constraint;
	int propertyID;
};

// digital constraints
UTL_CONSTRAINTS UTL_DIGITAL_CONSTRAINTS[] = {
	{EVP_PinVoltage, UTL_PROPERTY_UNKNOWN},
	{EVP_PinCurrent, UTL_PROPERTY_UNKNOWN},
	{EVP_Vil, DIGITAL_PR_VIL},
	{EVP_Vih, DIGITAL_PR_VIH},
	{EVP_Vol, DIGITAL_PR_VOL},
        {EVP_Voh, DIGITAL_PR_VOH},
	{EVP_Iol, DIGITAL_PR_IOL},
        {EVP_Ioh, DIGITAL_PR_IOH},
	{EVP_Vref,DIGITAL_PR_VREF},
	{EVP_ClampHi, DIGITAL_PR_VCH},
	{EVP_ClampLo, DIGITAL_PR_VCL}
};

// vi constraints.
UTL_CONSTRAINTS UTL_VI_CONSTRAINTS[] = {
	{EVP_PinVoltage,	VI_PR_VFORCE_RANGE},
	{EVP_PinCurrent,	VI_PR_MEASURE_IRANGE},
	{EVP_LoadComp, VI_PR_COMPENSATIONV_CLOAD}
       

};

// serdes constraints
UTL_CONSTRAINTS UTL_SERDES_CONSTRAINTS[] = {
	{EVP_Vswing, UTL_SERDES_PR_VSWING},
	{EVP_Vil,  UTL_SERDES_PR_VIL},
	{EVP_Vih,  UTL_SERDES_PR_VIH},
	{EVP_Vob,  UTL_SERDES_PR_VOB},
        {EVP_Vod,  UTL_SERDES_PR_VOD},
	{EVP_Vcom, UTL_SERDES_PR_VCOM},
	{EVP_Vref, UTL_SERDES_PR_VREF}
};


// rf constraints.
UTL_CONSTRAINTS UTL_RF_CONSTRAINTS[] = {
	{EVP_PowerLevel,	UTL_RF_PR_LEVEL_TONE_1}
};


// local function prototypes.
static void
ProcessDigitalCS(UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType,UTL_PROPERTY_MANAGER *propertyManager);
static void
ProcessViCS(UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType,UTL_PROPERTY_MANAGER *propertyManager);
static void
ProcessSerdesCS(UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType,UTL_PROPERTY_MANAGER *propertyManager);
static void
ProcessRfCS(UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType,UTL_PROPERTY_MANAGER *propertyManager);

// extern functions.
Expr* evD_CreateConstraintExpr(const char* resource_name, EVP_AllConstraint constraint_index, int column);
 
// 
// create hardware constraints expr. It calls the property manager to get the constraints and 
// create expr by calling evD_CreateConstraintExpr().
// Currently, it only supports digital and vi. It needs to be completed.
//
void UTLCreateHWConstraintsExpr()
{
	UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  	int numHWType = drvMgr->GetHardwareTypeNum();
  	for ( int i = 0; i < numHWType; i++) {
        UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType = drvMgr->GetHardwareType(i);
		UTL_DRIVER *driver = hwType->driver;
		if ( !driver || (driver->GetPropertiesNum() == 0) ) {
			// physical driver has not been loaded or not
			// initilaized.
			continue;
		}
		UTL_PROPERTY_MANAGER *propertyManager = hwType->driver->GetPropertyManager();
		if ( !(strcmp(driver->GetGenericName(), DIGITAL_NAME))) {
			// digital driver.
			ProcessDigitalCS(hwType,propertyManager);
		}
		else if ( !(strcmp(driver->GetGenericName(), VI_NAME))) { 
			ProcessViCS(hwType, propertyManager);
		}
		else if ( !(strcmp(driver->GetGenericName(), SERDES_NAME))) { 
			ProcessSerdesCS(hwType, propertyManager);
		}
		else if ( !(strcmp(driver->GetGenericName(), RF_NAME))) { 
			ProcessRfCS(hwType, propertyManager);
		}
  	}
}

// process digital instruments.
static void 
ProcessDigitalCS(UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType,UTL_PROPERTY_MANAGER *propertyManager)
{
	int numOfDigitalCS = sizeof(UTL_DIGITAL_CONSTRAINTS)/sizeof(UTL_CONSTRAINTS);
    // generic digital driver.
    for ( int ii = 0; ii < numOfDigitalCS; ii++) {
        double min = 0, max = 0;
        Expr* min_cell, *max_cell;
        if ( UTL_DIGITAL_CONSTRAINTS[ii].propertyID == UTL_PROPERTY_UNKNOWN) {
                // This should be filled in by the PPMU driver, do nothing
        }
	else {
        	propertyManager->GetPropertyConstraints(UTL_DIGITAL_CONSTRAINTS[ii].propertyID,hwType->hardware_type_id, min, max);
        	min_cell = evD_CreateConstraintExpr(hwType->hardware_type.c_str(), UTL_DIGITAL_CONSTRAINTS[ii].constraint, EVP_ColumnMin);
        	max_cell = evD_CreateConstraintExpr(hwType->hardware_type.c_str(), UTL_DIGITAL_CONSTRAINTS[ii].constraint, EVP_ColumnMax);
        	min_cell->Jam(min);
        	max_cell->Jam(max);
	}
    }
}

// vi instruments.
static void
ProcessViCS(UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType,UTL_PROPERTY_MANAGER *propertyManager )
{
	int numOfViCS = sizeof(UTL_VI_CONSTRAINTS)/sizeof(UTL_CONSTRAINTS);
    // generic vi driver.
    for ( int ii = 0; ii < numOfViCS; ii++) {
        double min = 0, max = 0;
        Expr* min_cell, *max_cell;
        if (propertyManager->GetPropertyConstraints(UTL_VI_CONSTRAINTS[ii].propertyID,hwType->hardware_type_id, min, max))
        {
        	min_cell = evD_CreateConstraintExpr(hwType->hardware_type.c_str(), UTL_VI_CONSTRAINTS[ii].constraint, EVP_ColumnMin);
        	max_cell = evD_CreateConstraintExpr(hwType->hardware_type.c_str(), UTL_VI_CONSTRAINTS[ii].constraint, EVP_ColumnMax);
        	min_cell->Jam(min);
        	max_cell->Jam(max);
        }    
	}
}

// process serdes instruments.
static void 
ProcessSerdesCS(UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType,UTL_PROPERTY_MANAGER *propertyManager)
{
	int numOfSerdesCS = sizeof(UTL_SERDES_CONSTRAINTS)/sizeof(UTL_CONSTRAINTS);
    // generic serdes driver.
    for ( int ii = 0; ii < numOfSerdesCS; ii++) {
        double min = 0, max = 0;
        Expr* min_cell, *max_cell;
        if ( UTL_SERDES_CONSTRAINTS[ii].propertyID == UTL_PROPERTY_UNKNOWN) {
                // This should be filled in by the PPMU driver, do nothing
        }
	else {
        	propertyManager->GetPropertyConstraints(UTL_SERDES_CONSTRAINTS[ii].propertyID,hwType->hardware_type_id, min, max);
        	min_cell = evD_CreateConstraintExpr(hwType->hardware_type.c_str(), UTL_SERDES_CONSTRAINTS[ii].constraint, EVP_ColumnMin);
        	max_cell = evD_CreateConstraintExpr(hwType->hardware_type.c_str(), UTL_SERDES_CONSTRAINTS[ii].constraint, EVP_ColumnMax);
        	min_cell->Jam(min);
        	max_cell->Jam(max);
	}
    }
}

// rf instruments
static void
ProcessRfCS(UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwType,UTL_PROPERTY_MANAGER *propertyManager )
{
	int numOfCS = sizeof(UTL_RF_CONSTRAINTS)/sizeof(UTL_CONSTRAINTS);
    char buff[32];
    // generic rf driver.
    for ( int ii = 0; ii < numOfCS; ii++) {
        double min = 0, max = 0;
        Expr* min_cell, *max_cell;
        if (propertyManager->GetPropertyConstraints(UTL_RF_CONSTRAINTS[ii].propertyID,hwType->hardware_type_id, min, max))
        {
        	min_cell = evD_CreateConstraintExpr(hwType->hardware_type.c_str(), UTL_RF_CONSTRAINTS[ii].constraint, EVP_ColumnMin);
        	max_cell = evD_CreateConstraintExpr(hwType->hardware_type.c_str(), UTL_RF_CONSTRAINTS[ii].constraint, EVP_ColumnMax);

 			sprintf (buff, "%.16edBm", min); 
            min_cell->ResetJamOnly();          
            min_cell->Change (buff);

 			sprintf (buff, "%.16edBm", max);           
            max_cell->ResetJamOnly();          
            max_cell->Change (buff);
        }    
	}
}

// ***************************************************************************** 

static bool utl_SendPinTypeProperty(const char *generic_name, int property_id, const PinML &pins, unsigned int value, bool do_reset)
{
    if (generic_name != NULL) {
        static UTL_DRIVER_MANAGER *DM = NULL;
        if (DM == NULL)
            DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM != NULL) {
            UTL_PROPERTY_MANAGER *PM = DM -> GetPropertyManager(generic_name);
            if (PM != NULL) {
                UTLPinTypeStruct OID(value);
                OID.DoReset = do_reset;
                PM -> WriteProperty(property_id, pins, OID);
                return true;
            }
        }
    }
    return false;
}

// ***************************************************************************** 

static struct {
    const char *GenericDriver;
    PINTYPE_TYPE BasicType;
    int PropID;
} utl_AllPinTypeGenerics[] = {
    { DIGITAL_NAME,     PINTYPE_DIGITAL_PIN,    DIGITAL_PR_PT_INTR },
    { SERDES_NAME,      PINTYPE_SERDES_PIN,     UTL_SERDES_PR_PT_INTR },
    { VI_NAME,          PINTYPE_VI_PIN,         VI_PR_PT_INTR },
    { RF_NAME,          PINTYPE_RF_PIN,         -1 },
//    { DSP_NAME,         PINTYPE_DSP_PIN,        UTL_DSP_PR_PT_INTR },
    { CBIT_NAME,        PINTYPE_CBIT_PIN,       -1 }
};

void UTL_ReportPinType(int pgid, unsigned int objectId, bool do_reset)
{
    const PinML pins = UTL_GetPinMLFromPgid(pgid);
    if (pins.Valid()) {
        UTLPinType pt = objectId;
        if (pt.Valid()) {
            unsigned int objid = objectId;
            PintypeTypeS basic_type = pt.GetBasicType();
            for (int ii = 0; ii < sizeof(utl_AllPinTypeGenerics)/sizeof(utl_AllPinTypeGenerics[0]); ii++) {
                if ((basic_type == utl_AllPinTypeGenerics[ii].BasicType) && (utl_AllPinTypeGenerics[ii].GenericDriver != NULL) && (utl_AllPinTypeGenerics[ii].PropID >= 0))
                     utl_SendPinTypeProperty(utl_AllPinTypeGenerics[ii].GenericDriver, utl_AllPinTypeGenerics[ii].PropID, pins, objid, do_reset);
            }
        }
    }
}

