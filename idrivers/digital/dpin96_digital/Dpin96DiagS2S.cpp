/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Dpin96 Diagnostic Digital Slot to Slot alignment

#include "digital/dpin96_digital/dpin96_digital.h"
#include "support_lib/include/d96/DMD_PatternExec.h"
#include "UODResMapInterface.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include <map>                               //    STL map class

#include "genericDlog.h"                  // for GenericDlog::


typedef unsigned int DMDsignalID;

//
// Physical Driver Property Interfaces
//

// *****************************************************************************
// Properties classes
// *****************************************************************************

class DPIN96_PR_S2S_INIT : public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_INIT() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_INIT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_INIT() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};

void DPIN96_PR_S2S_INIT::Write(const utl_IPinML& pins, int const & clnlvl )
{
	UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
	const UTL::PinML &allPins = ab.GetPinList();
	utl_IPinML iPinML = UTL_GetInternalPinML(allPins);

	CSCRM_ServicesResMapInterfaceImpl *pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
	pResMap->getResMap()->clear(); // clear out the resource map, for reallocation.
	DPIN96_DRIVER::ClearInstrumentPtr();

	UODResMapInterface *resMapIF  = UODResMapInterface::Instance();
	resMapIF->LoadDiamondResource(iPinML);
	// set qualify sites
	UTL_DMDSites dmdSites(false); // no restore of current active sites state
	int nsites;
	SITE const *sites = UTL_SiteInfo::GetLoadedSites(nsites);
	UTL_DMDSites::clearUnisonToDmdSiteMap();
	for (int idx(0); idx < nsites; ++idx) {
	    if (ActiveSites.IsSiteEnabled(sites[idx])) {
		    dmdSites.setSiteBit(idx); // DMD sites are consecutive. unison sites do not have to.
		    UTL_DMDSites::addUnisonToDmdMapEntry(sites[idx], idx);
        }
	}
	// there will never be sites per thread, thus this single idriver will always handle all loaded sites
	dmdSites.apply(nsites);

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));
    if (instrument != NULL)
        instrument->diagS2SInit(sigId);
}

////////////////////////////////////////////////////////////////////////
class DPIN96_PR_S2S_SETUPFORTEST: public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_SETUPFORTEST() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPFORTEST,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_SETUPFORTEST() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};

void DPIN96_PR_S2S_SETUPFORTEST::Write(const utl_IPinML& pins, int const & lvl )
{
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    // in cal mode, Disable interslot correction so it doesn't interfere with slot cal
    // in verify mode load the S2S Cal corrections
    bool isCalMode = (lvl ==0) ? true: false;
    if (instrument != NULL)
        instrument->diagS2SSetupForTest(sigId, isCalMode);

}
////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////
class DPIN96_PR_S2S_LOAD_PATTERN: public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_LOAD_PATTERN() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_LOAD_PATTERN,  // generic driver property id
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                          UTL_PROPERTY_WITHOUT_VALIDATE |
                          UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                          UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_LOAD_PATTERN() {}
    void Write(const utl_IPinML& pins, int const& unused1);
};

void DPIN96_PR_S2S_LOAD_PATTERN::Write(const utl_IPinML& pins, int const & unused1 )
{
    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    if (instrument != NULL) {
      // For DPIN96, there is nothing to be done here.  The pattern is loaded
      // during CSCDPIN96Type::diagS2SSetOMNIforParallelStarts().
      // The property implementation is here for
      // 1) so the property manager has something to call for DPIN96.
      // 2) for future expansion.
    }

}
////////////////////////////////////////////////////////////////////////

class  DPIN96_PR_S2S_CHECKCAL: public  UTL_PROPERTY_BOOL_PM1D
{
public:
     DPIN96_PR_S2S_CHECKCAL() :
       UTL_PROPERTY_BOOL_PM1D(DIGITAL_PR_S2S_CHECKCAL,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE ), 0, true )
     {}

    void Read(const utl_IPinML& pins, BoolM1D & value);
};

void DPIN96_PR_S2S_CHECKCAL::Read(const utl_IPinML& pins, BoolM1D& value)
{
    BoolM1D  &CalOk = value;

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    if (instrument != NULL) {
        bool isCalOK = instrument->diagS2SCheckCal(sigId);
        BoolM1D tmpp (pins.GetNumPins(), isCalOK);
        CalOk=tmpp;
    }
}
////////////////////////////////////////////////////////////////////////

class  DPIN96_PR_S2S_GETSTARTSTOP_REF: public  UTL_PROPERTY_STRUCT_PINML
{
public:
     DPIN96_PR_S2S_GETSTARTSTOP_REF() :
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_GETSTARTSTOP_REF,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){
     }

    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT  & value);
};

