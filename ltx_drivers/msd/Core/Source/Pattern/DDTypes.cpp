#include "DDTypes.h"

#include <string>
#ifdef WIN32
#include "../../../IDrivers/FX1/etic/FXSys/FX1PatternLimits.h"
#else
#include "../../../etic/FXSys/FX1PatternLimits.h"
#endif

static unsigned int ddType      = STEPTECH_DD1;
static unsigned int fileVersion = 0;

void          
DDType::SetDDType(unsigned int type)
{
    ddType = type;
}


unsigned int 
DDType::GetDDType(void)
{
    return ddType;
}

bool
DDType::Allowed(unsigned int type)
{
    return (type & ddType) ? true : false;
}

const char *
DDType::CurTarget(void)
{
    // add your target name here - these get outputed by DDdas (via PTDI.cpp) and message routines
    switch(ddType)
    {
    case STEPTECH_DD1:
	return "LTX CX Dynamic Digital (default)";
    case MTEST_DUTIO_DD1:
	return "MTest Dut IO Dynamic Digital Version 1";
    case LTXFX_DD1:
	return "LTX FX Dynamic Digital Version 1";
    }

    return "Invalid target type";
}


unsigned int DDType::GetShortMemorySize()
{
    if (ddType & LTXFX_DD1) 
        return FX1_USER_AVAILABLE_CPM;
    else
        return 16 * 1024;
}

unsigned int DDType::GetLongMemorySize()
{
    if (ddType & LTXFX_DD1) 
        return FX1_USER_AVAILABLE_DPM;
    else
        return 8 * 1024 * 1024;
}

const char* DDType::GetLongMemoryName()
{
    switch(ddType) {
    case STEPTECH_DD1:
		return "LVM";
    case LTXFX_DD1:
		return "DPM";
    }

    return "Invalid target type";
}

const char* DDType::GetShortMemoryName()
{
    switch(ddType) {
    case STEPTECH_DD1:
		return "SVM";
    case LTXFX_DD1:
		return "CPM";
    }

    return "Invalid target type";
}

unsigned int DDType::GetMaxLongMemoryRepeatCount()
{
    if (ddType & LTXFX_DD1) 
        return FX1_MAX_DPM_REPEAT_COUNT;
    else
        return 0xFFFF;
}


void          
DDType::SetBinaryFileVersion(unsigned int version)
{
    fileVersion = version;
}

unsigned int 
DDType::GetBinaryFileVersion(void)
{
    return fileVersion;
}


/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
