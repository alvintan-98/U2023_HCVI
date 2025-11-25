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
// Module: ACCharReceiver.cxx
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

#include "ACCharReceiver.hxx"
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
extern double vfyUIs[];
extern double vfyFreq[];
extern int emMode[];
extern int emReEnter[];
extern int failCountEm[];
extern const char* emModeStr[];
extern const char* emLoc[];

ACCharReceiver::ACCharReceiver(from_dcv_controller* dcvData, EV_Pgid pinId, CharOptions_struct copt, EnableReceiverTests ert) : DcvTask(dcvData) {
        _pinId = pinId;
	enableReceiverTest=ert;
        myOpt = copt;
}
ACCharReceiver::~ACCharReceiver()
{
}

void ACCharReceiver::hwError( int readRxError )
{
    char msgBuff[1024];
    char error[32];

    if (  readRxError&0xF0 > 0)
        snprintf(error, sizeof(error), "SD_ACQ_FIFO_OVERFLOW ");
    else if (  readRxError&0xF00 > 0)  // SD_CMP_FIFO_OVERFLOW
        snprintf(error, sizeof(error), "SD_CMP_FIFO_OVERFLOW ");
    else if (  readRxError&0xF000 > 0)  // SD_MATCH_TIMEOUT
        snprintf(error, sizeof(error), "SD_MATCH_TIMEOUT ");
    else if (  readRxError&0x10000 > 0)  // SD_LAPIS_CDRLOCK
        snprintf(error, sizeof(error), "SD_LAPIS_CDRLOCK ");
    else if (  readRxError&0x20000 > 0)  // SD_LAPIS_SIGDET
        snprintf(error, sizeof(error), "SD_LAPIS_SIGDET ");
    else if (  readRxError&0x40000 > 0)  // SD_TRACK_ERROR
        snprintf(error, sizeof(error), "SD_TRACK_ERROR ");
    else if (  readRxError&0x80000 > 0)  // SD_LAPIS_CPU_FAULT
        snprintf(error, sizeof(error), "SD_LAPIS_CPU_FAULT ");
    else if (  readRxError&0x200000 > 0)  // SD_LODI_CPU_FAULT
        snprintf(error, sizeof(error), "SD_LODI_CPU_FAULT ");
    else if (  readRxError&0x800000 > 0)  // SD_SDRAM_CPU_FAULT
        snprintf(error, sizeof(error), "SD_SDRAM_CPU_FAULT ");
    else
        snprintf(error, sizeof(error), "Something Wrong in HW. ");

    snprintf(msgBuff, sizeof(msgBuff), "HW Error %s, SERRORST=0x%x", error, readRxError);

}


int ACCharReceiver::convertDCLeveltoIntger(float dclLvl)
{
    float resolutionDcl = 16.0/65536;

    return (int(dclLvl/resolutionDcl));

}


boolean ACCharReceiver::datalogCommon(int readRxError, EV_Pgid mypin, int realChannel, const char* tmp, const char* tmpF, int slot,
                                      int pinOnCard, bool readSDRAMdata)
{
    boolean status = DcvPass ;  //pass
    int32 failCount=0;
    char tmpD[80];

    if ( readRxError & 0xAFFFF0 > 0 )  // HW fault
    {
        hwError( readRxError );
        failCount = 0xFFFFFFFF;
    }
    else
    {
        if ( readRxError&0xF > 0)  // Pin Fail
	{
            if ( readSDRAMdata )
	    {
		// read SDRAM data
	    }
	    else {
	        // Do or read fail count
	        failCount = tr_read_int(0, SFLCOUNT, mypin, NULL) & 0xFFFFFFFF;
	        // first fail location
	        int failLoc0 = tr_read_int(0, SFIRSTFL0, mypin, NULL) & 0xFFFFFFFF;
	        int failLoc1 = tr_read_int(0, SFIRSTFL1, mypin, NULL) & 0x3FFFFFF;
                int failLoc = failLoc0&0xFFFFFFF0;
                int failOffset = failLoc0&0xF;
                int repeatCountF = failLoc1&0x3FFFC00;
                int segmentOrderF = failLoc1&0x3FF;
                printf("FailCount=0x%x,FailLoc=0x%x,FailOfs=0x%x,rptCnt=0x%x,SegOdr=0x%x.\n",failCount,failLoc, failOffset, repeatCountF, segmentOrderF);
            }
        }
    }

    status &= tester->DLog (10000+realChannel+1, tmp, failCount, 0, 0, U_HEX32,tmpF, slot, pinOnCard );
    return ( status );
}


