// //-----------------------------------------------------------------------------
// // matrixDctmLib.cpp
// //-----------------------------------------------------------------------------
// // This unit tests all the functionality of the dctm Matrix driver.
// //-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "XDB/Phoenix/derived/registers/DCTM.h"
#include "dev/UnisonDriver.h"

using namespace LTXC;

void Breakpoint (const char* BPName, const char *udata = "")
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        if ((udata != 0) && (udata[0] != 0)) {
			UserStr += " - ";
			UserStr += udata;
		}
        RunTime.Breakpoint(BPName, UserStr);
    }
}

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    bool isVerbose = false; // for debug verbose mode
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

	bool findSubStr(const char *s1, const char *s2) {
		char c, match(*s2++);
		while ((c = *s1++) && (c != match));
		if (c != 0)
			while ((c = *s1++) && (match = *s2++) && (match == c));			
		return (match == 0) && (c != 0);
	}

	const std::string &findMtxRlyName(const Core::Resource &rsrc) {
		std::vector<const Core::ResourceId*> rIds;
		Core::ResourceManager::Reference().findIntersectingResources(rsrc, rIds);
		for(int i(0); i< rIds.size(); ++i)
			if (findSubStr(rIds[i]->getName().c_str(), ".MtxHw_C"))
				return rIds[i]->getName();
		return rsrc.getName();
	}

	std::string itos(int x) {
		std::stringstream s;
		s<<x;
		return s.str();
	}

	void printMtxSetting(Core::HWContext &hwc, const PinML &pins, const char *what) {
		utl_IPinML ipins(UTL_GetInternalPinML(pins));
		const Core::Resource &ipinRsrc(ipins.GetFilteredTesterBusResource());
		std::cout<<"\nMtxSetup for: "<<what<<" : "<<ipinRsrc<<" activeSites= "<<ActiveSites<<std::endl;
		Core::Register &reg(hwc.getRegister());
		for(Core::SlotRsrcIter sItr(ipinRsrc); !sItr.atEnd(); ++sItr) {
			Core::RegisterBus *rbus(sItr.getInstrument().getBus().findRegisterBus("MatrixBus"));
			if (!rbus) {
				std::cout<<" No Matrix for slot:"<<sItr.getSlotId()<<std::endl;
				continue;
			}
			Core::SitelessHwResource mtxRsrcs(rbus->getRsrcId());
			unsigned int aval(0);
			for(Core::RsrcItemIter rItr(mtxRsrcs); !rItr.atEnd(); ++rItr) {
				reg.setResource(*rItr);
				unsigned int rval(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY));
				aval |= rval;
				if (rval != 0)
					std::cout<<" "<<findMtxRlyName(*rItr)<<" Rid["<<rItr.getIterId()<<":"
							 <<rItr.getIterId()-rItr.getRegisterBus().getBaseRsrc()<<"]  RLY="<<std::hex<<rval<<std::dec<<std::endl;
			}
			if (aval == 0)
				std::cout<<" No Matrix programming for slot:"<<sItr.getSlotId()<<" MtxRsrcs:"<<mtxRsrcs<<std::endl;
		}
		std::cout<<std::endl;
    }

	void printGdtRelayState(const PinML &pins, const char *what, const UTL::MatrixGDTRelayID2D &rlyState) {
		utl_IPinML ipins(UTL_GetInternalPinML(pins));
		std::cout<<"\nDCTM Matrix "<<what<<" : "<<ipins.GetFilteredTesterBusResource()<<std::endl;
		for(utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
			std::string cstate;
			const char *sep("=");
			for (int i(0); i<MATRIX_GDT_RELAY_ID_MAX; ++i) {
				int val(rlyState[piter->GetSite()][piter->GetPinIndex()][i]);
				if(val != MATRIX_GDT_RELAY_ID_NONE) {
					switch(val) {
					case MATRIX_GDT_RELAY_ID_A_DZ: cstate += sep; cstate += "DZA"; break;
					case MATRIX_GDT_RELAY_ID_B_DZ: cstate += sep; cstate += "DZB"; break;
					case MATRIX_GDT_RELAY_ID_C_DZ: cstate += sep; cstate += "DZC"; break;
					case MATRIX_GDT_RELAY_ID_D_DZ: cstate += sep; cstate += "DZD"; break;

					case MATRIX_GDT_RELAY_ID_A_HF:    cstate += sep; cstate += "HFA";  break;
					case MATRIX_GDT_RELAY_ID_B_HF:    cstate += sep; cstate += "HFB";  break;
					case MATRIX_GDT_RELAY_ID_C_HF:    cstate += sep; cstate += "HFC";  break;
					case MATRIX_GDT_RELAY_ID_D_HF:    cstate += sep; cstate += "HFD";  break;
					case MATRIX_GDT_RELAY_ID_ALTA_HF: cstate += sep; cstate += "HFaA"; break;
					case MATRIX_GDT_RELAY_ID_ALTB_HF: cstate += sep; cstate += "HFaB"; break;
					case MATRIX_GDT_RELAY_ID_X_HF:    cstate += sep; cstate += "HFX";  break;
					case MATRIX_GDT_RELAY_ID_Y_HF:    cstate += sep; cstate += "HFY";  break;

					case MATRIX_GDT_RELAY_ID_A_LF:    cstate += sep; cstate += "LFA";  break;
					case MATRIX_GDT_RELAY_ID_B_LF:    cstate += sep; cstate += "LFB";  break;
					case MATRIX_GDT_RELAY_ID_C_LF:    cstate += sep; cstate += "LFC";  break;
					case MATRIX_GDT_RELAY_ID_D_LF:    cstate += sep; cstate += "LFD";  break;
					case MATRIX_GDT_RELAY_ID_ALTA_LF: cstate += sep; cstate += "LFaA"; break;
					case MATRIX_GDT_RELAY_ID_ALTB_LF: cstate += sep; cstate += "LFaB"; break;
					case MATRIX_GDT_RELAY_ID_X_LF:    cstate += sep; cstate += "LFX";  break;
					case MATRIX_GDT_RELAY_ID_Y_LF:    cstate += sep; cstate += "LFY";  break;

					case MATRIX_GDT_RELAY_ID_A_HS:    cstate += sep; cstate += "HSA";  break;
					case MATRIX_GDT_RELAY_ID_B_HS:    cstate += sep; cstate += "HSB";  break;
					case MATRIX_GDT_RELAY_ID_C_HS:    cstate += sep; cstate += "HSC";  break;
					case MATRIX_GDT_RELAY_ID_D_HS:    cstate += sep; cstate += "HSD";  break;
					case MATRIX_GDT_RELAY_ID_ALTA_HS: cstate += sep; cstate += "HSaA"; break;
					case MATRIX_GDT_RELAY_ID_ALTB_HS: cstate += sep; cstate += "HSaB"; break;
					case MATRIX_GDT_RELAY_ID_X_HS:    cstate += sep; cstate += "HSX";  break;
					case MATRIX_GDT_RELAY_ID_Y_HS:    cstate += sep; cstate += "HSY";  break;

					case MATRIX_GDT_RELAY_ID_A_LS:    cstate += sep; cstate += "LSA";  break;
					case MATRIX_GDT_RELAY_ID_B_LS:    cstate += sep; cstate += "LSB";  break;
					case MATRIX_GDT_RELAY_ID_C_LS:    cstate += sep; cstate += "LSC";  break;
					case MATRIX_GDT_RELAY_ID_D_LS:    cstate += sep; cstate += "LSD";  break;
					case MATRIX_GDT_RELAY_ID_ALTA_LS: cstate += sep; cstate += "LSaA"; break;
					case MATRIX_GDT_RELAY_ID_ALTB_LS: cstate += sep; cstate += "LSaB"; break;
					case MATRIX_GDT_RELAY_ID_X_LS:    cstate += sep; cstate += "LSX";  break;
					case MATRIX_GDT_RELAY_ID_Y_LS:    cstate += sep; cstate += "LSY";  break;
					default: cstate += sep; cstate += ("["+itos(i)+"]UVal("+itos(val)+")"); break;
					}
					sep = ",";
				}
			}
			if (!cstate.empty())
				std::cout<<piter->GetTesterBusResourceItem().getName()<<cstate<<std::endl;
		}
	}
}

