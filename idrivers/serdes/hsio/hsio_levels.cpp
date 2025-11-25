// ***************************************************************************** 
// hsio_levels.cpp
// This is the physical driver levels syntax of the HSIO.
// ***************************************************************************** 

#include <dev/UTL_LevelsSupport.h>
#include <HsioCtrl.h>
#include "UTL_ModelInterface.h"
// *: spec data from http://pdeng.ltx.com/projects/HSIO/HSIO_Spec_XVM.xls

const double MIN_DRIVER_SEPARATION(0.1); // *
const double MAX_DRIVER_SEPARATION(1.5);
const double MAX_VSWING(static_cast<double>(UTL_VOID_VALUE)); 
const double MIN_VSWING(-static_cast<double>(UTL_VOID_VALUE));
const double DEFAULT_VSWING(MAX_VSWING);
const double MAX_VIH(1.8); // *BDRHREF------
const double MIN_VIH(0.1); // *BDRHREF
const double DEFAULT_VIH(MIN_DRIVER_SEPARATION);
const double MAX_VIL(1.7); // *BDRSREF------
const double MIN_VIL(0.0); // *BDRSREF
const double DEFAULT_VIL(MIN_VIL);
const double MAX_VOB(1.5); // *BVSFTP BVSFTN---FX1_EVe_SerdesLevels.cxx   same as VIH---
const double MIN_VOB(0.0); // *Need real value here BVSFTP BVSFTN
const double DEFAULT_VOB(MIN_VOB);
const double MAX_VCOM(3.5); // *BPMUVF------
const double MIN_VCOM(0.0); // *BPMUVF
const double DEFAULT_VCOM(MIN_VCOM);
const double MAX_EMPHASIS(1.0); // *LOTXPRPKSD LOTXPRPKSI------user see 0% to 100%. FX1_EVe_SerdesLevels.cxx said 40% though
const double MIN_EMPHASIS(0.0); // *Need confirm! LOTXPRPKSD LOTXPRPKSI
const double DEFAULT_EMPHASIS(MIN_EMPHASIS);
const double MAX_VOD(1.5); // *BDCRHREF------
const double MIN_VOD(-1.5); // *BDCRHREF
const double DEFAULT_VOD(0.0);
const double MAX_VREF(1.5); // *BVCTRMREF------
const double MIN_VREF(0.0); // *BVCTRMREF
const double DEFAULT_VREF(MIN_VREF);
const double MAX_EQUALIZATION(1.0); // *LORXEQHYS------user see 0% to 100%
const double MIN_EQUALIZATION(0.0); // *LORXEQHYS
const double DEFAULT_EQUALIZATION(MIN_EQUALIZATION);    // TODO: Ta-Wei: Need to identify what should be the default value

static UTL_PROPERTY_MANAGER* propMgr = NULL;


