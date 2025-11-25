// *****************************************************************************
// hsio_eye.cpp
// This is the physical driver eyeMeasure of the HSIO.
// *****************************************************************************

#include <HsioCtrl.h>
#include "hsio_utilities.h"
#include "hsio_eye.h"

extern HSIO_PR_EYE_MEASURE_TIME  *hsioEyeMeasureTimePtr;   // Defined / initialized in hsio_driver.cpp

const double MAX_EYE_MASK_V      (1.5);
const double MIN_EYE_MASK_V     (-1.5);
const double INIT_EYE_MASK_V   (-99.9);   // odd number to make sure cache will get compared and updated with new value
const double MAX_EYE_MASK_T      (1.0);   // 100%
const double MIN_EYE_MASK_T      (0.0);   //   0%
const double INIT_EYE_MASK_T   (-99.9);   // odd number to make sure cache will get compared and updated with new value

/****  Example of EyeDiagram with proper values in TimeArray and LevelArray

                                                        A    B
           --- Example of 2 testPoints:   TimeArray:   25%, 75%
                                          LevelArray: 0.4V, 0.4V
                         ---------
                        /         \
                       /           \
               0.0V   .   A     B   .
                       \           /
                        \         /
                          --------

                                                        A     B     C     D
           --- Example of 4 testPoints:   TimeArray:   25%,  75%,  50%,  50%
                                          LevelArray: 0.0V, 0.0V, 0.6V, -0.6V
                          ---------
                0.6V     /    C    \
                        /           \
                0.0V   .   A     B   .
                        \           /
               -0.6V     \    D    /
                          --------

                                                        A     B     C     D     E     F
           --- Example of 6 testPoints:   TimeArray:   25%,  75%,  40%,  40%,  60%,  60%
                                          LevelArray: 0.0V, 0.0V, 0.6V, -0.6V, 0.6V, -0.6V
                          ---------
                0.6V     /   C  E   \
                        /            \
                0.0V   .   A      B   .
                        \            /
               -0.6V     \   D  F   /
                          ---------
*****/

enum EYE_MEASURE_TEST_POINT_IDX
{
    A = 0, B = 1, C = 2, D = 3, E = 4, F = 5
};

static UTL_PROPERTY_MANAGER* propMgr;

//-------------------------------------------------------------------------------
HSIO_PR_EYE_MEASURE_TIME::HSIO_PR_EYE_MEASURE_TIME() :
    UTL_PROPERTY_FLOAT_PM2D (UTL_SERDES_PR_EYE_MEASURE_TIME,
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                         UTL_PROPERTY_WITHOUT_CACHE |  //unison support no PM2D cache
                                                         UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                         UTL_PROPERTY_WITHOUT_LOCAL_SS))

{
    maxResource = HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM");
    InitializeCache();
}

void HSIO_PR_EYE_MEASURE_TIME::GetConstraints (double& min, double& max) const
{
    max = MAX_EYE_MASK_T;
    min = MIN_EYE_MASK_T;
}

void HSIO_PR_EYE_MEASURE_TIME::GetConstraints (int hwtype, double& min, double& max) const
{
    max = MAX_EYE_MASK_T;
    min = MIN_EYE_MASK_T;
}

void HSIO_PR_EYE_MEASURE_TIME::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter mniter(min, piter);
    utl_IRWFloatM1DIter mxiter(max, piter);
    for (piter = pins.Begin(); !piter.End(); piter++) {
        *mniter = MIN_EYE_MASK_T;
        *mxiter = MAX_EYE_MASK_T;
    }
}

