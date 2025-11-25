//-----------------------------------------------------------------------------
// tmuQfviLib.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the qfvi driver.
//-----------------------------------------------------------------------------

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
#include "XDB/Phoenix/derived/registers/QFVI.h"

#include "QFVIGlobals.h"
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
		std::cout<<"\nMtxSetup for: "<<what<<" : "<<ipinRsrc<<std::endl;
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
				unsigned int rval(reg.read(PHX_QFVI::SPIBUS::SMTX::RLY));
				aval |= rval;
				if (rval != 0)
					std::cout<<" "<<findMtxRlyName(*rItr)<<"  RLY="<<std::hex<<rval<<std::dec<<std::endl;
			}
			if (aval == 0)
				std::cout<<" No Matrix programming for slot:"<<sItr.getSlotId()<<std::endl;

		}
		std::cout<<std::endl;
    }

	void printGdtRelayState(const PinML &pins, const char *what, const UTL::MatrixGDTRelayID2D &rlyState) {
		utl_IPinML ipins(UTL_GetInternalPinML(pins));
		std::cout<<"\nQFVI Matrix "<<what<<" : "<<ipins.GetFilteredTesterBusResource()<<std::endl;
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

    std::cout << "********* Test Defaults :: " << std::endl;

} // TEST(Defaults)

// Test the Constraints routines
TEST(Constraints)
{
	printf ("********* Constraints \n");

	PinML pins("qfviPins");

}	// TEST(Constraints)

