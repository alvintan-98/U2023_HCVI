// ***************************************************************************** 
// hsio_pinmodes.cpp
// This is the physical driver pinmodes syntax of the HSIO. 
// ***************************************************************************** 

#include <HsioCtrl.h>

static UTL_PROPERTY_MANAGER* propMgr;

// ***************************************************************************** 
// Properties classes

//-------------------------------------------------------------------------------
// HSIO_PR_DRVMODE()
class HSIO_PR_DRVMODE: public UTL_PROPERTY_ENUM_PM1D<SERDES_DRV_MODE> {
    public:
        HSIO_PR_DRVMODE(int maxResourcesPerModule) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_DRV_MODE> (UTL_SERDES_PR_DRVMODE,
                            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                            maxResourcesPerModule,
                            SERDES_DRV_MODE_PAT)
        {
            AddConstraint(SERDES_DRV_MODE_PAT);
            AddConstraint(SERDES_DRV_MODE_LOW);
            AddConstraint(SERDES_DRV_MODE_HIGH);
        }

        void Write(const utl_IPinML& iPins, const SerdesDrvModeM1D& value);
};

void HSIO_PR_DRVMODE::Write(const utl_IPinML& iPins, const SerdesDrvModeM1D& value)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesPinMode.SetDriveMode(iPins, value);

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter drvModeIter(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int const inst((*pinItr).GetInstance());
        SetCache(inst, *drvModeIter);
    }
}

//-------------------------------------------------------------------------------
// HSIO_PR_CMPMODE()
class HSIO_PR_CMPMODE: public UTL_PROPERTY_ENUM_PM1D<SERDES_CMP_MODE> {
    public:
        HSIO_PR_CMPMODE(int maxResourcesPerModule) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_CMP_MODE> (UTL_SERDES_PR_CMPMODE,
                            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                            maxResourcesPerModule,
                            SERDES_CMP_MODE_PATTERN)
        {
            AddConstraint(SERDES_CMP_MODE_PATTERN);
            AddConstraint(SERDES_CMP_MODE_OFF);
        }

        void Write(const utl_IPinML& iPins, const SerdesCmpModeM1D& value);
};

void HSIO_PR_CMPMODE::Write(const utl_IPinML& iPins, const SerdesCmpModeM1D& value)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesPinMode.SetCompareMode(iPins,value);

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter cmpModeIter(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int const inst((*pinItr).GetInstance());
        SetCache(inst, *cmpModeIter);
    }
}

//-------------------------------------------------------------------------------
// HSIO_PR_LOADMODE()
class HSIO_PR_LOADMODE: public UTL_PROPERTY_ENUM_PM1D<SERDES_LOAD_MODE> {
    public:
        HSIO_PR_LOADMODE(int maxResourcesPerModule) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_LOAD_MODE> (UTL_SERDES_PR_LOADMODE,
                            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                            maxResourcesPerModule,
                            SERDES_LD_MODE_OFF)
        {
            AddConstraint(SERDES_LD_MODE_OFF);
            AddConstraint(SERDES_LD_MODE_VTT);
        }

        void Write(const utl_IPinML& iPins, const SerdesLoadModeM1D& value);
};

void HSIO_PR_LOADMODE::Write(const utl_IPinML& iPins, const SerdesLoadModeM1D& value)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesPinMode.SetLoadMode(iPins, value);

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter loadModeIter(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int const inst((*pinItr).GetInstance());
        SetCache(inst, *loadModeIter);
    }
}

//-------------------------------------------------------------------------------
// HSIO_PR_COMMONMODE()
class HSIO_PR_COMMONMODE: public UTL_PROPERTY_ENUM_PM1D<SERDES_COMMON_MODE> {
    public:
        HSIO_PR_COMMONMODE(int maxResourcesPerModule) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_COMMON_MODE> (UTL_SERDES_PR_COMMONMODE,
                            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                            maxResourcesPerModule,
                            SERDES_COM_MODE_OFF)
        {
            AddConstraint(SERDES_COM_MODE_OFF);
            AddConstraint(SERDES_COM_MODE_ON);
        }

        void Write(const utl_IPinML& iPins, const SerdesCommonModeM1D& value);
};

void HSIO_PR_COMMONMODE::Write(const utl_IPinML& iPins, const SerdesCommonModeM1D& value)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesPinMode.SetCommonMode(iPins, value);

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter commondModeIter(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int const inst((*pinItr).GetInstance());
        SetCache(inst, *commondModeIter);
    }
}

//-------------------------------------------------------------------------------
// HSIO_PR_JITTERMODE()
class HSIO_PR_JITTERMODE: public UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_MODE> {
    public:
        HSIO_PR_JITTERMODE(int maxResourcesPerModule) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_MODE> (UTL_SERDES_PR_JITTERMODE,
                            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                            maxResourcesPerModule,
                            SERDES_JT_MODE_PATTERN)
        {
            AddConstraint(SERDES_JT_MODE_OFF);
            AddConstraint(SERDES_JT_MODE_PATTERN);
        }

        void Write(const utl_IPinML& iPins, const SerdesJitterModeM1D& value);
};

void HSIO_PR_JITTERMODE::Write(const utl_IPinML& iPins, const SerdesJitterModeM1D& value)
{
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->serdesPinMode.SetJitterMode(iPins, value);


    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter jitterModeIter(value, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int const inst((*pinItr).GetInstance());
        SetCache(inst, *jitterModeIter);
    }
}

void HSIO_DRIVER::InitializePinModes()
{
    propMgr = GetPropertyManager();

    RegisterProperty(new HSIO_PR_DRVMODE(maxResourcesPerModule));
    RegisterProperty(new HSIO_PR_CMPMODE(maxResourcesPerModule));
    RegisterProperty(new HSIO_PR_LOADMODE(maxResourcesPerModule));
    RegisterProperty(new HSIO_PR_COMMONMODE(maxResourcesPerModule));
    RegisterProperty(new HSIO_PR_JITTERMODE(maxResourcesPerModule));
}