bool HSIO_PR_EYE_MEASURE_TIME::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{   // B > E ( ==F) > C (==D) > A
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_TIME::Validate (pins = %d, value.size = %d )",  pins.GetPgid () , value.GetSize(1));
    int size = value.GetSize();
    if ( (size != 2) && (size != 4) && (size != 6) ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "TestPointArray size must be 2, 4 or 6. This TestPointTimeArray size is ", NO_SITES, IntS(size),  __FILE__, __LINE__);
        return false;
    }
    for (int i = 0; i < size; i++) {
       if ((value[i].AnyLess(MIN_EYE_MASK_T)) || (value[i].AnyGreater(MAX_EYE_MASK_T))) {
           char buf[512];
           sprintf (buf, "TestPointTimeArray value is not within min:%f max:%f limit. value is ", MIN_EYE_MASK_T, MAX_EYE_MASK_T);
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER , buf, NO_SITES, value[i],  __FILE__, __LINE__);
           return false;
       }
    }
    bool status = true;
    if (size >= 2) {
       if (! (value[B] > value[A])) {
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "TestPointTimeArray value[1:B] must > value[0:A]", UTL_VOID, NO_SITES,
                                                       "value[1:B]", value[B], "value[0:A]", value[A], __FILE__, __LINE__);
           status = false;
       }
    }
    if (size >= 4) {
       if (! ((value[B] > value[C]) && (value[C] > value[A]) && (value[C] == value[D]))) {
           // B > C (==D) > A
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "TestPointTimeArray values must [1:B] > [2:C], [2:C] > [0:A], [2:C] == [3:D]", UTL_VOID, NO_SITES,
                                                       "value[0:A]", value[A], "value[1:B]", value[B], "value[2:C]", value[C], "value[3:D]", value[D], __FILE__, __LINE__);
           status = false;
       }
    }
    if (size == 6) {
        if (! ((value[B] > value[E]) && (value[E] > value[C]) && (value[E] == value[F]))) {
           // B > E (==F) > C (==D) > A
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "TestPointTimeArray values must [1:B] > [4:E], [4:E] > [2:C], [4:E] == [5:F]", UTL_VOID, NO_SITES,
                                                        "value[1:B]", value[B], "value[2:C]", value[C], "value[4:E]", value[E], "value[5:F]", value[F], __FILE__, __LINE__);
            status = false;
       }
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit HSIO_PR_EYE_MEASURE_TIME::Validate(pins ...) = %d", status);
    return status;
}

void HSIO_PR_EYE_MEASURE_TIME::SetCache(const utl_IPinML& pins, const FloatM1D& value)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_TIME::SetCache(pins = %d, value.size = %d )",  pins.GetPgid () , value.GetSize(1));
    int size;
    HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_4_rx, UTL::ACTIVE_SITES);
   	while (HsioChanIter.Next() != NO_MORE_RESOURCES) {
        int instance = HsioChanIter.GetInstance();
        SITE site = HsioChanIter.GetSite();
        const FloatS1D& fValue = value[site];
        if (fValue == INIT_EYE_MASK_T) {
            size = 0;
        }
        else {
            size = fValue.GetSize();
        }
        cacheSize[instance]     = size;
        cacheSize[instance ^ 1] = size;
        for (int i = 0; i < size; i++) {
            cacheDouble[instance][i]     = fValue[i];
            cacheDouble[instance ^ 1][i] = fValue[i];
        }
    }
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit HSIO_PR_EYE_MEASURE_TIME::SetCache(pins ...) = void");
}

FloatS1D HSIO_PR_EYE_MEASURE_TIME::GetCache(const int instance)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_TIME::GetCache(instance = %d)",  instance);
    int size = cacheSize[instance];
    cacheReturn.Resize(size, SV_CONTENT_LOSE);
    for (int i = 0; i < size; i++) {
        cacheReturn[i] = cacheDouble[instance][i];
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_3, 0, "  HSIO_PR_EYE_MEASURE_TIME::GetCache - cacheReturn[%d]=%f", i, cacheReturn[i]);
    }
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit HSIO_PR_EYE_MEASURE_TIME::GetCache(cacheReturn)");
    return cacheReturn;
}
void HSIO_PR_EYE_MEASURE_TIME::InitializeCache ()
{
     TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_TIME::InitializeCache()");
     cacheDouble.Resize(maxResource, 6, FloatS(INIT_EYE_MASK_T), SV_CONTENT_LOSE);
     cacheSize.Resize(maxResource, IntS(0), SV_CONTENT_LOSE);
     cacheReturn.Resize(maxResource, 0);
     TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit HSIO_PR_EYE_MEASURE_TIME::InitializeCache()");
}

//-------------------------------------------------------------------------------
static HSIO_PR_EYE_MEASURE_LEVEL *hsioEyeMeasureLevelPtr = NULL;
HSIO_PR_EYE_MEASURE_LEVEL::HSIO_PR_EYE_MEASURE_LEVEL() :
    UTL_PROPERTY_FLOAT_PM2D (UTL_SERDES_PR_EYE_MEASURE_LEVEL,
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                         UTL_PROPERTY_WITHOUT_CACHE |  //unison support no PM2D cache
                                                         UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                         UTL_PROPERTY_WITHOUT_LOCAL_SS))
{
//    m_MaxSdPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_SD_PER_SYSTEM");
    maxResource = HSIOSupport::GetHardwareConstraint("HSIO_MAX_RESOURCE_PER_SYSTEM");
    InitializeCache();
}

