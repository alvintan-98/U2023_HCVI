////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: ACCharTransmitter.cxx
//
// Purpose: Source file for HsioX Basic Function Verify
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(diagLoaders_hxx)
#endif

#if !defined(diagRunPattern_hxx)
#endif

#if !defined(diagPinInfo_hxx)
#endif

#if !defined(DIAGTESTOPT_HXX)
#endif

#if !defined(diagCriteria_hxx)
#endif

#include "ACCharTransmitter.hxx"
#include "lecroy_tcp.hxx"
#include "bertUtility.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

#define MAX_ST 512

static const char* bp_messages[] = {
	"Set Special BreakPoint TestTool Parameter to 1 to stop here, scope TP3, HSIO schematic pg 3",
	"Message 2",
	"Message 3",
	"Message 4",
	"Message 5",
	"Message 6"
};

extern const char* txPatternName[];
extern const char* rxPatternName[];
extern const char* txSequenceName[];
extern const char* rxSequenceName[];
extern const char* testName[];
extern const char *tempPattern;

extern double vfyUIs[];
extern double vfyFreq[];
extern int patStop;
extern double uii;

double vfyFreq11[] = { 6.4*1.0e+9, 6.25*1.0e+9, 5.824*1.0e+9, 5.0*1.0e+9, 4.25*1.0e+9, 3.4*1.0e+9, 2.912*1.0e+9, 1.650*1.0e+9, 1.456*1.0e+9, 1.0*1.0e+9, 0.1*1.0e+9};  // 11
double vfyUIs11[] = { 156.25e-12, 160.0e-12, (1/5.824)*1.0e-9, 200e-12, (1/4.25)*1.0e-9, (1/3.4)*1.0e-9, (1/2.912)*1.0e-9, (1/1.650)*1.0e-9, (1/1.456)*1.0e-9, 1.0e-9, 10e-9};  // 11

bool uiSecond = false;
bool loadOK = false;


ACCharTransmitter::ACCharTransmitter(from_dcv_controller* dcvData, EV_Pgid pinId, CharOptions_struct copt, EnableTransmitterTests ett) : DcvTask(dcvData) {
        _pinId = pinId;
	enableTransmitterTest=ett;
	myOpt=copt;
}
ACCharTransmitter::~ACCharTransmitter()
{
}


double ACCharTransmitter::realUISetup(int uiIndex, bool enableUISecondG, double vfyUIs11[], double vfyFreq11[])
{
    double finalUI;

    if ( myOpt.enableUISweep ) {
       if ( enableUISecondG ) {
           finalUI = uiIndex*myOpt.resolUI + myOpt.startUI;
       }
       else {
           finalUI = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
       }
    }
    else {
        if ( enableUISecondG )
            finalUI = vfyUIs11[uiIndex];
        else
            finalUI = vfyFreq11[uiIndex];
    }

    return finalUI;
}