DcvStatus ACCharReceiver::loopbackNoisesRxToTx(HsioDcvPattern HsioPat, evPinIterator pinInfoAll, EV_Pgid AllPins, EV_Pgid TxPins, EV_Pgid RxPins)
{
    boolean status;
    int32 pinTC;
    int maxPEValue, minPEValue, resolPEValue, maxUIIndex;
    float uii;
    const char* couplingStr;
    const char* preEmpStr;
    char tmp[80], tmpN[80], simStr[16];
    char outbuf1[512], msgBuff[512], read_result_string[512], read_result_stringv[512];
    const char* loopbackPatterns [] = {"Toggle01","Toggle10","K285", "PRBS7","PRBS15","PRBS23","PRBS31"};
    gpib = new StiGpib;
    int firstHsioRes = UTL_GetFirstHsioResource();
    int lastHsioRes = UTL_GetLastHsioResource();

    charUtils hwsetup(TxPins, RxPins);

    if ( myOpt.enableDCCouple )
        couplingStr = "DC";
        // set DC couple Levels
        // If DC couple relay, on relay(s).
    else
        couplingStr = "AC";

    if ( myOpt.enablePreEmpChar ) {
        preEmpStr = "Inc";
        maxPEValue = myOpt.endPreEmp;
        minPEValue = myOpt.startPreEmp;
        resolPEValue = myOpt.resolPreEmp;
    }
    else {   // Max
        preEmpStr = "Max";
        maxPEValue = myOpt.endPreEmp;
        minPEValue = myOpt.endPreEmp;
        resolPEValue = myOpt.resolPreEmp;
    }
    if ( myOpt.enableUISweep )
        maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
    else
        maxUIIndex = 7;


 	// Pre-Emphasis or Equal
        //   Tx : LOTXIPK    : 0xF8(0x18)
        //        ----------------------------------------------------------
        //        LOTXPRPKSD    0x0           0x0 ~ 0x1F
        //        LOTXPRPKSI    0x0 ~ 0x1F    0x1F
        //        LOTXSCPKTI    0x0           0x0
        //        LOTXSCPKV     0x0           0x0
        //   RX : LORXCSR  : 2# 1111 1111  - Pre_emp Value : 0xE0(0/5/10/15), Pre-Emp Enable : 0x10, Term Dis : 0x8, Diff compare : 0x2
        //                   Max 0xFA ( Enable, 15%, Diff Term, Diff Compare )
        //        LORXEQHYS : 0x3B  ( write HE(0x30) and write CEQ(0xB) )
	// Fix Pre-Emp to Max for Rx side
        //tr_write_int(LORXCSR, RxPins, 0xFA, 0);
        //tr_write_int(LORXEQHYS, RxPins, 0x3B, 0);
	// Fix Pre-Emp to Max for Tx side
        //tr_write_int(LOTXIPK, AllPins, 0xF8, 0);
        //tr_write_int(LOTXPRPKSD, AllPins, 0x1F, 0);
        //tr_write_int(LOTXPRPKSI, AllPins, 0x1F, 0);
        //tr_write_int(LORXCSR, AllPins, 0xFA, 0);
        //tr_write_int(LORXEQHYS, AllPins, 0x3B, 0);

    // Set INstrument Loopback Mode
    // Loop Back Mode for BERT PG - Rx - Loopback Path - Tx - BERT ED
    //   LOTXCSR : 0x0 - Signal from FPGA, 0x1 - Unused, 0x2 - Unused, 0x3 - Loopback Mode
    //tr_write_int(BPEINH, AllPins, 0x2, 0);  //PE Inh  - Should be 0x0
    tr_write_int(LOTXCSR, AllPins, 0x7, 0);  //Loopback Mode - 0x3
    //tr_write_int(BDUTRLYCTL, AllPins, 0x3, 0);  //connect DUT Mode 0x1

    pinInfoAll.Start();
    for ( EV_Pgid mypin = pinInfoAll.Next(); !pinInfoAll.Done(); mypin = pinInfoAll.Next())
    {
        pinTC = mypin.GetTCResource();

        // TEMPERATURE monitor
        bool tempStatus = hwsetup.testTemperature(mypin);
        printf(" Temp status = %s.\n", tempStatus==true?"PASS":"FAIL"); //SPR 161389



        // Slot:13,21,45,53,77,85,109,and 117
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
	    //if (( pinOnCard%2 == 0 ) && (( pinOnCard & 0x2 ) == 0x2 ) )  {
	    if ( ( pinOnCard == 0x2 ) && ( myOpt.hsioSpecialBreakPoint == 1 ) ) {
                printf("LORXCSR 0xFA = 0x%x. \n", tr_read_int(0,LORXCSR, mypin, NULL));
                printf("LORXEQHYS 0x3B = 0x%x. \n", tr_read_int(0,LORXEQHYS, mypin, NULL));
            }

	    if (( pinOnCard == 0 ))  {

		// BERT setup per pin
        	if ( !EVt_CONNECTED_TO_TESTER ) {
		    //printf("\nCould not connect to the Agilent BERT N4901B on GPIB: %d.\n",AGILENT_BERT_GPIB_ADDRESS);
                    strcpy(simStr,"SIM");
		    status = false;
        	}
		else {
                    strcpy(simStr,"");
    		    init_gpib(gpib, AGILENT_BERT_GPIB_ADDRESS, "*IDN?", GPIB_BERT_ID);
    		    prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT CONN");
 	       	    prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT CONN");
                    // setup
    		    setup_Agilent_Bert_PG(gpib, TRUE);

                    for (int pIndex = 0; pIndex < 1; pIndex++)
                    {
                        //loopbackPatterns[pIndex];
                        // If pat == k28.5 || toggle01 || toggle 10 || stress 0 | stress 1 |
                        //     use data pattern
                        // else  // PRBSx
                        //     use xxxxxx.pat file
    		        // pattern setup
    			sprintf(tmpN,"%s","K28.5");
    			tester->DLogTestSubtitle(tmpN);
		        strcpy(outbuf1,"11000001010011111010"); // k28.5
    		        prog_Agilent_Bert_PG_UPAT(gpib, outbuf1);

                        // Input swing for BERT and Tx
                        for ( double inputSwing = myOpt.startVswing; inputSwing <= myOpt.endVswing; inputSwing+=myOpt.resolVswing )    // 1.5
                        {
                          int sd, si;
			  serdes_levels(AllPins, 0.0, inputSwing, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,
			       TR_NO_FLOAT/*emphasis*/, inputSwing/2 /*Vod*/, inputSwing/2 /*vref*/, TR_NO_FLOAT/*equalization*/);
                          for ( int m=minPEValue; m <= maxPEValue; m+=resolPEValue ) {
        		    tr_write_int(LOTXPRPKSD, mypin, m, 0);
			    for ( int n=minPEValue; n <=maxPEValue; n+=resolPEValue ) {
        		       tr_write_int(LOTXPRPKSI, mypin, n, 0);

    		    	    // Level setup for BERT
    		    	    //prog_Agilent_Bert_PG(gpib, ":SOUR1:VOLT:LEV:IMM:AMPL 1.0");
		            strcpy(outbuf1,":SOUR1:VOLT:LEV:IMM:AMPL "); // set uiValue align
		            strcat(outbuf1, dtoa(inputSwing,msgBuff));
	                    if (  myOpt.hsioSpecialBreakPoint == 1 )
		                cout << " outbuf1 = " << outbuf1 << endl;
    		            prog_Agilent_Bert_PG(gpib, outbuf1);
    		    	    prog_Agilent_Bert_PG(gpib, ":SOUR1:VOLT:LEV:IMM:OFFS 0.0");

        	    	    //readStatus = gpib->DeviceListening(AGILENT_BERT_GPIB_ADDRESS, listeningdevice );   // ibrd(device, 100)
        	    	    //printf(" readStatus = %d. listening = %s\n", readStatus, listeningdevice );
		    	    // Level Setup for HSIO
                            // Connect
                            if ( myOpt.enableDCCouple )
                                serdes_connect_pins (AllPins, EV_SERDES_DCL, 100e-6);

    			    //tr_write_int(LOTXCSR, mypin, 0x7, 0);  //Loopback Mode
	                    if (  myOpt.hsioSpecialBreakPoint == 1 )  {
                                printf("pinTC=%d, slot=%d, lane=%d, realChannel=%d, pinOnCard=%d.\n", pinTC, slot, lane, realChannel, pinOnCard);
                                printf("BPEINH 0x0 = 0x%x. \n", tr_read_int(0, BPEINH, mypin, NULL));
                                printf("LOTXCSR 0x3 = 0x%x. \n", tr_read_int(0, LOTXCSR, mypin, NULL));
                    	        //setupLevels(AllPins/*pinTC*/, inputSwing, inputSwing, 0.5);   // vih/vil=1.0/0.0 vref = 0.5
    			        //tr_write_int(BDRHREF, pinTC /*AllPins*/, convertDCLeveltoIntger(inputSwing), 0);  // VIH 1.0V
    			        //tr_write_int(BDRSREF, pinTC /*AllPins*/, convertDCLeveltoIntger(inputSwing), 0);  // VSwing 1.0V
                                printf("BDRHREF 0x1800 = 0x%x. \n", tr_read_int(0, BDRHREF, mypin, NULL));
                                printf("BDRSREF 0x1800 = 0x%x. \n", tr_read_int(0, BDRSREF, mypin, NULL));
                                printf("BDUTRLYCTL 0x1 = 0x%x. \n", tr_read_int(0, BDUTRLYCTL, mypin, NULL));

        		        printf("LOTXIPK 0xF8 = 0x%x. \n", tr_read_int(0,LOTXIPK, mypin, NULL));
                                sd =  tr_read_int(0,LOTXPRPKSD, mypin, NULL);
        		        printf("LOTXPRPKSD 0x1F = 0x%x. \n", sd);
                                si =  tr_read_int(0,LOTXPRPKSI, mypin, NULL);
        		        printf("LOTXPRPKSI 0x1F = 0x%x. \n", si);
                            }

                            // UI for BERT
                            for ( int uiIndex = 0; uiIndex <= maxUIIndex; uiIndex ++ )    //was 250pS ~ 1000pS by 50pS
                            {
                                if ( myOpt.enableUISweep )
                         	    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                                else
                                    uii = vfyUIs[uiIndex];

                                // UI setup
		                strcpy(outbuf1,":SOUR9:FREQ "); // set uiValue align
		                strcat(outbuf1, dtoa((1/uii),msgBuff));
	                        if (  myOpt.hsioSpecialBreakPoint == 1 )
		                    cout << " outbuf1 = " << outbuf1 << endl;
    		                prog_Agilent_Bert_PG(gpib, outbuf1);

    		    		// Align - Usually it takes about 15 seconds to find center point
    		    		prog_Agilent_Bert_PG(gpib, ":SENSe1:EYE:ALIGN:AUTO ON");
    		    		StiIDriver::WaitmSec (9999);
    		    		StiIDriver::WaitmSec (9999);

				// Break here to measure or connect LeCroy
	                        if (  myOpt.hsioSpecialBreakPoint == 1 )  {
                		    printf("Break after sending data patterns.............\n");
                		    EV_BreakPoint("After setup All");
                                }

    		                prog_Agilent_Bert_PG(gpib, "*OPC?");
    		                prog_Agilent_Bert_PG(gpib, ":STAT:QUES:COND?");
    		                // Agilent BERT settling delay - 50mS
    		                StiIDriver::WaitmSec (AGILENT_N490X_SETTLING_DELAY);
    		                prog_Agilent_Bert_PG(gpib, ":SENSe1:EYE:ALIGN:AUTO?");
                                // Horizontal Eye Opening
		                strcpy(outbuf1,":SENSe1:EYE:WIDTh?");
        	                STISTATUS readStatus = gpib->Talk(AGILENT_BERT_GPIB_ADDRESS, outbuf1);   // ibwrt(device, cmd)
        	                //STISTATUS readStatus = STISTATUS_OK;
        	                readStatus = gpib->Listen(AGILENT_BERT_GPIB_ADDRESS, read_result_string, 2000);   // ibwrt(device, cmd)
		                StiIDriver::WaitmSec (100);

        	    		if ( readStatus == STISTATUS_OK )
       				    printf(" readStatus : %d. :SENSe1:EYE:WIDTh? = %6.4f pS \n", readStatus, atof(read_result_string)*1.0e+12);
                                // Vertical Eye Opening
		    		strcpy(outbuf1,":SENSe1:EYE:HEIGht?"); // Auto align
        	    		readStatus = gpib->Talk(AGILENT_BERT_GPIB_ADDRESS, outbuf1);   // ibwrt(device, cmd)
        	    		readStatus = gpib->Listen(AGILENT_BERT_GPIB_ADDRESS, read_result_stringv, 500);   // ibwrt(device, cmd)
        	    		if ( readStatus == STISTATUS_OK )
       		                    printf(" readStatus : %d. :SENSe1:EYE:HEIGht? = %6.3f V \n", readStatus, atof(read_result_stringv));

    			        prog_Agilent_Bert_PG(gpib, "*OPC?");
    			        prog_Agilent_Bert_PG(gpib, ":STAT:QUES:COND?");


                                // disconnect pin
                                if ( myOpt.enableDCCouple )
			            serdes_disconnect_pins(AllPins, EV_SERDES_DCL, 100e-6);

                                // Disconnect
    		                prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT DISC");
    		                prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT DISC");


				double uiValueResult = 0.0;
				double vsValueResult = 0.0;
        			if ( EVt_CONNECTED_TO_TESTER ) {
		    		    uiValueResult = atof(read_result_string); // pS
		    		    vsValueResult = atof(read_result_stringv); // V
                                }
		                else {
		    		    uiValueResult = uii; // pS
		    		    vsValueResult = inputSwing; // V
                                }
				// HE
				double lowLimit = uii-20*1.0e-12;
				double highLimit = uii+20*1.0e-12;
				// VE
				double lowLimitV = inputSwing*0.6;
				double highLimitV = inputSwing*0.7;
	    			snprintf(tmp,sizeof(tmp),"%s%s-%s,Rx-%d,UI=%5.3f,V=%4.3f,%s,SD=0x%x,SI=0x%x.", simStr,testTitle.c_str(), tmpN, pinOnCard, uii*1.0e+12, inputSwing,loopbackPatterns[pIndex], sd, si);
	    			status &= tester->DLog (10000+realChannel+1, tmp, uiValueResult, lowLimit, highLimit, U_ps,"HEyeOpening", slot, pinOnCard );
	    			status &= tester->DLog (10000+realChannel+1, tmp, vsValueResult, lowLimitV, highLimitV, U_V,"VEyeOpening", slot, pinOnCard );
                                // Connect for a Next test
    		                prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT CONN");
 	       	                prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT CONN");
                            } // UI
                        } // Vswing
                        }  // SD
                        } // SI



                    } // Pattern
                    // Disconnect
    		    prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT DISC");
    		    prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT DISC");
                } // GPIB OK
                // Do something if GPIB is not OK

            } // Rx pin
        } // HW ?
    } // Pin Iterator
    tr_write_int(BPEINH, AllPins, 0x2, 0);  //PE Inh  - Should be 0
    tr_write_int(LOTXCSR, AllPins, 0x4, 0);  //Disable Loopback Mode


    if ( status == true ) return DcvPass ;
    else return DcvFail ;
}