void HSIO_PR_EYE_MEASURE_LEVEL::GetConstraints (double& min, double& max) const
{
    max = MAX_EYE_MASK_V;
    min = MIN_EYE_MASK_V;
}

void HSIO_PR_EYE_MEASURE_LEVEL::GetConstraints (int hwtype, double& min, double& max) const
{
    max = MAX_EYE_MASK_V;
    min = MIN_EYE_MASK_V;
}

void HSIO_PR_EYE_MEASURE_LEVEL::GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter mniter(min, piter);
    utl_IRWFloatM1DIter mxiter(max, piter);
    for (piter = pins.Begin(); !piter.End(); piter++) {
        *mniter = MIN_EYE_MASK_V;
        *mxiter = MAX_EYE_MASK_V;
    }
}

bool HSIO_PR_EYE_MEASURE_LEVEL::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{   // C (==E) > A (==B) > D (==F)
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_LEVEL::Validate (pins = %d, value.size = %d )",  pins.GetPgid () , value.GetSize(1));
    int size = value.GetSize();
    if ( (size != 2) && (size != 4) && (size != 6) ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "TestPointArray size must be 2, 4 or 6. This TestPointLevelArray size is ", NO_SITES, IntS(size),  __FILE__, __LINE__);
        return false;
    }
    for (int i = 0; i < size; i++) { // no loop needed using AnyLess/AnyGreater, but loop give better error reporting
       if ((value[i].AnyLess(MIN_EYE_MASK_V)) || (value[i].AnyGreater(MAX_EYE_MASK_V))) {
           char buf[8192];
           sprintf (buf, "TestPointLevelArray value is not within min:%f max:%f limit. value is ", MIN_EYE_MASK_V, MAX_EYE_MASK_V);
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER , buf, NO_SITES, value[i],  __FILE__, __LINE__);
           return false;
       }
    }
    bool status = true;
    if (size >= 2) {
       if (! (value[A] == value[B])) {
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "TestPointLevelArray value[0:A] must equal value[1:B]", UTL_VOID, NO_SITES,
                                                       "value[0:A]", value[A], "value[1:B]", value[B], __FILE__, __LINE__);
           status = false;
       }
    }
    if (size >= 4) {
       if (! ((value[C] > value[A]) && (value[A] > value[D]))) {
           // C > A > D
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "TestPointLevelArray values must [2:C] > [0:A], [2:C] > [3:D]", UTL_VOID, NO_SITES,
                                                       "value[0:A]", value[A], "value[2:C]", value[C], "value[3:D]", value[D], __FILE__, __LINE__);
           status = false;
       }
    }
    if (size == 6) {
       if (! ((value[C] == value[E]) && (value[D] == value[F]))) {
           // C (== E) > A (==B) > D(==F)
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "TestPointLevelArray values must [2:C] == [4:E], [3:D] > [5:F]", UTL_VOID, NO_SITES,
                                                       "value[2:C]", value[C], "value[3:D]", value[D], "value[4:E]", value[E], "value[5:F]", value[F], __FILE__, __LINE__);
           status = false;
       }
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit HSIO_PR_EYE_MEASURE_LEVEL::Validate(pins ...) = %d", status);
    return status;
}
void HSIO_PR_EYE_MEASURE_LEVEL::SetCache(const utl_IPinML& pins, const FloatM1D& value)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_LEVEL::SetCache(pins = %d, value.size = %d )",  pins.GetPgid () , value.GetSize(1));
    int size;
    HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_4_rx, UTL::ACTIVE_SITES);
   	while (HsioChanIter.Next() != NO_MORE_RESOURCES) {
        int instance = HsioChanIter.GetInstance();
        SITE site = HsioChanIter.GetSite();
        const FloatS1D& fValue = value[site];
        if (fValue == INIT_EYE_MASK_V) {
            size = 0;
        }
        else {
            size = fValue.GetSize();
        }
        cacheSize[instance]     = size;
        cacheSize[instance ^ 1] = size;
        for (int i = 0; i < size; i++) {
            cacheDouble[instance][i]     = fValue[i];
            cacheDouble[instance ^ 1][i] = fValue[i];
        }
    }
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit HSIO_PR_EYE_MEASURE_LEVEL::SetCache(pins ...) = void");
}

