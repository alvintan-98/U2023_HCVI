/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "raven_externMapper.h" // First include to assure can compile standalone.
#include "UTLRFSetupManager.h"

namespace RAVEN {
    extern UTL_RF_SETUP_MANAGER *RAVENSM;
    extern UTL_PROPERTY_MANAGER *RAVENDSPPM;
}

using RAVEN::ExternDspMapper_PR_DoWrite;
using RAVEN::ExternDspMapper_PR_DoRead;
using RAVEN::ExternDspMapper_PR_ResultM1D;
using RAVEN::ExternDspMapper_PR_ResultM2D;


namespace {
    void dispPinInfo(const utl_IPinML &rIPins, const PinML &digPins, const char *mName) {
        return;
        utl_IPinML dIPins(UTL_GetInternalPinML(digPins));
        LTXC::Core::Resource userRsrc(rIPins.GetInternalTesterBusResourceId());
        LTXC::Core::Resource rfRsrcs(rIPins.GetFilteredTesterBusResource());
        LTXC::Core::Resource digRsrcs(dIPins.GetFilteredTesterBusResource());
        const LTXC::Core::InstrumentInfo &digInst(digRsrcs.getFirstResourceItem().getInstrInfo());
        std::cout<<"CardinalDspMapper::"<<mName<<" got here"
                 <<"; digInstr="<<digInst
                 <<"; digPins="<<digRsrcs<<std::endl
                 <<"; rfPins="<<rfRsrcs
                 <<"; userPins="<<userRsrc
                 <<std::endl;
    }
}

//---------------------------------------------------------------------------------
ExternDspMapper_PR_DoWrite::ExternDspMapper_PR_DoWrite():
    UTL_PROPERTY_STRUCT_PINML (UTL_RF_PR_EXTRN_DSP_DOWRITE,
                               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY + 
                                                          UTL_PROPERTY_WITHOUT_CACHE +
                                                          UTL_PROPERTY_WITHOUT_VALIDATE +
                                                          UTL_PROPERTY_WITHOUT_GLOBAL_SS +
                                                          UTL_PROPERTY_WITHOUT_LOCAL_SS))
{
}

void ExternDspMapper_PR_DoWrite::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &st)
{
    PinML digPins = RAVEN::RAVENSM->GetDIGPins();
    dispPinInfo(pins, digPins, "Command");
    RAVEN::RAVENDSPPM->WriteProperty(UTL_DSP_PR_EXTRN_DOWRITE, digPins, st);
}

//---------------------------------------------------------------------------------
ExternDspMapper_PR_DoRead::ExternDspMapper_PR_DoRead():
    UTL_PROPERTY_STRUCT_PINML (UTL_RF_PR_EXTRN_DSP_DOREAD,
                               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + 
                                                          UTL_PROPERTY_WITHOUT_CACHE))
{
}

void ExternDspMapper_PR_DoRead::Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &st)
{
    PinML digPins = RAVEN::RAVENSM->GetDIGPins();
    dispPinInfo(pins, digPins, "DoRead");
    RAVEN::RAVENDSPPM->ReadProperty(UTL_DSP_PR_EXTRN_DOREAD, digPins, st);
}

//---------------------------------------------------------------------------------
ExternDspMapper_PR_ResultM1D::ExternDspMapper_PR_ResultM1D( int maxRsrcs):
    UTL_PROPERTY_FLOAT_PM1D (UTL_RF_PR_EXTRN_DSP_READM1D,
                             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + 
                                                        UTL_PROPERTY_WITHOUT_CACHE),
                             maxRsrcs, 0)
{
}

void ExternDspMapper_PR_ResultM1D::Read (const utl_IPinML& pins, FloatM1D& value)
{
    PinML digPins = RAVEN::RAVENSM->GetDIGPins();
    dispPinInfo(pins, digPins, "ReadM1D");
    RAVEN::RAVENDSPPM->ReadProperty(UTL_DSP_PR_EXTRN_READM1D, digPins, value, UTL_VOID);
}

//---------------------------------------------------------------------------------
ExternDspMapper_PR_ResultM2D::ExternDspMapper_PR_ResultM2D():
    UTL_PROPERTY_FLOAT_PM2D (UTL_RF_PR_EXTRN_DSP_READM2D,
                             (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY + 
                                                        UTL_PROPERTY_WITHOUT_CACHE))
{
}

void ExternDspMapper_PR_ResultM2D::Read (const utl_IPinML& pins, FloatM2D& value)
{
    PinML digPins = RAVEN::RAVENSM->GetDIGPins();
    dispPinInfo(pins, digPins, "ReadM2D");
    RAVEN::RAVENDSPPM->ReadProperty(UTL_DSP_PR_EXTRN_READM2D, digPins, value, UTL_VOID);
}