DcvStatus ACCharReceiver::receiverNoisesEyeMask(HsioDcvPattern HsioPat, evPinIterator pinInfoAll, EV_Pgid TxPins, EV_Pgid RxPins)
{

    boolean status, statusTemp = false;
    int32 pinTC;
    int maxUIIndex, maxEmIndex;
    float uii;
    char tmp[80], tmpN[80], tmpF[80], simStr[16];
    char outbuf1[512], msgBuff[512], read_result_string[512], read_result_stringv[512];
    const char* loopbackPatterns [] = {"Toggle01","Toggle10","K285", "PRBS7","PRBS15","PRBS23","PRBS31"};
    gpib = new StiGpib;
    int firstHsioRes = UTL_GetFirstHsioResource();
    int lastHsioRes = UTL_GetLastHsioResource();

    char tmpem1[16], tmpem[128];
    const char* pChar="P";

    if ( myOpt.enableUISweep )
        maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
    else
        maxUIIndex = 7;
    if ( myOpt.enableEyeMaskSweep )
        maxEmIndex = 3;
    else
        maxEmIndex = 1;

    // Input swing for BERT and Eye Mask
    for ( double inputSwing = myOpt.startVswing; inputSwing < myOpt.endVswing; inputSwing+=myOpt.resolVswing ) {
    //***************   Eye Mask *****************************
    // or Error capture
    // enable Eye Mask
    int statusEmControl = tr_read_int(0, SEMCTL, RxPins, NULL);
    if ( (tr_read_int(0, SEMCTL, RxPins, NULL) & 0x1) == 0x0 )  // disabled eye mask
        tr_write_int(SEMCTL, RxPins, 0x1 | statusEmControl, 0 );        // enable eye mask
    for ( int emModeIdx = 0; emModeIdx < maxEmIndex; emModeIdx++ )
    {
        int emModeFinal = 2;
        if ( myOpt.enableEyeMaskSweep )
            emModeFinal =  emMode[emModeIdx];
        else
            emModeFinal =  emMode[myOpt.eyeMaskPoint];
        tr_write_int(SEMCTL, RxPins, emModeFinal | statusEmControl, 0 );
	// Enable re-enter : 0x60, Re-Enter interval : Undefined : 0x200, 1EM : 0x280, 2EM : 0x300, 3EM : 0x380
        // Re-enter doesn't support.
	// 2 points Eye : Mid point((VIH+VIH-Vswing)/2)
	// 4 points Eye : Mid point((VIH+VIH-Vswing)/2) + Mid point +/- Offset
	// 6 points Eye : Mid point((VIH+VIH-Vswing)/2) + Mid point +/- Offset
        if ( ( tr_read_int(0, SLVLCTRL, RxPins, NULL)&0x5 ) > 0x0 )
        {
            //update the DACs
            tr_write_int(SLVLCTRL, RxPins, 0x0, 0 );        // Normal mode - Diag Mode = 0xF
        }
        //write Differential compare levels
        // BDCRHREFD and BDCRHREFU
        if (  emModeFinal == 2 )
            tr_write_int(BDCRHREFD, RxPins, convertDCLeveltoIntger(inputSwing/2), 0 );
        else {
            tr_write_int(BDCRHREFD, RxPins, convertDCLeveltoIntger((inputSwing/2)-(inputSwing*0.3)), 0 );
            tr_write_int(BDCRHREFU, RxPins, convertDCLeveltoIntger((inputSwing/2)+(inputSwing*0.3)), 0 );
        }
        for ( int reEnter = 0; reEnter < 4; reEnter++ )
	{
	    tr_write_int(SEMCTL, RxPins, emReEnter[reEnter] | statusEmControl, 0 );
	    // set UI
            //  t1 : 3FF800   t0 : 7FF
	    // set strobe location - t1 = 0, t2 = 32*subrate-1   : 0x3ffC00
	    // set strobe location - t1 = 32*subrate-1, t2 = 0   : 0x2007FF
	    tr_write_int(SEMSTB0, RxPins, 0x3FFC00, 0 );   // t1 : Max   t0 : 0
	    tr_write_int(SEMSTB1, RxPins, 0x3FFC00, 0 );   // t3 : Max   t2 : 0
            // EV_BreakPoint("After setup All");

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
		    if (!isDriverChannel(pinTC))  {
		        // BERT setup per pin
        	        if ( !EVt_CONNECTED_TO_TESTER ) {
		            //printf("\nCould not connect to the Agilent BERT N4901B on GPIB: %d.\n",AGILENT_BERT_GPIB_ADDRESS);
                            strcpy(simStr,"SIM");
		            status = false;
        	        }
		        else {
                            strcpy(simStr,"");
    		            init_gpib(gpib, AGILENT_BERT_GPIB_ADDRESS, "*IDN?", GPIB_BERT_ID);
    		            prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT CONN");
 	       	            prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT CONN");
                            // setup
    		            setup_Agilent_Bert_PG(gpib, TRUE);

                            for (int pIndex = 0; pIndex < 1; pIndex++)
                            {
                                //loopbackPatterns[pIndex];
                                // If pat == k28.5 || toggle01 || toggle 10 || stress 0 | stress 1 |
                                //     use data pattern
                                // else  // PRBSx
                                //     use xxxxxx.pat file
    		                // pattern setup
    			        sprintf(tmpN,"%s","K28.5");
    			        tester->DLogTestSubtitle(tmpN);
		                strcpy(outbuf1,"11000001010011111010"); // k28.5
    		                prog_Agilent_Bert_PG_UPAT(gpib, outbuf1);

                                // Input swing for BERT and Tx
				//for(double vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue+=myOpt.resolVswing)
	                        //{
    		    	    	    // Level setup for BERT
		                    strcpy(outbuf1,":SOUR1:VOLT:LEV:IMM:AMPL ");
		                    strcat(outbuf1, dtoa(inputSwing,msgBuff));
    		    	            prog_Agilent_Bert_PG(gpib, outbuf1);
    		    	    	    prog_Agilent_Bert_PG(gpib, ":SOUR1:VOLT:LEV:IMM:OFFS 0.0");
        	    	    	    //readStatus = gpib->DeviceListening(AGILENT_BERT_GPIB_ADDRESS, listeningdevice );   // ibrd(device, 100)
        	    	    	    //printf(" readStatus = %d. listening = %s\n", readStatus, listeningdevice );
		    	    	    // Level Setup for HSIO
                    	    	    //setupLevels(pinTC, inputSwing, inputSwing, 0.75);

                            	    // UI for BERT
				    for ( int uiIndex = 0; uiIndex < maxUIIndex; uiIndex++)
	        		    {
                     			if ( myOpt.enableUISweep )
                         		    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                     			else
                         		    uii = vfyUIs[uiIndex];

					// Open Rx pin
                                        if ( myOpt.enableDCCouple )
                                            serdes_connect_pins (mypin, EV_SERDES_DCL, 100e-6);

                                        // UI setup
		                        strcpy(outbuf1,":SOUR9:FREQ "); // set uiValue align
		                        strcat(outbuf1, dtoa((1/uii),msgBuff));
		                        cout << " outbuf1 = " << outbuf1 << endl;
    		                        prog_Agilent_Bert_PG(gpib, outbuf1);

    		    		        // Align - Usually it takes about 15 seconds to find center point
    		    		        prog_Agilent_Bert_PG(gpib, ":SENSe1:EYE:ALIGN:AUTO ON");
    		    		        StiIDriver::WaitmSec (9999);
    		    		        StiIDriver::WaitmSec (9999);

    		                        prog_Agilent_Bert_PG(gpib, "*OPC?");
    		                        prog_Agilent_Bert_PG(gpib, ":STAT:QUES:COND?");
    		                        // Agilent BERT settling delay - 50mS
    		                        StiIDriver::WaitmSec (AGILENT_N490X_SETTLING_DELAY);
    		                        prog_Agilent_Bert_PG(gpib, ":SENSe1:EYE:ALIGN:AUTO?");

                                        // Disconnect
    		                        //prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT DISC");
    		                        //prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT DISC");


				        // Read fail count
                                        int readFailStatus = tr_read_int(0, SEMFLST, mypin, NULL);
                                        //if ( ( readFailStatus & 0xFFF ) > 0 )
                                        if ( false )
                                        {
                                            switch ( emModeFinal ) {
		                            case 4:  // 4 points
                                                if ( ( readFailStatus & 0x3C ) > 0 )  // 4 point fail
                                                    emLoc[0] =  (( readFailStatus & 0x4 )>0)?"A4":pChar;
                                                    emLoc[1] =  (( readFailStatus & 0x8 )>0)?"B4":pChar;
                                                    emLoc[2] =  (( readFailStatus & 0x10 )>0)?"C4":pChar;
                                                    emLoc[3] =  (( readFailStatus & 0x20 )>0)?"D4":pChar;
                                                    emLoc[4] =  "";
                                                    emLoc[5] =  "";
                                                break;
		                            case 6:  // 6 points
                                                if ( ( readFailStatus & 0xFC0 ) > 0 )  // 6 point fail
                                                    emLoc[0] =  (( readFailStatus & 0x40 )>0)?"A6":pChar;
                                                    emLoc[1] =  (( readFailStatus & 0x80 )>0)?"B6":pChar;
                                                    emLoc[2] =  (( readFailStatus & 0x100 )>0)?"C6":pChar;
                                                    emLoc[3] =  (( readFailStatus & 0x200 )>0)?"D6":pChar;
                                                    emLoc[4] =  (( readFailStatus & 0x400 )>0)?"E6":pChar;
                                                    emLoc[5] =  (( readFailStatus & 0x800 )>0)?"F6":pChar;
                                                break;
		                            case 0:  // 2 points
                                            default:
                                                if ( ( readFailStatus & 0x3 ) > 0 )  // 2 point fail
                                                {
                                                    emLoc[0] =  (( readFailStatus & 0x1 )>0)?"A2":pChar;
                                                    emLoc[1] =  (( readFailStatus & 0x2 )>0)?"B2":pChar;
                                                    emLoc[2] =  "";
                                                    emLoc[3] =  "";
                                                    emLoc[4] =  "";
                                                    emLoc[5] =  "";
                                                }
                                                break;
                                            }
                                            for ( int eml=0; eml < 12; eml++) {
		                                // Get Fail count and location
		                                tr_write_int(SEMFLCIX, mypin, eml, 0);  // index 12 locations 4 bits
		                                int readFailCountEm = tr_read_int(0, SEMFLCDA, mypin, NULL);
                                                failCountEm[eml] = readFailCountEm;
                                            }
                                            tmpem1[0] = '\0'; tmpem[0] = '\0';
                                            for ( int eml=0; eml < 6; eml++) {
			                        sprintf(tmpem1, "_%s", emLoc[eml]);
                                                strcat(tmpem, tmpem1);
			                    }
                                            statusTemp |= true;
                                        }
                                        else // first location or couples of runs PASS - It will not going to happen.....
                                        {
                                            statusTemp &= false;
			                    //printf("PASS ---Current Location : \n", tmpem);
                                            // PASS then break and report current setup-----
                                            //break;
                                        }
                                        // Data log
	    	                        sprintf(tmpF,"V-%4.3f,UI %6.4f pS", inputSwing, uii*1.0e+12);
                                        if ( statusTemp ) {
                                            snprintf(tmp,sizeof(tmp),"%s,%s,%s,%s",tmpN,emModeStr[emModeFinal/2-1],tmpem,testTitle.c_str());
                                            for(int n=0; n < 12; n++) {
                                                status &= tester->DLog (40000+n+1, tmp, failCountEm[n], 0, 0, U_HEX32,tmpF, slot, pinOnCard );
                                            }
                                        }
                                        else {
		        		    int stb0 = tr_read_int(0,SEMSTB0, mypin, NULL );   // t1 : Max   t0 : 0
		        		    int stb1 = tr_read_int(0,SEMSTB1, mypin, NULL );   // t3 : Max   t2 : 0
                                            // TODO  -  Meaningful output for reEnter and Strobe location
                                            snprintf(tmp,sizeof(tmp),"%s,%s,RE-0x%x,S0-0x%x,S1-0x%x,%s",tmpN,emModeStr[emModeFinal/2-1],emReEnter[reEnter],stb0,stb1,testTitle.c_str());
                                            status &= tester->DLog (40000+realChannel+1, tmp, 0, 0, 0, U_HEX32,tmpF, slot, pinOnCard );
                                        }

                                        if ( myOpt.enableDCCouple )
                                            serdes_disconnect_pins (mypin, EV_SERDES_DCL, 100e-6);
                                        // Connect for a Next test
    		                        prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT CONN");
 	       	                        prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT CONN");
                                    } // UI
                                //} // Vswing
                            } // Pattern
                            // Disconnect
    		            prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT DISC");
    		            prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT DISC");
                        } // GPIB OK
                        // Do something if GPIB is not OK
                    } // Rx pin
                } // HW ?
            } // Pin Iterator
        } // Eye Comparee re-entry
    } // 2,4,6 Eye Mask Points
    } // input swing


    if ( status == true ) return DcvPass ;
    else return DcvFail ;
}