FloatS1D HSIO_PR_EYE_MEASURE_LEVEL::GetCache(const int instance)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_LEVEL::GetCache(instance = %d)",  instance);
    int size = cacheSize[instance];
    cacheReturn.Resize(size, SV_CONTENT_LOSE);
    for (int i = 0; i < size; i++) {
        cacheReturn[i] = cacheDouble[instance][i];
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_3, 0, "  HSIO_PR_EYE_MEASURE_LEVEL::GetCache - cacheReturn[%d]=%f", i, cacheReturn[i]);
    }
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit HSIO_PR_EYE_MEASURE_LEVEL::GetCache(cacheReturn)");
    return cacheReturn;
}

void HSIO_PR_EYE_MEASURE_LEVEL::InitializeCache ()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_LEVEL::InitializeCache()");
    cacheDouble.Resize(maxResource, 6, FloatS(INIT_EYE_MASK_V), SV_CONTENT_LOSE);
    cacheSize.Resize(maxResource, IntS(0), SV_CONTENT_LOSE);
    cacheReturn.Resize(maxResource, 0);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit HSIO_PR_EYE_MEASURE_LEVEL::InitializeCache()");
}

//-------------------------------------------------------------------------------
HSIO_PR_EYE_MEASURE_SETUP::HSIO_PR_EYE_MEASURE_SETUP():
        UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_EYE_MEASURE_SETUP,
                                  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                              UTL_PROPERTY_WITHOUT_CACHE |
                                                              UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                              UTL_PROPERTY_WITHOUT_LOCAL_SS))
{
}
bool HSIO_PR_EYE_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HSIO_PR_EYE_MEASURE_SETUP::Validate (pins = %d, UTL_SERDES_EYE_MEASURE_STRUCT)", pins.GetPgid ());
    int size = 0;
    bool status = true;
    UTL_SERDES_EYE_MEASURE_STRUCT& st = (UTL_SERDES_EYE_MEASURE_STRUCT&) value;
    if (st.eyeScan == true) {
        EV_String errorStr;
        errorStr.sprintf ("The HSIO instrument does not support the EyeScan interface of the SetupEyeMeasure() API.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return true;
    }
    const FloatM1D& timeArray  = st.testPointsTime;
    const FloatM1D& levelArray = st.testPointsLevel;
    if ((timeArray == UTL_VOID ) && (levelArray == UTL_VOID)) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HSIO_PR_EYE_MEASURE_SETUP:: true (timeAry and LevelAry are UTL_VOID)");
        return true;  // OK. pass validation. will turn off EyeMeasure and clear the cache accordingly.
    }
    if (timeArray == UTL_VOID) {   // timeArray in cache must be the same as level array size
        size = levelArray.GetSize();
        HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_4_rx, UTL::ACTIVE_SITES);
       	while (HsioChanIter.Next() != NO_MORE_RESOURCES) {
            int instance = HsioChanIter.GetInstance();
            int timeArraySize = (hsioEyeMeasureTimePtr->GetCache(instance)).GetSize();
            if (size != timeArraySize) {
                //error: timeArray is UTL_VOID so the size in cache must be the same as levelArray
                char buf[512];
                sprintf (buf, "TestPointTimeArray not specified. The cached TestPointTimeArray size:%d is different from levelArray size:%d", timeArraySize, size);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
                break;
            }
        }
        status &= hsioEyeMeasureLevelPtr->Validate(pins, levelArray);
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HSIO_PR_EYE_MEASURE_SETUP:: status = %d", status);
        return status;
    }
    if (levelArray == UTL_VOID) {   // levelArray in cache must be the same as timeArray size
        size = timeArray.GetSize();
        HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_4_rx, UTL::ACTIVE_SITES);
       	while (HsioChanIter.Next() != NO_MORE_RESOURCES) {
            int instance = HsioChanIter.GetInstance();
            int levelArraySize = (hsioEyeMeasureLevelPtr->GetCache(instance)).GetSize();
            if (size != levelArraySize) {
                //error: levelArray is UTL_VOID so the size in cache must be the same as timeArray
                char buf[512];
                sprintf (buf,"TestPointLevelArray not specified. The cached TestPointLevelArray size:%d is different from timeArray size:%d", levelArraySize, size);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , buf, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                status = false;
                break;
            }
        }
        status &= hsioEyeMeasureTimePtr->Validate(pins, timeArray);
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HSIO_PR_EYE_MEASURE_SETUP:: status = %d", status);
        return status;
    }
    size = timeArray.GetSize();
    if (size != levelArray.GetSize()) {
	    //error: two array's size must be the same
        char buf[8192];
        sprintf (buf, "TestPointLevelArray size:%d is different from TestPointTimeArray size:%d", levelArray.GetSize(), size);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER , buf, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    	status = false;
    }
    status &= hsioEyeMeasureTimePtr->Validate(pins, timeArray);
    status &= hsioEyeMeasureLevelPtr->Validate(pins, levelArray);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HSIO_PR_EYE_MEASURE_SETUP:: status = %d", status);
    return status;
}

