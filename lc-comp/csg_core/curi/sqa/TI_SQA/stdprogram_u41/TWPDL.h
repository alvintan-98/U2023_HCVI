/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TWPDL.h                           ***/
/***                    Description : TWPDL include file             ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/


#include <Unison.h>
#ifndef TWPDL_H
#define TWPDL_H

enum TWDataType { TWMinimumData = 0,
                  TWNominalData = 1,
                  TWExtendedData = 2,
                  TWExhaustiveData = 3, 
                  lastTWDataType
}; // enum TWDataType


enum evLogCols {
    evLogDataName,
    evLogDataValue,
    evLogDataUnits,
    evLogDataTWDataType
};

static Log TWPDLData;
static const char* TWPDLRecordName = "TWPDLData"; 
static Log TWPDLControlData;
static const char* TWPDLControlName = "TWPDLControlInfo"; 
static Log TWPDLPMsgData;
static const char* TWPDLPRecordName = "TWPDLPMsgData"; 

const int     TWNameLen = 30;
const int     TWValStrLen = 254;
const int     TWPMessageStrLen = 4000;

static bool   TWPDLControlInitialized[] = {                   // Init for 128 + 4 more sites  
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false ,
		  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false ,
		  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false ,
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false ,
		  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false ,
		  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false ,
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false ,
		  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false , 
                  false ,  false ,  false ,  false ,
		  false ,  false ,  false ,  false 
};		

struct TWPDLColConfigType{
    evLogCols Col;
    const char *Str; 
    VarTypeS Type; 
};


static TWPDLColConfigType TWPDLColConfig[] = {
    { evLogDataName,            "Name",         SV_STRING	},
    { evLogDataValue,           "Data",         SV_STRING	},
    { evLogDataUnits,           "Units",        SV_STRING	},
    { evLogDataTWDataType,      "TWDataType",   SV_INT	}
}; 

static TWPDLColConfigType TWPDLControlColConfig[] = {
    { evLogDataName,            "Name",         SV_STRING	},
    { evLogDataValue,           "Val",          SV_STRING	}
};


/* ALWAYS make sure that the TWPDLControlVals match the TWPDLControlVars array positions */
static const char *TWPDLControlVars[] = {              //The control record has the following fixed rows 
                                    "TWMinDataFreq" ,                   // 0 
                                    "TWNomDataFreq" ,                   // 1 
                                    "TWExtDataFreq" ,                   // 2 
                                    "TWExhDataFreq" ,                   // 3 
                                    "TWMinUnitOK"   ,                   // 4 
                                    "TWNomUnitOK"   ,                   // 5 
                                    "TWExtUnitOK"   ,                   // 6 
                                    "TWExhUnitOK"   ,                   // 7 
                                    "TWPDLInit"     ,                   // 8 
                                    "TWPDLSerialNumber"                 // 9 
};

enum TWPDLControlVals {
	TWPDLInit = 8,
	TWPDLSerialNumber = 9
};
	
#endif /* #ifndef TWPDL_H */