TEST( Leaf_Connection )
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    PinML pins("pin1H+pin1L+pin2");
    PinML otherPins("pin3+pin4+alt1H+alt1L+alt2+alt3+alt4");
    PinML allPins(pins+otherPins);
    cout << "********* Test Leaf Connection" << endl;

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
		expVal[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
		expVal[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
		expVal[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
		expVal[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
		expVal[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
		expVal[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
		expVal[MATRIX_GDT_RELAY_ID_A_LF   -1] = MATRIX_GDT_RELAY_ID_A_LF;
		expVal[MATRIX_GDT_RELAY_ID_B_LF   -1] = MATRIX_GDT_RELAY_ID_B_LF;
		expVal[MATRIX_GDT_RELAY_ID_C_LF   -1] = MATRIX_GDT_RELAY_ID_C_LF;
		expVal[MATRIX_GDT_RELAY_ID_D_LF   -1] = MATRIX_GDT_RELAY_ID_D_LF;
		expVal[MATRIX_GDT_RELAY_ID_ALTA_LF-1] = MATRIX_GDT_RELAY_ID_ALTA_LF;
		expVal[MATRIX_GDT_RELAY_ID_ALTB_LF-1] = MATRIX_GDT_RELAY_ID_ALTB_LF;
		expVal[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
		expVal[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
		expVal[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
		expVal[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
		expVal[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
		expVal[MATRIX_GDT_RELAY_ID_ALTB_HS-1] = MATRIX_GDT_RELAY_ID_ALTB_HS;
		expVal[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
		expVal[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
		expVal[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
		expVal[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
		expVal[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;
		expVal[MATRIX_GDT_RELAY_ID_ALTB_LS-1] = MATRIX_GDT_RELAY_ID_ALTB_LS;
		UTL::MatrixGDTRelayID2D expSupport(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX);
		utl_IPinML ipins(UTL_GetInternalPinML(allPins));
		for(utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter)
			expSupport[piter->GetSite()][piter->GetPinIndex()] = expVal;

		CHECK_EQUAL(expSupport, relaysSupported.RelaysId);
		//printGdtRelayState(allPins, "Relays Supported", relaysSupported.RelaysId);
		//printGdtRelayState(allPins, "Relays Expected",  expSupport);
	}

    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
    CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, mtxRelayStateM2D);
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
    
    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
	//printGdtRelayState(allPins, "Relays Closed after pinConnect", relaysClosed.RelaysId);

	Breakpoint("LeafConnect", "Step1: pin1&2 connected with tracking");

	{
		PinML pin2("pin2");
		UTL::MatrixGDTRelayID2D mtxOpen(pin2.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxOpen[SITE_1][0][MATRIX_GDT_RELAY_ID_C_HS -1] = MATRIX_GDT_RELAY_ID_C_HS;
		mtxOpen[SITE_2][0][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_A_HF;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rOpen(mtxOpen, cMode);

		PinML pin3("pin3");
		MATRIX_CONNECT_MODE tMode(MATRIX_MODE_TRACKING);
		UTL::MatrixGDTRelayID2D mtxCloseT(pin3.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxCloseT[SITE_1][0][MATRIX_GDT_RELAY_ID_C_LS -1] = MATRIX_GDT_RELAY_ID_C_LS;
		mtxCloseT[SITE_2][0][MATRIX_GDT_RELAY_ID_B_HF -1] = MATRIX_GDT_RELAY_ID_B_HF;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseT(mtxCloseT, tMode);

		PinML pin4("pin4");
		UTL::MatrixGDTRelayID2D mtxCloseI(pin4.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxCloseI[SITE_1][0][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF;
		mtxCloseI[SITE_2][0][MATRIX_GDT_RELAY_ID_ALTB_LS -1] = MATRIX_GDT_RELAY_ID_ALTB_LS;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseI(mtxCloseI, cMode);

		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin3, rCloseT);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin4, rCloseI);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin2, rOpen);

		UTL::MatrixGDTRelayID2D mtxState2(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterA(mtxState2, cMode);
		mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfterA);

		UTL::MatrixGDTRelayID2D expState(relaysClosed.RelaysId);
		expState[SITE_1][2][MATRIX_GDT_RELAY_ID_C_HS -1] = MATRIX_GDT_RELAY_ID_NONE; // Site1-Pin2 HS opened
		expState[SITE_2][2][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_NONE; // Site2-Pin2 HF opened
		expState[SITE_1][3][MATRIX_GDT_RELAY_ID_C_LS -1] = MATRIX_GDT_RELAY_ID_C_LS; // Site1-Pin3 LS closed
		expState[SITE_2][3][MATRIX_GDT_RELAY_ID_B_HF -1] = MATRIX_GDT_RELAY_ID_B_HF; // Site2-Pin3 HF closed (tracking)
		expState[SITE_2][3][MATRIX_GDT_RELAY_ID_B_HS -1] = MATRIX_GDT_RELAY_ID_B_HS;
		expState[SITE_1][4][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF; // Site1-Pin4 HF closed
		expState[SITE_2][4][MATRIX_GDT_RELAY_ID_ALTB_LS -1] = MATRIX_GDT_RELAY_ID_ALTB_LS; // Site2-Pin4 LS closedk (tracking)

		expState[SITE_1][5] = expState[SITE_1][1]; // pin1 / alt1H on same instr Channel, different ports.
		expState[SITE_2][5] = expState[SITE_2][1];
		expState[SITE_1][6] = expState[SITE_1][1]; // pin1 / alt1L on same instr Channel, different ports.
		expState[SITE_2][6] = expState[SITE_2][1];
		expState[SITE_1][7] = expState[SITE_1][2]; // pin2 / alt2 on same instr Channel, different ports.
		expState[SITE_2][7] = expState[SITE_2][2];
		expState[SITE_1][8] = expState[SITE_1][3]; // pin3 / alt3 on same instr Channel, different ports.
		expState[SITE_2][8] = expState[SITE_2][3];
		expState[SITE_1][9] = expState[SITE_1][4]; // pin4 / alt4 on same instr Channel, different ports.
		expState[SITE_2][9] = expState[SITE_2][4];
		CHECK_EQUAL(expState, rlyAfterA.RelaysId);
		printGdtRelayState(allPins, "Relays After GDT update", rlyAfterA.RelaysId);
		//printGdtRelayState(allPins, "ExpState",                expState);

		Breakpoint("LeafConnect", "Step2: Individual control from GDT Open/Close");

		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin3, rCloseT);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin4, rCloseI);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin2, rOpen);

		UTL::MatrixGDTRelayID2D mtxState3(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterB(mtxState3, cMode);
		mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfterB);
		CHECK_EQUAL(relaysClosed.RelaysId, rlyAfterB.RelaysId);
		//printGdtRelayState(allPins, "Relays After GDT cleanup", rlyAfterB.RelaysId);
	}

    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
    CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, mtxRelayStateM2D);
	//printGdtRelayState(allPins, "Relays Closed after pinDisConnect", relaysClosed.RelaysId);

	Breakpoint("LeafConnect", "Step3: All pins disconnected");

    // Connect Sense only - Leaf method
    MATRIX.Connect(pins, MATRIX_MODE_SENSE_ONLY);  // Leaf close method
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Force should be open
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);  // Sense should be closed
	//printMtxSetting(hwc, allPins, "Leaf sense only");

    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Force should be open
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Sense should be open

    // Connect Force only - Leaf method
    MATRIX.Connect(pins, MATRIX_MODE_FORCE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);  // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D); // Sense should be open
	printMtxSetting(hwc, allPins, "Leaf force only");

    // Connect both - Leaf method
    MATRIX.Connect(pins, MATRIX_MODE_TRACKING);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D); // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D); // Sense should be closed

    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
	printGdtRelayState(allPins, "Relays Closed after leaf operations", relaysClosed.RelaysId);

	Breakpoint("LeafConnect", "Step4: Pin1&2 tracking");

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

    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
	//printGdtRelayState(allPins, "Relays Closed after pin ForceOnly", relaysClosed.RelaysId);

	// Disconnect sense only
    MATRIX.Disconnect(pins, false, MATRIX_MODE_SENSE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);   // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Sense should be open

	// Disconnect both. 
    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Force should be open
    stateM1D = MATRIX.GetConnectState(pins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Sense should be open
}

TEST( Pair_Connection )
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    PinML pins("qfviPins");
    PinML matrixPins("altPins");
    PinML ovPinA("pin13");
    PinML ovPinB("pin23");
    PinML allPins(pins+matrixPins+ovPinA+ovPinB);
    cout << "********* Test Connection" << endl;

    ConnectStateM1D stateM1D;
    ConnectStateM stateM;

    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    // Path method
    MATRIX.Connect(pins,   matrixPins, true);
    MATRIX.Connect(pins,   matrixPins, false);
    MATRIX.Connect(ovPinA, ovPinB, true);
    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM = MATRIX.GetConnectState(pins[0], matrixPins[0]);
    CHECK_EQUAL(CONNECT_ON, stateM);
    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    stateM1D = MATRIX.GetConnectState(pins+matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);   // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins+matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);  // Sense should be closed

    PinML pin1h("pin1H");
    PinML alt1h("alt1H");
    PinML opins("pin1L+pin2+pin3+pin4");
    PinML oalts("alt1L+pin2+pin3+pin4");
    PinML xPins(opins + oalts);
	// Open Force/Sense of Pin1H.
	MATRIX.Disconnect(pin1h, false);
    stateM1D = MATRIX.GetConnectState(pin1h, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1h, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1h, alt1h, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(opins, oalts, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1h, alt1h, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(opins, oalts, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

	// Only open the force side of Pin1H.
	MATRIX.Disconnect(pin1h, false, MATRIX_MODE_FORCE_ONLY);
    stateM1D = MATRIX.GetConnectState(pin1h, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1h, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1h, alt1h, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(opins, oalts, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

	// Only open the sense side of Pin1H.
	MATRIX.Disconnect(pin1h, false, MATRIX_MODE_SENSE_ONLY);
    stateM1D = MATRIX.GetConnectState(pin1h, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1h, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(xPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1h, alt1h, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(opins, oalts, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Connect(pins, matrixPins, true, MATRIX_MODE_FORCE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    stateM1D = MATRIX.GetConnectState(pins+matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);   // Force should be closed
    stateM1D = MATRIX.GetConnectState(pins+matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);  // Sense should be open

    MATRIX.Disconnect(allPins, true); // clean all
    stateM1D = MATRIX.GetConnectState(allPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    MATRIX.Connect(pins, matrixPins, true, MATRIX_MODE_SENSE_ONLY);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    stateM1D = MATRIX.GetConnectState(pins+matrixPins, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);   // Force should be open
    stateM1D = MATRIX.GetConnectState(pins+matrixPins, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);  // Sense should be closed
	printMtxSetting(hwc, allPins, "Pair senseOnly closed");

	Breakpoint("PairConnect", "TestX: Pair senseOnly closed");

}	// TEST( Connection )

TEST( Test_RsrcItem_PinQuery)
{
    const Core::InstrumentInfo &instrInfo(Core::Resource("pin1H.site1").getFirstResourceItem().getInstrInfo());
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

TEST( Test_ViConnect)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    PinML pin1h("pin1H");   // H path Tracking to lowM
    PinML pin1x("pin1H+pin1L"); // Split L+H connect
    PinML pin1lm("pin1Lm"); // Tracking match pin to Pin1H.
    PinML pin1lu("pin1L");  // unique L connect

    PinML pin2("pin2");
    PinML pins("qfviOddPins");

    PinML allpins("qfviPins+altPins");

    ConnectStateM1D stateM1D;

    MATRIX.Disconnect(allpins, true); // Open all.
    stateM1D = MATRIX.GetConnectState(allpins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

    VI.Connect (pin2, VI_TO_DUT, VI_MODE_REMOTE);
    stateM1D = MATRIX.GetConnectState(pin2, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin2, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);

    stateM1D = MATRIX.GetConnectState(PinML("pin1H+pin3+pin4"), MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

	printMtxSetting(hwc, allpins, "Pin2_Remote_Connected");
	Breakpoint("ViConnect", "Pin2_Remote_Connected");

    VI.Connect (pin2, VI_TO_DUT, VI_MODE_LOCAL);
    stateM1D = MATRIX.GetConnectState(pin2, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin2, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, allpins, "Pin2_Local_Connected");

    VI.Connect (pin2, VI_TO_DUT, VI_MODE_VM);
    stateM1D = MATRIX.GetConnectState(pin2, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin2, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
	printMtxSetting(hwc, allpins, "Pin2_VM_Connected");

    MATRIX.Disconnect(allpins, true); // Open all.

    VI.Connect (pin2, VI_TO_DUT, VI_MODE_LOCAL);
    stateM1D = MATRIX.GetConnectState(pin2, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin2, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, allpins, "Pin2_Local_Connected");
	Breakpoint("ViConnect", "Pin2_Local_Connected");

    MATRIX.Disconnect(allpins, true); // Open all.

	// Setup with H/L paths to different ports.
    VI.Connect (pin1x, VI_TO_DUT, VI_MODE_REMOTE);
    stateM1D = MATRIX.GetConnectState(pin1x, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1x, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1lm, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1lm, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, allpins, "Pin1x_Remote_Connected");

	// Setup with H/L paths to common ports.
    VI.Connect (pin1h, VI_TO_DUT, VI_MODE_REMOTE);
    stateM1D = MATRIX.GetConnectState(pin1h, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1h, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1lm, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1lm, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1lu, MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM1D = MATRIX.GetConnectState(pin1lu, MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, allpins, "Pin1h_Remote_Connected");

    VI.Connect ("alt4", VI_TO_DUT, VI_MODE_LOCAL);
    stateM1D = MATRIX.GetConnectState(PinML("alt4"), MATRIX_MODE_FORCE_ONLY);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM1D = MATRIX.GetConnectState(PinML("alt4"), MATRIX_MODE_SENSE_ONLY);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
	printMtxSetting(hwc, allpins, "alt4_Local_Connected");

    MATRIX.Disconnect(allpins, true); // Open all.
	printMtxSetting(hwc, allpins, "AllDisconnect3");
	Breakpoint("ViConnect", "AllDisconnect");
}

TEST( Test_ViGang)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    PinML master1("mstr1");   // Pin 1 master (Gang10,15,20: Stack 120,180,240)
    PinML master2("mstr2");   // Pin 3 master (Gang10: Stack 120)
    PinML mstrBoth(master1+master2); // Gang10: Stack 120
    PinML slvX_2("slv1x+slv2x");
    PinML slv1b4("slv1x+slv1y+slv1z");
    PinML slv1b3("slv1x+slv1y");
    PinML pin4   ("pin4");    // Pin 4 remainder

    PinML allp("pin1L+pin2+pin3+pin4+pin13");
    PinML alta("alt1H+alt1L+alt2+alt3+alt4");
	PinML slv2x("slv2x");
    PinML allpins(mstrBoth+allp+alta+slv1b4+slv2x); 

	Sites allSites = ActiveSites;
	allSites += UTL::SITE_1;
	allSites += UTL::SITE_2;

	std::cout << "********* Test QFVI Connection:  Sites=" << ActiveSites << std::endl;

    ConnectStateM1D stateM1D;

	VI.SetConfigIndependent(allpins);
	VI.Disconnect(allpins);
    MATRIX.Disconnect(allpins, true); // Open all.
    stateM1D = MATRIX.GetConnectState(allpins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);

	RunTime.SetActiveSites(allSites);
	{
		std::cout << "*********   Stack/gang to 2 master 240V @ 5A:  Sites=" << ActiveSites << std::endl;
		VI.SetConfig(master1, 240, 5); // All resources to both sites, allow 240V / 10A.
		PinML cpins(master1);
		VI.Connect (cpins, VI_TO_DUT, VI_MODE_REMOTE);
		//printMtxSetting(hwc, allpins, "master1 = 240V @ 5A");
		PinML tpins(cpins+slv1b4);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);

		PinML opins(allpins-tpins);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);

		VI.Disconnect(cpins);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		VI.SetConfigIndependent(allpins);
	}

	{
		std::cout << "*********   Stack/gang to 2 master 180V @ 5A:  Sites=" << ActiveSites << std::endl;
		VI.SetConfig(master1, 180, 5); // Site1/2 , master1 = 180V @ 5Amp
		PinML cpins(master1+pin4);
		VI.Connect (cpins, VI_TO_DUT, VI_MODE_REMOTE);
		//printMtxSetting(hwc, allpins, "master1 = 180V @ 5A, pin4&8 = 60V @ 5A");
		PinML tpins(cpins+slv1b3);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);

		PinML opins(allpins-tpins);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);

		VI.Disconnect(cpins);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		VI.SetConfigIndependent(allpins);
	}

	{
		std::cout << "*********   Stack/gang to 1&2 master 120V @ 5A:  Sites=" << ActiveSites << std::endl;
		VI.SetConfig(mstrBoth, 120, 5); // Site1/2 , master1&2 = 120V @ 5Amp
		PinML cpins(mstrBoth);
		VI.Connect (cpins, VI_TO_DUT, VI_MODE_REMOTE);
		//printMtxSetting(hwc, allpins, "master1&2 = 120V @ 5A");
		PinML tpins(cpins+slvX_2);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);

		PinML opins(allpins-tpins);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);

		VI.Disconnect(cpins);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		VI.SetConfigIndependent(allpins);
	}

	{
		std::cout << "*********   Stack/gang to 1&2 master 120V @ 10A:  Sites=" << ActiveSites << std::endl;
		VI.SetConfig(master1, 120, 10); // Site1/2 , master1&2 = 120V @ 10Amp
		PinML cpins(master1);
		VI.Connect (cpins, VI_TO_DUT, VI_MODE_REMOTE);
		//printMtxSetting(hwc, allpins, "master1 = 120V @ 10A");
		PinML tpins(cpins+slv1b4);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);

		PinML opins(allpins-tpins);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);

		VI.Disconnect(cpins);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		VI.SetConfigIndependent(allpins);
	}

	{
		std::cout << "*********   Stack/gang to 1&2 master 60V @ 10A:  Sites=" << ActiveSites << std::endl;
		VI.SetConfig(mstrBoth, 60, 10); // Site1/2 , master1&2 = 60V @ 10Amp
		PinML cpins(mstrBoth);
		VI.Connect (cpins, VI_TO_DUT, VI_MODE_REMOTE);
		//printMtxSetting(hwc, allpins, "master1&2 = 60V @ 10A");
		PinML tpins(cpins+slvX_2);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);

		PinML opins(allpins-tpins);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);

		VI.Disconnect(cpins);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		VI.SetConfigIndependent(allpins);
	}

	{
		std::cout << "*********   Stack/gang to master1 60V @ 15A:  Sites=" << ActiveSites << std::endl;
		VI.SetConfig(master1, 60, 15); // Site1/2 , master1 = 60V @ 15Amp
		PinML cpins(master1+pin4);
		VI.Connect (cpins, VI_TO_DUT, VI_MODE_REMOTE);
		//printMtxSetting(hwc, allpins, "master1 = 60V @ 15A, pin4&8 = 60V @ 5A");
		PinML tpins(cpins+slv1b3);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);

		PinML opins(allpins-tpins);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);

		VI.Disconnect(cpins);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		VI.SetConfigIndependent(allpins);
	}

	{
		std::cout << "*********   Stack/gang to 1 master 60V @ 20A:  Sites=" << ActiveSites << std::endl;
		VI.SetConfig(master1, 60, 20); // Site1/2 , master1 = 60V @ 20Amp
		PinML cpins(master1);
		VI.Connect (cpins, VI_TO_DUT, VI_MODE_REMOTE);
		//printMtxSetting(hwc, allpins, "master1 = 60V @ 20A");
		PinML tpins(cpins+slv1b4);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);
		stateM1D = MATRIX.GetConnectState(tpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_ON, stateM1D);

		PinML opins(allpins-tpins);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(opins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);

		VI.Disconnect(cpins);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		stateM1D = MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY);
		CHECK_EQUAL(CONNECT_OFF, stateM1D);
		VI.SetConfigIndependent(allpins);
	}
    MATRIX.Disconnect(allpins, true); // Open all.
}