class HSIO_LEVEL : public UTL_PROPERTY_FLOAT_PM1D
{
public:
//???    using UTL_PROPERTY_FLOAT_PM1D::SetCache;//to call PROPERTY_PM1D<UTL::FloatM1D, UTL::FloatS1D, UTL::FloatM, double, double>::SetCache;
    HSIO_LEVEL (UTL_SERDES_PR propertyId, double min, double max,    double initVal = 0,
                 UTL_PROPERTY_DESCRIPTION propDesc = UTL_PROPERTY_WITHOUT_WRITE ,
                 int instanceNum = 0)
        : UTL_PROPERTY_FLOAT_PM1D(propertyId, propDesc, instanceNum, initVal)
        , minLimit(min), maxLimit(max+1e-12), initValue(initVal)
    {
        constraintValidated = false;
    }
    void SetCache(const utl_IPinML& pins, const FloatM1D& value,  const HsioIterator::hsio_iterator_filter hsioFilter)
    {
    	UTL_PROPERTY_FLOAT_PM1D::SetCache(pins, value);
        HsioIterator HsioChanIter(pins, hsioFilter);
        int tChan = NO_MORE_RESOURCES;

       	UTL_PROPERTY_FLOAT_PM1D::SetCache(pins, FloatM1D(pins.GetNumPins(), initValue)); // init those pins being filtered out(i.e. vih for receiver pin)
        while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {                     // otherwise, receiver's vih cache will contain fValue
            int instance = HsioChanIter.GetInstance();
            const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
            double fValue = value[HsioChanIter.GetSite()][pinSRec->GetPinIndex()];
        	UTL_PROPERTY_FLOAT_PM1D::SetCache(instance, fValue);
        	UTL_PROPERTY_FLOAT_PM1D::SetCache(instance ^ 1, fValue); // update differential pair
        }



    }
    virtual bool Validate(const utl_IPinML& pins, const FloatM1D& value) const
    {
        return constraintValidated = UTL_PROPERTY_FLOAT_PM1D::Validate(pins, value);
    }
    bool ConstraintViolation()
    {
        return ! constraintValidated;
    }
    void GetConstraints (const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
    {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter mniter(min, piter);
        utl_IRWFloatM1DIter mxiter(max, piter);
        for (piter = pins.Begin(); !piter.End(); piter++) {
            *mniter = minLimit;
            *mxiter = maxLimit;
        }
    }
    void GetConstraints(int hardware_type_id, FloatS& min, FloatS& max) const
    {
        min = minLimit;
        max = maxLimit;
    }
    void GetConstraints(FloatS& min, FloatS& max) const
    {
        min = minLimit;
        max = maxLimit;
    }
    void GetConstraints(double &min, double &max) const
    {
        min = minLimit;
        max = maxLimit;
    }
protected:
    const double minLimit;
    const double maxLimit;
    const double initValue;
private:
    mutable bool constraintValidated;
};

//-------------------------------------------------------------------------------
// I. Individual Property
//

//-------------------------------------------------------------------------------
// HSIO_PR_VSWING()
class HSIO_PR_VSWING : public UTL_PROPERTY_FLOAT_PM1D
{
public:
    HSIO_PR_VSWING(int maxResourcesPerModule) : UTL_PROPERTY_FLOAT_PM1D(
                        UTL_SERDES_PR_VSWING,
                        UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_VALIDATE   |
                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS  |
                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                        maxResourcesPerModule,
                        DEFAULT_VSWING)
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML& pins, const FloatM1D& value);

    void GetConstraints (const utl_IPinML& p, FloatM1D& min, FloatM1D& max) const;
    void GetConstraints(int hardware_type_id, FloatS& min, FloatS& max) const;
    void GetConstraints(double &min, double &max) const;

};
static HSIO_PR_VSWING *hsio_pr_vswing = NULL;

void HSIO_PR_VSWING::Write(const utl_IPinML& pins, const FloatM1D& value)
{
        // Intentionally left blank
}

void HSIO_PR_VSWING::GetConstraints (const utl_IPinML&, FloatM1D& min, FloatM1D& max) const
{
    UTL::SITE site = UTL_SiteInfo::GetFirstActiveSite();
    GetConstraints(min[site][0], max[site][0]);
}

void HSIO_PR_VSWING::GetConstraints(int hardware_type, FloatS& min, FloatS& max) const
{
    GetConstraints((double&)min,(double&)max);
}

void HSIO_PR_VSWING::GetConstraints(double &min, double &max) const
{
    max = MAX_VSWING;
    min = MIN_VSWING;
}