DcvStatus ACCharReceiver::receiverNoises(HsioDcvPattern HsioPat, evPinIterator pinInfoAll, bool readSDRAMdata)
{
    boolean status;
    int32 pinTC;
    int maxUIIndex;
    float uii;
    char tmp[80], tmpN[80], tmpF[80];
    char outbuf1[512], msgBuff[512];
    int firstHsioRes = UTL_GetFirstHsioResource();
    int lastHsioRes = UTL_GetLastHsioResource();

    if ( myOpt.enableUISweep )
        maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
    else
        maxUIIndex = 7;

    // Pin iterator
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
	    int lane = getPinNumberOnCard(pinTC)/4;
	    int slot = getDigitalSlotNum(pinTC);

            if (!isDriverChannel(pinTC))
	    {
    		//Bert
        	if ( !EVt_CONNECTED_TO_TESTER ) {
		    //printf("\nCould not connect to the Agilent BERT N4901B on GPIB: %d.\n",AGILENT_BERT_GPIB_ADDRESS);
		    //return DcvFail;
		    int sim = 1;
        	}
		else {
    		    init_gpib(gpib, AGILENT_BERT_GPIB_ADDRESS, "*IDN?", GPIB_BERT_ID);
    		    prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT CONN");
    		    prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT CONN");

                    // setup
    		    setup_Agilent_Bert_PG(gpib, TRUE);

                    for (int pIndex = 0; pIndex < 1; pIndex++)
                    {
                        //loopbackPatterns[pIndex];
                        // If pat == k28.5 || toggle01 || toggle 10 || stress 0 | stress 1 |
                        //     use data pattern
                        // else  // PRBSx
                        //     use xxxxxx.pat file
    		        // pattern setup
    			sprintf(tmpN,"%s","K28.5");
    			tester->DLogTestSubtitle(tmpN);
		        strcpy(outbuf1,"11000001010011111010"); // k28.5
    		        prog_Agilent_Bert_PG_UPAT(gpib, outbuf1);

                        // Input swing for BERT and Tx
    			for ( double inputSwing = myOpt.startVswing; inputSwing < myOpt.endVswing; inputSwing+=myOpt.resolVswing )
                        {
    		    	    // Level setup for BERT
		            strcpy(outbuf1,":SOUR1:VOLT:LEV:IMM:AMPL ");
		            strcat(outbuf1, dtoa(inputSwing,msgBuff));
    		    	    prog_Agilent_Bert_PG(gpib, outbuf1);
    		    	    prog_Agilent_Bert_PG(gpib, ":SOUR1:VOLT:LEV:IMM:OFFS 0.0");
        	    	    //readStatus = gpib->DeviceListening(AGILENT_BERT_GPIB_ADDRESS, listeningdevice );   // ibrd(device, 100)
        	    	    //printf(" readStatus = %d. listening = %s\n", readStatus, listeningdevice );
		    	    // Level Setup for HSIO
                    	    // setupLevels(pinTC, inputSwing, inputSwing, 0.75);

			    // Open Rx pin
			    for ( int uiIndex = 0; uiIndex < maxUIIndex; uiIndex++)
	        	    {
                     	        if ( myOpt.enableUISweep )
                         	    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                     	        else
                                    uii = vfyUIs[uiIndex];

                                if ( HsioPat.dcvPatLaunch(false, 0))  // 0mS
                                {
                 		    if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                     			EV_BreakPoint("After launch .....");
                                    }

                                    if ( myOpt.enableDCCouple )
                                        serdes_connect_pins (mypin, EV_SERDES_DCL, 100e-6);
                                    // UI setup
		                    strcpy(outbuf1,":SOUR9:FREQ "); // set uiValue align
		                    strcat(outbuf1, dtoa((1/uii),msgBuff));
		                    cout << " outbuf1 = " << outbuf1 << endl;
    		                    prog_Agilent_Bert_PG(gpib, outbuf1);

    		    		    // Align - Usually it takes about 15 seconds to find center point
    		    		    prog_Agilent_Bert_PG(gpib, ":SENSe1:EYE:ALIGN:AUTO ON");
    		    		    StiIDriver::WaitmSec (9999);
    		    		    StiIDriver::WaitmSec (9999);

    		                    prog_Agilent_Bert_PG(gpib, "*OPC?");
    		                    prog_Agilent_Bert_PG(gpib, ":STAT:QUES:COND?");
    		                    // Agilent BERT settling delay - 50mS
    		                    StiIDriver::WaitmSec (AGILENT_N490X_SETTLING_DELAY);
    		                    prog_Agilent_Bert_PG(gpib, ":SENSe1:EYE:ALIGN:AUTO?");

    			            prog_Agilent_Bert_PG(gpib, "*OPC?");
    			            prog_Agilent_Bert_PG(gpib, ":STAT:QUES:COND?");
                                    // check receievr fail count

				    int readRxError = tr_read_int(0, SERRORST, mypin, NULL) & 0xAFFFFF;
	    			    snprintf(tmp,sizeof(tmp),"%s,%s",tmpN,testTitle.c_str());
	    			    snprintf(tmpF,sizeof(tmpF),"UI %6.4f pS", uii*1.0e+12);
				    status &=datalogCommon(readRxError, mypin, realChannel, tmp, tmpF, slot, pinOnCard, readSDRAMdata);

                                    int patStop = HsioPat.dcvPatStop();
                                    if ( myOpt.enableDCCouple )
                                        serdes_disconnect_pins (mypin, EV_SERDES_DCL, 100e-6);
                                } // Launcher pat
                                else {
                                    printf(" Couldn't launch HSIO pattern ...\n");
                                    return DcvFail;
                                }

    			        // Disconnect
    			        prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT DISC");
    			        prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT DISC");
                                // connect for next
    			        prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT CONN");
    			        prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT CONN");
                           } // ui
                       } // vswing
    		       // Disconnect
    		       prog_Agilent_Bert_PG(gpib, ":OUTP1:CENT DISC");
    		       prog_Agilent_Bert_PG(gpib, ":OUTP2:CENT DISC");
                   } // Pattern
	       } // GPIB exist

           } // Rx
       } // HW
    } // Pin

    if ( status == true ) return DcvPass ;
    else return DcvFail ;
}