DcvStatus ACCharTransmitter::transmitterNormalPattern(PatternType pt, evPinIterator pinInfoAll,
                              evPinIterator pinInfoTx, evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple,
                              bool enablePreEmpChar, bool enableUISecondG)
{
	char tmpJit[80], tmpN[80];
   	int32 pinTC;
        int maxUIIndex;
        double maxPEValue, minPEValue, resolPEValue;
	bool status = true ; // pass
	bool leCroyStatus = true ; // pass
	const char* LeCroyOpVar;
        const char* couplingStr;
        const char* preEmpStr;
        if ( !DiagSupportLib::GetTaskParameter("LeCroyScopeName", LeCroyOpVar, "_NO_TASK_")) {
            cout << "DiagSupportLib::GetTaskParameter() for LeCroyScopeName could not be found" << endl ;
            return DcvFail;
        }
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

	// read test results
	FILE * pFile;
   	FILE * pFileSwap;
   	char pname [256] = "";
	float valueTj, valueDj, valueRj, valueHEye, valueVEye;
        char name1[256], name2[256], name3[256];
  	const char *resultsfilepath = "//hosts/mifs4.milpitas.credence.com/vol/dept/hydra/hydra3_share/results1.txt";

        HsioDcvPattern HsioPat;
        int slotNumForDly;// Need to get any hsio slot number for the delay WaitWithSlotWrite()
        EV_Pgid TxLapis1 = ev_PG_Allocate(BASE_SHMINFO);
        EV_Pgid TxLapis2 = ev_PG_Allocate(BASE_SHMINFO);
        EV_Pgid currPinPair;
        pinInfoAll.Start();
        for (currPinPair = pinInfoAll.Next(); !pinInfoAll.Done(); currPinPair = pinInfoAll.Next()) {
            int hsioChan1 = currPinPair.GetTCResource(1);
            int pinNumber = getPinNumberOnCard(hsioChan1);
            slotNumForDly= getDigitalSlotNum( hsioChan1);
            if (isDriverChannel(hsioChan1) && ( pinNumber < 16)) //for half driver resources
                TxLapis1 +=currPinPair; // ch0,4,8,12, Tx
            else if (isDriverChannel(hsioChan1) && ( pinNumber >= 16))
                TxLapis2 +=currPinPair;    // ch16,20,24,28 Tx
        }

        if ( ( myOpt.hsioSpecialBreakPoint == 999 ) || ( myOpt.hsioSpecialBreakPoint == 9999 ) || ( myOpt.hsioSpecialBreakPoint == 8282 ) )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( enableDCCouple )
            couplingStr = "DC";
        else
            couplingStr = "AC";

        if ( myOpt.enablePreEmpChar ) {
            preEmpStr = "Inc";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.startPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        else {   // Max
            preEmpStr = "Max";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.endPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 11;

	sprintf(tmpN,"%s-%s-%s",tempPattern,couplingStr,preEmpStr);
	tester->DLogTestSubtitle(tmpN);

        for(double peValue = minPEValue; peValue <= maxPEValue; peValue+=resolPEValue )
        {
	    for(double vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue+=myOpt.resolVswing)
	    {
                serdes_levels(_pinId /*myOpt.testPins*/,0.0/*Vil*/, vihValue/*vih*/, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,
		              peValue/*emphasis*/, myOpt.startVod /*Vod*/, vihValue/2 /*vref*/, 1.0/*equalization*/);
	        for ( int uiIndex = 0; uiIndex < maxUIIndex; uiIndex++)
	        {
                    if ( ( peValue > minPEValue ) || ( vihValue > myOpt.startVswing ) || ( uiIndex > 0 ) || ( pt > NORMALP ) )
                        loadOK = HsioPat.dcvPatReload(tempPattern);
                    else
   	                loadOK = HsioPat.dcvPatLoad(tempPattern);
                    if ( !loadOK ) {
                        cout << " Couldn't load HSIO pattern " << tempPattern << endl;;
                        return DcvFail;
                    }
                    uii = realUISetup( uiIndex, uiSecond, vfyUIs11, vfyFreq11);
       		    // Verify : 6.4Gbps, 6.25Gbps, 5.824Gbps, 5Gbps, 4.25Gbps, 3.4Gbps, 2.912Gbps, 1.650Gbps, 1.456Gbps, 1.0Gbps, 0.1Gbps (11-UI )
                    bool freqStatus = false;
                    if ( myOpt.enableMTDTiming == 1 )  // Lapis 1 < Lapis 2
                        freqStatus = Freq.setDualFreq(TxLapis1, uii/myOpt.mtdDivisor, TxLapis2, uii);  // 2G - 4G
                    else if (myOpt.enableMTDTiming == 2 ) // Lapis 1 > Lapis 2
                        freqStatus = Freq.setDualFreq(TxLapis1, uii, TxLapis2, uii/myOpt.mtdDivisor);  // 4G - 2G
                    else freqStatus = Freq.setFreq(_pinId, uiSecond?(1/uii):uii);    // Lapis 1 == Lapis 2

                    WaitWithSlotWrite(10000, slotNumForDly);// wait 10mS for settling	

                    if ( !freqStatus )
                        printf(" Can't set required frequency %6.3f Gbps.\n", uiSecond?(1.0e-9/uii):(uii*1.0e-9));
		    if ( enableDCCouple )
		        serdes_connect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                    else
		        serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                    if ( HsioPat.dcvPatLaunch(false, 0))
                    {
                        if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                            EV_BreakPoint("After launch .....");
                        }

                        pinInfoAll.Start();
                        for ( EV_Pgid mypin = pinInfoAll.Next(); !pinInfoAll.Done(); mypin = pinInfoAll.Next())
	                {
                            pinTC = mypin.GetTCResource();
#if 0
	                    if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#else
	                    if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#endif
	                    {
		            int pinOnCard = getPinNumberOnCard(pinTC);
		            int realChannel = getChanNum(pinTC);
		            int slot = getDigitalSlotNum(pinTC);
		            //if ( (pinOnCard%4 == myOpt.embeddedPatternIndex) ) {
		            if ( (pinOnCard == myOpt.embeddedPatternIndex) ) {
                                if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                                    EV_BreakPoint("Per Pin Loop .....");
                                    int32 ddsctl = tr_read_int(0,BDDSCSR, mypin,NULL);
                                    int32 ddsinst = tr_read_int(0,BDDSINST, mypin,NULL);
                                    int32 ddsd0 = tr_read_int(0,BDDSDAT0, mypin,NULL);
                                    int32 ddsd1 = tr_read_int(0,BDDSDAT1, mypin,NULL);
                                    printf("pinOnCard=%d, realChannel=%d, slot=%d.\n",pinOnCard, realChannel, slot);
                                    printf("BEPEINH=0x%x. \n", tr_read_int(0,BPEINH, mypin,NULL));
                                    printf("BDRHREF=0x%x. \n", tr_read_int(0,BDRHREF, mypin,NULL));
                                    printf("BDRSREF=0x%x. \n", tr_read_int(0,BDRSREF, mypin,NULL));
                                    printf("ddsctl=0x%x, ddsd0=0x%x, ddsd1=0x%x. ddsinst=0x%x\n", ddsctl, ddsd0, ddsd1, ddsinst ); //SPR 161389 
                                }

                    		int32 ddsinst = tr_read_int(0,BDDSINST, mypin,NULL);
                    		int32 ddsd0 = tr_read_int(0,BDDSDAT0, mypin,NULL);
                    		int32 ddsd1 = tr_read_int(0,BDDSDAT1, mypin,NULL);
                    		printf("UII=%6.3f, ddsd0=0x%x, ddsd1=0x%x. ddsinst=0x%x\n", uii, ddsd0, ddsd1, ddsinst );

                                int synthInfo = tr_read_int(0,SYNTHFREQ, mypin,NULL);
                                int synSub = tr_read_int(0,SYNTHCTRL, mypin,NULL);
                                int m = synthInfo & 0x1F;
                                int n =  ( synthInfo & 0xF00 ) >> 8 ;
                                int subR =  (synSub & 0x70) >> 4;
                                int fconst =2;
                                fconst = int(pow(double(2),double(subR))) ;
                                double refClkF = (uii*n*fconst)/(2*m);

			        leCroyStatus &= LeCroySetup(myOpt.userSelected_IPaddress/*LeCroyOpVar*/, couplingStr, vihValue, 1.5, uiSecond?(1/uii):uii, slotNumForDly);
			        WaitWithSlotWrite(1000000, slotNumForDly);// wait 1000mS for settling.

			        if (leCroyStatus)
			        {
			            while ( access(resultsfilepath,F_OK) == -1 )
			            {
			            }
			            if ( access(resultsfilepath,F_OK) != -1 )
        		            {
				        // Read values
			                pFile = fopen(resultsfilepath,"r");
			                fscanf(pFile,"%f,%f,%f,%f,%f", &valueTj, &valueDj, &valueRj, &valueHEye, &valueVEye);
			                //fscanf(pFile,"%s %s %s", name1, name2, name3);
			                fclose(pFile);
	                            }
			            else {
		                        printf("File or path %s doesn't exist. \n", resultsfilepath);
        		            }
			        }

                                double picoSecond =  uiSecond?(uii*1.0e+12):((1.0e+12)/uii);
			        double tjValueResult = 0.0, rjValueResult = 0.0, djValueResult = 0.0, hEyeValueResult = 0.0, vEyeValueResult = 0.0;
			        double SpecTj = 60e-12, SpecRj = 10e-12, SpecDj = 30e-12, SpecHEye = picoSecond*1.0e-12, SpecVEye = myOpt.startVswing; // pS
			        double highLimitTj = SpecTj, highLimitRj = SpecRj, highLimitDj = SpecDj, highLimitHEye = SpecHEye, highLimitVEye = SpecVEye;
			        if ( leCroyStatus )
			        {
			            tjValueResult = valueTj; // pS
		                    rjValueResult = valueRj; // pS
		                    djValueResult = valueDj; // pS
		                    hEyeValueResult = valueHEye; // pS
		                    vEyeValueResult = valueVEye; // pS
			        }
			        else {
			            tjValueResult = SpecTj/2; // pS
			            rjValueResult = SpecRj/2; // pS
			            djValueResult = SpecDj/2; // pS
		                    hEyeValueResult = SpecHEye/2; // pS
		                    vEyeValueResult = SpecVEye/2; // pS
			        }
        		        if ( EVt_CONNECTED_TO_TESTER )
			        {
	    	                    //sprintf(tmpJit,"%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS_%6.3fGbps", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, picoSecond, 1.0e+3/picoSecond);
	    	                    snprintf(tmpJit,sizeof(tmpJit),"%s-Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS_%6.3fGbps-m-%d-n-%d-Sub-%d-RefClk-%7.4fMHz", tmpN, (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, picoSecond, 1.0e+3/picoSecond, m, n, subR, refClkF*1.0e-6);
			        }
			        else
			        {
	    	                    //sprintf(tmpJit,"SIM%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS_%6.3fGbps", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, picoSecond, 1.0e+3/picoSecond);
	    	                    snprintf(tmpJit,sizeof(tmpJit),"SIM%s-Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS_%6.3fGbps-m-%d-n-%d-Sub-%d-RefClk-%7.4fMHz", tmpN, (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, picoSecond, 1.0e+3/picoSecond, m, n, subR, refClkF*1.0e-6);
			        }

			        // read pin value
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, tjValueResult, 0.0, highLimitTj, U_ps,"Tj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, rjValueResult, 0.0, highLimitRj, U_ps,"Rj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, djValueResult, 0.0, highLimitDj, U_ps,"Dj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, hEyeValueResult, 0.0, highLimitHEye, U_ps,"HEye", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, vEyeValueResult, 0.0, highLimitVEye, U_V,"VEye", slot, pinOnCard );
                                if ( myOpt.hsioSpecialBreakPoint == 8282 )
                                    printf("Rawdata,%f,%f,%f,%f,%f \n",tjValueResult*1.0e+12, djValueResult*1.0e+12,rjValueResult*1.0e+12,hEyeValueResult*1.0e+12,vEyeValueResult);
		            }  // Lane only
	                  } // resource exist
	               }  // pin loop
                    } // Launch loop
                    else {
                        printf(" Couldn't launch HSIO pattern ...\n");
                        return DcvFail;
                    }
                    // stop pattern
                    patStop = HsioPat.dcvPatStop();
		    if ( enableDCCouple )    // DC Couple
		        serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                } // UI
	    } // Vih or Vswing
          } // Pre-Emphasis

          ev_PG_Deallocate((int)TxLapis1);   // deallocate
          ev_PG_Deallocate((int)TxLapis2);   // deallocate

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACCharTransmitter::transmitterNormalPatternHP8561E(PatternType pt, evPinIterator pinInfoAll,
                              evPinIterator pinInfoTx, evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple,
                              bool enablePreEmpChar, bool enableUISecondG)
{
	char tmpJit[1024], tmpN[128];
   	int32 pinTC;
        int maxUIIndex;
        double maxPEValue, minPEValue, resolPEValue;
	bool status = true ; // pass
        const char* couplingStr;
        const char* preEmpStr;
        // HP8561E
        gpib = new StiGpib;
        char outbuf1[512], read_result_string[512];
        double rdataMKA[6] = {0,0,0,0,0,0};
		double rdataMKF[6] = {0,0,0,0,0,0};
        int HP8561E_GPIB_ADDRESS = 7;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

        HsioDcvPattern HsioPat;

        // Need to get the first slot number for the delay WaitWithSlotWrite()
        pinInfoAll.Start();
        EV_Pgid currPin = pinInfoAll.Next();
        int32 hsioChan = currPin.GetTCResource(1);
        int slotNumForDly= getDigitalSlotNum( hsioChan);
        //////

        if ( ( myOpt.hsioSpecialBreakPoint == 999 ) || ( myOpt.hsioSpecialBreakPoint == 9999 ) ||
             ( myOpt.hsioSpecialBreakPoint == 8282 ) || ( myOpt.hsioSpecialBreakPoint == 99999 ) )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( enableDCCouple )
            couplingStr = "DC";
        else
            couplingStr = "AC";

        if ( myOpt.enablePreEmpChar ) {
            preEmpStr = "Inc";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.startPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        else {   // Max
            preEmpStr = "Max";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.endPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 11;

	sprintf(tmpN,"%s-%s-%s",tempPattern,couplingStr,preEmpStr);
	tester->DLogTestSubtitle(tmpN);

        for(double peValue = minPEValue; peValue <= maxPEValue; peValue+=resolPEValue )
        {
	    // Input swing
	    for(double vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue+=myOpt.resolVswing)
	    {
		// VIH and vswing
                serdes_levels(_pinId/*myOpt.testPins*/,0.0/*Vil*/, vihValue/*vih*/, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,
		              peValue/*emphasis*/, myOpt.startVod /*Vod*/, vihValue/2 /*vref*/, 1.0/*equalization*/);
                //tr_write_int(LOTXIPK, TxPins, 0xF8, 0);
                //tr_write_int(LOTXPRPKSD, TxPins, peValue, 0);
                //tr_write_int(LOTXPRPKSI, TxPins, peValue, 0);
                //tr_write_int(LORXCSR, RxPins, 0xF0, 0);
                //tr_write_int(LORXEQHYS, RxPins, 0x3B, 0);
	        for ( int uiIndex = 0; uiIndex < maxUIIndex; uiIndex++)
	        {
                    // Load Pattern
                    if ( ( peValue > minPEValue ) || ( vihValue > myOpt.startVswing ) || ( uiIndex > 0 ) || ( pt > NORMALP ) )
                        loadOK = HsioPat.dcvPatReload(tempPattern);
                    else
   	                loadOK = HsioPat.dcvPatLoad(tempPattern);
                    if ( !loadOK ) {
                        cout << " Couldn't load HSIO pattern " << tempPattern << endl;;
                        return DcvFail;
                    }
                    // pS or Hz
                    uii = realUISetup( uiIndex, uiSecond, vfyUIs11, vfyFreq11);
       		    // Verify : 6.4Gbps, 6.25Gbps, 5.824Gbps, 5Gbps, 4.25Gbps, 3.4Gbps, 2.912Gbps, 1.650Gbps, 1.456Gbps, 1.0Gbps, 0.1Gbps (11-UI )
                    bool freqStatus = Freq.setFreq(_pinId, uiSecond?(1/uii):uii);  // 4GHz - 250pS
                   WaitWithSlotWrite(10000, slotNumForDly);// wait 10mS for settling	

                    if ( !freqStatus )
                        printf(" Can't set required frequency %6.3f Gbps.\n", uiSecond?(1.0e-9/uii):(uii*1.0e-9));

		    if ( enableDCCouple )    // DC Couple
		        serdes_connect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                    else
		        serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                    if ( HsioPat.dcvPatLaunch(false, 0))
                    {
                        if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                            EV_BreakPoint("After launch .....");
                        }

                        pinInfoAll.Start();
                        for ( EV_Pgid mypin = pinInfoAll.Next(); !pinInfoAll.Done(); mypin = pinInfoAll.Next())
	                {
                            pinTC = mypin.GetTCResource();
#if 0
	                    if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#else
	                    if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#endif
	                    {
		            int pinOnCard = getPinNumberOnCard(pinTC);
		            int realChannel = getChanNum(pinTC);
		            int slot = getDigitalSlotNum(pinTC);

		            if ( (pinOnCard == myOpt.embeddedPatternIndex) ) {
                                if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                                    EV_BreakPoint("Per Pin Loop .....");
                                    int32 ddsctl = tr_read_int(0,BDDSCSR, mypin,NULL);
                                    int32 ddsinst = tr_read_int(0,BDDSINST, mypin,NULL);
                                    int32 ddsd0 = tr_read_int(0,BDDSDAT0, mypin,NULL);
                                    int32 ddsd1 = tr_read_int(0,BDDSDAT1, mypin,NULL);
                                    printf("pinOnCard=%d, realChannel=%d, slot=%d.\n",pinOnCard, realChannel, slot);
                                    printf("BEPEINH=0x%x. \n", tr_read_int(0,BPEINH, mypin,NULL));
                                    printf("BDRHREF=0x%x. \n", tr_read_int(0,BDRHREF, mypin,NULL));
                                    printf("BDRSREF=0x%x. \n", tr_read_int(0,BDRSREF, mypin,NULL));
                                    printf("ddsctl=0x%x, ddsd0=0x%x, ddsd1=0x%x. ddsinst=0x%x\n", ddsctl, ddsd0, ddsd1, ddsinst ); //SPR 161389 
                                }

                    		int32 ddsinst = tr_read_int(0,BDDSINST, mypin,NULL);
                    		int32 ddsd0 = tr_read_int(0,BDDSDAT0, mypin,NULL);
                    		int32 ddsd1 = tr_read_int(0,BDDSDAT1, mypin,NULL);
                    		printf("UII=%6.3f, ddsd0=0x%x, ddsd1=0x%x. ddsinst=0x%x\n", uii, ddsd0, ddsd1, ddsinst );

                                int synthInfo = tr_read_int(0,SYNTHFREQ, mypin,NULL);
                                int synSub = tr_read_int(0,SYNTHCTRL, mypin,NULL);
                                int m = synthInfo & 0x1F;
                                int n =  ( synthInfo & 0xF00 ) >> 8 ;
                                int subR =  (synSub & 0x70) >> 4;
                                int fconst =2;
                                fconst = int(pow(double(2),double(subR))) ;
                                double refClkF;
                                //double refClkF = ((uii*n*fconst)/(2*m))/myOpt.compmodeCompareOrAcquisition;
                                //double refClkF = uii/myOpt.compmodeCompareOrAcquisition;   // Lapis SClk
                                if ( myOpt.compmodeCompareOrAcquisition == 22 )
                                    refClkF = uii/2;  // HSIO output
                                else refClkF = (uii*n*fconst)/(2*m);

                                double picoSecond =  uiSecond?(uii*1.0e+12):((1.0e+12)/uii);

/******************** GPIB for HP6541E Spectrum analyzer *********************/
                                int gpib_status = init_gpib(gpib, HP8561E_GPIB_ADDRESS, "*IDN?", 0);   // GPIB ANALYZER Address - 18
                                if ( gpib_status == 0 ) {
                                // set Center frequency and Span
                                //prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "OUTPUT 718;\"CF 300MHZ;SP 1MHz;\"");
                                prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "IP;SNGLS;");   // initialze
                                // CenterFrequency = refClkF
            			strcpy(outbuf1,"CF ");
	    			char sr[16];
	    			sprintf(sr,"%4.3f",refClkF*1.0e-6);  // MHz
	    			strcat(outbuf1,sr);
	    		   strcat(outbuf1,"MHZ");
                           prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, outbuf1);   // Center Frequency
                                // Resolution bandwidth=10Hz, RL=Range Level, LGLogScale=5dB
                                //1.prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "SP 5MHZ;RB 10KHZ;RL -5DBM;LG 5DB");
                                //2.prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "SP 5MHZ;RL -5DBM");
            			strcpy(outbuf1,"RB ");
	    			sprintf(sr,"%4.3f",myOpt.resolutionBandwidthSA);  // Hz
	    			strcat(outbuf1,sr);
	    			strcat(outbuf1,"HZ");
                                prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, outbuf1);   // initialze
                                //prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "RB 10HZ");
                                prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "SP 5MHz;RL 0DBM");   // 5MHZ -5DBM   - 1K ( SP 200KHz, RL 0DBM)

                                strcpy(outbuf1,"CF?;");
                                STISTATUS readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                WaitWithSlotWrite(100000, slotNumForDly); // till settle

                                if ( readStatus == STISTATUS_OK ) {
                                     //printf(" readStatus : %d.  Center Frequency CF? = %6.3f Hz \n", readStatus, atof(read_result_string));
				}
                                strcpy(outbuf1,"SP?;");
                                readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                WaitWithSlotWrite(100000, slotNumForDly); // till settle
                                if ( readStatus == STISTATUS_OK ) {
                                     //printf(" readStatus : %d.  Span SP? = %6.3f MHz \n", readStatus, atof(read_result_string)*1.0e-6 );
				}
                                strcpy(outbuf1,"RB?;");
                                readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                WaitWithSlotWrite(100000, slotNumForDly); // till settle
                                if ( readStatus == STISTATUS_OK ) {
                                     //printf(" readStatus : %d.  Resolution Bandwidth RB? = %6.3f Hz \n", readStatus, atof(read_result_string) );
				}
                                strcpy(outbuf1,"RL?;");
                                readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                WaitWithSlotWrite(100000, slotNumForDly); // till settle
                                if ( readStatus == STISTATUS_OK ) {
                                     //printf(" readStatus : %d.  Range Level RL? = %6.3f dBM \n", readStatus, atof(read_result_string) );
				}
                                strcpy(outbuf1,"LG?;");
                                readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                WaitWithSlotWrite(100000, slotNumForDly); // till settle
                                if ( readStatus == STISTATUS_OK ) {
                                     //printf(" readStatus : %d.  LogScale LG? = %6.3f dB \n", readStatus, atof(read_result_string) );
				}

                                prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "TS;");      // Update Trace
                                // RBW 3K - 2~3 seconds
                                // RBW 1K - 14 seconds
                                // RBW 500Hz - 106 seconds
                                // RBW 100Hz - 7 min 10 seconds
                                WaitWithSlotWrite(myOpt.eyeMaskPoint *1000, slotNumForDly); // 100seconds   ms
                                prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "MKPK HI;");  // Place Marker on highest level
                                WaitWithSlotWrite(1000000, slotNumForDly); // till settle
                                strcpy(outbuf1,"MKA?;");
                                readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                WaitWithSlotWrite(100000, slotNumForDly); // till settle
                                if ( readStatus == STISTATUS_OK ) {
                                         //printf(" UI= %6.3f Gbps, readStatus : %d.  MKA? = %6.3f dB\n", 1.0e+3/picoSecond, readStatus, atof(read_result_string));
                                }
                                double peakMKA = atof(read_result_string);
if ( myOpt.hsioSpecialBreakPoint == 99999 ) {
                                printf("%6.3f,%6.3f\n", refClkF*1.0e-6 , peakMKA);
                                //printf("%6.3f,%6.3f\n", refClkF*1.0e-6 , peakMKA);
				for(int g=0; g < 300; g++) {
                                    prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "MKPK NH;");  // Place Marker on highest level
                                    strcpy(outbuf1,"MKA?;");
                                    readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                    readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                    WaitWithSlotWrite(100000, slotNumForDly);// wait 100mS for settling. 
                                    double mka = atof(read_result_string);
                                    strcpy(outbuf1,"MKF?;");
                                    readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                    readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                    WaitWithSlotWrite(100000, slotNumForDly);// wait 100mS for settling. 
                                    double mkf = atof(read_result_string);
                                    printf("%6.3f,%6.3f\n", mkf*1.0e-6, mka);
                                }
}
else {
                                // read 6 times
				for(int g=0; g < 6; g++) {
                                    prog_GPIB(gpib, HP8561E_GPIB_ADDRESS, "MKPK NH;");  // Place Marker on highest level
                                    strcpy(outbuf1,"MKA?;");
                                    readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                    readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                    WaitWithSlotWrite(100000, slotNumForDly);// wait 100mS for settling. 
                                    if ( readStatus == STISTATUS_OK ) {
                                         //printf(" UI= %6.3f Gbps, readStatus : %d.  MKA? = %6.3f dB\n", 1.0e+3/picoSecond, readStatus, atof(read_result_string));
                                    }
                                    rdataMKA[g] = atof(read_result_string);
                                    strcpy(outbuf1,"MKF?;");
                                    readStatus = gpib->Talk(HP8561E_GPIB_ADDRESS, outbuf1);
                                    readStatus = gpib->Listen(HP8561E_GPIB_ADDRESS, read_result_string, 500);
                                    WaitWithSlotWrite(100000, slotNumForDly);// wait 100mS for settling. 
                                    if ( readStatus == STISTATUS_OK ) {
                                         //printf(" UI= %6.3f Gbps, readStatus : %d.  MKF? = %6.3f MHz \n", 1.0e+3/picoSecond, readStatus, atof(read_result_string)*1.0e-6);
                                    }
                                    rdataMKF[g] = atof(read_result_string);
                                }
                                if ( myOpt.hsioSpecialBreakPoint == 8282 ) {
                                    printf("DataR,%6.5f,%6.4f MHz,%6.3f,",1.0e+3/picoSecond,refClkF*1.0e-6,peakMKA);
                                    printf("AMPdB,");
                                    for(int g=0; g < 6; g++)
                                        printf("%6.3f,",rdataMKA[g]);
                                    printf("FREQMHz,");
                                    for(int g=0; g < 6; g++)
                                        printf("%6.3f,",rdataMKF[g]*1.0e-6);
                                    printf("\n");
                                }
} // Not 99999
                          }  // Check GPIB
                          else {
                              printf("Couldn't initialize GPIB to HP8561E Spectrum Analyzer, Address %d. .......\n", HP8561E_GPIB_ADDRESS);
                              return DcvFail;
                          }


/******************************************************************************/
			  double spurResults = 0.0, refClkResults = 0.0;
			  double SpecSpurs = -50.0, SpecRefClk = 500*1.0e+6; // -dB, MHz
			  double highLimitSpurs = SpecSpurs, lowLimitSpurs = -100.0, highLimitRefClk = SpecRefClk;
			  // read pin value rdataMKA[], rdataMKF[]
                          for( int h=0; h < 6; h++) {
			      if ( ( gpib_status == 0 ) && ( EVt_CONNECTED_TO_TESTER ) )   // HW
			      {
			          spurResults = rdataMKA[h]; // dB
		                  refClkResults = rdataMKF[h]*1.0e-6; // MHz
			      }
			      else {                     // SIM
			          spurResults = -75.0; // dB
		                  refClkResults = 450*1.0e+6; // MHz
			      }
        		        //if ( EVt_CONNECTED_TO_TESTER )
if ( myOpt.hsioSpecialBreakPoint != 99999 ) {
	    	              sprintf(tmpJit,"%s-Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS_%6.5fGbps-m-%d-n-%d-Sub-%d-RefClk-%7.4fMHz,-%7.4fMHz", tmpN, (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, picoSecond, 1.0e+3/picoSecond, m, n, subR, refClkF*1.0e-6, rdataMKF[h]*1.0e-6);
	    		      status &= tester->DLog (10000+realChannel+1, tmpJit, spurResults, lowLimitSpurs, highLimitSpurs, U_dB,"Spurs", slot, pinOnCard );
                              memset(tmpJit,0,sizeof(tmpJit));
}
                          } // 6 Spurs

		          }  // Lane only
	              } // resource exist
	          }  // pin loop
              } // Launch loop
              else {
                  printf(" Couldn't launch HSIO pattern ...\n");
                  return DcvFail;
              }
                    // stop pattern
              patStop = HsioPat.dcvPatStop();
	      if ( enableDCCouple )    // DC Couple
		  serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);
              } // UI
	   } // Vih or Vswing
        } // Pre-Emphasis

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACCharTransmitter::transmitterHKALnBistPattern(PatternType pt, evPinIterator pinInfoAll,
                              evPinIterator pinInfoTx, evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple,
                              bool enablePreEmpChar, bool enableUISecondG)
{
	char tmpJit[80], tmpN[80];
   	int32 pinTC;
        int maxUIIndex;
        double maxPEValue, minPEValue, resolPEValue;
	bool status = true ; // pass
	bool leCroyStatus = false;
	const char* LeCroyOpVar;
        const char* couplingStr;
        const char* preEmpStr;
        if ( !DiagSupportLib::GetTaskParameter("LeCroyScopeName", LeCroyOpVar, "_NO_TASK_")) {
            cout << "DiagSupportLib::GetTaskParameter() for LeCroyScopeName could not be found" << endl ;
            return DcvFail;
        }

	// read test results
	FILE * pFile;
   	FILE * pFileSwap;
   	char pname [256] = "";
	float valueTj, valueDj, valueRj;
        char name1[256], name2[256], name3[256];
  	const char *resultsfilepath = "//hosts/mifs4.milpitas.credence.com/vol/dept/hydra/hydra3_share/results1.txt";
	int firstHsioRes = UTL_GetFirstHsioResource();
	int lastHsioRes = UTL_GetLastHsioResource();

	double deNom[6] = {1, 0.5, 0.25, 0.125, 0.0625, 0.03125};
        int subRate[6] = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5};
        int synthCtrl[6] = {0x8, 0x9, 0xA, 0xB, 0xC, 0xD};

        if ( enableDCCouple )
            couplingStr = "DC";
        else
            couplingStr = "AC";

        if ( myOpt.enablePreEmpChar ) {
            preEmpStr = "Inc";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.startPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        else {   // Max
            preEmpStr = "Max";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.endPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 11;

	sprintf(tmpN,"%s-%s-%s",testName[pt],couplingStr,preEmpStr);
	tester->DLogTestSubtitle(tmpN);


        // Input Pre-Emphasis
        for(double peValue = minPEValue; peValue <= maxPEValue; peValue+=resolPEValue )
        {
	    // Input swing
	    for(double vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue+=myOpt.resolVswing)
	    {
		// VIH and vswing
                serdes_levels(_pinId,0.0/*Vil*/, vihValue, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,
		              peValue/*emphasis*/, myOpt.startVod /*Vod*/, vihValue/2 /*vref*/, 1.0/*equalization*/);

	        for ( int uiIndex = 0; uiIndex < maxUIIndex; uiIndex++)
	        {
                     uii = realUISetup( uiIndex, uiSecond, vfyUIs11, vfyFreq11);

                    pinInfoTx.Start();
                    for ( EV_Pgid mypin = pinInfoTx.Next(); !pinInfoTx.Done(); mypin = pinInfoTx.Next())
	            {
                        pinTC = mypin.GetTCResource();
#if 0
	                if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#else
	                if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#endif
	                {
		            int pinOnCard = getPinNumberOnCard(pinTC);
		            int realChannel = getChanNum(pinTC);
		            int lane = getPinNumberOnCard(pinTC)/4;
		            int slot = getDigitalSlotNum(pinTC);
		            int bdrhref = 0;

		            //if ( (pinOnCard%4 == 1) ) {
                                boolean freqStatus = Freq.setFreq(mypin, uiSecond?(1/uii):uii);  // 4GHz - 250pS
	                        waitForBpestBusy(mypin, BPEST_ANY_BUSY);
	                        WaitWithSlotWrite(10000, slot);// Some delay to allow counter to finish

                                //status = checkFrequency(slot, realChannel, mypin, uiSecond?(1/uii):uii);

                                if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                                    printf("pinOnCard=%d, realChannel=%d, lane=%d, slot=%d.\n",pinOnCard, realChannel, lane, slot);
                                    printf("BFAULT=0x%x, LOOVCSR=0x%x, SERRORST=0x%x.\n", tr_read_int(0,BFAULT, mypin,NULL), tr_read_int(0,LOOVCSR, mypin,NULL), tr_read_int(0,SERRORST, mypin, NULL));
                                    printf("BEPEINH=0x%x. \n", tr_read_int(0,BPEINH, mypin,NULL));
                                    printf("freqStatus = %d.  Set Frequency = %6.4f Gbps. \n", freqStatus,uiSecond?(1.0e-9/uii):(uii*1.0e-9));
				}

                                tr_write_int(LOTXCSR, mypin, 0x5, 0);    // 0x0   -DIAG MODE   - 101

                                if ( myOpt.hsioSpecialBreakPoint == 1 )
                                    printf("LOTXCSR 0x1=0x%x, STXDPCTL 0xC3000=0x%x.\n", tr_read_int(0,LOTXCSR, mypin,NULL), tr_read_int(0,STXDPCTL, mypin,NULL) );
                                // 0x9: 8bit HF(1010 1010 1010 1010)
                                // 0xA: 8bit LF(1111 1111 0000 0000)
                                // 0xB: 8bit Mix Freq(0111 1010 1000 0101)
                                // 0xC: PRBS (2 ^ 31 w/o CID)
                                // 0xD: PRBS (2 ^ 31 w 80 CID)
                                // 0xE: All Ones
                                // 0xF: All Zeros
                                // When use HKA register
                                tr_write_int(LNSDBIST, mypin, 0x0, 0);
                                tr_write_int(STXIDSYM, mypin, 0x3FF, 0);  // Tx Idle Symbol register

                                if ( myOpt.hsioSpecialBreakPoint == 1 )  {
                                    printf("LNTXCTL0 = 0x%x. \n", tr_read_int(0, LNTXCTL0, mypin, NULL) );
                                    printf("LNSDBIST = 0x%x. \n", tr_read_int(0, LNSDBIST, mypin, NULL) );
                                    printf("LNSEL = 0x%x. \n", tr_read_int(0, LNSEL, mypin, NULL) );
                                    printf("STXIDSYM = 0x%x. \n", tr_read_int(0, STXIDSYM, mypin, NULL) );
                                }

				if ( enableDCCouple )
				    serdes_connect_pins (_pinId, EV_SERDES_DCL, 100e-6);
				else
				    serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);

                                if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                                   printf("AFter connect :: BDUTRLYCTL = 0x%x. \n", tr_read_int(0, BDUTRLYCTL, mypin, NULL) );
                                   printf("Error status :: SERRORST = 0x%x. \n",tr_read_int(0,SERRORST, mypin, NULL));
                                   printf(" EV_DUMP_LAPIS_SETTINGS = %p.\n", getenv("EV_DUMP_LAPIS_SETTINGS"));

	                           // Break here to measure or connect LeCroy
                                   printf("Break after closing the relays.............\n");
                                   EV_BreakPoint("Before Launcher");
                                }
			        // LeCroy setup
			        //leCroyStatus &= LeCroySetup(myOpt.userSelected_IPaddress, couplingStr, vihValue, 1.5, uiSecond?(1/uii):uii, slotNumForDly);

			        // Check for existence
			        if (leCroyStatus == true )
			        {
			            while ( access(resultsfilepath,F_OK) == -1 )
			            {
			            }
			            if ( access(resultsfilepath,F_OK) != -1 )
        		            {
				        // Read values
			                pFile = fopen(resultsfilepath,"r");
			                fscanf(pFile,"%f,%f,%f", &valueTj, &valueDj, &valueRj);
			                //fscanf(pFile,"%s %s %s", name1, name2, name3);
			                fclose(pFile);
	                            }
			            else {
		                        printf("File or path %s doesn't exist. \n", resultsfilepath);
        		            }
			        }

			        double tjValueResult = 0.0, rjValueResult = 0.0, djValueResult = 0.0;
			        double SpecTj = 60e-12, SpecRj = 10e-12, SpecDj = 30e-12; // pS
			        double highLimitTj = SpecTj, highLimitRj = SpecRj, highLimitDj = SpecDj;
			        if ( leCroyStatus )
			        {
			            tjValueResult = valueTj; // pS
		                    rjValueResult = valueRj; // pS
		                    djValueResult = valueDj; // pS
			        }
			        else {
			            tjValueResult = SpecTj/2; // pS
			            rjValueResult = SpecRj/2; // pS
			            djValueResult = SpecDj/2; // pS
			        }
        		        if ( EVt_CONNECTED_TO_TESTER )
			        {
	    	            	    snprintf(tmpJit,sizeof(tmpJit),"%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, uiSecond?(uii*1.0e+12):((1.0e+12)/uii));
			        }
			        else
			        {
	    	                    snprintf(tmpJit,sizeof(tmpJit),"SIM%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue,uiSecond?(uii*1.0e+12):((1.0e+12)/uii));
			        }

			        // read pin value
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, tjValueResult, 0.0, highLimitTj, U_ps,"Tj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, rjValueResult, 0.0, highLimitRj, U_ps,"Rj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, djValueResult, 0.0, highLimitDj, U_ps,"Dj", slot, pinOnCard );

				if ( enableDCCouple )     // DC Couple
				    serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);
		             //}  // Lane only
	                } // resource exist
	            }  // pin loop
                } // UI
	    } // Vih or Vswing
          } // Pre-Emphasis

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACCharTransmitter::transmitterEmbeddedPattern(PatternType pt, evPinIterator pinInfoAll,
                              evPinIterator pinInfoTx, evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple,
                              bool enablePreEmpChar, bool enableUISecondG)
{
	char tmpJit[80], tmpN[80];
   	int32 pinTC;
        int maxUIIndex, ePIndex, RxOn = 0;
        double maxPEValue, minPEValue, resolPEValue;
	bool status = true ; // pass
	bool leCroyStatus = false;
        bool tempStatus = true;
	const char* LeCroyOpVar;
        const char* couplingStr;
        const char* preEmpStr;
        if ( !DiagSupportLib::GetTaskParameter("LeCroyScopeName", LeCroyOpVar, "_NO_TASK_")) {
            cout << "DiagSupportLib::GetTaskParameter() for LeCroyScopeName could not be found" << endl ;
            return DcvFail;
        }

	// read test results
	FILE * pFile;
   	FILE * pFileSwap;
   	char pname [256] = "";
	float valueTj, valueDj, valueRj;
        char name1[256], name2[256], name3[256];
  	const char *resultsfilepath = "//hosts/mifs4.milpitas.credence.com/vol/dept/hydra/hydra3_share/results1.txt";
	int firstHsioRes = UTL_GetFirstHsioResource();
	int lastHsioRes = UTL_GetLastHsioResource();

	double deNom[6] = {1, 0.5, 0.25, 0.125, 0.0625, 0.03125};
        int subRate[6] = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5};
        int synthCtrl[6] = {0x8, 0x9, 0xA, 0xB, 0xC, 0xD};

        HsioDcvPattern HsioPat;

        // Need to get the first slot number for the delay WaitWithSlotWrite()
        pinInfoAll.Start();
        EV_Pgid currPin = pinInfoAll.Next();
        int32 hsioChan = currPin.GetTCResource(1);
        int slotNumForDly= getDigitalSlotNum( hsioChan);
        //////

        if ( ( myOpt.hsioSpecialBreakPoint == 999 ) || ( myOpt.hsioSpecialBreakPoint == 9999 ) )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( enableDCCouple )
            couplingStr = "DC";
        else
            couplingStr = "AC";

        if ( myOpt.enablePreEmpChar ) {
            preEmpStr = "Inc";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.startPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        else {   // Max
            preEmpStr = "Max";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.endPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 11;

	sprintf(tmpN,"%s-%s-%s",testName[pt],couplingStr,preEmpStr);
	tester->DLogTestSubtitle(tmpN);

        // Input Pre-Emphasis
        for(double peValue = minPEValue; peValue <= maxPEValue; peValue+=resolPEValue )
        {
	    // Input swing
	    for(double vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue+=myOpt.resolVswing)
	    {
		// VIH and vswing
                serdes_levels(_pinId,0.0 /* Vil*/, vihValue /*vih*/, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,
		               peValue /*emphasis*/, myOpt.startVod /*Vod*/, vihValue/2 /*vref*/,  1.0 /*equalization*/);

       		// Verify : 6.4Gbps, 6.25Gbps, 5.824Gbps, 5Gbps, 4.25Gbps, 3.4Gbps, 2.912Gbps, 1.650Gbps, 1.456Gbps, 1.0Gbps, 0.1Gbps (11-UI )
	        for ( int uiIndex = 0; uiIndex < maxUIIndex; uiIndex++)
	        {
                    uii = realUISetup( uiIndex, uiSecond, vfyUIs11, vfyFreq11);
                    // Load Pattern
                    if ( ( peValue < minPEValue ) || ( vihValue > myOpt.startVswing ) || ( uiIndex > 0 ) || ( pt > NORMALP ) )
                        loadOK = HsioPat.dcvPatReload(tempPattern);
                    else
   	                loadOK = HsioPat.dcvPatLoad(tempPattern);

                    if ( !loadOK ) {
                        cout << " Couldn't load HSIO pattern " << tempPattern << endl;;
                        return DcvFail;
                    }
                    bool freqStatus = Freq.setFreq(_pinId, uiSecond?(1/uii):uii);  // 4GHz - 250pS
                   WaitWithSlotWrite(10000, slotNumForDly);// wait 10mS for settling	

                    if ( !freqStatus )
                        printf(" Can't set required frequency %6.3f Gbps.\n", uiSecond?(1.0e-9/uii):(uii*1.0e-9));

	            if ( enableDCCouple )    // DC Couple
	                serdes_connect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                    else
		        serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);

                    if ( HsioPat.dcvPatLaunch(false, 0))  // 100mS
                    {
                        if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                            EV_BreakPoint("After launch .....");
                        }

                        pinInfoTx.Start();
                        for ( EV_Pgid mypin = pinInfoTx.Next(); !pinInfoTx.Done(); mypin = pinInfoTx.Next())
	                {
                            pinTC = mypin.GetTCResource();
#if 0
	                    if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#else
	                    if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#endif
	                    {
		                int pinOnCard = getPinNumberOnCard(pinTC);
		                int realChannel = getChanNum(pinTC);
		                int slot = getDigitalSlotNum(pinTC);

		                //if ( (pinOnCard%4 == 1) ) {
                                    if ( myOpt.hsioSpecialBreakPoint == 1 ) {
        		                EV_BreakPoint("Per Pin Break. .......");
        			    }

			            // LeCroy setup
			            leCroyStatus &= LeCroySetup(myOpt.userSelected_IPaddress,  couplingStr, vihValue, 1.5, uiSecond?(1/uii):uii, slotNumForDly);
			            WaitWithSlotWrite(3000000, slotNumForDly);// wait 3000mS for settling	

			            // Check for existence
			            if (leCroyStatus == true )
			            {
			                while ( access(resultsfilepath,F_OK) == -1 )
			                { }
			                if ( access(resultsfilepath,F_OK) != -1 )
        		                {
				            // Read values
			                    pFile = fopen(resultsfilepath,"r");
			                    fscanf(pFile,"%f,%f,%f", &valueTj, &valueDj, &valueRj);
			                    //fscanf(pFile,"%s %s %s", name1, name2, name3);
			                    fclose(pFile);
	                                }
			                else {
		                            printf("File or path %s doesn't exist. \n", resultsfilepath);
        		                }
			            }

			            double tjValueResult = 0.0, rjValueResult = 0.0, djValueResult = 0.0;
			            double SpecTj = 60e-12, SpecRj = 10e-12, SpecDj = 30e-12; // pS
			            double highLimitTj = SpecTj, highLimitRj = SpecRj, highLimitDj = SpecDj;
			            if ( leCroyStatus )
			            {
			                tjValueResult = valueTj; // pS
		                        rjValueResult = valueRj; // pS
		                        djValueResult = valueDj; // pS
			            }
			            else {
			                tjValueResult = SpecTj/2; // pS
			                rjValueResult = SpecRj/2; // pS
			                djValueResult = SpecDj/2; // pS
			            }
        		            if ( EVt_CONNECTED_TO_TESTER )
			            {
	    	            	        snprintf(tmpJit,sizeof(tmpJit),"%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, uiSecond?(uii*1.0e+12):((1.0e+12)/uii));
			            }
			            else
			            {
	    	                        snprintf(tmpJit,sizeof(tmpJit),"SIM%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue,uiSecond?(uii*1.0e+12):((1.0e+12)/uii));
			            }

			            // read pin value
	    		            status &= tester->DLog (10000+realChannel+1, tmpJit, tjValueResult, 0.0, highLimitTj, U_ps,"Tj", slot, pinOnCard );
	    		            status &= tester->DLog (10000+realChannel+1, tmpJit, rjValueResult, 0.0, highLimitRj, U_ps,"Rj", slot, pinOnCard );
	    		            status &= tester->DLog (10000+realChannel+1, tmpJit, djValueResult, 0.0, highLimitDj, U_ps,"Dj", slot, pinOnCard );
		                //}  // Lane only
	                    } // resource exist
	                }  //  Per Tx pin
                    } // In launcher pattern
		    if ( enableDCCouple )    // DC Couple
		        serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                } // UI
	    } // Vih or Vswing
          } // Pre-Emphasis

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACCharTransmitter::LoopbackEmbeddedPattern(PatternType pt, evPinIterator pinInfoAll,
                              evPinIterator pinInfoTx, evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple,
                              bool enablePreEmpChar, bool enableUISecondG)
{
	char tmpJit[80], tmpN[80];
   	int32 pinTC;
        int maxUIIndex, ePIndex, RxOn = 0;
        double maxPEValue, minPEValue, resolPEValue;
	bool status = true; // pass
	bool leCroyStatus = false;
        bool tempStatus = true;
        //bool uiSecond = false;
	const char* LeCroyOpVar;
        const char* couplingStr;
        const char* preEmpStr;
        if ( !DiagSupportLib::GetTaskParameter("LeCroyScopeName", LeCroyOpVar, "_NO_TASK_")) {
            	cout << "DiagSupportLib::GetTaskParameter() for LeCroyScopeName could not be found" << endl ;
			return DcvFail;
        }
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

        // Need to get the first slot number for the delay WaitWithSlotWrite()
        pinInfoAll.Start();
        EV_Pgid currPin = pinInfoAll.Next();
        int32 hsioChan = currPin.GetTCResource(1);
        int slotNumForDly= getDigitalSlotNum( hsioChan);
        //////

	// read test results
	FILE * pFile;
   	FILE * pFileSwap;
   	char pname [256] = "";
	float valueTj, valueDj, valueRj;
        char name1[256], name2[256], name3[256];
  	const char *resultsfilepath = "//hosts/mifs4.milpitas.credence.com/vol/dept/hydra/hydra3_share/results1.txt";

	double deNom[6] = {1, 0.5, 0.25, 0.125, 0.0625, 0.03125};
        int subRate[6] = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5};
        int synthCtrl[6] = {0x8, 0x9, 0xA, 0xB, 0xC, 0xD};

        if ( enableDCCouple )
            couplingStr = "DC";
        else
            couplingStr = "AC";

        if ( myOpt.enablePreEmpChar ) {
            preEmpStr = "Inc";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.startPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        else {   // Max
            preEmpStr = "Max";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.endPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        if ( myOpt.enableUISweep ) {
            printf("Decide maxUIIndex --- enableUISecondG = %d. \n", enableUISecondG);
            uiSecond = false;
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 11;

	sprintf(tmpN,"%s-%s-%s",testName[pt],couplingStr,preEmpStr);
	tester->DLogTestSubtitle(tmpN);

        if ( ( myOpt.embeddedPatternIndex >= 10) && ( myOpt.embeddedPatternIndex <= 13 ) )
	    ePIndex = 1;
        else if ( ( myOpt.embeddedPatternIndex >= 20) && ( myOpt.embeddedPatternIndex <= 21 ) )
	    ePIndex = 2;
        else
	    ePIndex = myOpt.embeddedPatternIndex;

        // pre-emp
        for(double peValue = minPEValue; peValue <= maxPEValue; peValue+=resolPEValue )
        {
            // vih/vil
	    for(double vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue+=myOpt.resolVswing)
	    {
                serdes_levels(_pinId,0.0 /* Vil*/, vihValue /*vihValue vih*/, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,
		               peValue /*emphasis*/, myOpt.startVod /*Vod*/, vihValue/2 /*vref*/,  1.0 /*equalization*/);
                //tr_write_int(LOTXIPK, TxPins, 0xF8, 0);
                //tr_write_int(LOTXPRPKSD, TxPins, peValue, 0);
                //tr_write_int(LOTXPRPKSI, TxPins, peValue, 0);

		// Temp test before run
	        charUtils hwsetup(TxPins, RxPins);
                if ( myOpt.enableTemperatureTest )
	            tempStatus = hwsetup.testTemperature(_pinId);

       		// Verify : 6.4Gbps, 6.25Gbps, 5.824Gbps, 5Gbps, 4.25Gbps, 3.4Gbps, 2.912Gbps, 1.650Gbps, 1.456Gbps, 1.0Gbps, 0.1Gbps (11-UI )
	        for ( int uiIndex = 0; uiIndex < maxUIIndex; uiIndex++)
	        {
                    if ( myOpt.hsioSpecialBreakPoint == 1 )
                        printf("uiSecond = %d. VSwing = %6.4f. myOpt.enablePreEmpChar = %d. \n", uiSecond, vihValue, myOpt.enablePreEmpChar);
                    uii = realUISetup( uiIndex, uiSecond, vfyUIs11, vfyFreq11);
 // All slots TX
                    boolean freqStatus = Freq.setFreq(_pinId,uiSecond?(1/uii):uii); // 4GHz - 250pS
                    //boolean freqStatus = Freq.setFreq(_pinId,uiSecond?(1.0e-9/uii):uii );  // 4GHz - 250pS
                    WaitWithSlotWrite(10000, slotNumForDly);// wait 10mS for settling. some delay to allow counter to finish	

                    // SETUP TX (Lapis0or1 ) SD or BDRAM
                    //uiSecond = false;
                    if ( myOpt.hsioSpecialBreakPoint == 1 )
                        printf("freqStatus = %d.  Set Frequency = %6.4f Gbps. \n", freqStatus, uiSecond?(1.0e-9/uii):(uii*1.0e-9));

                    EV_Pgid myTxpin, myRxpin;

                    pinInfoTx.Start();
                    for ( EV_Pgid mypin = pinInfoTx.Next(); !pinInfoTx.Done(); mypin = pinInfoTx.Next())
	            {
                         pinTC = mypin.GetTCResource();
#if 0
	                 if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes)) {
#else
	                 if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes)) {
#endif
		             int pinOnCard = getPinNumberOnCard(pinTC);
                             if (isDriverChannel(pinTC)) {  //  1-5-9-13-17-21-25-29
                                 printf("Tx - pinOnCard = %d.\n", pinOnCard );
                                 myTxpin = mypin;
                             }
                         }
                    }
                    pinInfoRx.Start();
                    for ( EV_Pgid mypin = pinInfoRx.Next(); !pinInfoRx.Done(); mypin = pinInfoRx.Next())
	            {
                         pinTC = mypin.GetTCResource();
#if 0
	                 if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes)) {
#else
	                 if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes)) {
#endif
		             int pinOnCard = getPinNumberOnCard(pinTC);
                             if (!isDriverChannel(pinTC)) {  // 3-7-11-15-19-23-27-31
                                 printf("Rx - pinOnCard = %d.\n", pinOnCard );
                                 myRxpin = mypin;
                             }
                         }
                    }

                    tr_write_int( SSDRCSR, myTxpin, 0x8, 0 );
                    tr_write_int( SSDRCSR, myRxpin, 0xC, 0 );  // 0x8-Tx channel, 0xA-Rx Compare Expect Memory, 0xC-Rx Acquisition data

                    if ( myOpt.hsioSpecialBreakPoint == 1 ) {
		    printf("SDLOGIX=0x%x \n", tr_read_int(0, SDLOGIX, myRxpin, NULL));
                    printf("SDLOGCTL=0x%x, SDLOGDA0=0x%x, SDLOGDA1=0x%x.\n", tr_read_int(0, SDLOGCTL, myRxpin, NULL), tr_read_int(0, SDLOGDA0, myRxpin, NULL), tr_read_int(0, SDLOGDA1, myRxpin, NULL));
                    printf("SDLOGDA2=0x%x, SDLOGDA3=0x%x, SDLOGDA4=0x%x.\n", tr_read_int(0, SDLOGDA2, myRxpin, NULL), tr_read_int(0, SDLOGDA3, myRxpin, NULL), tr_read_int(0, SDLOGDA4, myRxpin, NULL));
                    printf("SDLOGIX=0x%x, SDONEST=0x%x, \n", tr_read_int(0, SDLOGIX, myRxpin, NULL), tr_read_int(0, SDONEST, myRxpin, NULL));
		    }


                     // Lapis Pre-Emp
                     if ( tr_read_int(0,LNTXCTL0, myTxpin,NULL)&0x6 != 0x6 )
                         tr_write_int( LNTXCTL0, myTxpin, 0xE, 0 );    // PRE-EMP - Max
                     if ( tr_read_int(0,LNRXCTL0, myRxpin,NULL)&0x3 != 0x3 )
                         tr_write_int( LNRXCTL0, myRxpin, 0x7, 0 );    // EQ - Max

		     //SEGORD_START_ADDR
                     // LOAD_SEGORD_START_ADDR('d510);
 		     // Set Play list -----------------------------------------------------------------------------
    // TX ****************  start address of the SDRAM Tx Segment Drive Data
                     // BRAM
                     int b,d;
                     if ( myOpt.embeddedPatternIndex == 0 ) {
                         // bit lock
                         tr_write_int(STXBRIX, myTxpin, 0x0, 0);
                         for ( b=0; b < 8000; b++)  {
                             tr_write_int(STXBRD, myTxpin, 0x2AA02AA, 0);
                         }
                         // adress 8000
                         for ( b=0; b < 80; b++)  {
                             tr_write_int(STXBRD, myTxpin, 0x3E003E0, 0);
                             tr_write_int(STXBRD, myTxpin, 0x01F001F, 0);
                         }
                         //address 8160
                     }
                     // SDRAM
                     else if ( myOpt.embeddedPatternIndex == 6 ) {
                         // bit lock
                         tr_write_int(SSDRIX, myTxpin, 0x0, 0);
                         for ( b=0; b < 8000; b++)  {
                             tr_write_int(SSDRDA, myTxpin, 0x2AA02AA, 0);
                         }
                         // adress 8000
                         for ( b=0; b < 80; b++)  {
                             tr_write_int(SSDRDA, myTxpin, 0x3E003E0, 0);
                             tr_write_int(SSDRDA, myTxpin, 0x01F001F, 0);
                         }
                         //address 8160
                    }

                    if ( myOpt.hsioSpecialBreakPoint == 99 ) {
                        if ( myOpt.embeddedPatternIndex == 0 ) {
                            tr_write_int( STXBRIX, myTxpin, 0x0, 0 );    //
                            for ( b=0; b < 8160; b++)
                                printf("STXBRIX=0x%x, STXBRD=0x%x\n", tr_read_int(0, STXBRIX, myTxpin, NULL), tr_read_int(0, STXBRD, myTxpin, NULL) );
                        }
                        else if ( myOpt.embeddedPatternIndex == 6 ) {
                            printf("SSDRCSR=0x%x.\n", tr_read_int(0, SSDRCSR, myTxpin, NULL));
                            tr_write_int( SSDRIX, myTxpin, 0x0, 0 );    //
                            for ( b=0; b < 8160; b++)
                                printf("SSDRIX=0x%x, SSDRDA=0x%x\n", tr_read_int(0, SSDRIX, myTxpin, NULL), tr_read_int(0, SSDRDA, myTxpin, NULL) );
		        }
                    }

 		     // Set Play list -----------------------------------------------------------------------------
    // TX ****************  start address of the SDRAM Tx Segment Drive Data
                     tr_write_int ( STXSOSTADR, myTxpin, 0x1FE, 0);  // 10'b  - d'510  - SD_TX_SEGORD_START_ADDR
                     // SET_IDLE_SYMBOL(10'b00_0000_0001);
                     // set IDLE symbol
                     tr_write_int ( STXIDSYM, myTxpin, 0x1, 0);        //10'b  - SD_TX_ID_SYM
                     // set Pin List for all TX pins
                     // LOAD_TX_SEGORD(510, 8, 0, 0);  // bit lock
                     // Load TX segment order
                     tr_write_int ( STXSOIX, myTxpin, 0x1FE, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SO_DATA_RAM
                     tr_write_int ( STXSODA, myTxpin, 0x20011400, 0);  // rpt-8, lastseg-0, segdef-0,
                     // LOAD_TX_SEGORD(511, 0, 1, 1);  // bit lock
                     tr_write_int ( STXSOIX, myTxpin, 0x1FF, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SO_DATA_RAM
                     //tr_write_int ( STXSODA, myTxpin, 0x20003C01, 0);  // rpt-1, lastseg-1, segdef-1
                     tr_write_int ( STXSODA, myTxpin, 0x20001C01, 0);  // rpt-0(loop), lastseg-1, segdef-1
                     // LOAD_TX_SEGDEF(0, 'TX_REF_OFF,'TX_PLOG_ON, 'TX_OOB_OFF,1,'TX_JITTER_OFF,100,1000);
                     // Load TX SegDef RAM
                     tr_write_int ( STXSLIX, myTxpin, 0, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SL_DATA_RAM
                     tr_write_int ( STXSAIX, myTxpin, 0, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SA_DATA_RAM
                     tr_write_int ( STXSPIX, myTxpin, 0, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SP_DATA_RAM
                     tr_write_int ( STXSLDA, myTxpin, 0x3E8, 0);  // 32'b, Segment Length - d'1000(0x3E8)
                     // 5080(127*40 - 0x13D8)  - prbs7-508(1FC) - prbs15-131068(1FFFC) -
                     //                          prbs23-33554428(1FFFFFC) - prbs31-8589934588(1FFFFFFFC)
                     tr_write_int ( STXSADA, myTxpin, 0x1D46, 0);  // 12'b, PLOG-off, REP-off, Jitter-Off, SrcIndex-1, OOB-OFF
                     tr_write_int ( STXSPDA, myTxpin, 0x64, 0);  // 32'b, TX Segment Pointer RAM  - d'100
                     // LOAD_TX_SEGDEF(1, 'TX_REF_OFF,'TX_PLOG_ON, 'TX_OOB_OFF,2,'TX_JITTER_OFF,800,1700);
                     tr_write_int ( STXSLIX, myTxpin, 1, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SL_DATA_RAMSRCDA =0x0
                     tr_write_int ( STXSAIX, myTxpin, 1, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SA_DATA_RAM
                     tr_write_int ( STXSPIX, myTxpin, 1, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SP_DATA_RAM
                     tr_write_int ( STXSLDA, myTxpin, 0x6A4, 0);  // 32'b, Segment Length  d'1700(0x6A4)
                     // 5080(127*40 - 0x13D8)
                     tr_write_int ( STXSADA, myTxpin, 0x1D4A, 0);  // 12'b, PLOG-off, REP-off, Jitter-Off, SrcIndex-2, OOB-OFF
                     tr_write_int ( STXSPDA, myTxpin, 0x320, 0);  // 32'b, TX Segment Pointer RAM - d'800(0x320)
                     // LOAD_TX_DATASRC(1, 'TX_TOGGLE);
                     // TX Data Src RAM
                     tr_write_int ( STXDSRCIX, myTxpin, 0x1, 0);  // 4'b, TX  Data Source Select Index
                     // 0-BRAM, 1-PRBS(7/15/23/31 by SDPATHCTRL),2-Toggle,3-1's,4-0's,5-K285,6-SDRAM
                     tr_write_int ( STXDSRCDA, myTxpin, 0x2 /*ePIndex*/, 0);  // Toggle - TX Data Source Sel Data
                     // LOAD_TX_DATASRC(2, 'TX_PRBS);
                     // TX Data Src RAM
                     tr_write_int ( STXDSRCIX, myTxpin, 0x2, 0);  // 4'b, TX  Data Source Select Index
                     // 0-BRAM, 1-PRBS(7/15/23/31 by SDPATHCTRL),2-Toggle,3-1's,4-0's,5-K285,6-SDRAM
                     tr_write_int ( STXDSRCDA, myTxpin, ePIndex, 0);  // PRBS7 - TX Data Source Sel Data
                     // LOAD_TX_DATASRC('NEXT_LOC, 'TX_BRAM)
                     // 0-BRAM, 1-PRBS(7/15/23/31 by SDPATHCTRL),2-Toggle,3-1's,4-0's,5-K285,6-SDRAM
                     tr_write_int ( STXDSRCDA, myTxpin, ePIndex, 0);  // BRAM - TX Data Source Sel Data -- WHY???

    //* RX **************************      Setup RX or Lapis1or0, SDRAM1, BRAM1
                     // Set Pin List
                     // Set Match to
                     // 'SET_MATCH_T0(match_To)SRCDA =0x0
                     // RX Seg Order
                     tr_write_int ( SRXSOSTADR, myRxpin, 0x1FE, 0);  // 10'b  - d'510  - SD_RX_SEGORD_START_ADDR
                     // 'LOAD_RX_SEGORD(510, 8, 0, 0);
                     tr_write_int ( SRXSOIX, myRxpin, 0x1FE, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SO_DATA_RAM
                     tr_write_int ( SRXSODA, myRxpin, 0x20011400, 0);  // rpt-8, lastseg-0, segdef-0,
                     // 'LOAD_RX_SEGORD(511, 0, 1, 1);
                     tr_write_int ( SRXSOIX, myRxpin, 0x1FF, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SO_DATA_RAM
                     //tr_write_int ( SRXSODA, myRxpin, 0x20003C01, 0);  // rpt-1, lastseg-1, segdef-1
                     tr_write_int ( SRXSODA, myRxpin, 0x20001C01, 0);  // rpt-0, lastseg-1, segdef-1
                     // 32'b, Segment Length - d'1000
                     tr_write_int ( SRXSLIX, myRxpin, 0, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SL_DATA_RAM
                     tr_write_int ( SRXSAIX, myRxpin, 0, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SA_DATA_RAM
                     tr_write_int ( SRXSPIX, myRxpin, 0, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SP_DATA_RAM
                     tr_write_int ( SRXSLDA, myRxpin, 0x3E8, 0);  // 32'b, Segment Length  d'1000(0x3E8), 8000(0x1f40)
                      // 5080(127*40 - 0x13D8)  - prbs7-508(1FC) - prbs15-131068(1FFFC) -
                     //                          prbs23-33554428(1FFFFFC) - prbs31-8589934588(1FFFFFFFC)
                     // org-AA546    BRAM,    PRBS,    TGL,     All1,    ALL0, K285, SDRAM
                     // No-Compare - 0xAA542, 0xAA546, 0xAA54A, 0xAA54E, 0xAA552, 0xAA556, 0xAA55A
                     // Compare    - 0xAA543, 0xAA547, 0xAA54B, 0xAA54F, 0xAA553, 0xAA557, 0xAA55B
                     unsigned int rxsada;
                     switch ( myOpt.embeddedPatternIndex ) {
                         case 0: rxsada = 0xAA542; break;
                         case 1: case 10: case 11: case 12: case 13: rxsada = 0xAA546; break;
                         case 2: case 20: case 21: rxsada = 0xAA54A; break;
                         case 4: rxsada = 0xAA552; break;
                         case 5: rxsada = 0xAA556; break;
                         case 6: rxsada = 0xAA55A; break;
                         case 3: default: rxsada = 0xAA54E; break;  // All High
                     }
                     tr_write_int ( SRXSADA, myRxpin, rxsada, 0);  // 12'b, DLOG-off, REP-off, Jitter-Off, SrcIndex-1-PRBS, OOB-OFF, CMP-OFF
                     tr_write_int ( SRXSPDA, myRxpin, 0x64, 0);  // 32'b, TX Segment Pointer RAM  - d'100
                     // 'LOAD_RX_SEGDEF(0, 'RX_DEC_OFF, 'RX_DLOG_ON,'RX_COMPACQ_ON, 'RX_PRBS, 'RX_SRCH_OFF, 'RX_SYM0, 800, 1600);
                     tr_write_int ( SRXSLIX, myRxpin, 1, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SL_DATA_RAM
                     tr_write_int ( SRXSAIX, myRxpin, 1, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SA_DATA_RAM
                     tr_write_int ( SRXSPIX, myRxpin, 1, 0);  // 10'b, This index auto increments on every wr or rd to SD_TX_SP_DATA_RAM
                     tr_write_int ( SRXSLDA, myRxpin, 0x640, 0);  // 32'b, Segment Length  d'1600(0x640)
                      // 5080(127*40 - 0x13D8)  - prbs7-508(1FC) - prbs15-131068(1FFFC) -
                     //                          prbs23-33554428(1FFFFFC) - prbs31-8589934588(1FFFFFFFC)
                     // No-Compare - 0xBA542, 0xBA546, 0xBA54A, 0xBA54E, 0xBA552, 0xBA556, 0xBA55A
                     // Compare    - 0xBA543, 0xBA547, 0xBA54B, 0xBA54F, 0xBA553, 0xBA557, 0xBA55B
                     switch ( myOpt.embeddedPatternIndex ) {
                         case 0: rxsada = 0xBA543; break;
                         case 1: case 10: case 11: case 12: case 13: rxsada = 0xBA547; break;
                         case 2: case 20: case 21: rxsada = 0xBA54B; break;
                         case 4: rxsada = 0xBA553; break;
                         case 5: rxsada = 0xBA557; break;
                         case 6: rxsada = 0xBA55B; break;
                         case 3: default: rxsada = 0xBA54F; break;  // All High
                     }
                     tr_write_int ( SRXSADA, myRxpin, rxsada, 0);  // 12'b, DLOG-on, REP-off, Jitter-Off, SrcIndex-1-PRBS, OOB-OFF, CMP-ON
                     tr_write_int ( SRXSPDA, myRxpin, 0x320, 0);  // 32'b, TX Segment Pointer RAM - d'800
                     // RX Tracking Seg Order
                     // 'LOAD_TR_SEGORD(510, 8, 0, 0);
#if 0
??????????????????????
                     tr_write_int ( SRXTRSOIX, myRxpin, 0x1FE, 0);
                     tr_write_int ( S 1-5-9-13-17-21-25-29
RXTRSODA, myRxpin, 0x20011400, 0);  // rpt-8, lastseg-0, segdef-0,
                     // 'LOAD_TR_SEGORD(511, 0, 1, 1);
                     tr_write_int ( SRXTRSOIX, myRxpin, 0x1FF, 0);
                     //tr_write_int ( SRXTRSODA, myRxpin, 0x20003C01, 0);  // rpt-1, lastseg-1, segdef-1
                     tr_write_int ( SRXTRSODA, myRxpin, 0x20001C01, 0);  // rpt-0, lastseg-1, segdef-1
                     // RX Tracking SegDef Table
                     // 'LOAD_TR_SEGDEF(0, 'RX_DEC_OFF, 'RX_TRACK_SELF, 1000);
                     tr_write_int ( SRXTRSLIX, myRxpin, 0, 0);  // 10'b,
                     tr_write_int ( SRXTRSAIX, myRxpin, 0, 0);  // 10'b,
                     tr_write_int ( SRXTRSLDA, myRxpin, 0x3E8, 0);  // 32'b, Segment Length - d'1000(0x3E8)
                     tr_write_int ( SRXTRSADA, myRxpin, 0x2A, 0);  // 5'b, Dec-off, Track-Self    // No track 0x2D
                     // 'LOAD_TR_SEGDEF(1, 'RX_DEC_OFF, 'RX_TRACK_SELF, 1600);
                     tr_write_int ( SRXTRSLIX, myRxpin, 1, 0);  // 10'b,
                     tr_write_int ( SRXTRSAIX, myRxpin, 1, 0);  // 10'b,
                     tr_write_int ( SRXTRSLDA, myRxpin, 0x640, 0);  // 32'b, Segment Length - d'1600(0x640)
                     tr_write_int ( SRXTRSADA, myRxpin, 0x2A, 0);  // 5'b,  Dec-off, Track-Self  // No Track 0x2D
#endif
                     // Adjust Rx Latency
                     //unsigned int rx40 = tr_read_int (0, SRX40LAT, myRxpin, NULL);
                     //tr_write_int ( SRX40LAT, myRxpin, rx40 | 0x6, 0);

//

                     if ( myOpt.hsioSpecialBreakPoint == 1 )
                         EV_BreakPoint("Before STXDPCTL ....");
                     // Setup PRBSSSD
                     // SRXPRBSSD  - Different seed for lanes
                     pinInfoTx.Start();
                     for ( EV_Pgid mypin = pinInfoTx.Next(); !pinInfoTx.Done(); mypin = pinInfoTx.Next())
	             {
                         pinTC = mypin.GetTCResource();
#if 0
	                 if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#else
	                 if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#endif
                         {
		             int pinOnCard = getPinNumberOnCard(pinTC);

                             if (isDriverChannel(pinTC)) {
		                 if ( pinOnCard == 5 )
                                     // Measure Pin
                                     tr_write_int(STXPRBSSD, mypin, 0x1, 0);   // PRBS Seed
                                 else
                                     // Negihbor Pins
                                     tr_write_int(STXPRBSSD, mypin, 0x1, 0);   // PRBS Seed
                                     //tr_write_int(STXPRBSSD, mypin, 0x513679AC, 0);   // PRBS Seed

                                 tr_write_int(STXDPCTL, mypin, 0xAA814, 0);   // C : DisparityON, 4 : Disparity Off
                                 switch ( myOpt.embeddedPatternIndex ) {
		                 case 1 : case 10:
                     	             tr_write_int(STXDPCTL, mypin, 0x4, 0);     // PRBS7
                                     break;
			         case 11 :
                     	             tr_write_int(STXDPCTL, mypin, 0x5, 0);     // PRBS15
                                     break;
			         case 12 :
                     	             tr_write_int(STXDPCTL, mypin, 0x6, 0);     // PRBS23
                                     break;
		                 case 13 :
                     	             tr_write_int(STXDPCTL, mypin, 0x7, 0);     // PRBS31
                                     break;
			         case 2 : case 20:
                     	             tr_write_int(STXDPCTL, mypin, 0x2000, 0);  // Toggle 01
                                     break;
		                 case 21 :
                     	             tr_write_int(STXDPCTL, mypin, 0x3000, 0);  // Toggle 10
                                     break;
			         case 0: case 3 : case 4 : case 5 : case 6:
                                 default:
                                     break;
                                 }
                                 if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                                     printf("PRBS Seed - STXPRBSSD = 0x%x. Channels = %d. \n", tr_read_int(0, STXPRBSSD, mypin, NULL), pinOnCard );
                                     EV_BreakPoint("After STXDPCTL ....");
                                 }
                             }
                         }
                     } // Tx PRBSSEED and STXDPCTL
                     if ( myOpt.hsioSpecialBreakPoint == 1 )
                         EV_BreakPoint("Before SRXDPCTL ....");
                     // SRXPRBSSD  - Different seed for lanes
//
                     pinInfoRx.Start();
                     for ( EV_Pgid mypin = pinInfoRx.Next(); !pinInfoRx.Done(); mypin = pinInfoRx.Next())
	             {
                         pinTC = mypin.GetTCResource();
#if 0
	                 if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#else
	                 if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#endif
	                 {
		             int pinOnCard = getPinNumberOnCard(pinTC);
                             if ( pinOnCard == 23 )
                                 tr_write_int ( SRXPRBSSD, myRxpin, 0x1, 0);
                             else
                                 tr_write_int ( SRXPRBSSD, myRxpin, 0x1, 0);
                                 //tr_write_int ( SRXPRBSSD, myRxpin, 0x513679AC, 0);
		             // Set ComPACQ_Mode // 18'b, 0x17024(Toggle10), 0x15024(Toggle01),
                             //                     0x15024(PRBS7), 0x15025(PRBS15), 0x15026(PRBS23), 0x15027(PRBS31)
                             //if (  pinOnCard%4 == 1 ) {   // 3
                             if (!isDriverChannel(pinTC)) {  // 3-7-11-15-19-23-27-31
                                 tr_write_int ( SSDRCMPSA, myRxpin, 0x320, 0);  // Compare  8000*0x320

                                 // WCOM(bit5-4-3) - 100(compare no log). 101(log BRAM, No Compare) , 110(log SDRAM, No compare)
                                 //                      0x15024            0x1502C         0c15034
                                 unsigned int srxdpctl;
                                 if ( myOpt.compmodeCompareOrAcquisition == 0 )   // default Compare No Log
                                         srxdpctl = 0x15024;
                                 else {
                                     if (  myOpt.embeddedPatternIndex == 0 )
                                         srxdpctl = 0x1502C;
                                     else if (  myOpt.embeddedPatternIndex == 6 )
                                         srxdpctl = 0x15034;
                                 }

                                 tr_write_int ( SRXDPCTL, mypin, srxdpctl, 0);
                                 WaitWithSlotWrite(250000, slotNumForDly);// wait 250mS for settling	

                                 switch ( myOpt.embeddedPatternIndex ) {
		                 case 1 : case 10:
                     	             tr_write_int(SRXDPCTL, mypin, 0x4, 0);     // PRBS7
                                     break;
			         case 11 :
                     	             tr_write_int(SRXDPCTL, mypin, 0x5, 0);     // PRBS15
                                     break;
			         case 12 :
                     	             tr_write_int(SRXDPCTL, mypin, 0x6, 0);     // PRBS23
                                     break;
		                 case 13 :
                     	             tr_write_int(SRXDPCTL, mypin, 0x7, 0);     // PRBS31
                                     break;
			         case 2 : case 20:
                     	             tr_write_int(SRXDPCTL, mypin, 0x2000, 0);  // Toggle 01
                                     break;
		                 case 21 :
                     	             //tr_write_int(SRXDPCTL, mypin, 0x3000, 0);  // Toggle 10
                     	             tr_write_int(SRXDPCTL, mypin, 0x2000, 0);  // Toggle 01
                                     break;
			         case 0: case 3 : case 4 : case 5 : case 6:
                                 default:
                                     break;
                                 }
                                 // SRXIDSYM
                                 tr_write_int ( SRXIDSYM, mypin, 0x1, 0);
                                 if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                                     printf("PRBS Seed - SRXPRBSSD = 0x%x. Channels = %d. \n", tr_read_int(0, SRXPRBSSD, mypin, NULL), pinOnCard );
                                     EV_BreakPoint("After SRXDPCTL ....");
                                 }
                             }
                         }
                     } // Rx PRBSSEED and RXDPCTL

                     // Train FIFOs
                     tr_write_int ( SCPUCSR, myRxpin, 0x3, 0);  // Bypass resource
                     tr_write_int ( LNSEL, myRxpin, 0xF0, 0);  // select lane 4-7
                     tr_write_int ( LNCTRL1, myRxpin, 0x3, 0);  // RXMOON0_ARM_ON
                     tr_write_int ( SCPUCSR, myRxpin, 0x2, 0);  // Resource loaded

                     // Drive Mode
                     tr_write_int(LOTXCSR, myTxpin, 0x5, 0);    // 0x0   -DIAG MODE   - 101
                     // Comparator mode : Differential 0x2, Common 0x3
                     // 7654 32 10
                     // wPVPEwTDwCS  - 0xFA ( Pre-em Max + Diff-Term Enable + Diff Compare )
                     tr_write_int(LORXCSR, myRxpin, 0xFA, 0);    // 0x0   -DIAG MODE   - 101

                     // Launch the SD into HKA   FMT-0x16
     //** Tx
                     int inc=0;
                        tr_write_int(SLNCHCTL, myTxpin, 0x2, 0);   // Bit 1 - HK Tx data from playlist
                        // Polling
                        while (( tr_read_int(0, STXLNCHST, myTxpin, NULL)& 0x1 ) != 0x1 )
                        {
                            if ( !EVt_CONNECTED_TO_TESTER )
                                break;
                            WaitWithSlotWrite(1, slotNumForDly);// wait 1uS for settling	

                            inc++;
                            if ( inc > 999999 )
                                break;
                        };
                        WaitWithSlotWrite(100, slotNumForDly);// wait 100uS for settling	

                        // SD Tx PRIME  ??? NEED THIS ??
                        tr_write_int(SLNCHCTL, myTxpin, 0x1000, 0);   // Bit 12 - PRIME the SDRAM

                        if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                            printf("STXLNCHST = 0x%x. inc=%d. \n", tr_read_int(0, STXLNCHST, myTxpin, NULL), inc );
                            printf(" After Home Keep Alive Tx ..\n");
                        }
    // Rx
                        tr_write_int(BCHSEL, myRxpin, 0xC0000, 0);   // select Rx4_P and Rx4_N
                        inc = 0;
                        tr_write_int(SLNCHCTL, myRxpin, 0x2, 0);   // Bit 1 - HK Rx prepare to receive rx data from Lapis
                        while (( tr_read_int(0, SRXLNCHST, myRxpin, NULL)& 0x1 ) != 0x1 )
                        {
                            if ( !EVt_CONNECTED_TO_TESTER )
                                break;
                            WaitWithSlotWrite(1, slotNumForDly);// wait 1uS for settling	

                            inc++;
                            if ( inc > 999999 )
                                break;
                        };
                        WaitWithSlotWrite(100, slotNumForDly);// wait 100uS for settling	

                        // SD Rx PRIME  ??? NEED THIS ??
                        tr_write_int(SLNCHCTL, myRxpin, 0x1000, 0);   // Bit 12 - PRIME the SDRAM


                        if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                            printf("SRXLNCHST = 0x%x. inc=%d. \n", tr_read_int(0, SRXLNCHST, myRxpin, NULL), inc );
                            printf(" After Home Keep Alive Rx...\n");
                        }

                        // 3. Close the relays
			if ( enableDCCouple )    // DC Couple
			    serdes_connect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                        else
			    serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                        // Launch
                        // 4. Launch the SD FPGA
                        unsigned int currentSetup = tr_read_int(0, SLNCHCTL, _pinId, NULL);
                        tr_write_int(SLNCHCTL,myTxpin, 0x1 | currentSetup , 0);   // Bit 0 - LC
                        tr_write_int(SLNCHCTL,myRxpin, 0x1 | currentSetup , 0);   // Bit 0 - LC

                   if ( myOpt.hsioSpecialBreakPoint == 1 ) {
          	       printf("After Launch:: SLNCHCTL = 0x%x. \n", tr_read_int(0, SLNCHCTL, _pinId, NULL) );
		       EV_BreakPoint("ALL - - - After Launch");
                   }
                   if ( myOpt.enableTemperatureTest ) {
                       printf(" After Launch :: Temp \n");
	               tempStatus = hwsetup.testTemperature(_pinId);          //PATK285, PRBS7, and so on
                   }

                   // Acqusition or Expect data
                   if ( myOpt.hsioSpecialBreakPoint == 99 ) {
                        if ( myOpt.embeddedPatternIndex == 0 ) {
                            tr_write_int( SRXBRIX, myRxpin, 0x0, 0 );    //
                            for ( b=0; b < 8160; b++)
                                printf("RX::SRXBRIX=0x%x, SRXBRD=0x%x. \n", tr_read_int(0, SRXBRIX, myRxpin, NULL), tr_read_int(0, SRXBRD, myRxpin, NULL) );
                        }
                        else if ( myOpt.embeddedPatternIndex == 6 ) {
                            printf("RX::SSDRCSR=0x%x. \n", tr_read_int(0, SSDRCSR, myRxpin, NULL));
                            tr_write_int( SSDRIX, myRxpin, 0x320, 0 );    //
                            for ( b=0; b < 8160; b++)
                                printf("RX::SSDRIX=0x%x, SSDRDA=0x%x. \n", tr_read_int(0, SSDRIX, myRxpin, NULL), tr_read_int(0, SSDRDA, myRxpin, NULL) );
                                //printf("RX::SSDRDA=0x%x. \n", tr_read_int(0, SSDRDA, myRxpin, NULL) );
		        }
                   }

                    // Measure Waveform or Compare Data for Rx Pins
                    pinInfoRx.Start();
                    for ( EV_Pgid mypin = pinInfoRx.Next(); !pinInfoRx.Done(); mypin = pinInfoRx.Next())
	            {
                        pinTC = mypin.GetTCResource();
                        int inc = 0;
#if 0
	                if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#else
	                if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#endif
	                {
		            int pinOnCard = getPinNumberOnCard(pinTC);
		            int realChannel = getChanNum(pinTC);
		            int lane = getPinNumberOnCard(pinTC)/4;
		            int slot = getDigitalSlotNum(pinTC);
		            int bdrhref = 0;

                            if ( (!isDriverChannel(pinTC)) && ( pinOnCard >= 17 ) ) {  // 3-7-11-15-19-23-27-31
			        // LeCroy setup
			        //leCroyStatus &= LeCroySetup(myOpt.userSelected_IPaddress,  couplingStr, vihValue, 1.5, uiSecond?(1/uii):uii, slotNumForDly);

				WaitWithSlotWrite(500000, slotNumForDly);// wait 500mS for settling	
                              
				unsigned int readRxError = tr_read_int(0, SERRORST, mypin, NULL) & 0xAFFFFF;
                                printf("vod=%6.4f, SERRORST = 0x%x. \n", myOpt.startVod, readRxError);
				// Do or read fail count
	        		unsigned int failCount = tr_read_int(0, SFLCOUNT, mypin, NULL) & 0xFFFFFFFF;
	        		// first fail location
	        		unsigned int failLoc0 = tr_read_int(0, SFIRSTFL0, mypin, NULL) & 0xFFFFFFFF;
	        		unsigned int failLoc1 = tr_read_int(0, SFIRSTFL1, mypin, NULL) & 0x3FFFFFF;
                                const char *pname;
                                switch ( myOpt.embeddedPatternIndex ) {
                                    case 1: case 10: pname = testName[0];
                                        break;
                                    case 11: pname = testName[1];
                                        break;
                                    case 12: pname = testName[2];
                                        break;
                                    case 13: pname = testName[3];
                                        break;
                                    case 2: case 20: pname = testName[4];
                                        break;
                                    case 21: pname = testName[5];
                                        break;
                                    case 3: pname = testName[6];
                                        break;
                                    case 4: pname = testName[7];
                                        break;
                                    case 5: pname = testName[15];
                                        break;
                                    case 0: pname = "BRAM";
                                        break;
                                    case 6: pname = "SDRAM";
                                        break;
                                    default:
                                        pname = testName[6];
                                        break;
                                }
                                printf("DataSource=%s, SFLCOUNT=0x%x, SFIRSTFL0=0x%x, SFIRSTFL1=0x%x.\n", pname, failCount, failLoc0, failLoc1);
                    if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                                printf("SDLOGIX=0x%x \n", tr_read_int(0, SDLOGIX, mypin, NULL));
                                printf("SDLOGCTL=0x%x, SDLOGDA0=0x%x, SDLOGDA1=0x%x.\n", tr_read_int(0, SDLOGCTL, mypin, NULL), tr_read_int(0, SDLOGDA0, mypin, NULL), tr_read_int(0, SDLOGDA1, mypin, NULL));
                                printf("SDLOGDA2=0x%x, SDLOGDA3=0x%x, SDLOGDA4=0x%x.\n", tr_read_int(0, SDLOGDA2, mypin, NULL), tr_read_int(0, SDLOGDA3, mypin, NULL), tr_read_int(0, SDLOGDA4, mypin, NULL));
                                printf("SDLOGIX=0x%x, SDONEST=0x%x, \n", tr_read_int(0, SDLOGIX, mypin, NULL), tr_read_int(0, SDONEST, mypin, NULL));
                    }
			        // Check for existence
			        if (leCroyStatus == true )
			        {
			            while ( access(resultsfilepath,F_OK) == -1 )
			            {
			            }
			            if ( access(resultsfilepath,F_OK) != -1 )
        		            {
				        // Read values
			                pFile = fopen(resultsfilepath,"r");
			                fscanf(pFile,"%f,%f,%f", &valueTj, &valueDj, &valueRj);
			                //fscanf(pFile,"%s %s %s", name1, name2, name3);
			                fclose(pFile);
	                            }
			            else {
		                        printf("File or path %s doesn't exist. \n", resultsfilepath);
        		            }
			        }

			        double tjValueResult = 0.0, rjValueResult = 0.0, djValueResult = 0.0;
			        double SpecTj = 60e-12, SpecRj = 10e-12, SpecDj = 30e-12; // pS
			        double highLimitTj = SpecTj, highLimitRj = SpecRj, highLimitDj = SpecDj;
			        if ( leCroyStatus )
			        {
			            tjValueResult = valueTj; // pS
		                    rjValueResult = valueRj; // pS
		                    djValueResult = valueDj; // pS
			        }
			        else {
			            tjValueResult = SpecTj/2; // pS
			            rjValueResult = SpecRj/2; // pS
			            djValueResult = SpecDj/2; // pS
			        }
        		        if ( EVt_CONNECTED_TO_TESTER )
			        {
	    	            	    snprintf(tmpJit,sizeof(tmpJit),"%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, uiSecond?(uii*1.0e+12):((1.0e+12)/uii));
			        }
			        else
			        {
	    	                    snprintf(tmpJit,sizeof(tmpJit),"SIM%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue,uiSecond?(uii*1.0e+12):((1.0e+12)/uii));
			        }

			        // read pin value
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, tjValueResult, 0.0, highLimitTj, U_ps,"Tj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, rjValueResult, 0.0, highLimitRj, U_ps,"Rj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, djValueResult, 0.0, highLimitDj, U_ps,"Dj", slot, pinOnCard );
		            }  // Lane only
	                } // resource exist
	            }  //  EV_Pgid

		    inc=0;
                    // 5. Halt the SD FPGA
                    tr_write_int(SLNCHCTL, _pinId, 0x4, 0);   // Bit 2 - HALT
          	    if ( myOpt.hsioSpecialBreakPoint == 1 ) {
          	       	printf("After HALT:: SLNCHCTL = 0x%x. \n", tr_read_int(0, SLNCHCTL, _pinId, NULL) );
          	       	EV_BreakPoint("ALL - - - After CPU Halt");
                    }

                    if ( myOpt.enableTemperatureTest ) {
          	       	printf("After CPU Halt");
	                tempStatus = hwsetup.testTemperature(_pinId);
                    }
		    if ( enableDCCouple )    // DC Couple
                    {
		        serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                    }

                } // UI
	    } // Vih or Vswing
          } // Pre-Emphasis

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}
DcvStatus ACCharTransmitter::transmitterJitterInjection(PatternType pt, evPinIterator pinInfoAll,
                              evPinIterator pinInfoTx, evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple,
                              bool enablePreEmpChar, bool enableUISecondG)
{
	char tmpJit[80], tmpN[80];
   	int32 pinTC;
        int maxUIIndex;
        double maxPEValue, minPEValue, resolPEValue;
	bool status = true ; // pass
	bool leCroyStatus = true ; // pass
	const char* LeCroyOpVar;
        const char* couplingStr;
        const char* preEmpStr;
        if ( !DiagSupportLib::GetTaskParameter("LeCroyScopeName", LeCroyOpVar, "_NO_TASK_")) {
            	cout << "DiagSupportLib::GetTaskParameter() for LeCroyScopeName could not be found" << endl ;
			return DcvFail;
        }
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

        // Need to get the first slot number for the delay WaitWithSlotWrite()
        pinInfoAll.Start();
        EV_Pgid currPin = pinInfoAll.Next();
        int32 hsioChan = currPin.GetTCResource(1);
        int slotNumForDly= getDigitalSlotNum( hsioChan);
        //////

	// read test results
	FILE * pFile;
   	FILE * pFileSwap;
   	char pname [256] = "";
	float valueTj, valueDj, valueRj;
        char name1[256], name2[256], name3[256];
  	const char *resultsfilepath = "//hosts/mifs4.milpitas.credence.com/vol/dept/hydra/hydra3_share/results1.txt";

	double deNom[6] = {1, 0.5, 0.25, 0.125, 0.0625, 0.03125};
        int subRate[6] = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5};
        int synthCtrl[6] = {0x8, 0x9, 0xA, 0xB, 0xC, 0xD};

        HsioDcvPattern HsioPat;

        if ( ( myOpt.hsioSpecialBreakPoint == 999 ) || ( myOpt.hsioSpecialBreakPoint == 9999 ) )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( enableDCCouple )
            couplingStr = "DC";
        else
            couplingStr = "AC";

        if ( myOpt.enablePreEmpChar ) {
            preEmpStr = "Inc";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.startPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        else {
            preEmpStr = "Max";
            maxPEValue = myOpt.endPEFloat;
            minPEValue = myOpt.endPEFloat;
            resolPEValue = myOpt.resolPEFloat;
        }
        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 11;

	sprintf(tmpN,"%s-%s-%s",testName[pt],couplingStr,preEmpStr);
	tester->DLogTestSubtitle(tmpN);


        // Need Jitter type, Amplitude, UI
        // STXSADA   -  Bit 8-7    Enable Jitter
        // tr_write_int ( STXSADA, mypin, 0x1D46, 0);  // 12'b, PLOG-On, REP-off, Jitter-Off, SrcIndex-1, OOB-OFF
        // tr_write_int ( STXSADA, mypin, 0x1D4A, 0);  // 12'b, PLOG-On, REP-off, Jitter-Off, SrcIndex-2, OOB-OFF
        // SJITTERCSR
	// SJITTERDA
	// SJITTERIX
        // DIAGLO ???
        // LORST  - bit 1   reset Jitter Generator RAM register

        // Input Pre-Emphasis
        for(double peValue = minPEValue; peValue <= maxPEValue; peValue+=resolPEValue )
        {
	    // Input swing
	    for(double vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue+=myOpt.resolVswing)
	    {
                serdes_levels(_pinId, 0.0, vihValue, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,
		              peValue/*emphasis*/, myOpt.startVod /*Vod*/, vihValue/2 /*vref*/, 1.0/*equalization*/);

	        for ( int uiIndex = 0; uiIndex < maxUIIndex; uiIndex++)
	        {
		    uii = realUISetup( uiIndex, uiSecond, vfyUIs11, vfyFreq11);
                    // Load Pattern
                    if ( ( peValue < minPEValue ) || ( vihValue > myOpt.startVswing ) || ( uiIndex > 0 ) || ( pt > NORMALP ) )
                        loadOK = HsioPat.dcvPatReload(tempPattern);
                    else
   	                loadOK = HsioPat.dcvPatLoad(tempPattern);
                    if ( !loadOK ) {
                        cout << " Couldn't load HSIO pattern " << tempPattern << endl;;
                        return DcvFail;
                    }
       		    // Verify : 6.4Gbps, 6.25Gbps, 5.824Gbps, 5Gbps, 4.25Gbps, 3.4Gbps, 2.912Gbps, 1.650Gbps, 1.456Gbps, 1.0Gbps, 0.1Gbps (11-UI )
                    bool freqStatus = Freq.setFreq(_pinId, uiSecond?(1/uii):uii);  // 4GHz - 250pS
                    WaitWithSlotWrite(10000, slotNumForDly);// wait 10mS for settling	

                    if ( !freqStatus )
                        printf(" Can't set required frequency %6.3f Gbps.\n", uiSecond?(1.0e-9/uii):(uii*1.0e-9));

		    if ( myOpt.enableDCCouple )    // DC Couple
		        serdes_connect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                    else
		        serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);

                    if ( HsioPat.dcvPatLaunch(false, 0))  // 0mS
                    {
                        if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                            EV_BreakPoint("After launch .....");
                        }

                    pinInfoTx.Start();
                    for ( EV_Pgid mypin = pinInfoTx.Next(); !pinInfoTx.Done(); mypin = pinInfoTx.Next())
	            {
                        pinTC = mypin.GetTCResource();
#if 0
	                if ( utl->IsResourceInstalled(pinTC) && ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#else
	                if ( ( pinTC >= firstHsioRes ) && ( pinTC <= lastHsioRes))
#endif
	                {
		            int pinOnCard = getPinNumberOnCard(pinTC);
		            int realChannel = getChanNum(pinTC);
		            int slot = getDigitalSlotNum(pinTC);
		            int bdrhref = 0;

		            if (isDriverChannel(pinTC)) {
				if ( myOpt.enableDCCouple )    // DC Couple
				    serdes_connect_pins (_pinId, EV_SERDES_DCL, 100e-6);
                                else
				    serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);

	                        // Break here to measure or connect LeCroy
                                if ( myOpt.hsioSpecialBreakPoint == 1 ) {
        	                    EV_BreakPoint("Per Pin Loop");
                                }

			        // LeCroy setup
			        leCroyStatus &= LeCroySetup(myOpt.userSelected_IPaddress,  couplingStr, vihValue, 1.5, uiSecond?(1/uii):uii, slotNumForDly);
			        WaitWithSlotWrite(300000, slotNumForDly);// wait 300mS for settling	


			        // Check for existence
			        if (leCroyStatus == true )
			        {
			            while ( access(resultsfilepath,F_OK) == -1 )
			            {
			            }
			            if ( access(resultsfilepath,F_OK) != -1 )
        		            {
				        // Read values
			                pFile = fopen(resultsfilepath,"r");
			                fscanf(pFile,"%f,%f,%f", &valueTj, &valueDj, &valueRj);
			                //fscanf(pFile,"%s %s %s", name1, name2, name3);
			                fclose(pFile);
	                            }
			            else {
		                        printf("File or path %s doesn't exist. \n", resultsfilepath);
        		            }
			        }

			        double tjValueResult = 0.0, rjValueResult = 0.0, djValueResult = 0.0;
			        double SpecTj = 60e-12, SpecRj = 10e-12, SpecDj = 30e-12; // pS
			        double highLimitTj = SpecTj, highLimitRj = SpecRj, highLimitDj = SpecDj;
			        if ( leCroyStatus )
			        {
			            tjValueResult = valueTj; // pS
		                    rjValueResult = valueRj; // pS
		                    djValueResult = valueDj; // pS
			        }
			        else {
			            tjValueResult = SpecTj/2; // pS
			            rjValueResult = SpecRj/2; // pS
			            djValueResult = SpecDj/2; // pS
			        }
        		        if ( EVt_CONNECTED_TO_TESTER )
			        {
	    	            	    snprintf(tmpJit,sizeof(tmpJit),"%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, uiSecond?(uii*1.0e+12):((1.0e+12)/uii));
			        }
			        else
			        {
	    	                    snprintf(tmpJit,sizeof(tmpJit),"SIM%s-%s Tx-PE_%2.1f_Vih_%5.3fV-UI_%6.3fpS", tmpN, testTitle.c_str(), (myOpt.enablePreEmpChar)?peValue:0x1f,vihValue, uiSecond?(uii*1.0e+12):((1.0e+12)/uii));
			        }

			        // read pin value
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, tjValueResult, 0.0, highLimitTj, U_ps,"Tj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, rjValueResult, 0.0, highLimitRj, U_ps,"Rj", slot, pinOnCard );
	    		        status &= tester->DLog (10000+realChannel+1, tmpJit, djValueResult, 0.0, highLimitDj, U_ps,"Dj", slot, pinOnCard );
		             }  // Lane only
	                } // resource exist
	            }  // pin loop
                   } // Launch loop
                   else {
                       printf(" Couldn't launch HSIO pattern ...\n");
                       return DcvFail;
                   }
                   // stop
		   patStop = HsioPat.dcvPatStop();
		   if ( myOpt.enableDCCouple )    // DC Couple
		       serdes_disconnect_pins (_pinId, EV_SERDES_DCL, 100e-6);

                } // UI
	    } // Vih or Vswing
        } // Pre-Emphasis

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACCharTransmitter::Test()
{
        DcvStatus status = DcvPass;
        EV_Pgid currPinPair;
        EV_Pgid currTxPgId = ev_PG_Allocate(BASE_SHMINFO);
        EV_Pgid currRxPgId = ev_PG_Allocate(BASE_SHMINFO);
	char tmp[80], tmpN[80];
   	int32 pinTC;
        bool enablePreEmpChar = false;
        bool enableUISecondG = false;
        bool enableDCCouple = false;
        if ( DiagSupportLib::GetTaskParameter("EnableDCCoupleGlobal", enableDCCouple, "_NO_TASK_")) {}
        if ( DiagSupportLib::GetTaskParameter("EnablePreEmpCharGlobal", enablePreEmpChar, "_NO_TASK_")) {}
        if ( DiagSupportLib::GetTaskParameter("EnableUISecondGlobal", enableUISecondG, "_NO_TASK_")) {}

	utl = UTL_RESOURCE_MANAGER::instance();
        DiagLoaders loadPat;
        DiagNormalRun runPat(NULL, NULL);
	clearPatternTimingfileNames();
        int hsioChant;

        HsioPinGroupFilter filtByPair(_pinId, 1); //16 per board    _pinId - from SMC+ pineditor
	evPinIterator pinInfoAll(filtByPair.DlogGroup());
        HsioPinGroupFilter filtByLane(_pinId, 2); //8 per board  1-5-9-13-17-21-25-29
	evPinIterator pinInfoTx(filtByLane.DlogGroup());
	evPinIterator pinInfoRx(filtByPair.DlogGroup());
        pinInfoAll.Start();
	for (currPinPair = pinInfoAll.Next(); !pinInfoAll.Done(); currPinPair = pinInfoAll.Next()) {
	    int hsioChan1 = currPinPair.GetTCResource(1);
	    if (isDriverChannel(hsioChan1)) //for driver resources
	        currTxPgId +=currPinPair; // ch0,4,8,12,16,20,24,28 Tx
            else currRxPgId +=currPinPair;    // ch2,6,10,14,18,22,26,30 Rx
            hsioChant = hsioChan1;
	}
        // For Phoenix
        EV_Pgid pg = _pinId;
        setDefaultCal(hsioChant);
        dcv_load_hsio_cal(false);
        serdes_voltage_ppmu(pg, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 0.1);

	PatternType ptStart, ptEnd;
        switch( enableTransmitterTest ) {
            case hsioTransmitterNoisesEnable:
            case hsioTransmitterNoisesRefClkEnable:
            case hsioTransmitterHKALnBistEnable:
            case hsioTransmitterJitterInjectionEnable:
                ptStart = NORMALP;
                ptEnd = NORMALP;
                //ptEnd = K285SUB1;
                break;
            case hsioTransmitterEmbeddedEnable:
            case hsioTxRxLoopbackEmbeddedEnable:
            default:
                ptStart = ETOGGLE10;
                ptEnd = ETOGGLE10;
                break;
        }

	for (PatternType pt = ptStart; pt <= ptEnd; pt = PatternType(pt+1)) {
            if ( enableTransmitterTest == hsioTransmitterNoisesEnable )
                status = transmitterNormalPattern(pt, pinInfoAll, pinInfoTx, pinInfoRx, currTxPgId, currRxPgId, enableDCCouple, enablePreEmpChar, enableUISecondG);
            if ( enableTransmitterTest == hsioTransmitterNoisesRefClkEnable )
                status = transmitterNormalPatternHP8561E(pt, pinInfoAll, pinInfoTx, pinInfoRx, currTxPgId, currRxPgId, enableDCCouple, enablePreEmpChar, enableUISecondG);
	    if ( enableTransmitterTest == hsioTransmitterEmbeddedEnable )
                status = transmitterEmbeddedPattern(pt, pinInfoAll, pinInfoTx, pinInfoRx, currTxPgId, currRxPgId, enableDCCouple, enablePreEmpChar, enableUISecondG);
	    if ( enableTransmitterTest == hsioTxRxLoopbackEmbeddedEnable )
                status = LoopbackEmbeddedPattern(pt, pinInfoAll, pinInfoTx, pinInfoRx, currTxPgId, currRxPgId, enableDCCouple, enablePreEmpChar, enableUISecondG);
	    if ( enableTransmitterTest == hsioTransmitterHKALnBistEnable )
                status = transmitterHKALnBistPattern(pt, pinInfoAll, pinInfoTx, pinInfoRx, currTxPgId, currRxPgId, enableDCCouple, enablePreEmpChar, enableUISecondG);
	    if ( enableTransmitterTest == hsioTransmitterJitterInjectionEnable )
                status = transmitterJitterInjection(pt, pinInfoAll, pinInfoTx, pinInfoRx, currTxPgId, currRxPgId, enableDCCouple, enablePreEmpChar, enableUISecondG);
        }
        ev_PG_Deallocate((int)currTxPgId);   // deallocate
        ev_PG_Deallocate((int)currRxPgId);   // deallocate
	return status ;
}

 bool ACCharTransmitter::LeCroySetup(const char* LeCroyOpVar, const char* commentStr, double vihValue, double vswingValue, double uiOrFrequency, int slotNumForDly)
{
	char *ip_address;
	int sockfd;
	char outbuf[MAX_ST];
	char findPattern[MAX_ST];
	char inbuf[MAX_ST];

        time_t rawtime;
        time( &rawtime);
        char dtr[128];
        char ndtr[128];
        char ctimeBuf[32];
        sprintf(dtr,"%s",ctime_r(&rawtime, ctimeBuf));
        int i, j;
        for ( i=j=0; i < dtr[i] != '\0';i++) {
            if ( (dtr[i] == ' ') || (dtr[i] == ':') || ( dtr[i] == '\n') ) {
            }
            else {
		ndtr[j] = dtr[i];
                //printf("ndtr[%d]=%s.\n", j, ndtr);
                j++;
            }
        }
        ndtr[j]='\0';  /// last end of line
        //printf("time1=%s\n", ndtr);


	snprintf(inbuf,sizeof(inbuf),"%s",LeCroyOpVar);
	char *lasts(0);
	ip_address = strtok_r(inbuf,"'", &lasts);
	sockfd=LECROY_TCP_connect(ip_address, MAX_TCP_CONNECT);
	if (sockfd<0) {
	    printf("\nCould not connect to the scope on IP: %s\n",ip_address);
	    return false;
	}
	if ( sockfd >= 0 ) {
	    strcpy(outbuf,"*idn?\n");
	    LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s", outbuf);

	    LECROY_TCP_read(sockfd, inbuf, sizeof(inbuf), MAX_TCP_READ);
	    //printf ("Scope returned:\n%s", inbuf);

	    // Level setup
#if 0
	    strcpy(outbuf,"C1:vdiv");
	    char sr[16];
	    sprintf(sr, " %f",vihValue);
	    strcat(outbuf,sr);    // double to String ???

	    LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s from socketID: %d.\n", outbuf, sockfd);
	    strcpy(outbuf,"C2:vdiv 0.35");
	    LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s\n", outbuf);
	    strcpy(outbuf,"VBS 'app.SaveRecall.Setup.PanelFilename=\"ST_Demo_JI_Setup.lss\"'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s\n", outbuf);
	    strcpy(outbuf,"VBS 'app.SaveRecall.Setup.DoRecallPanel'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s\n", outbuf);
#endif

	    // Hang in somewhere
	    strcpy(outbuf,"VBS 'app.WaitUntilIdle(5)'");
	    LECROY_TCP_write(sockfd, outbuf);
	    WaitWithSlotWrite(500000, slotNumForDly);// wait 500mS for settling	

	    //LECROY_TCP_write(sockfd, "VBS 'app.WaitUntilIdle(5)'");
	    //printf ("Request to scope:\n%s\n", outbuf);
	    strcpy(outbuf, "VBS 'app.Acquisition.TriggerMode=\"Auto\"'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //LECROY_TCP_write(sockfd, "VBS 'app.Acquisition.TriggerMode=\"Auto\"'");
	    //printf ("Request to scope:\n%s\n", outbuf);
	    strcpy(outbuf, "VBS 'app.Acquisition.Acquire(350, true)'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //LECROY_TCP_write(sockfd, "VBS 'app.Acquisition.Acquire(350, true)'");
	    //printf ("Request to scope:\n%s\n", outbuf);

	    //strcpy(outbuf, "VBS 'app.SDA.ClearSweeps'");
	    //LECROY_TCP_write(sockfd, outbuf);
	    strcpy(outbuf, "VBS 'app.SDA.EyeThresholdFind'");
	    LECROY_TCP_write(sockfd, outbuf);
	    WaitWithSlotWrite(10000000, slotNumForDly);// wait 10S for settling	

	    strcpy(outbuf, "VBS 'app.SDA.RefThresholdFind'");
	    LECROY_TCP_write(sockfd, outbuf);
	    WaitWithSlotWrite(10000000, slotNumForDly);// wait 10S for settling	
	    strcpy(outbuf, "VBS 'app.SDA.FindFrequency'");
	    LECROY_TCP_write(sockfd, outbuf);
	    WaitWithSlotWrite(10000000, slotNumForDly);// wait 10S for settling	
	    strcpy(outbuf, "VBS 'app.WaitUntilIdle(5)'");
	    LECROY_TCP_write(sockfd, outbuf);
	    WaitWithSlotWrite(5000000, slotNumForDly);// wait 5S for settling	
	    strcpy(findPattern, "VBS 'app.SDA.FindPattern'");
	    //strcpy(findPattern, "VBS 'app.SDA.PatternLength 127'");   // PRBS7
	    LECROY_TCP_write(sockfd, findPattern);   // Need time or Write ???
	    WaitWithSlotWrite(30000000, slotNumForDly);// wait 30S for settling	

	    strcpy(outbuf, "VBS 'app.Acquisition.Acquire(350, true)'");
	    LECROY_TCP_write(sockfd, outbuf);

	    //LECROY_TCP_write(sockfd, "VBS 'app.SDA.FindFrequency'");
	    //printf ("Request to scope:\n%s\n", outbuf);
	    strcpy(outbuf, "VBS 'app.WaitUntilIdle(5)'");
	    LECROY_TCP_write(sockfd, outbuf);
	    WaitWithSlotWrite(1000000, slotNumForDly);// wait 1S for settling	

	    //LECROY_TCP_write(sockfd, "VBS 'app.WaitUntilIdle(5)'");
	    //printf ("Request to scope:\n%s\n", outbuf);
	    strcpy(outbuf, "VBS 'app.Acquisition.TriggerMode=\"Stopped\"'");
	    LECROY_TCP_write(sockfd, outbuf);
	    WaitWithSlotWrite(5000000, slotNumForDly);// wait 5S for settling	

	    //LECROY_TCP_write(sockfd, "VBS 'app.Acquisition.TriggerMode=\"Stopped\"'");
	    //printf ("Request to scope:\n%s\n", outbuf);

	    strcpy(outbuf, "VBS 'set fso=CreateObject(\"Scripting.FileSystemObject\")'");
	    //LECROY_TCP_write(sockfd, "VBS 'set fso=CreateObject(\"Scripting.FileSystemObject\")'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s\n", outbuf);
	    strcpy(outbuf, "VBS 'Const OPEN_FILE_FOR_APPENDING=2'");  // APPENDING 8, ReadOnly 1, Overwrite 2
	    //LECROY_TCP_write(sockfd, "VBS 'Const OPEN_FILE_FOR_APPENDING=8'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s\n", outbuf);
  	    strcpy(outbuf, "VBS 'set MyFile=fso.OpenTextFile(\"K:\\hydra\\hydra3_share\\results1.txt\",2,True)'");
	    //strcpy(outbuf, "VBS 'set MyFile=fso.OpenTextFile(\"S:\\Misc\\results1.txt\",8,True)'");
	    //LECROY_TCP_write(sockfd, "VBS 'set MyFile=fso.OpenTextFile(\"S:\\Misc\\results1.txt\",8,True)'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s\n", outbuf);
// Doesn't work ************************************************
	//LECROY_TCP_write(sockfd, "VBS 'myvalue=app.Measure.P4.Statistics(\"max\").Result.Value*1e12'");
	//LECROY_TCP_write(sockfd, "VBS 'app.WaitUntilIdle(5)'");
	//LECROY_TCP_write(sockfd, "VBS 'myvalue1=app.Measure.P5.Statistics(\"max\").Result.Value*1e12'");
	//LECROY_TCP_write(sockfd, "VBS 'app.WaitUntilIdle(5)'");
	//LECROY_TCP_write(sockfd, "VBS 'myvalue2=app.Acquisition.Channels(\"C1\").VerScale'");
	//LECROY_TCP_write(sockfd, "VBS 'myvalue3=app.Acquisition.Channels(\"C2\").VerOffset'");
	//strcpy(outbuf, "VBS 'myvalue2=app.Acquisition.C1.VerScale'");   // D each function it appears in.)
	//LECROY_TCP_write(sockfd, outbuf);
	//strcpy(outbuf, "VBS 'myvalue3=app.Acquisition.C2.VerOffset'");  // Doesn't work
	//LECROY_TCP_write(sockfd, outbuf);
	//LECROY_TCP_write(sockfd, "VBS 'MyFile.Write(myvalue&\",\"&myvalue1&\",\"&myvalue2&\",\"&myvalue3&\",\"'");
	//LECROY_TCP_write(sockfd, "VBS 'MyFile.WriteLine(myvalue2&\",\"&myvalue3&\",\"'");
//**********************************
            // should wait till everythings done.
            strcpy(outbuf, "VBS 'app.WaitUntilIdle(5)'");
            LECROY_TCP_write(sockfd, outbuf);
            WaitWithSlotWrite(5000000, slotNumForDly);// wait 5S for settling	

// Doesn't work
	//strcpy(outbuf, "VBS 'MyFile.WriteLine(app.Acquisition.Channels(\"C2\").VerOffset&\",\")'");
	//LECROY_TCP_write(sockfd, outbuf);
	//strcpy(outbuf, "VBS 'MyFile.Write(app.Acquisition.C1.VerScale&\",\")'");
	//LECROY_TCP_write(sockfd, outbuf);
	//LECROY_TCP_write(sockfd, "VBS 'MyFile.Write(\"123.56\")'");    ///  It works fine

//strcpy(outbuf, "VBS 'MyFile.WriteLine(\",\"&\"2345.234567\"&\",\")'");    ///  It works fine
	//LECROY_TCP_write(sockfd, outbuf);
	//strcpy(outbuf, "VBS 'MyFile.WriteLine(\"P1=\"&app.Measure.P1.Statistics(\"max\").Result.Value&\",\")'");
	//strcpy(outbuf, "VBS 'MyFile.WriteLine(\"P1=\"&app.Measure.P1.Statistics(\"max\").Result.Value&\",P4=\"&app.Measure.P4.Statistics(\"max\").Result.Value&\",P5=\"&app.Measure.P5.Statistics(\"max\").Result.Value&\",\")'");
	//LECROY_TCP_write(sockfd, outbuf);
	    // Tj, Rj, and Dj
	    //strcpy(outbuf, "VBS 'MyFile.WriteLine(app.Measure.P1.Statistics(\"max\").Result.Value&\",\"&app.Measure.P2.Statistics(\"max\").Result.Value&\",\"&app.Measure.P3.Statistics(\"max\").Result.Value&\",\")'");
	    //strcpy(outbuf, "VBS 'MyFile.WriteLine(app.Measure.P1.Statistics(\"max\").Result.Value&\",\"&app.Measure.P3.last.Result.Value&\",\"&app.Measure.P2.last.Result.Value&\",\")'");
	    strcpy(outbuf, "VBS 'MyFile.WriteLine(app.Measure.P1.Statistics(\"max\").Result.Value&\",\"&app.Measure.P3.last.Result.Value&\",\"&app.Measure.P2.last.Result.Value&\",\"&app.Measure.P7.last.Result.Value&\",\"&app.Measure.P8.last.Result.Value&\",\")'");
	    LECROY_TCP_write(sockfd, outbuf);
	    // Need write time for LeCroy
	    WaitWithSlotWrite(5000000, slotNumForDly);// wait 5S for settling	

//Doesn't work
	//LECROY_TCP_write(sockfd, "VBS 'MyFile.WriteLine(\"P1=\"&app.Measure.P1.Statistics(\"max\").Result.Value&\",P4=\"&app.Measure.P4.Statistics(\"max\").Result.Value&\",P5=\"&app.Measure.P5.Statistics(\"max\").Result.Value&\",\")'");
	//strcpy(outbuf, "VBS 'MyFile.WriteLine(\"P4=\"&app.Measure.P4.Statistics(\"max\").Result.Value&\",\")'");
	//LECROY_TCP_write(sockfd, outbuf);
	//LECROY_TCP_write(sockfd, "VBS 'MyFile.WriteLine(\"P4=\"&app.Measure.P4.Statistics(\"max\").Result.Value&\",\")'" );
	//strcpy(outbuf, "VBS 'MyFile.WriteLine(\"P5=\"&app.Measure.P5.Statistics(\"max\").Result.Value&\",\")'");
	//LECROY_TCP_write(sockfd, outbuf);
	//LECROY_TCP_write(sockfd, "VBS 'MyFile.WriteLine(\"P5=\"&app.Measure.P5.Statistics(\"max\").Result.Value&\",\")'" );
	    strcpy(outbuf, "VBS 'app.WaitUntilIdle(5)'");
	    LECROY_TCP_write(sockfd, outbuf);
	    WaitWithSlotWrite(500000, slotNumForDly);// wait 500mS for settling	

	    strcpy(outbuf, "VBS 'MyFile.Close'");
	    LECROY_TCP_write(sockfd, outbuf);
	    strcpy(outbuf, "VBS 'set fso=Nothing'");
	    LECROY_TCP_write(sockfd, outbuf);

	    strcpy(outbuf, "VBS 'app.HardCopy.Destination=\"File\"'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //strcpy(outbuf, "VBS 'app.HardCopy.Directory=\"S:\\Misc\\\"'");
  	    strcpy(outbuf, "VBS 'app.HardCopy.Directory=\"K:\\hydra\\hydra3_share\\\"'");
	    LECROY_TCP_write(sockfd, outbuf);
	    strcpy(outbuf, "VBS 'app.HardCopy.HardCopyArea=\"DSOWindow\"'");
	    LECROY_TCP_write(sockfd, outbuf);
	    strcpy(outbuf, "VBS 'app.HardCopy.ImageFileFormat=\"TIFF\"'");
	    LECROY_TCP_write(sockfd, outbuf);

	    strcpy(outbuf,"VBS 'app.HardCopy.PreferredFilename=\"wf_");
	    char sr[16];
	    sprintf(sr,"%4.3fGbps",uiOrFrequency*1.0e-9);
            //printf("sr=%s.\n", outbuf);
	    strcat(outbuf,sr);
	    strcat(outbuf,commentStr);
	    strcat(outbuf,"_");
	    strcat(outbuf,ndtr);
            //printf("1.outbuf=%s\n", outbuf);
	    strcat(outbuf,"\"'");
            //printf("2.outbuf=%s\n", outbuf);

	    //strcpy(outbuf, "VBS 'app.HardCopy.PreferredFilename=\"myexample\"'");
	    LECROY_TCP_write(sockfd, outbuf);
	    strcpy(outbuf, "VBS 'app.HardCopy.print'");
	    LECROY_TCP_write(sockfd, outbuf);
	    //strcpy(outbuf,"C2:PAVA?\n");
	    //LECROY_TCP_write(sockfd, outbuf);
	    //printf ("Request to scope:\n%s\n", outbuf);
	    //LECROY_TCP_read(sockfd, inbuf, sizeof(inbuf), MAX_TCP_READ);
	    //printf ("Scope returned:\n%s\n", inbuf);
	    WaitWithSlotWrite(3000000, slotNumForDly);// wait 3S for settling	


      	}  // if true
	LECROY_TCP_disconnect(sockfd);
	//printf("Successfully disconnected... bye!\n");S
	return true;
}


void ACCharTransmitter::setup()
{
}
void ACCharTransmitter::cleanup()
{
}
