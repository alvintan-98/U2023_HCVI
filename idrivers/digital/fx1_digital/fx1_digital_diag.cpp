// *****************************************************************************
// fx1_digital_diag.cpp
// This is the physical driver for the FX1 digital diagnostics.
// *****************************************************************************
//
/*#include "etic/EVe_Levels.hxx" //should be first include

//#include <dev/PinSupport.h>
#include <UnisonDriver.h>
#include "fx1_digital.h"
#include <dev/UTLDigitalSupport.h>

static UTL_PROPERTY_MANAGER *pMan = NULL;

class FX1_PR_DCV_SET_LEVELS: public  UTL_PROPERTY_STRUCT_PINML
{
public:
	FX1_PR_DCV_SET_LEVELS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_DCV_SET_LEVELS,// generic driver property id
														(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
																					UTL_PROPERTY_WITHOUT_VALIDATE |
																					UTL_PROPERTY_WITHOUT_CACHE )) {}

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT  & value);
};

void FX1_PR_DCV_SET_LEVELS::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value)
{
	UTL_DiagSetLevelsStruct& setLevelsInfo = (UTL_DiagSetLevelsStruct&) value;
	utl_IPinMLIter piter;
	int pgid = 0;

    float vil = setLevelsInfo.vil;
    float vih = setLevelsInfo.vih;
    float vol = setLevelsInfo.vol;
    float voh = setLevelsInfo.voh;
    float iol = setLevelsInfo.iol;
    float iolrange = setLevelsInfo.iolrange;
    float ioh = setLevelsInfo.ioh;
    float iohrange = setLevelsInfo.iohrange;
    float vref = setLevelsInfo.vref;
    float tcl = setLevelsInfo.tcl;
    float tch = setLevelsInfo.tch;
    const ev_MinorId& minor_id = setLevelsInfo.minor_id;
    const char *source_file = setLevelsInfo.source_file;
    unsigned32 line_num = setLevelsInfo.line_num;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
    	pgid = (*piter).GetPgid();
    	levels(pgid, vil, vih, vol, voh, iol, iolrange, ioh, iohrange, vref, tcl, tch, minor_id, source_file, line_num);
    }
}

void FX1_DRIVER::InitializeDiags()
{
    pMan = GetPropertyManager();

    RegisterProperty (new FX1_PR_DCV_SET_LEVELS());
}*/