void DPIN96_PR_S2S_GETSTARTSTOP_REF::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT & value)
{
    UTL_DiagS2SInfoStruct &ds2sInfo = ( UTL_DiagS2SInfoStruct&) value;

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    double startPt, stopPt, bestFind;
    int width;

    if (instrument != NULL)
        instrument->diagS2SSetupAndGetStartStopPt_Ref(sigId,startPt, stopPt, width, bestFind);

    ds2sInfo.startPt=startPt;
    ds2sInfo.stopPt=stopPt;
    ds2sInfo.width=width;
    ds2sInfo.bestFind=bestFind;
    ds2sInfo.vernierLsb = 19.53125;

    /*
      utl_IPinML ipins(UTL_GetInternalPinML(ds2sInfo.Pins));
      for (utl_IPinMLIter tempIter (ipins.Begin()); !tempIter.End(); ++tempIter){
    int slotNum= (*tempIter).GetBoardSlot();
    int chNum  = (*tempIter).GetBoardChannel();
    if ((chNum<5)||(chNum>90))
      std::cout<< " \n  DPIN96_PR_S2S_GETSTARTSTOP_REF::Read slotNum=" <<slotNum << " chNum="<< chNum<<endl;
  }
     */

}
////////////////////////////////////////////////////////////////////////

class  DPIN96_PR_S2S_GETSTARTSTOP: public  UTL_PROPERTY_STRUCT_PINML
{
public:
     DPIN96_PR_S2S_GETSTARTSTOP() :
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_GETSTARTSTOP,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){
     }

    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT  & value);
};

void DPIN96_PR_S2S_GETSTARTSTOP::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT & value)
{
    UTL_DiagS2SInfoStruct &ds2sInfo = ( UTL_DiagS2SInfoStruct&) value;

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    double startPt, stopPt, bestFind;
    int width;

    if (instrument != NULL)
        instrument->diagS2SSetupAndGetStartStopPt(sigId,startPt, stopPt, width, bestFind);

    ds2sInfo.startPt=startPt;
    ds2sInfo.stopPt=stopPt;
    ds2sInfo.width=width;
    ds2sInfo.bestFind=bestFind;
    ds2sInfo.vernierLsb = 19.53125;

}

////////////////////////////////////////////////////////////////////////
class DPIN96_PR_S2S_SETUP_FINAL_REF: public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_SETUP_FINAL_REF() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUP_FINAL_REF,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_SETUP_FINAL_REF() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};


void DPIN96_PR_S2S_SETUP_FINAL_REF::Write(const utl_IPinML& iPins, int const & lvl )
{

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(iPins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    if (instrument != NULL) {
        // This programs Tset and Fset memory
        instrument->diagS2SSetupFinal_ref(sigId);
        // This loads the slot cal pattern into main vector memory.
        int pgid = iPins.GetPgid();
        UTL::PinML pins = UTL_GetPinMLFromPgid(pgid);
        DMD_PatternLV *dmdPatLV = DMD_PatternLVManager::Instance()->GetPatternLV(0 /*patLVId*/);
				// This loads per-pin pattern data.
        bool status = DMD_PatternLV::LoadSlotCalSlice(pins,
            DPIN96_DRIVER::Get_DD1096_32_HWType());

        DMD_PatExecMgr   *PatExecMgr = DMD_PatExecMgr::Instance();
        DMD_PatternExec  *dmdPatExec = PatExecMgr->GetPatternExec(0 /*burstId*/);
				// This loads Omni URAM.
        status = dmdPatExec->LoadSlotCalBurstSetup();
    }

}

////////////////////////////////////////////////////////////////////////

class  DPIN96_PR_S2S_SET_EDGE_START: public  UTL_PROPERTY_STRUCT_PINML
{
public:
     DPIN96_PR_S2S_SET_EDGE_START() :
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_SET_EDGE_START,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){
     }

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT  & value);
};

void DPIN96_PR_S2S_SET_EDGE_START::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value)
{
    UTL_DiagS2SSetEdgeStruct &ds2sInfo = ( UTL_DiagS2SSetEdgeStruct&) value;

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    if (instrument != NULL)
        instrument->diagS2SSetEdgeStartTime(sigId,ds2sInfo.offset,ds2sInfo.width );

}

////////////////////////////////////////////////////////////////////////
class DPIN96_PR_S2S_SETUPSTART_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_SETUPSTART_PAT() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPSTART_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_SETUPSTART_PAT() {}
    void Write(const utl_IPinML& pins, int const& startAddr);
};


void DPIN96_PR_S2S_SETUPSTART_PAT::Write(const utl_IPinML& pins, int const & startAddr )
{

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    if (instrument != NULL)
        instrument->diagS2SSetupForPatternStart(sigId, startAddr);

}
////////////////////////////////////////////////////////////////////////
class DPIN96_PR_S2S_POSTSETUPSTART_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_POSTSETUPSTART_PAT() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_POSTSETUPSTART_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_POSTSETUPSTART_PAT() {}
    void Write(const utl_IPinML& pins, int const& startAddr);
};