DcvStatus ACCharReceiver::Test()
{
    DcvStatus status = DcvPass ;  //pass
    EV_Pgid currPinPair;
    bool readSDRAMdata = false;
    if ( DiagSupportLib::GetTaskParameter("ReadSDRAMData", readSDRAMdata, "_NO_TASK_")) {}

    HsioDcvPattern HsioPat;

    if ( !EVt_CONNECTED_TO_TESTER ) {
        printf("\nCould not connect to the Agilent BERT N4901B on GPIB: %d.\n",AGILENT_BERT_GPIB_ADDRESS);
        //return DcvFail;
    }

    utl = UTL_RESOURCE_MANAGER::instance();
    DiagLoaders loadPat;
    DiagNormalRun runPat(NULL, NULL);
    clearPatternTimingfileNames();
    int idx=0, hsioChant;

    HsioPinGroupFilter filtByPair(_pinId, 1); //16 per board
    evPinIterator pinInfoAll(filtByPair.DlogGroup());
    EV_Pgid currTxPgId = ev_PG_Allocate(BASE_SHMINFO);
    EV_Pgid currRxPgId = ev_PG_Allocate(BASE_SHMINFO);
    pinInfoAll.Start();
    for (currPinPair = pinInfoAll.Next(); !pinInfoAll.Done(); currPinPair = pinInfoAll.Next()) {
        int hsioChan1 = currPinPair.GetTCResource(1);
        if (isDriverChannel(hsioChan1)) //for driver resources
            currTxPgId +=currPinPair; // ch0,4,8,12,16,20,24,28 Tx
        else currRxPgId +=currPinPair;    // ch2,6,10,14,18,22,26,30 Rx
        if ( idx == 0 ) hsioChant = hsioChan1;
        idx++;
    }

    // For Phoenix
    EV_Pgid pg = _pinId;
    setDefaultCal(hsioChant);
    dcv_load_hsio_cal(false);
    serdes_voltage_ppmu(pg, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 0.1);

    if (  ( enableReceiverTest == hsioReceiverNoiseEnable ) || ( enableReceiverTest == hsioReceiverNoiseEyeMaskEnable ) )
    {
    //boolean loadOK = HsioPat.dcvPatLoad("Rx.pat");
    //loadOK = HsioPat.dcvPatParseSeq("Rx.pat");
    }

    tr_write_int(SERRORST, ~0, 0x1500000, 0);  //Reset Error Status register

    //if ( enableReceiverTest == hsioReceiverNoiseEnable )
    //    status = receiverNoisesBase(HsioPat, pinInfoAll);
    if ( enableReceiverTest == hsioReceiverNoiseEnable )
        status = receiverNoises(HsioPat, pinInfoAll, readSDRAMdata);
    if ( enableReceiverTest == hsioReceiverNoiseEyeMaskEnable )
        status = receiverNoisesEyeMask(HsioPat, pinInfoAll, currTxPgId, currRxPgId);
    if ( enableReceiverTest == hsioRxToTxLoopbackEnable )
        status = loopbackNoisesRxToTx(HsioPat, pinInfoAll, _pinId, currTxPgId, currRxPgId);

    ev_PG_Deallocate((int)currTxPgId);   // deallocate
    ev_PG_Deallocate((int)currRxPgId);   // deallocate


    return ( status ) ;
}

void ACCharReceiver::setup()
{
}
void ACCharReceiver::cleanup()
{
}