bool HSIO_PR_EYE_MEASURE_SETUP::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
	return true; // TODO
}

void HSIO_PR_EYE_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter  HSIO_PR_EYE_MEASURE_SETUP::Write (pins = %d, UTL_SERDES_EYE_MEASURE_STRUCT)", pins.GetPgid());
    UTL_SERDES_EYE_MEASURE_STRUCT& st = (UTL_SERDES_EYE_MEASURE_STRUCT&) value;
    const FloatM1D& timeArray  = st.testPointsTime;
    const FloatM1D& levelArray = st.testPointsLevel;
    if ((timeArray == UTL_VOID) && (levelArray == UTL_VOID))
    {
        hsioEyeMeasureTimePtr->SetCache(pins,  FloatM1D(6, INIT_EYE_MASK_T));
        hsioEyeMeasureLevelPtr->SetCache(pins, FloatM1D(6, INIT_EYE_MASK_V));
        HsioUtilities::setEyeMeasure(pins, (int) 0);
    }
    //
    // Write Timing Test Points
    //
    bool writeHardware = false;
    if ( timeArray != UTL_VOID) {
        HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_4_rx, UTL::ACTIVE_SITES);
       	while (HsioChanIter.Next() != NO_MORE_RESOURCES) {
            int instance = HsioChanIter.GetInstance();
            FloatS1D  timeCache = hsioEyeMeasureTimePtr->GetCache(instance);
            if ((timeArray != UTL_VOID) && (timeArray != timeCache)) { //todo Check NOT EQUAL
                writeHardware = true; // if cache already has the target values, don't writeHardware
                break;
            }
        }
    }
    if (writeHardware) {
    	HsioUtilities::setEyeMeasure(pins, timeArray.GetSize());
        HsioUtilities::setupRxEyeMeasureTimeArray(pins, timeArray);
        hsioEyeMeasureTimePtr->SetCache(pins, timeArray);
    }
    //
    // Write Level Test Points
    //
    writeHardware = false;
    if ( levelArray != UTL_VOID) {
        HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_4_rx, UTL::ACTIVE_SITES);
       	while (HsioChanIter.Next() != NO_MORE_RESOURCES) {
            int instance = HsioChanIter.GetInstance();
            FloatS1D  levelCache = hsioEyeMeasureLevelPtr->GetCache(instance);
            if ((levelArray != UTL_VOID) && (levelArray != levelCache)) {
                writeHardware = true; // if cache already has the target values, don't writeHardware
                break;
            }
        }
    }
    if (writeHardware) {
    	HsioUtilities::setEyeMeasure(pins, levelArray.GetSize());
        HsioUtilities::setupRxEyeMeasureLevelArray(pins, levelArray);
        hsioEyeMeasureLevelPtr->SetCache(pins, levelArray);
    }
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exiting  HSIO_PR_EYE_MEASURE_SETUP::Write ()");
}

//-------------------------------------------------------------------------------
// HSIO_PR_EYE_MEASURE_READ_RESULT()
HSIO_PR_EYE_MEASURE_READ_RESULT::HSIO_PR_EYE_MEASURE_READ_RESULT():
                UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_EYE_MEASURE_READ_RESULT,
                                          (UTL_PROPERTY_DESCRIPTION)  (UTL_PROPERTY_READ_ONLY  |
                                                                       UTL_PROPERTY_WITHOUT_CACHE |
                                                                       UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                       UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                       UTL_PROPERTY_WITHOUT_LOCAL_SS ))
{
}