//-------------------------------------------------------------------------------
// HSIO_PR_VIH()
class HSIO_PR_VIH: public HSIO_LEVEL
{
public:
    HSIO_PR_VIH(int maxResourcesPerModule) : HSIO_LEVEL(UTL_SERDES_PR_VIH, MIN_VIH, MAX_VIH, DEFAULT_VIH,
            (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WRITE_ONLY
            		| UTL_PROPERTY_WITHOUT_GLOBAL_SS
                    | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                    maxResourcesPerModule)
    {
    }
    void Write(const utl_IPinML& pins, const FloatM1D& Vob);
};

static HSIO_PR_VIH *hsio_pr_vih = NULL;

void HSIO_PR_VIH::Write(const utl_IPinML& pins, const FloatM1D& Vih)
{
    SetCache(pins, Vih, HsioIterator::hsio_resource_grp_4_tx);
}

//-------------------------------------------------------------------------------
// HSIO_PR_VIL()
class HSIO_PR_VIL: public HSIO_LEVEL
{
public:
    HSIO_PR_VIL(int maxResourcesPerModule) : HSIO_LEVEL(UTL_SERDES_PR_VIL, MIN_VIL, MAX_VIL, DEFAULT_VIL,
            (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WRITE_ONLY
                    | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                    | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                    maxResourcesPerModule)
    {
    }
    void Write(const utl_IPinML& pins, const FloatM1D& Vil);
};

static HSIO_PR_VIL *hsio_pr_vil = NULL;

void HSIO_PR_VIL::Write(const utl_IPinML& pins, const FloatM1D& Vil)
{
    SetCache(pins, Vil, HsioIterator::hsio_resource_grp_4_tx);
}

//-------------------------------------------------------------------------------
// HSIO_PR_VOB()
class HSIO_PR_VOB: public HSIO_LEVEL
{
public:
    HSIO_PR_VOB(int maxResourcesPerModule) : HSIO_LEVEL(UTL_SERDES_PR_VOB, MIN_VOB, MAX_VOB, DEFAULT_VOB,
                (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WRITE_ONLY
                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                        | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                        maxResourcesPerModule)
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML& pins, const FloatM1D& Vob);
};
static HSIO_PR_VOB *hsio_pr_vob = NULL;

void HSIO_PR_VOB::Write(const utl_IPinML& pins, const FloatM1D& Vob)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesLevels.SetVOB(pins, Vob);
    SetCache(pins, Vob, HsioIterator::hsio_resource_grp_4_tx);
}

//-------------------------------------------------------------------------------
// HSIO_PR_VCOM()
class HSIO_PR_VCOM: public HSIO_LEVEL
{
public:
    HSIO_PR_VCOM(int maxResourcesPerModule) : HSIO_LEVEL(UTL_SERDES_PR_VCOM, MIN_VCOM, MAX_VCOM, DEFAULT_VCOM,
                (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WRITE_ONLY
                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                        | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                        maxResourcesPerModule)
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML& pins, const FloatM1D& Vcom);
};
static HSIO_PR_VCOM *hsio_pr_vcom = NULL;

void HSIO_PR_VCOM::Write(const utl_IPinML& pins, const FloatM1D& Vcom)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesLevels.SetVCOM(pins, Vcom);
    SetCache(pins, Vcom, HsioIterator::hsio_resource_grp_2);
}

//-------------------------------------------------------------------------------
// HSIO_PR_EMPHASIS()
class HSIO_PR_EMPHASIS: public HSIO_LEVEL
{
public:
    HSIO_PR_EMPHASIS(int maxResourcesPerModule) : HSIO_LEVEL(UTL_SERDES_PR_EMPHASIS, MIN_EMPHASIS, MAX_EMPHASIS, DEFAULT_EMPHASIS,
                (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WRITE_ONLY
                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                        | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                        maxResourcesPerModule)

    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML& pins, const FloatM1D& Emphasis);
};
static HSIO_PR_EMPHASIS *hsio_pr_emphasis = NULL;

void HSIO_PR_EMPHASIS::Write(const utl_IPinML& pins, const FloatM1D& Emphasis)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesLevels.SetEMPHASIS(pins, Emphasis);
    SetCache(pins, Emphasis, HsioIterator::hsio_resource_grp_4_tx);
}

//-------------------------------------------------------------------------------
// HSIO_PR_VOD()
class HSIO_PR_VOD: public HSIO_LEVEL
{
public:
    HSIO_PR_VOD(int maxResourcesPerModule) : HSIO_LEVEL (UTL_SERDES_PR_VOD, MIN_VOD, MAX_VOD, DEFAULT_VOD,
                (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WRITE_ONLY
                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                        | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                        maxResourcesPerModule)

    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML& pins, const FloatM1D& Vod);
};
static HSIO_PR_VOD *hsio_pr_vod = NULL;

void HSIO_PR_VOD::Write(const utl_IPinML& pins, const FloatM1D& Vod)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesLevels.SetVOD(pins, Vod);
    SetCache(pins, Vod, HsioIterator::hsio_resource_grp_4_rx);
}

//-------------------------------------------------------------------------------
// HSIO_PR_VREF()
class HSIO_PR_VREF: public HSIO_LEVEL
{
public:
    HSIO_PR_VREF(int maxResourcesPerModule) : HSIO_LEVEL(UTL_SERDES_PR_VREF, MIN_VREF, MAX_VREF, DEFAULT_VREF,
                (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WRITE_ONLY
                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                        | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                        maxResourcesPerModule)

    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML& pins, const FloatM1D& Vref);
 };