// Test the default status values
TEST( Defaults )
{
//    if (!isSim())
//    	return;

	std::cout << "********* Test Defaults" << std::endl;

} // TEST(Defaults)

// Test the Constraints routines
TEST(Constraints)
{
	printf ("********* Constraints \n");

 	PinML pins("alldctmpins");

}	// TEST(Constraints)

TEST( Leaf_DCSource_Connection )
{
	PinML pins("pinDS1+pinDS2");
	PinML otherPins("pinDS11+pinDS22+pinDM11+pinAS22+pinAS2+pinAM33+pinAM44");
	PinML allPins(pins+otherPins);
	std::cout << "********* Test Leaf Connection" << std::endl;

 	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
 	//printMtxSetting(hwc, allPins, "Init setup");

	ConnectStateM1D stateM1D;
    ConnectStateM stateM;

	UTL_PROPERTY_MANAGER *mtxPM(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("matrix"));
    typedef EnumS1D<MATRIX_GDT_RELAY_ID> MatrixGDTRelayIdS1D;
	MATRIX_CONNECT_MODE cMode(MATRIX_MODE_FORCE_ONLY);
    UTL::MatrixGDTRelayID2D mtxRelayStateM2D(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
	UTL::UTL_MATRIX_RELAY_STATE_STRUCT relaysClosed(mtxRelayStateM2D, cMode);
	{
		UTL::MatrixGDTRelayID2D mtxRelaysSupp(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT relaysSupported(mtxRelaysSupp, cMode);
		mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYOPEN, allPins, relaysSupported);

		MatrixGDTRelayIdS1D expVal(UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		expVal[MATRIX_GDT_RELAY_ID_A_DZ   -1] = MATRIX_GDT_RELAY_ID_A_DZ;
		expVal[MATRIX_GDT_RELAY_ID_B_DZ   -1] = MATRIX_GDT_RELAY_ID_B_DZ;
		expVal[MATRIX_GDT_RELAY_ID_C_DZ   -1] = MATRIX_GDT_RELAY_ID_C_DZ;
		expVal[MATRIX_GDT_RELAY_ID_D_DZ   -1] = MATRIX_GDT_RELAY_ID_D_DZ;
		expVal[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
		expVal[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
		expVal[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
		expVal[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
		expVal[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
		expVal[MATRIX_GDT_RELAY_ID_A_LF   -1] = MATRIX_GDT_RELAY_ID_A_LF;
		expVal[MATRIX_GDT_RELAY_ID_B_LF   -1] = MATRIX_GDT_RELAY_ID_B_LF;
		expVal[MATRIX_GDT_RELAY_ID_C_LF   -1] = MATRIX_GDT_RELAY_ID_C_LF;
		expVal[MATRIX_GDT_RELAY_ID_D_LF   -1] = MATRIX_GDT_RELAY_ID_D_LF;
		expVal[MATRIX_GDT_RELAY_ID_ALTA_LF-1] = MATRIX_GDT_RELAY_ID_ALTA_LF;
		expVal[MATRIX_GDT_RELAY_ID_A_MH   -1] = MATRIX_GDT_RELAY_ID_A_MH;
		expVal[MATRIX_GDT_RELAY_ID_B_MH   -1] = MATRIX_GDT_RELAY_ID_B_MH;
		expVal[MATRIX_GDT_RELAY_ID_C_MH   -1] = MATRIX_GDT_RELAY_ID_C_MH;
		expVal[MATRIX_GDT_RELAY_ID_D_MH   -1] = MATRIX_GDT_RELAY_ID_D_MH;
		expVal[MATRIX_GDT_RELAY_ID_ALTA_MH-1] = MATRIX_GDT_RELAY_ID_ALTA_MH;
		expVal[MATRIX_GDT_RELAY_ID_A_ML   -1] = MATRIX_GDT_RELAY_ID_A_ML;
		expVal[MATRIX_GDT_RELAY_ID_B_ML   -1] = MATRIX_GDT_RELAY_ID_B_ML;
		expVal[MATRIX_GDT_RELAY_ID_C_ML   -1] = MATRIX_GDT_RELAY_ID_C_ML;
		expVal[MATRIX_GDT_RELAY_ID_D_ML   -1] = MATRIX_GDT_RELAY_ID_D_ML;
		expVal[MATRIX_GDT_RELAY_ID_ALTA_ML-1] = MATRIX_GDT_RELAY_ID_ALTA_ML;
		MatrixGDTRelayIdS1D expAms(expVal);
		expAms[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
		expAms[MATRIX_GDT_RELAY_ID_X_HF   -1] = MATRIX_GDT_RELAY_ID_X_HF;
		expAms[MATRIX_GDT_RELAY_ID_ALTB_LF-1] = MATRIX_GDT_RELAY_ID_ALTB_LF;
		expAms[MATRIX_GDT_RELAY_ID_X_LF   -1] = MATRIX_GDT_RELAY_ID_X_LF;
		expAms[MATRIX_GDT_RELAY_ID_ALTB_MH-1] = MATRIX_GDT_RELAY_ID_ALTB_MH;
		expAms[MATRIX_GDT_RELAY_ID_X_MH   -1] = MATRIX_GDT_RELAY_ID_X_MH;
		expAms[MATRIX_GDT_RELAY_ID_ALTB_ML-1] = MATRIX_GDT_RELAY_ID_ALTB_ML;
		expAms[MATRIX_GDT_RELAY_ID_X_ML   -1] = MATRIX_GDT_RELAY_ID_X_ML;
		MatrixGDTRelayIdS1D expDsr(expVal);
		expDsr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
		expDsr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
		expDsr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
		expDsr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
		expDsr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
		expDsr[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
		expDsr[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
		expDsr[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
		expDsr[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
		expDsr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;

		UTL::MatrixGDTRelayID2D expSupport(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX);
		utl_IPinML ipins(UTL_GetInternalPinML(allPins));
		for(utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) 
			if (findSubStr(piter->GetPinName(),"pinDS"))
				expSupport[piter->GetSite()][piter->GetPinIndex()] = expDsr;
			else if (findSubStr(piter->GetPinName(),"pinAM"))
				expSupport[piter->GetSite()][piter->GetPinIndex()] = expAms;
			else 
				expSupport[piter->GetSite()][piter->GetPinIndex()] = expVal;

		CHECK_EQUAL(expSupport, relaysSupported.RelaysId);
		//printGdtRelayState(allPins, "Relays Supported", relaysSupported.RelaysId);
		//printGdtRelayState(allPins, "Relays Expected",  expSupport);
	}

	MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
    CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, relaysClosed.RelaysId);
	//printGdtRelayState(allPins, "Relays Closed after init", relaysClosed.RelaysId);
	//printMtxSetting(hwc, allPins, "Init setup");

    // Leaf method
    MATRIX.Connect(pins);  // Leaf close method
    stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM = MATRIX.GetConnectState(pins[0]);
    CHECK_EQUAL(CONNECT_ON, stateM);

    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM = MATRIX.GetConnectState(pins[0], MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM);

	//printMtxSetting(hwc, allPins, "Leaf tracking closed");

    stateM1D = MATRIX.GetConnectState(otherPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(otherPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
 
    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    // Connect Sense only - Leaf method
    MATRIX.Connect(pins, MATRIX_MODE_SENSE_ONLY);  // Leaf close method
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Force should be open
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);  // Sense should be closed

	Breakpoint("LeafDCSource", "Point1" );

    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Force should be open
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Sense should be open

    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
    CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, relaysClosed.RelaysId);

    // Connect Force only - Leaf method
    MATRIX.Connect(pins, MATRIX_MODE_FORCE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);  // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D); // Sense should be open

    // Connect both - Leaf method
    MATRIX.Connect(pins, MATRIX_MODE_TRACKING);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D); // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D); // Sense should be closed

    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
	//printGdtRelayState(allPins, "Relays Closed after pinConnect", relaysClosed.RelaysId);
	Breakpoint("LeafDCSource", "Point2" );

	{
		PinML pinA("pinDS2");
		UTL::MatrixGDTRelayID2D mtxOpen(pinA.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxOpen[SITE_1][0][MATRIX_GDT_RELAY_ID_B_HS -1] = MATRIX_GDT_RELAY_ID_B_HS;
		mtxOpen[SITE_2][0][MATRIX_GDT_RELAY_ID_D_HF -1] = MATRIX_GDT_RELAY_ID_D_HF;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rOpen(mtxOpen, cMode);

		PinML pinB("pinDS11");
		MATRIX_CONNECT_MODE tMode(MATRIX_MODE_TRACKING);
		UTL::MatrixGDTRelayID2D mtxCloseT(pinB.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxCloseT[SITE_1][0][MATRIX_GDT_RELAY_ID_C_LS -1] = MATRIX_GDT_RELAY_ID_C_LS;
		mtxCloseT[SITE_2][0][MATRIX_GDT_RELAY_ID_B_HF -1] = MATRIX_GDT_RELAY_ID_B_HF;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseT(mtxCloseT, tMode);

		PinML pinC("pinAS22");
		UTL::MatrixGDTRelayID2D mtxCloseI(pinC.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxCloseI[SITE_1][0][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF;
		mtxCloseI[SITE_2][0][MATRIX_GDT_RELAY_ID_B_LF -1] = MATRIX_GDT_RELAY_ID_B_LF;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseI(mtxCloseI, cMode);

		PinML pinD("pinDM11");
		UTL::MatrixGDTRelayID2D mtxCloseD(pinD.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxCloseD[SITE_1][0][MATRIX_GDT_RELAY_ID_C_ML -1] = MATRIX_GDT_RELAY_ID_C_ML;
		mtxCloseD[SITE_2][0][MATRIX_GDT_RELAY_ID_B_MH -1] = MATRIX_GDT_RELAY_ID_B_MH;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseD(mtxCloseD, tMode);

		PinML pinE("pinAM33");
		UTL::MatrixGDTRelayID2D mtxOpenE(pinE.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxOpenE[SITE_1][0][MATRIX_GDT_RELAY_ID_C_ML -1] = MATRIX_GDT_RELAY_ID_C_ML;
		mtxOpenE[SITE_2][0][MATRIX_GDT_RELAY_ID_B_MH -1] = MATRIX_GDT_RELAY_ID_B_MH;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rOpenE(mtxOpenE, tMode);

		// Apply new relay states.
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pinB, rCloseT);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pinC, rCloseI);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pinA, rOpen);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pinD, rCloseD);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pinE, rOpenE);

		UTL::MatrixGDTRelayID2D mtxState2(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterA(mtxState2, cMode);
		mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfterA);

		UTL::MatrixGDTRelayID2D expState(relaysClosed.RelaysId);
		expState[SITE_1][1][MATRIX_GDT_RELAY_ID_B_HS -1] = MATRIX_GDT_RELAY_ID_NONE; // Site1-PinDS2  HS opened
		expState[SITE_2][1][MATRIX_GDT_RELAY_ID_D_HF -1] = MATRIX_GDT_RELAY_ID_NONE; // Site2-PinDS2  HF opened
		expState[SITE_1][0][MATRIX_GDT_RELAY_ID_C_LS -1] = MATRIX_GDT_RELAY_ID_C_LS; // Site1-PinDS11 LS closed (no tracking)
		expState[SITE_2][0][MATRIX_GDT_RELAY_ID_B_HF -1] = MATRIX_GDT_RELAY_ID_B_HF; // Site2-PinDS11 HF closed (tracking sense)
		expState[SITE_2][0][MATRIX_GDT_RELAY_ID_B_HS -1] = MATRIX_GDT_RELAY_ID_B_HS;
		expState[SITE_1][5][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF; // Site1-PinAS22 HF closed
		expState[SITE_2][5][MATRIX_GDT_RELAY_ID_B_LF -1] = MATRIX_GDT_RELAY_ID_B_LF; // Site2-PinAS22 LF closed
		expState[SITE_1][4][MATRIX_GDT_RELAY_ID_C_ML -1] = MATRIX_GDT_RELAY_ID_C_ML; // Site1-PinDM11 ML closed
		expState[SITE_2][4][MATRIX_GDT_RELAY_ID_B_MH -1] = MATRIX_GDT_RELAY_ID_B_MH; // Site2-PinDM11 MH closed
		expState[SITE_1][7][MATRIX_GDT_RELAY_ID_C_ML -1] = MATRIX_GDT_RELAY_ID_NONE; // Site1-PinAM33 ML open
		expState[SITE_2][7][MATRIX_GDT_RELAY_ID_B_MH -1] = MATRIX_GDT_RELAY_ID_NONE; // Site2-PinAM33 MH open

		expState[SITE_1][2] = expState[SITE_1][0]; // pinDS1 / DS11 on same instr Channel, different ports.
		expState[SITE_2][2] = expState[SITE_2][0];
		expState[SITE_1][3] = expState[SITE_1][1]; // pinDS2 / DS22 on same instr Channel, different ports.
		expState[SITE_2][3] = expState[SITE_2][1]; 
		expState[SITE_1][6] = expState[SITE_1][5]; // pinAS2 / AS22 on same instr Channel, different ports.
		expState[SITE_2][6] = expState[SITE_2][5];
		CHECK_EQUAL(expState, rlyAfterA.RelaysId);
		printGdtRelayState(allPins, "Relays After GDT update", rlyAfterA.RelaysId);
		//printGdtRelayState(allPins, "ExpState",                expState);

		Breakpoint("LeafDCSource", "Point3 after RelayClose addition" );

		// Restore pins to original state.  
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pinB, rCloseT); 
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pinC, rCloseI);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pinA, rOpen);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pinD, rCloseD);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pinE, rOpenE);

		UTL::MatrixGDTRelayID2D mtxState3(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterB(mtxState3, cMode);
		mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfterB);
		CHECK_EQUAL(relaysClosed.RelaysId, rlyAfterB.RelaysId);
		//printGdtRelayState(allPins, "Relays After GDT cleanup", rlyAfterB.RelaysId);
	}

	// Disconnect force only
    MATRIX.Disconnect(pins, false, MATRIX_MODE_FORCE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Force should be open
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);   // Sense should be closed

    // Connect both - Leaf method
    MATRIX.Connect(pins, MATRIX_MODE_TRACKING);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D); // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D); // Sense should be closed

	// Disconnect sense only
    MATRIX.Disconnect(pins, false, MATRIX_MODE_SENSE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);   // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Sense should be open

	Breakpoint("LeafDCSource", "Point4" );

	// Disconnect both. 
    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Force should be open
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Sense should be open

    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
    CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, relaysClosed.RelaysId);
}

TEST( Leaf_2_Connection )
{
    PinML pins("pinDM1+pinAS2+pinAM33");
    PinML otherPins("pinDM11+pinAS22+pinAM44");
    PinML allPins(pins+otherPins);
	std::cout << "********* Test Leaf 2 Connection" << std::endl;

    MATRIX.Disconnect(allPins, true); // clean all

    ConnectStateM1D stateM1D;

    // Leaf method
    MATRIX.Connect(pins);  // Leaf close method
    stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY); // Check that non-sense pins default to single value
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_LOSENSE_ONLY);  // Check that LoSense does not show connection.
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    stateM1D = MATRIX.GetConnectState(otherPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
 
    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY); // Check that non-sense pins default to single value
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_LOSENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
}

TEST( Pair_DCSource_Connection )
{
    PinML pins("pinDS1+pinDS2");
    PinML matrixPins("pinDS11+pinDS22");
	PinML allPins(pins+matrixPins);
	std::cout << "********* Test DCSource Connection" << std::endl;

	UTL_PROPERTY_MANAGER *mtxPM(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("matrix"));
	MATRIX_CONNECT_MODE cMode(MATRIX_MODE_FORCE_ONLY);
	UTL::MatrixGDTRelayID2D rlyState(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
	UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfter(rlyState, cMode);

    ConnectStateM1D stateM1D;

    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfter);
    CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, rlyAfter.RelaysId);

    // Path method
    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
	mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfter);
	//printGdtRelayState(allPins, "Relays After pair connect", rlyAfter.RelaysId);

    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    stateM1D = MATRIX.GetConnectState(allPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(allPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    PinML pin1("pinDS1");
    PinML pin2("pinDS2");
    PinML pin11("pinDS11");
    PinML pin22("pinDS22");
    PinML xPins(matrixPins + pin2);
	MATRIX.Disconnect(pin1, false);

	mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfter);
	//printGdtRelayState(allPins, "Relays After pair connect/ pinDS1 disconnect", rlyAfter.RelaysId);
	Breakpoint("PairDCSource", "Point1" );

    stateM1D = MATRIX.GetConnectState(pin1, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1, pin11, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin2, pin22, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1, pin11, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin2, pin22, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    // Path connect 
    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

	// Only open the force side of PinDS1.
	MATRIX.Disconnect(pin1, false, MATRIX_MODE_FORCE_ONLY);
    stateM1D = MATRIX.GetConnectState(pin1, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(allPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1, pin11, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin2, pin22, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

	Breakpoint("PairDCSource", "Point2" );

    // Path connect 
    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

	// Only open the sense side of PinDS1.
	MATRIX.Disconnect(pin1, false, MATRIX_MODE_SENSE_ONLY);
    stateM1D = MATRIX.GetConnectState(allPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1, pin11, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin2, pin22, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    MATRIX.Disconnect(allPins, true); // clean all

    MATRIX.Connect(pins, matrixPins, true, MATRIX_MODE_FORCE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Disconnect(allPins, true); // clean all

    MATRIX.Connect(pins, matrixPins, true, MATRIX_MODE_SENSE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

}  // TEST( Connection )


TEST( Pair_2_Connection )
{
    PinML pins("pinDM1+pinAS2");
    PinML matrixPins("pinDM11+pinAS22");
    PinML ovPinA("pinAM33");
    PinML ovPinB("pinAM44");
	PinML allPins(pins+matrixPins+ovPinA+ovPinB);
	std::cout << "********* Test Pair 2 Connection" << std::endl;

    MATRIX.Disconnect(allPins, true); // clean all

    ConnectStateM1D stateM1D;
    ConnectStateM stateM;

    // Path method
    MATRIX.Connect(pins, matrixPins, true);
    MATRIX.Connect(pins, matrixPins, false);

    MATRIX.Connect(ovPinA, ovPinB, true);
    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM = MATRIX.GetConnectState(pins[0], matrixPins[0]);
    CHECK_EQUAL(CONNECT_ON, stateM);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

}	// TEST( Connection )

TEST( Test_RsrcItem_PinQuery)
{
    const Core::InstrumentInfo &instrInfo(Core::Resource("pinDS11.site1").getFirstResourceItem().getInstrInfo());
    Core::Resource instrGrp(instrInfo.getManagedResources());
    std::cout<<"Matrix Connect stateScan: "<<instrInfo<<std::endl;
    for(Core::RsrcItemIter rItr(instrGrp); !rItr.atEnd(); ++rItr) {
        const utl_PinSRec &psrec(utl_PinSRec::Lookup(rItr.getResourceItem()));
        const UTL::PinM &pinM(UTL_GetPinMFromPgid(psrec.GetPgid()));

        ConnectStateM stateM = MATRIX.GetConnectState(pinM);
        
        std::cout<<"  "<<(stateM == CONNECT_ON ? " ON" : "OFF")
                 <<" :: "<<std::left<<std::setw(20)<<pinM.GetName()<<std::right
                 <<" / "<<rItr.getResourceItem()<<std::endl;
    }
}	// TEST( Test_RsrcItem_PinQuery )

TEST( Test_DCTM_DSP_Connect)
{
 	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    PinML pins("pinDS1+pinDS2");
    PinML matrixPins("pinDS11+pinDS22");
    PinML otherPins("pinDM11+pinAS22+pinAM33+pinAM44+pinDM1+pinAS2");
		PinML otherACPins("pinAS22+pinAM33+pinAM44+pinAS2");
		PinML otherDCPins("pinDM11+pinDM1");
	PinML allPins(pins+matrixPins+otherPins);
	PinML allACPins(otherACPins);
	PinML allDCPins(pins+matrixPins+otherDCPins);

	Sites allSites = ActiveSites;
	allSites += UTL::SITE_1;
	allSites += UTL::SITE_2;
	allSites += UTL::SITE_3;
	allSites += UTL::SITE_4;

	std::cout << "********* Test DCSource Connection:  Sites-" << ActiveSites << std::endl;

    ConnectStateM1D stateM1D;

    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);


	DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
	printMtxSetting(hwc, pins, "DSP Diff remote: All sites");

	DSP.Disconnect(allACPins, DSP_TO_DUT);
	DSP.Disconnect(allDCPins, DSP_TO_DUT);
    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, pins, "All open: All Sites");

	Sites actSites = ActiveSites;
	actSites -= UTL::SITE_2;  // Disable site2
	RunTime.SetActiveSites(actSites);
	DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
	printMtxSetting(hwc, pins, "DSP Diff remote: Sites-2");

	DSP.Disconnect(allACPins, DSP_TO_DUT);
	DSP.Disconnect(allDCPins, DSP_TO_DUT);
    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, pins, "All open: Sites-2");

	actSites -= UTL::SITE_3;  // Disable site3
	actSites += UTL::SITE_2;  // Renable site2
	RunTime.SetActiveSites(actSites);
	DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
	printMtxSetting(hwc, pins, "DSP Diff remote: Sites-3");

	DSP.Disconnect(allACPins, DSP_TO_DUT);
	DSP.Disconnect(allDCPins, DSP_TO_DUT);
    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, pins, "All open: Sites-3");

	actSites -= UTL::SITE_1;  // Disable site1
	RunTime.SetActiveSites(actSites);
	DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE);
	printMtxSetting(hwc, pins, "DSP Diff remote: Sites-1&3");
	
	RunTime.SetActiveSites(allSites);
	DSP.Disconnect(allACPins, DSP_TO_DUT);
	DSP.Disconnect(allDCPins, DSP_TO_DUT);
    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, pins, "All open: Sites-1&3");
}