void HSIO_PR_EYE_MEASURE_READ_RESULT::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter  HSIO_PR_EYE_MEASURE_READ_RESULT::Read (pins = %d, UTL_SERDES_EYE_MEASURE_RESULT_STRUCT)", pins.GetPgid());
    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT& st = (UTL_SERDES_EYE_MEASURE_RESULT_STRUCT&) value;
    st.eyeScan = false;  // HSIO does not support eyeScan
    TMResultM& flag = st.flag;
    flag = TM_PASS;
    UnsignedM2D& failData    = st.failData;
    FloatM2D& timeTestPoint  = st.timeTestPoint;
    UnsignedM1D& timeTestPointNum = st.timeTestPointNum;
    FloatM2D& levelTestPoint = st.levelTestPoint;
    UnsignedM1D& levelTestPointNum = st.levelTestPointNum;


    if (failData != UTL_VOID) {
        flag = HsioUtilities::readBitErrorCnt(pins, failData);
    } else if ( flag != UTL_VOID) {
        flag = HsioUtilities::readResult(pins);
    }

    if ((timeTestPoint == UTL_VOID)    && (levelTestPoint == UTL_VOID) &&
        (timeTestPointNum == UTL_VOID) && (levelTestPointNum == UTL_VOID)) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exiting  HSIO_PR_EYE_MEASURE_READ_RESULT::Read ()");
        return; // no need to go futher for testPoints setup
    }

    HsioIterator HsioIter (pins, HsioIterator::hsio_resource_grp_1, ACTIVE_SITES);
   	while (HsioIter.Next() != NO_MORE_RESOURCES) {
        int instance = HsioIter.GetInstance();
        SITE site = HsioIter.GetSite();
        int pinIndex = HsioIter.GetPinSRec()->GetPinIndex();
        if (timeTestPoint != UTL_VOID) {
            int size = (hsioEyeMeasureTimePtr->GetCache(instance)).GetSize(1);
            for (int i = 0; i < size; i++) {
                timeTestPoint[site][pinIndex][i] = (hsioEyeMeasureTimePtr->GetCache(instance))[i];
                TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "HSIO_PR_EYE_MEASURE_READ_RESULT::Read () timeTestPoint[site:%d][%d][%d]:%f = cache[%d].GetSize(1)",
                           site, pinIndex, i, timeTestPoint[site][pinIndex][i], instance);
            }
        }
        if (timeTestPointNum != UTL_VOID) {
            timeTestPointNum[site][pinIndex] = (hsioEyeMeasureTimePtr->GetCache(instance)).GetSize(1);
            TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "HSIO_PR_EYE_MEASURE_READ_RESULT::Read () timeTestPointNum[site:%d][%d]:%d = cache[%d].GetSize(1)",
                       site, pinIndex, timeTestPointNum[site][pinIndex], instance);
        }
        if (levelTestPoint != UTL_VOID) {
            int size = (hsioEyeMeasureLevelPtr->GetCache(instance)).GetSize(1);
            for (int i = 0; i < size; i++) {
                levelTestPoint[site][pinIndex][i] = (hsioEyeMeasureLevelPtr->GetCache(instance))[i];
                TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "HSIO_PR_EYE_MEASURE_READ_RESULT::Read () levelTestPoint[site:%d][%d][%d]:%f = cache[%d].GetSize(1)",
                           site, pinIndex, i, levelTestPoint[site][pinIndex][i], instance);
            }
        }
        if (levelTestPointNum != UTL_VOID) {
            levelTestPointNum[site][pinIndex] = (hsioEyeMeasureLevelPtr->GetCache(instance)).GetSize(1);
            TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "HSIO_PR_EYE_MEASURE_READ_RESULT::Read () levelTestPointNum[site:%d][%d]:%d = cache[%d].GetSize(1)",
                       site, pinIndex, levelTestPointNum[site][pinIndex], instance);
        }
   	}
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exiting  HSIO_PR_EYE_MEASURE_READ_RESULT::Read ()");
    return;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HSIO_DRIVER::InitializeEyeMeasure()
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Entering  HSIO_DRIVER::InitializeEyeMeasure()");
    propMgr = GetPropertyManager();

//    // I.  Structure Properties
    RegisterProperty(new HSIO_PR_EYE_MEASURE_SETUP());
    RegisterProperty(new HSIO_PR_EYE_MEASURE_READ_RESULT());

    // II.  Individual Properties.
    RegisterProperty(hsioEyeMeasureTimePtr  = new HSIO_PR_EYE_MEASURE_TIME());
    RegisterProperty(hsioEyeMeasureLevelPtr = new HSIO_PR_EYE_MEASURE_LEVEL());

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exiting  HSIO_DRIVER::InitializeEyeMeasure()");
}