static HSIO_PR_VREF *hsio_pr_vref = NULL;

void HSIO_PR_VREF::Write(const utl_IPinML& pins, const FloatM1D& Vref)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesLevels.SetVREF(pins, Vref);
    SetCache(pins, Vref, HsioIterator::hsio_resource_grp_4_rx);
}

//-------------------------------------------------------------------------------
// HSIO_PR_EQUALIZATION()
class HSIO_PR_EQUALIZATION: public HSIO_LEVEL
{
public:
    HSIO_PR_EQUALIZATION(int maxResourcesPerModule) : HSIO_LEVEL(UTL_SERDES_PR_EQUALIZATION, MIN_EQUALIZATION, MAX_EQUALIZATION, DEFAULT_EQUALIZATION,
                (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WRITE_ONLY
                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                        | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                        maxResourcesPerModule)

    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML& pins, const FloatM1D& Equalization);
};
static HSIO_PR_EQUALIZATION *hsio_pr_equalization = NULL;

void HSIO_PR_EQUALIZATION::Write(const utl_IPinML& pins, const FloatM1D& Equalization)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesLevels.SetEQUALIZATION(pins, Equalization);
    SetCache(pins, Equalization, HsioIterator::hsio_resource_grp_4_rx);
}

// *****************************************************************************
// Properties classes

//-------------------------------------------------------------------------------
// II.  Structure Property
//

//-------------------------------------------------------------------------------
class HSIO_PR_VILVIH_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_VILVIH_SETUP() : UTL_PROPERTY_STRUCT_PINML(UTL_SERDES_PR_LEVELS_SETUP,
                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY
                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                        | UTL_PROPERTY_WITHOUT_LOCAL_SS)) {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool HSIO_PR_VILVIH_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_LEVELS_STRUCT& st = (const UTL_SERDES_LEVELS_STRUCT&) value;
    int numpins = pins.GetNumPins();
    FloatM1D vils(pins.GetNumPins());
    FloatM1D vihs(pins.GetNumPins());
    utl_IPinMLIter piter;
    bool status1 = true;
    bool status2 = true;
    char const *errorString1, *errorString2;

    switch (st.Task) {
    case UTL_SERDES_VIH_TASK:
        status1 = hsio_pr_vih->Validate(pins, st.Vih);
        vihs = st.Vih;
        hsio_pr_vil->Get(pins, vils);
        errorString1 = "SetVih -- vih:";
        errorString2 = "existing  vil:";
        break;
    case UTL_SERDES_VIL_TASK:
        status2 = hsio_pr_vil->Validate(pins, st.Vil);
        vils = st.Vil;
        hsio_pr_vih->Get(pins, vihs);
        errorString1 = "existing  vih:";
        errorString2 = "SetVil -- vil:";
        break;
    case UTL_SERDES_VIH_VIL_TASK:
        status1 = hsio_pr_vih->Validate(pins, st.Vih);
        status2 = hsio_pr_vil->Validate(pins, st.Vil);
        vils = st.Vil;
        vihs = st.Vih;
        errorString1 = "SetVihVil vih:";
        errorString2 = "SetVihVil vil:";
        break;
    default:
        return false;
    }
    HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_4_tx);
    while ( HsioChanIter.Next() != NO_MORE_RESOURCES ) {
    	const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
    	double fVih = vihs[HsioChanIter.GetSite()][pinSRec->GetPinIndex()];
    	double fVil = vils[HsioChanIter.GetSite()][pinSRec->GetPinIndex()];
        if ( (fVih - fVil) < (MIN_DRIVER_SEPARATION - 1e-12)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "Values violate minimum separation constraint",
                *piter,
                errorString1, FloatS(fVih),
                errorString2, FloatS(fVil),
                "Min Separation:", FloatS(MIN_DRIVER_SEPARATION),
                __FILE__, __LINE__);
            return false;
        } else if (fVih - fVil > MAX_DRIVER_SEPARATION + 1e-12) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "Values violate maximum separation constraint",
                *piter,
                errorString1, FloatS(fVih),
                errorString2, FloatS(fVil),
                "Max Separation:", FloatS(MAX_DRIVER_SEPARATION),
                __FILE__, __LINE__);
            return false;
        }        
    }
    return status1 && status2;
}

