//-----------------------------------------------------------------------------
// tmuQtmpLib.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the qtmp/qtmu driver.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>
#include "testerbus/resource/RsrcItemIter.h"
#include "dev/UnisonDriver.h"

#include "QTMPGlobals.h"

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

	std::string itos(int x) {
		std::stringstream s;
		s<<x;
		return s.str();
	}

	void printGdtRelayState(const PinML &pins, const char *what, const UTL::MatrixGDTRelayID2D &rlyState) {
		utl_IPinML ipins(UTL_GetInternalPinML(pins));
		std::cout<<"\nQTMP Matrix "<<what<<" : "<<ipins.GetFilteredTesterBusResource()<<std::endl;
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

	cout << "********* Test Defaults" << endl;

} // TEST(Defaults)

// Test the Constraints routines
TEST(Constraints)
{
	printf ("********* Constraints \n");

	PinML pins("allqtmupins");

}	// TEST(Constraints)

TEST( Connection )
{
    PinML pins("allqtmupins");
    PinML matrixPins("pin11+pin22");
    PinML ovPinA("pin33");
    PinML ovPinB("pin44");
    PinML allPins(pins+matrixPins+ovPinA+ovPinB);
    cout << "********* Test Connection" << endl;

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
		expVal[MATRIX_GDT_RELAY_ID_X_HF   -1] = MATRIX_GDT_RELAY_ID_X_HF;
		UTL::MatrixGDTRelayID2D expSupport(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX);
		utl_IPinML ipins(UTL_GetInternalPinML(allPins));
		for(utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter)
			expSupport[piter->GetSite()][piter->GetPinIndex()] = expVal;

		CHECK_EQUAL(expSupport, relaysSupported.RelaysId);
		//printGdtRelayState(allPins, "Relays Supported", relaysSupported.RelaysId);
		//printGdtRelayState(allPins, "Relays Expected",  expSupport);
	}

    MATRIX.Disconnect(pins, true); // clean all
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
    
    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
	//printGdtRelayState(allPins, "Relays Closed after leafConnect", relaysClosed.RelaysId);

	Breakpoint("MtxConnect", "Step1: pin1&2 connected");

	{
		PinML pin2("pin2");
		UTL::MatrixGDTRelayID2D mtxOpen(pin2.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxOpen[SITE_2][0][MATRIX_GDT_RELAY_ID_A_HF -1] = MATRIX_GDT_RELAY_ID_A_HF;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rOpen(mtxOpen, cMode);

		PinML pin3("pin33");
		MATRIX_CONNECT_MODE tMode(MATRIX_MODE_TRACKING);
		UTL::MatrixGDTRelayID2D mtxCloseT(pin3.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxCloseT[SITE_1][0][MATRIX_GDT_RELAY_ID_B_HF -1] = MATRIX_GDT_RELAY_ID_B_HF;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseT(mtxCloseT, tMode);

		PinML pin4("pin22");
		UTL::MatrixGDTRelayID2D mtxCloseI(pin4.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		mtxCloseI[SITE_1][0][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF;
		mtxCloseI[SITE_2][0][MATRIX_GDT_RELAY_ID_ALTB_HF -1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rCloseI(mtxCloseI, cMode);

		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin3, rCloseT);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYCLOSE, pin4, rCloseI);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN,  pin2, rOpen);

		UTL::MatrixGDTRelayID2D mtxState2(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterA(mtxState2, cMode);
		mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfterA);

		UTL::MatrixGDTRelayID2D expState(relaysClosed.RelaysId);
		expState[SITE_2][0][MATRIX_GDT_RELAY_ID_B_HF -1] = MATRIX_GDT_RELAY_ID_B_HF; 
		expState[SITE_1][1][MATRIX_GDT_RELAY_ID_C_HF -1] = MATRIX_GDT_RELAY_ID_C_HF; 
		expState[SITE_2][1][MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF; 
		expState[SITE_2][1][MATRIX_GDT_RELAY_ID_X_HF-1]    = MATRIX_GDT_RELAY_ID_X_HF; 
		expState[SITE_1][2] = expState[SITE_1][0];
		expState[SITE_2][2] = expState[SITE_2][0];
		expState[SITE_1][3] = expState[SITE_1][1];
		expState[SITE_2][3] = expState[SITE_2][1];
		expState[SITE_1][4] = expState[SITE_1][1];
		expState[SITE_2][4] = expState[SITE_2][0];
		expState[SITE_1][5] = expState[SITE_1][1];
		expState[SITE_2][5] = expState[SITE_2][0];

		CHECK_EQUAL(expState, rlyAfterA.RelaysId);
		//printGdtRelayState(allPins, "Relays After GDT update", rlyAfterA.RelaysId);
		//printGdtRelayState(allPins, "Expected State", expState);
		Breakpoint("MtxConnect", "Step2: Individual control from GDT Open/Close");

		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN, pin3, rCloseT);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN, pin4, rCloseI);
		mtxPM->WriteProperty(MATRIX_GDT_PR_RELAYOPEN, pin2, rOpen);

		UTL::MatrixGDTRelayID2D mtxState3(allPins.GetNumPins(), UTL::MATRIX_GDT_RELAY_ID_MAX, UTL::MATRIX_GDT_RELAY_ID_NONE);
		UTL::UTL_MATRIX_RELAY_STATE_STRUCT rlyAfterB(mtxState3, cMode);
		mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, rlyAfterB);
		CHECK_EQUAL(relaysClosed.RelaysId, rlyAfterB.RelaysId);
		//printGdtRelayState(allPins, "Relays After GDT cleanup", rlyAfterB.RelaysId);
	}

    MATRIX.Disconnect(pins, false); // otherwise leaf open.
    stateM1D = MATRIX.GetConnectState(pins);
    CHECK_EQUAL(CONNECT_OFF, stateM1D);
    stateM = MATRIX.GetConnectState(pins[0]);
    CHECK_EQUAL(CONNECT_OFF, stateM);

    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
    CHECK_EQUAL(UTL::MATRIX_GDT_RELAY_ID_NONE, mtxRelayStateM2D);
	//printGdtRelayState(allPins, "Relays Closed after pinDisConnect", relaysClosed.RelaysId);

	Breakpoint("MtxConnect", "Step3: All pins disconnected");

    // Path method
    MATRIX.Connect(pins,   matrixPins, true);
    MATRIX.Connect(pins,   matrixPins, false);
    MATRIX.Connect(ovPinA, ovPinB, true);
    MATRIX.Connect(pins, matrixPins, true);
    stateM1D = MATRIX.GetConnectState(pins, matrixPins);
    CHECK_EQUAL(CONNECT_ON, stateM1D);
    stateM = MATRIX.GetConnectState(pins[0], matrixPins[0]);
    CHECK_EQUAL(CONNECT_ON, stateM);

    mtxPM->ReadProperty(MATRIX_GDT_PR_RELAYCLOSE, allPins, relaysClosed);
	printGdtRelayState(allPins, "Relays Closed after pin PathConnect", relaysClosed.RelaysId);

	Breakpoint("MtxConnect", "Step4: Pin1&2 path connection");

}	// TEST( Connection )

TEST( Test_RsrcItem_PinQuery)
{
    const Core::InstrumentInfo &instrInfo(Core::Resource("pin11.site1").getFirstResourceItem().getInstrInfo());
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