void DPIN96_PR_S2S_POSTSETUPSTART_PAT::Write(const utl_IPinML& pins, int const & startAddr )
{

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    if (instrument != NULL)
        instrument->diagS2SPostPatternStart();

}

////////////////////////////////////////////////////////////////////////
class DPIN96_PR_S2S_SETUPSTOP_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_SETUPSTOP_PAT() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPSTOP_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_SETUPSTOP_PAT() {}
    void Write(const utl_IPinML& pins, int const& val);
};


void DPIN96_PR_S2S_SETUPSTOP_PAT::Write(const utl_IPinML& pins, int const & val )
{

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument != NULL)
        instrument->diagS2SSetupForPatternStop();

}
////////////////////////////////////////////////////////////////////////
class DPIN96_PR_S2S_POSTSETUPSTOP_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_POSTSETUPSTOP_PAT() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_POSTSETUPSTOP_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_POSTSETUPSTOP_PAT() {}
    void Write(const utl_IPinML& pins, int const& val);
};


void DPIN96_PR_S2S_POSTSETUPSTOP_PAT::Write(const utl_IPinML& pins, int const & val )
{

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    if (instrument != NULL)
        instrument->diagS2SPostPatternStop();

}

////////////////////////////////////////////////////////////////////////

class  DPIN96_PR_S2S_SAVE_CAL: public  UTL_PROPERTY_STRUCT_PINML
{
public:
     DPIN96_PR_S2S_SAVE_CAL() :
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_SAVE_CAL,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){
     }

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT  & value);
};

void DPIN96_PR_S2S_SAVE_CAL::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value)
{
    UTL_DiagS2SSaveCalInfoStruct &ds2sSaveCalInfo = (UTL_DiagS2SSaveCalInfoStruct &) value;

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    float valOffset = float (ds2sSaveCalInfo.offset);
    float calTemperatures[4];
    if (instrument != NULL)
        instrument->diagS2SSaveCal(sigId, valOffset, calTemperatures);

    static UTL_PROPERTY_MANAGER* propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
    if(propMgr->GetSimulation()){ // simulation value
        for (int sensor = 1 ; sensor < 4 ; sensor++)
            calTemperatures[sensor]=45;
    }

    utl_IPinMLIter piter ( pins.Begin());
    int slot = (*piter).GetBoardSlot();
    char buf[100];
    for (int sensor = 1 ; sensor < 4 ; sensor++) { //start from second sensor, see above comment
        sprintf(buf, "Temperature sensor %1d", sensor);
        DCV::GenericDlog::DLog(500+1, buf, calTemperatures[sensor],
                               5, 85, U_deg_C, "", slot, 0);
    }

}

////////////////////////////////////////////////////////////////////////

class DPIN96_PR_S2S_CLEANUP: public UTL_PROPERTY_INT_PINML
{
	public:
     DPIN96_PR_S2S_CLEANUP() :
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_CLEANUP,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_S2S_CLEANUP() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};


void DPIN96_PR_S2S_CLEANUP::Write(const utl_IPinML& pins, int const & initlvl )
{

    CSCInstrumentType *instrument = DPIN96_DRIVER::GetInstrumentPtr();
    DMDsignalID sigId(UTL_DMDGetSignalID(pins, DPIN96_DRIVER::Get_DD1096_32_HWType()));

    if (instrument != NULL)
        instrument->diagS2SCleanUp(sigId);
}

////////////////////////////////////////////////////////////////////////

void DPIN96_DRIVER::InitializeDiagS2S()
{
  if ( UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType ( GetGenericName ( ) ) == UTL_DRIVER_TYPE_GENERIC_DIAG ) {
    RegisterProperty (new DPIN96_PR_S2S_INIT());
    RegisterProperty (new DPIN96_PR_S2S_SETUPFORTEST());
    RegisterProperty (new DPIN96_PR_S2S_LOAD_PATTERN());
    RegisterProperty (new DPIN96_PR_S2S_CHECKCAL());
    RegisterProperty (new DPIN96_PR_S2S_GETSTARTSTOP_REF());
    RegisterProperty (new DPIN96_PR_S2S_GETSTARTSTOP());
    RegisterProperty (new DPIN96_PR_S2S_SETUP_FINAL_REF());
    RegisterProperty (new DPIN96_PR_S2S_SET_EDGE_START());
    RegisterProperty (new DPIN96_PR_S2S_SETUPSTART_PAT());
    RegisterProperty (new DPIN96_PR_S2S_POSTSETUPSTART_PAT());
    RegisterProperty (new DPIN96_PR_S2S_SETUPSTOP_PAT());
    RegisterProperty (new DPIN96_PR_S2S_POSTSETUPSTOP_PAT());
    RegisterProperty (new DPIN96_PR_S2S_SAVE_CAL());
    RegisterProperty (new DPIN96_PR_S2S_CLEANUP());
  }
}