bool HSIO_PR_VILVIH_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    // TODO - This is for future hwType
    const UTL_SERDES_LEVELS_STRUCT& st = (const UTL_SERDES_LEVELS_STRUCT&) value;
    switch (st.Task) {
    case UTL_SERDES_VIH_TASK:
        break;
    case UTL_SERDES_VIL_TASK:
        break;
    case UTL_SERDES_VIH_VIL_TASK:
        break;
    default:
        return false;
    }
    return true;
}

void HSIO_PR_VILVIH_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    UTL_SERDES_LEVELS_STRUCT const &val = static_cast<UTL_SERDES_LEVELS_STRUCT const &> (value);
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    FloatM1D vOther(pins.GetNumPins());

    switch (val.Task) {
    case UTL_SERDES_VIH_TASK:
        hsio_pr_vil->Get(pins, vOther);
        HsioCtrl->serdesLevels.SetVIHVIL(pins, val.Vih, vOther);
        hsio_pr_vih->SetCache(pins, val.Vih, HsioIterator::hsio_resource_grp_4_tx);
        break;
    case UTL_SERDES_VIL_TASK:
        hsio_pr_vih->Get(pins, vOther);
        HsioCtrl->serdesLevels.SetVIHVIL(pins, vOther, val.Vil);
        hsio_pr_vil->SetCache(pins, val.Vil, HsioIterator::hsio_resource_grp_4_tx);
        break;
    case UTL_SERDES_VIH_VIL_TASK:
        HsioCtrl->serdesLevels.SetVIHVIL(pins, val.Vih, val.Vil);
        hsio_pr_vih->SetCache(pins, val.Vih, HsioIterator::hsio_resource_grp_4_tx);
        hsio_pr_vil->SetCache(pins, val.Vil, HsioIterator::hsio_resource_grp_4_tx);
        break;
    default:
        break; // should never reach here thanks to Validate
    }
}//end Write
// *****************************************************************************
// HSIO_PR_LVL_INTR Property
// *****************************************************************************


// Levels interpreter.
class HSIO_PR_LVL_INTR : public UTL_PROPERTY_STRUCT_PINML
{
        public:
                HSIO_PR_LVL_INTR ():UTL_PROPERTY_STRUCT_PINML(
                        UTL::UTL_SERDES_PR_LVL_INTR,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ))
               { };
        virtual ~HSIO_PR_LVL_INTR() {};
        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
    private:
        void AddHSIOHWCell(UTLSerdesColumn &colObj);
};

typedef enum {V_NONE = 0, V_L, V_H, V_LH} V_FLAGS;

void
HSIO_PR_LVL_INTR::AddHSIOHWCell(UTLSerdesColumn &colObj)
{
    UTL::Expression pinExpr = colObj.GetPins();
    UTL::Expression valueExpr;

    //For levels subject to min separation constrain save usage flags
    //to be used during Validation of min separation constraint
    V_FLAGS vlFlags;

    vlFlags = ( colObj.GetVil() != UTL_VOID ) && ( colObj.GetVih() != UTL_VOID )  ? V_LH
              : colObj.GetVil() != UTL_VOID ? V_L
              : colObj.GetVih() != UTL_VOID ? V_H
              : V_NONE;

    int HwTypeTx = -1, HwTypeRx = -1;
    HSIO_DRIVER::GetHSIOHWType (HwTypeTx, HwTypeRx);
    HwTypeTx += UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT;
    intptr_t driver_id = HSIO_DRIVER::GetInstance()->GetDriverID();

    valueExpr = colObj.GetVil();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell( HwTypeTx, UTL::UTL_SERDES_PR_LVL_MCL_EXEC, driver_id, UTL::SERDES_VIL, pinExpr, valueExpr, vlFlags );
    }
    valueExpr = colObj.GetVih();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell( HwTypeTx, UTL::UTL_SERDES_PR_LVL_MCL_EXEC, driver_id, UTL::SERDES_VIH, pinExpr, valueExpr, vlFlags );
    }
    valueExpr = colObj.GetVob();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell( HwTypeTx, UTL::UTL_SERDES_PR_LVL_MCL_EXEC, driver_id, UTL::SERDES_VOB, pinExpr, valueExpr, V_NONE );
    }
    valueExpr = colObj.GetVcom();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell( HwTypeTx, UTL::UTL_SERDES_PR_LVL_MCL_EXEC, driver_id, UTL::SERDES_VCOM, pinExpr, valueExpr, V_NONE );
    }
    valueExpr = colObj.GetEmphasis();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell( HwTypeTx, UTL::UTL_SERDES_PR_LVL_MCL_EXEC, driver_id, UTL::SERDES_EMPHASIS, pinExpr, valueExpr, V_NONE );
    }
    valueExpr = colObj.GetVod();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell( HwTypeTx, UTL::UTL_SERDES_PR_LVL_MCL_EXEC, driver_id, UTL::SERDES_VOD, pinExpr, valueExpr, V_NONE );
    }
    valueExpr = colObj.GetVref();
    if ( valueExpr != UTL_VOID) {
        colObj.AddHardwareCell( HwTypeTx, UTL::UTL_SERDES_PR_LVL_MCL_EXEC, driver_id, UTL::SERDES_VREF, pinExpr, valueExpr, V_NONE );
    }
    valueExpr = colObj.GetEqualization();
    if ( valueExpr != UTL_VOID) {
       colObj.AddHardwareCell( HwTypeTx, UTL::UTL_SERDES_PR_LVL_MCL_EXEC, driver_id, UTL::SERDES_EQUALIZATION, pinExpr, valueExpr, V_NONE );
    }
}

