/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#pragma once
#include "UnisonDriver.h"

//Forward Declaration
class VIS72_TMU_PR_INVALID_MEASURE_VALUE;
class VIS72_TMU_PR_VLEVELS_SETUP;
class VIS72_TMU_PR_VOL;
class VIS72_TMU_PR_VOH;
class VIS72_TMU_PR_ILEVELS_SETUP;
class VIS72_TMU_PR_IOL;
class VIS72_TMU_PR_IOH;

class VIS72_TMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
public:
    VIS72_TMU_PR_INITIALIZE ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual void Write (const utl_IPinML& pins, const int& value);
    void InitCache ();
    void Unload ();
    void setProperties(VIS72_TMU_PR_INVALID_MEASURE_VALUE* prVis72TmuMeasureInvalid, VIS72_TMU_PR_VLEVELS_SETUP* prVis72TmuVLevelSetup, VIS72_TMU_PR_VOL* prVis72TmuVol,
                       VIS72_TMU_PR_VOH* prVis72TmuVoh, VIS72_TMU_PR_ILEVELS_SETUP* prVis72TmuILevelSetup, VIS72_TMU_PR_IOL* prVis72TmuIol, VIS72_TMU_PR_IOH* prVis72TmuIoh,
                       UTL_DRIVER* theDriverInstance, std::vector<UTL_PROPERTY*> internalPropertyPtrs);

private:
    VIS72_TMU_PR_INVALID_MEASURE_VALUE*  PrVis72TmuMeasureInvalid;
    VIS72_TMU_PR_VLEVELS_SETUP*          PrVis72TmuVLevelSetup;
    VIS72_TMU_PR_VOL*                    PrVis72TmuVol;
    VIS72_TMU_PR_VOH*                    PrVis72TmuVoh;
    VIS72_TMU_PR_ILEVELS_SETUP*          PrVis72TmuILevelSetup;
    VIS72_TMU_PR_IOL*                    PrVis72TmuIol;
    VIS72_TMU_PR_IOH*                    PrVis72TmuIoh;
    UTL_DRIVER*                          TheDriverInstance;
    std::vector<UTL_PROPERTY*>           InternalPropertyPtrs;
};