void
HSIO_PR_LVL_INTR::Write(const utl_IPinML &pins,  const UTL_GENERIC_STRUCT &value)
{
    UTLLevelsStruct &levelsStruct = (UTLLevelsStruct&)value;
    if (levelsStruct.Type != UTL::SERDES_COLUMN)  {
        UTL_ReportError(UTL_ERR_INTERNAL, "SERDES Column interpreter is invoked for non Serdes Column");
    }
    unsigned int id = levelsStruct.LevelsObjID;
    int col = levelsStruct.ColumnIndex;

    UTLLevels utlLevels(id);
    UTLSerdesColumn colObj = utlLevels.GetSerdesColumn(col);
    AddHSIOHWCell(colObj);
}

void HSIO_DRIVER::InitializeLevels()
{
    propMgr = GetPropertyManager();    

    // I.  Structure Proporties
    RegisterProperty(new HSIO_PR_VILVIH_SETUP());
    RegisterProperty(new HSIO_PR_LVL_INTR());
/***
 *
 *    RegisterProperty(new HSIO_PR_MCL_EXEC());
***/
    // II.  Individual Properties.
    RegisterProperty(hsio_pr_vswing = new HSIO_PR_VSWING (maxResourcesPerModule));   
    RegisterProperty(hsio_pr_vih  = new HSIO_PR_VIH (maxResourcesPerModule));
    RegisterProperty(hsio_pr_vil  = new HSIO_PR_VIL (maxResourcesPerModule));
    RegisterProperty(hsio_pr_vob  = new HSIO_PR_VOB (maxResourcesPerModule));
    RegisterProperty(hsio_pr_vcom = new HSIO_PR_VCOM (maxResourcesPerModule));
    RegisterProperty(hsio_pr_emphasis = new HSIO_PR_EMPHASIS (maxResourcesPerModule));
    RegisterProperty(hsio_pr_vod  = new HSIO_PR_VOD (maxResourcesPerModule));
    RegisterProperty(hsio_pr_vref = new HSIO_PR_VREF (maxResourcesPerModule));
    RegisterProperty(hsio_pr_equalization = new HSIO_PR_EQUALIZATION (maxResourcesPerModule));

    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

    HsioCtrl->serdesLevels.SetPropertyReference(
            static_cast<UTL_PROPERTY_FLOAT_PM1D*> (hsio_pr_vih),
            static_cast<UTL_PROPERTY_FLOAT_PM1D*> (hsio_pr_vil),
            static_cast<UTL_PROPERTY_FLOAT_PM1D*> (hsio_pr_vob),
            static_cast<UTL_PROPERTY_FLOAT_PM1D*> (hsio_pr_vcom),
            static_cast<UTL_PROPERTY_FLOAT_PM1D*> (hsio_pr_emphasis),
            static_cast<UTL_PROPERTY_FLOAT_PM1D*> (hsio_pr_vod),
            static_cast<UTL_PROPERTY_FLOAT_PM1D*> (hsio_pr_vref),
            static_cast<UTL_PROPERTY_FLOAT_PM1D*> (hsio_pr_equalization));

}
