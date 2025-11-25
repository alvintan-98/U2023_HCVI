/////////////////////////////////////////////////////////////////////////////////////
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
// Module: ACVfyBasicFunc.cxx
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

#include "ACVfyBasicFunc.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib

#include <etic/EVe_SerdesVoltagePpmu.hxx>

const char* txPatternName[]={"PRBS7Tx.pat","PRBS15Tx.pat","PRBS23Tx.pat","PRBS31Tx.pat","ToggleTx.pat","ToggleRx.pat","A1Tx.pat","A0Tx.pat",
                             "NormalTx.pat","Toggle01Tx.pat","Toggle10Tx.pat","AllOnePatternTx.pat","AllZeroPatternTx.pat",
                             "K285TxPA_1KSeg.pat","K285HKATx.pat",
                             "K285Tx.pat","K285TxSub2.pat","K285TxSub4.pat","K285TxSub8.pat","K285TxSub16.pat","K285TxSub32.pat",
                             "NormalTxN.pat","Toggle01TxN.pat","Toggle10RxN.pat","AllOnePatternRxN.pat","AllZeroPatternTxN.pat","K285RxN.pat",
                             "K285TxSegL.pat","K285TxSegLNoTran0.pat","K285TxSegLNoTran1.pat",
                             "All0_OOB_EnableTx.pat","All1_OOB_EnableTx.pat", "A0KATx.pat", "A1KATx.pat" };
const char* rxPatternName[]={"PRBS7Rx.pat","PRBS15Rx.pat","PRBS23Rx.pat","PRBS31Rx.pat","ToggleRx.pat","ToggleRx.pat","A1Rx.pat","A0Rx.pat",
                             "NormalRx.pat","Toggle01Rx.pat","Toggle10Rx.pat","AllOnePatternRx.pat","AllZeroPatternRx.pat",
                             "K285RxPA_1KSeg.pat","K285HKARx.pat",
                             "K285Rx.pat","K285RxSub2.pat","K285RxSub4.pat","K285RxSub8.pat","K285RxSub16.pat","K285RxSub32.pat",
                             "NormalRxN.pat","Toggle01Rx.pat","Toggle10RxN.pat","AllOnePatternRxN.pat","AllZeroPatternRx.pat","K285RxN.pat",
                             "K285RxSegL.pat","K285RxSegL.pat","K285RxSegL.pat",
                             "All0_OOB_Enable.pat","All1_OOB_Enable.pat", "A0KATx.pat", "A1KATx.pat" };
const char* testName[]={"EPRBS7","EPRBS15","EPRBS23","EPRBS31","EToggle01","EK285","EAllOne","EAllZero",
                        "Normal","Toggle01","Toggle10","AllOne","AllZero","K285Sub1OneK","K285Sub1KHA",
                        "K285Sub1","K285Sub2","K285Sub4","K285Sub8","K285Sub16","K285Sub32",
                        "NegNormal","NToggle01","NToggle10","NAllOne","NAllZero","NK285Sub1","NK285SegL","NK285SegLNoTran0","NK285SegLNoTran1",
                        "AllZeroOOB","AllOneOOB", "DiffDynamicVil", "DiffDynamicVih" };
const char* tempPatternName[]={"NormalSdBr.pat","NormalBrSd.pat","NormalSdSdBrBr.pat"};
const char* tempUKAPatternName[]={"NormalSdBrUKA.pat","NormalBrSdUKA.pat","NormalSdSdBrBrUKA.pat"};
const char *tempPattern;
const char *tempUKAPattern;

double vfyUIs[] = { (1/4.0)*1.0e-9, (1/3.4)*1.0e-9, (1/2.912)*1.0e-9, (1/1.650)*1.0e-9, (1/1.456)*1.0e-9, (1/1.0)*1.0e-9, (1/0.1)*1.0e-9};
double vfyFreq[] = { 4.0*1.0e+9, 3.4*1.0e+9, 2.912*1.0e+9, 1.650*1.0e+9, 1.456*1.0e+9, 1.0*1.0e+9, 0.1*1.0e+9};
//Eye Mask
int emMode[] = {0x10, 0x14, 0x18}; //  0x10 : 2 points, 0x14 : 4 points, 0x18 : 6 points
int emReEnter[] = {0x260, 0x2E0, 0x360, 0x3E0}; //  0x10 : 2 points, 0x14 : 4 points, 0x18 : 6 points
int failCountEm[] = {0,0,0,0,0,0,0,0,0,0,0,0};
const char* emModeStr[] = {"EyeMask2", "EyeMask4", "EyeMask6"}; //  0x10 : 2 points, 0x14 : 4 points, 0x18 : 6 points
const char* emLoc[] = {" "," "," "," "," "," "};

//Global
float uii, freqi;
int maxUIIndex, patStop;
bool tempStatus = true;




static const char* bp_messages[] = {
	"Set Special BreakPoint TestTool Parameter to 1 to stoFX1_diagTimingLdr.cxxp here, scope TP3, HSIO schematic pg 3",
	"Message 2",
	"Message 6"
};

ACVfyBasicFunc::ACVfyBasicFunc(from_dcv_controller* dcvData, EV_Pgid pinId, CharOptions_struct copt, EnableTests et) : DcvTask(dcvData) {
        _pinId = pinId;
	enableTest=et;
        myOpt = copt;
}
ACVfyBasicFunc::~ACVfyBasicFunc()
{
}

void ACVfyBasicFunc::setup()
{
}
void ACVfyBasicFunc::cleanup()
{
}

int ACVfyBasicFunc::convertDCLeveltoIntger(float dclLvl)
{
    float resolutionDcl = 16.0/65536;

    return (int(dclLvl/resolutionDcl));

}


void ACVfyBasicFunc::hwError( int readRxError )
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

void ACVfyBasicFunc::readSDBR(EV_Pgid myPin, int realChannel, int slot, int readSA, int readLength, bool readSDRAMdata )
{
    if ( readSDRAMdata )
    {
        tr_write_int(SSDRIX, myPin, readSA, 0);  // SD-16+8
        for ( int b=0; b < readLength; b++ )     // 16 symbols/2
            printf("SD:realChannel = %d, Address = %d, symbols = 0x%x \n", realChannel, readSA+b, tr_read_int(0,SSDRDA, myPin, 0));
    }
    else {       // BRAM
	tr_write_int(SRXBRIX, myPin, readSA, 0);  // SD-16+8
        for ( int b=0; b < readLength; b++ )     // 16 symbols/2
	    printf("BR:realChannel = %d, Address = %d, symbols = 0x%x \n", realChannel, readSA+b, tr_read_int(0,SRXBRD, myPin, 0));
    }
}

boolean ACVfyBasicFunc::datalogCommon(PatternType pt, int readRxError, EV_Pgid myPin, int realChannel, const char* tmp, const char* tmpF, int slot,
                                      int pinOnCard, bool readSDRAMdata, bool negativeCase)
{
    boolean status = true ;  //pass
    int32 failCount=0, failLoc, failOffset, repeatCountF, segmentOrderF;
    int32 loLimit = 0, hiLimit = 0;
    int expectFailCountArray [8];
    // Negativecase - check fail location and number of failures
    // pinOnCard    3    7    11    15      19  23  27  31
    int tempPinOnCard = pinOnCard;
    int pinoncard [] = { 3, 7, 11, 15, 19, 23, 27, 31};
    int nom[] =   {0x4,  0,    0,    0,     0x2,0,  0,  0};
    int tgl01[] = {0x5,  0x5,  0x6,  0x6,   0x5,0xA,0x2,0xA};
    int tgl10[] = {0xA,  0,    0,    0,     0x6,0,  0,  0};
    int all1[] =  {0x0,  0,    0xA,  0x7,   0x1,0x3,0,  0};
    int all0[] =  {0x0,  0x9,  0,    0x3,   0x1,0x6,0,  0};
    int ksub1[] = {0x14, 0,    0,    0,     0xA,0,  0,  0xA};
    int ksubL[] = {0x280,0x280,0x280,0x280, 0,  0,  0,  0};
    int readLength = 32, readSA = 16;
    char tmpD[80];
    // Read SD
    unsigned int burstLength=100, StartIndex=0;   // burstLength = numOfRepeats*expectLength  from HSIO_LBFuncTest.cxx
    short unsigned int readData[burstLength];

    if ( readSDRAMdata ) readSA = 16;
    else   readSA = 16;

    failCount = tr_read_int(0, SFLCOUNT, myPin, NULL) & 0xFFFFFFFF;
    if ( failCount > 0)  // Pin Fail
    {
        if ( myOpt.hsioSpecialBreakPoint == 9999 )   { // debug mode
            if ( readRxError & 0xAFFFF0 > 0 )  // HW fault  - Temp
            {
                hwError( readRxError );
                //failCount = 0xFFFFFFFF;
            }
        }
        if ( myOpt.compmodeCompareOrAcquisition == 1 )
                readSDBR(myPin, realChannel, slot, readSA, readLength, readSDRAMdata );
	else {
	        // first fail location
	        int failLoc0 = tr_read_int(0, SFIRSTFL0, myPin, NULL) & 0xFFFFFFFF;
	        int failLoc1 = tr_read_int(0, SFIRSTFL1, myPin, NULL) & 0x3FFFFFF;
                failLoc = failLoc0&0xFFFFFFF0;
                failOffset = failLoc0&0xF;
                repeatCountF = failLoc1&0x3FFFC00;
                segmentOrderF = failLoc1&0x3FF;
                if ( myOpt.hsioSpecialBreakPoint == 9999 )
                    printf("FailCount=0x%x,FailLoc=0x%x,FailOfs=0x%x,rptCnt=0x%x,SegOdr=0x%x.\n",failCount,failLoc, failOffset, repeatCountF, segmentOrderF);
        }
    }
    else { // PASS
        if ( myOpt.compmodeCompareOrAcquisition == 1 )
            readSDBR(myPin, realChannel, slot, readSA, readLength, readSDRAMdata );
    }

    if ( negativeCase )
    {
       switch ( pt ) {
           case NNORMALP:
               for(int b=0; b < 8; b++)
                   expectFailCountArray[b]= nom[b];
               break;
           case NTOGGLE01:
               for(int b=0; b < 8; b++)
                   expectFailCountArray[b]= tgl01[b];
               break;
           case NTOGGLE10:
               for(int b=0; b < 8; b++)
                   expectFailCountArray[b]= tgl10[b];
               break;
           case NALLONE:
               for(int b=0; b < 8; b++)
                   expectFailCountArray[b]= all1[b];
               break;
           case NALLZERO:
               for(int b=0; b < 8; b++)
                   expectFailCountArray[b]= all0[b];
               break;
           case NK285SUB1:
               for(int b=0; b < 8; b++)
                   expectFailCountArray[b]= ksub1[b];
               break;
           case NK285SEGL:
           case NK285SEGLNOTRAN0:
           case NK285SEGLNOTRAN1:
           default:
               for(int b=0; b < 8; b++)
                   expectFailCountArray[b]= ksubL[b];
               break;
       }

       //int pinOnCard = getPinNumberOnCard(myPin.GetTCResource());
       for ( int y=0; y < 8; y++) {
           if ( tempPinOnCard == pinoncard[y] ) {
               loLimit = expectFailCountArray[y];
               hiLimit = expectFailCountArray[y];
               if ( ( pt == NK285SEGL ) || ( pt == NK285SEGLNOTRAN0 ) || ( pt == NK285SEGLNOTRAN1 ) ) {
                   if ( expectFailCountArray[y] <= 0 ) {
                       loLimit = expectFailCountArray[y];
                       hiLimit = expectFailCountArray[y]+0x20;
                   }
                   else {
                       loLimit = expectFailCountArray[y]-0x20;
                       hiLimit = expectFailCountArray[y]+0x20;
                   }
               }
           }
       }
       //printf("FailCount=0x%x,FailLoc=0x%x,FailOfs=0x%x,rptCnt=0x%x,SegOdr=0x%x.\n",failCount,failLoc, failOffset, repeatCountF, segmentOrderF);
    }

    status &= tester->DLog (10000+realChannel+1, tmp, failCount, loLimit, hiLimit, U_HEX32,tmpF, slot, pinOnCard );

    return ( status );
}

boolean ACVfyBasicFunc::datalogCommonDC(EV_Pgid myPin, double finalV, double expectV, double testLimit, int realChannel,
                                        const char* tmp, const char* tmpF, int slot, int pinOnCard, bool negativeCase)
{
    boolean status = true ;  //pass
    double loLimitV = expectV-testLimit, hiLimitV = expectV+testLimit;

    int failCount = tr_read_int(0, SFLCOUNT, myPin, NULL) & 0xFFFFFFFF;
    //int readRxError = tr_read_int(0, SERRORST, myPin, NULL) & 0xAFFFFF;
    //if ( readRxError & 0xAFFFF0 > 0 )  // HW fault
    //    hwError( readRxError );

    status &= tester->DLog (10000+realChannel+1, tmp, finalV, loLimitV, hiLimitV, U_V,tmpF, slot, pinOnCard );

    return ( status );
}


//**************************************************************************************************
DcvStatus ACVfyBasicFunc::basicFunctionTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                      EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                      bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80];
        boolean status = true;
        boolean loadOK = false;
        boolean uiSecond = false;
        bool readSD = readSDRAMdata;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

        HsioDcvPattern HsioPat;

        charUtils hwsetup(TxPins, RxPins);
        int slot=0;
        EV_Pgid TxLapis1 = ev_PG_Allocate(BASE_SHMINFO);
        EV_Pgid TxLapis2 = ev_PG_Allocate(BASE_SHMINFO);
        EV_Pgid currPinPair;
        pinInfoAll.Start();
        for (currPinPair = pinInfoAll.Next(); !pinInfoAll.Done(); currPinPair = pinInfoAll.Next()) {
            int hsioChan1 = currPinPair.GetTCResource(1);
            int pinNumber = getPinNumberOnCard(hsioChan1);
            int slot= getDigitalSlotNum( hsioChan1);
            if (isDriverChannel(hsioChan1) && ( pinNumber < 16)) //for half driver resources
                TxLapis1 +=currPinPair; // ch0,4,8,12, Tx
            else if (isDriverChannel(hsioChan1) && ( pinNumber >= 16))
                TxLapis2 +=currPinPair;    // ch16,20,24,28 Tx
        }

        if ( ( myOpt.hsioSpecialBreakPoint == 999 ) || ( myOpt.hsioSpecialBreakPoint == 9999 ) )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];


        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 7;
	tester->DLogTestSubtitle(tmpN);
    	for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
            if ( myOpt.enableUISweep ) {
                if ( uiSecond )
                    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                else freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
            }
            else {
                if ( uiSecond )
                uii = vfyUIs[uiIndex];
                else freqi = vfyFreq[uiIndex];
            }

            if ( ( uiIndex > 0 ) || ( pt > NORMALP ) )
                loadOK = HsioPat.dcvPatReload(tempPattern);
            else
   	        loadOK = HsioPat.dcvPatLoad(tempPattern);

            if ( !loadOK ) {
                cout << " Couldn't load HSIO pattern " << tempPattern << endl;;
                return DcvFail;
            }

            bool freqStatus = false;  // 4GHz - 250pS
            if ( myOpt.enableMTDTiming == 1 )  // Lapis 1 < Lapis 2
                freqStatus = Freq.setDualFreq(TxLapis1, freqi, TxLapis2, freqi/myOpt.mtdDivisor);  // 4G - 2G
            else if (myOpt.enableMTDTiming == 2 ) // Lapis 1 > Lapis 2
                freqStatus = Freq.setDualFreq(TxLapis1, freqi/myOpt.mtdDivisor, TxLapis2, freqi);  // 2G - 4G
            else freqStatus = Freq.setFreq(_pinId, uiSecond?(1/uii):freqi);    // Lapis 1 == Lapis 2

            WaitWithSlotWrite(10000, slot);// wait 10mS for settling	

            if ( !freqStatus )
                printf(" Can't set required frequency %6.3f Gbps.\n", (uiSecond)?1.0e-9/uii:freqi*1.0e-9);

            if ((  myOpt.hsioSpecialBreakPoint == 999 ) && ( myOpt.embeddedPatternIndex == 999 ))  {
                EV_BreakPoint("After Load and Frequency setup .....");
            }

	    if ( myOpt.enableDCCouple )
                serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);

            if ( HsioPat.dcvPatLaunch(false, 0))  // 100mS
            {
                if ( ( myOpt.hsioSpecialBreakPoint == 1 ) || ((  myOpt.hsioSpecialBreakPoint == 999 ) && ( myOpt.embeddedPatternIndex == 999 )))  {
                   EV_BreakPoint("After launch .....");
                }
                // Check the ERROR status for each Rx channel - FMT016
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
		         //int lane = getPinNumberOnCard(pinTC)/4;
		         int slot = getDigitalSlotNum(pinTC);

		         if (!isDriverChannel(pinTC))  {
                             if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                                 EV_BreakPoint("Inside per pin loop ........\n");
                             }

                             int readRxError = tr_read_int(0, SERRORST, mypin, NULL) & 0xAFFFFF;
	    		     sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		     sprintf(tmpF,"Freq %6.4f Gbps", (uiSecond)?1.0e-9/uii:freqi*1.0e-9);
			     status &=datalogCommon(pt, readRxError, mypin, realChannel, tmp, tmpF, slot, pinOnCard, readSDRAMdata, false);
                         }
	            } // Real HW ?
                } // Pin Loop
		int patStop = 0;
                patStop = HsioPat.dcvPatStop();
		if ( myOpt.hsioSpecialBreakPoint == 1 )
                {
                    printf("After disconnect relays and stopping launch ....... Hsio.dcvPatStop :: %d.\n", patStop);
                    EV_BreakPoint("After disconnect relays and stopping pattern ....... \n");
                }
           }
           else {
              printf(" Couldn't launch HSIO pattern ...\n");
              return DcvFail;
           }

        } // SubRate

        ev_PG_Deallocate((int)TxLapis1);   // deallocate
        ev_PG_Deallocate((int)TxLapis2);   // deallocate

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACVfyBasicFunc::thermalFullTxRxPpmuTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                      EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                      bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80], tmpN1[128];
        boolean status=true, loadOK=false;
        bool uiSecond = false;
        // DC
        int numberOfmeas=1, numberOfpin=32, i,j;
        float real_measure[1][32];
        int slot, realChannel, pinOnCard, tpMax;
	ev_multi_float ppmu_meas;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

        double uiPS[] = { 156.25*1.0e-12, 250*1.0e-12, 300*1.0e-12, 500*1.0e-12, 1000.0*1.0e-12};
        double uiFREQ[] = { 6.4*1.0e+9, 4.0*1.0e+9, 3.333*1.0e+9, 2.0*1.0e+9, 0.1*1.0e+9};

        HsioDcvPattern HsioPat;

        charUtils hwsetup(TxPins, RxPins);

        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 5;

	tester->DLogTestSubtitle(tmpN);

        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tpMax = 3;
        else
            tpMax = 1;

        for ( int tp = 0; tp < tpMax; tp++) {
            if ( myOpt.hsioSpecialBreakPoint == 999 ) {
                tempPattern = tempPatternName[tp];
                tempUKAPattern = tempUKAPatternName[tp];
            }
            else {
                tempPattern = myOpt.patternName;
                if ( strcmp(tempPattern,tempPatternName[0]) == 0 )
                    tempUKAPattern = tempUKAPatternName[0];
                else if ( strcmp(tempPattern,tempPatternName[1]) == 0 )
                    tempUKAPattern = tempUKAPatternName[1];
                else if ( strcmp(tempPattern,tempPatternName[2]) == 0 )
                    tempUKAPattern = tempUKAPatternName[2];
                else tempUKAPattern = tempUKAPatternName[0];
            }

	sprintf(tmpN1,"%s-%s",tempPattern, tempUKAPattern);

    	for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
            if ( myOpt.enableUISweep ) {
                if ( uiSecond == false )
                    freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
                else
                    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
            }
            else {
                if ( uiSecond == false ) freqi = uiFREQ[uiIndex];
                else uii = uiPS[uiIndex];
            }

            // Temperature test
            if ( myOpt.enableTemperatureTest ) {
                printf("Before Start Test......\n");
                tempStatus = hwsetup.testTemperature(_pinId);
            }
            // Break
            if ( myOpt.hsioSpecialBreakPoint == 1 )
                EV_BreakPoint("Before Start test.....");


            if ( myOpt.hsioSpecialBreakPoint == 1 )
                printf("BFAULT=0x%x, LOOVCSR=0x%x, BPEINH=0x%x. \n", tr_read_int(0,BFAULT, _pinId,NULL), tr_read_int(0,LOOVCSR, _pinId,NULL), tr_read_int(0,BPEINH, _pinId,NULL));

            if (  tr_read_int(0,BFAULT, _pinId,NULL) != 0 )
                tr_write_int(BFAULT, _pinId, 0xFF, 0);
            if (  tr_read_int(0,LOOVCSR, _pinId,NULL) != 0 )
                tr_write_int(LOOVCSR, _pinId, 0x4, 0);


            for ( int numLoops = 0; numLoops < myOpt.embeddedPatternIndex; numLoops++ )
            {
                printf("*** NUMBER OF LOOPS = %d. ********************************************************************** \n", numLoops );
                if ( myOpt.hsioSpecialBreakPoint == 1 )
                    printf("BFAULT=0x%x, LOOVCSR=0x%x, BPEINH=0x%x. \n", tr_read_int(0,BFAULT, _pinId,NULL), tr_read_int(0,LOOVCSR, _pinId,NULL), tr_read_int(0,BPEINH, _pinId,NULL));

                // Load pattern
                if ( ( uiIndex > 0)  ||  ( tp > 0 ) || ( numLoops > 0 ) )
                    loadOK = HsioPat.dcvPatReload(tempUKAPattern);
                else
   	            loadOK = HsioPat.dcvPatLoad(tempUKAPattern);
   	        if ( !loadOK ) {
                    cout << " Couldn't load HSIO pattern " <<  tempUKAPattern << endl;;
                    return DcvFail;
                }

                // set Frequency
                bool freqStatus = Freq.setFreq(_pinId, uiSecond?1/uii:freqi);  // 4GHz - 250pS
                printf("Pattern runs at %6.4f Gbps.\n", uiSecond?1.0e-9/uii:freqi*1.0e-9);
                // set levels
                serdes_levels(_pinId, 0.0, myOpt.startVswing, TR_NO_FLOAT, TR_NO_FLOAT,
		              myOpt.startPEFloat, myOpt.startVod , myOpt.startVswing/2 , myOpt.startPEFloat);
                if ( myOpt.hsioSpecialBreakPoint == 1 )
                    printf("BFAULT=0x%x, LOOVCSR=0x%x, BPEINH=0x%x. \n", tr_read_int(0,BFAULT, _pinId,NULL), tr_read_int(0,LOOVCSR, _pinId,NULL), tr_read_int(0,BPEINH, _pinId,NULL));
                // connect relays
	        if ( myOpt.enableDCCouple )
                    serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);
                // Launcher pattern
                if ( false == HsioPat.dcvPatLaunch(false, 0)) {
                    printf(" Couldn't launch HSIO pattern ...\n");
                    return DcvFail;
                }
                if ( myOpt.hsioSpecialBreakPoint == 1 )
                    printf("BFAULT=0x%x, LOOVCSR=0x%x, BPEINH=0x%x. \n", tr_read_int(0,BFAULT, _pinId,NULL), tr_read_int(0,LOOVCSR, _pinId,NULL), tr_read_int(0,BPEINH, _pinId,NULL));

    // User Keep Alive
                // wait 100ms
                 WaitWithSlotWrite(100000, slot);// wait 100mS for settling	

                // Temperature test
                if ( myOpt.enableTemperatureTest ) {
                    printf("Pattern running ......\n");
                    tempStatus = hwsetup.testTemperature(_pinId);
                }
                // Break
                if ( myOpt.hsioSpecialBreakPoint == 1 )
                    EV_BreakPoint("After launch after KEEP Alive.....");

    //Reload
                loadOK = HsioPat.dcvPatReload(tempPattern);
   	        if ( !loadOK ) {
                    cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
                    return DcvFail;
                }
    // Re--set Frequency
                freqStatus = Freq.setFreq(_pinId, uiSecond?1/uii:freqi);  // 4GHz - 250pS
                printf("Pattern runs at %6.4f Gbps.\n", uiSecond?1.0e-9/uii:freqi*1.0e-9);
    //ReLaunch
                if ( false == HsioPat.dcvPatLaunch(false, 0)) {
                    printf(" Couldn't launch HSIO pattern ...\n");
                    return DcvFail;
                }


                // Break
                if ( myOpt.hsioSpecialBreakPoint == 1 )
                    EV_BreakPoint("After launch .....");

                // data log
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
                        pinOnCard = getPinNumberOnCard(pinTC);
		        realChannel = getChanNum(pinTC);
		        //int lane = getPinNumberOnCard(pinTC)/4;
		        slot = getDigitalSlotNum(pinTC);

		        if (!isDriverChannel(pinTC))  {

                            int readRxError = tr_read_int(0, SERRORST, mypin, NULL) & 0xAFFFFF;
	    		    //sprintf(tmp,"%s,%s Tx-%d",tmpN1,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
	    		    snprintf(tmp,sizeof(tmp),"%s,%s Tx-%d",tmpN1,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		    snprintf(tmpF,sizeof(tmpF),"Freq %6.4f Gbps", uiSecond?1.0e-9/uii:freqi*1.0e-9);
			    status &=datalogCommon(pt, readRxError, mypin, realChannel, tmp, tmpF, slot, pinOnCard, readSDRAMdata, false);
                        }
	            } // Real HW ?
                } // Pin Loop

                // wait 100ms
                WaitWithSlotWrite(100000, slot);// wait 100mS for settling	

                // Temperature test
                if ( myOpt.enableTemperatureTest ) {
                    printf("After SDRAM Trans/Receive ......\n");
                    tempStatus = hwsetup.testTemperature(_pinId);
                }
                if ( myOpt.hsioSpecialBreakPoint == 1 )
                    EV_BreakPoint("After SDRAM Trans/Receive .....");

                // Pattern stop
                int patStop = 0;
                patStop = HsioPat.dcvPatStop();

                // Disconnect relays
                if ( myOpt.enableDCCouple )
                    serdes_disconnect_pins(_pinId, EV_SERDES_DCL, 0.001);

	        if ( myOpt.hsioSpecialBreakPoint == 1 )
                {
                    printf("After disconnect relays and stopping launch ....... Hsio.dcvPatStop :: %d.\n", patStop);
                    EV_BreakPoint("After disconnect relays and stopping pattern ....... \n");
                }

                // DC
                serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);
                //if ( myOpt.enableTemperatureTest )
                //    tempStatus = hwsetup.testTemperature(_pinId);

                serdes_voltage_ppmu( TxPins /*myOpt.testTxPins*/, myOpt.fvTempTest,  6.0,  0.032,  TR_NO_FLOAT,   TR_NO_FLOAT,   APPLY, 0.1);   // Tx - FVMI
                serdes_current_ppmu( RxPins /*myOpt.testRxPins*/, -0.032, 0.032 , 6.0,   TR_NO_FLOAT,   TR_NO_FLOAT,   APPLY, 0.1);      // Rx - FIMV
                //ppmu_meas = measure_serdes_voltage_ppmu(myOpt.testRxPins, 6.0/* vrange[]*/, 64, OO_NC, 10e-3);
                for ( i=0; i < numberOfmeas; i++) {
                    for ( j=0; j < numberOfpin; j++) {
                        ppmu_meas = measure_serdes_voltage_ppmu(TxPins/*myOpt.testRxPins*/, 6.0/* vrange[]*/, 64, OO_NC, 10e-3);
	    		snprintf(tmp,sizeof(tmp),"%s,%s NOM-%d",tmpN1,testTitle.c_str(),i);
                        //if ( EVt_CONNECTED_TO_TESTER ) {
                            real_measure[i][j]=(double)ppmu_meas;
                            status &= tester->DLog (10000+j+1, tmp, real_measure[i][j], 0.7, 2.7, U_V, "MV_", slot, j+1 /*pinOnCard*/ );
                        //}
                    }
                }


//#if 0
                // DISCONN
                //serdes_voltage_ppmu( TxPins, 1.0,  6.0,  0.032,    -0.032,   0.032,   DISCONN, 0.1);
                //serdes_current_ppmu( RxPins, 0.000, 0.032 , 6.0,    -6.0,   6.0,   DISCONN, 0.1);

                //serdes_current_ppmu( RxPins, -0.032, 0.032 , 6.0,    -6.0,   6.0,   APPLY, 0.1);      // Rx - FIMV
                //serdes_voltage_ppmu( TxPins, 0.000,  6.0,  0.032,    -0.032,   0.032,   APPLY, 0.1); // Tx - FVMI
                for ( i=0; i < numberOfmeas; i++) {
                    for ( j=0; j < numberOfpin; j++) {
                        ppmu_meas = measure_serdes_current_ppmu(TxPins/*myOpt.testTxPins*/, 0.032/* irange[]*/, 64, OO_NC, PARALLEL, 10e-3);
	    		snprintf(tmp,sizeof(tmp),"%s,%s NOM-%d",tmpN1,testTitle.c_str(),i);
                        //if ( EVt_CONNECTED_TO_TESTER ) {
                            real_measure[i][j]=(double)ppmu_meas;
                            status &= tester->DLog (11000+j+1, tmp, real_measure[i][j]*1.0e-3, -0.032, 0.032, U_A, "MI_", slot, j+1 /*pinOnCard*/ );
                        //}
                    }
                }
                // DISCONN
                //serdes_current_ppmu( RxPins, 0.002, 0.032 , 6.0,    -6.0,   6.0,   DISCONN, 0.1);
                //serdes_voltage_ppmu( TxPins, 0.000,  6.0,  0.032,    -0.032,   0.032,   DISCONN, 0.1);
//#endif

                WaitWithSlotWrite(500000, slot);// till settlemeasure_serdes_current_ppmu(myOpt.testTxPins, 0.032/* irange[]*

                if ( myOpt.enableTemperatureTest ) {
                    printf("After PPPMU test ......\n");
                    tempStatus = hwsetup.testTemperature(_pinId);
                }
                if ( myOpt.hsioSpecialBreakPoint == 1 )
                    EV_BreakPoint("After PPPMU test .....");

                serdes_voltage_ppmu( TxPins,TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT,REMOVE, 0.1);
                serdes_current_ppmu( RxPins,TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT,REMOVE, 0.1);

                serdes_disconnect_pins(_pinId, EV_SERDES_DCL, 0.001);

         // DC
/*

            // connect PPPMU
            serdes_connect_pins(_pinId, EV_SERDES_PPMU, 0.001);
            // Temperature test
            tempStatus = hwsetup.testTemperature(_pinId);

            ***************** PPPMU Force and Measure
            // voltage : EVe_SerdesVoltagePpmu() - serdes_voltage_ppmu, measure_serdes_voltage_ppmu, test_serdes_voltage_ppmu
            // Current : EVe_SerdesCurrentPpmu() - serdes_current_ppmu, measure_serdes_current_ppmu, test_serdes_current_ppmu
            //                      EV_Pgid,     Force  Vrange IRange, clampLo, clampHi, State, Delay
            // PPPMU Tx pins force 1V
            serdes_voltage_ppmu( TxPins, 1.0,  6.0,  0.032,    -0.032,   0.032,   APPLY, 0.1);
            //                      EV_Pgid,     Force  Irange VRange, clampLo, clampHi, State, Delay
            // PPPMU Rx pins sink 32mA, TR_NO_FLOAT

enum  ev_RTLS_on_off {
  REMOVE,			// power down and disconnect //
  APPLY,			// power up and connect //
  CONN,				// connect //
  DISCONN,			// disconnect //
  RSEQ,				// connect before and disconnect after //
  RSEQ_SWAP,			// SWAP_TO before and SWAP_FROM after //
  POWER_UP,			// power on //
  POWER_DOWN,			// power down //
  RSEQ_SWAP_FROM,               // SWAP_FROM before and SWAP_TO after //
  OO_NC = TR_NO_INT
};
enum ev_RTLS_meas_method {
  PARALLEL,
  SERIAL,
  GANGED,
  MM_NC = TR_NO_INT
};
            serdes_current_ppmu( RxPins, -0.032, 0.032 , 8.0,    -8.0,   8.0,   APPLY, 0.1);
            //                               EV_Pgid,  IRange  Averages State, MEAS Method Delay
            // wait 50ms
            WaitWithSlotWrite(50000, slot);// wait 50mS for settling	
            // Temperature test
            tempStatus = hwsetup.testTemperature(_pinId);
            // disconnect PPPMU
            serdes_disconnect_pins(_pinId, EV_SERDES_PPMU, 0.001);

            ppmu_meas = measure_serdes_current_ppmu(RxPins, irange[], 64, OO_NC, PARALLEL, 10e-3);
            //                               EV_Pgid,  VRange  Averages State, Delay
            ppmu_meas = measure_serdes_voltage_ppmu(TxPins, vrange[], 64, OO_NC, 10e-3);

*/

/****************************************************************************************************************/
            } // number of loops

        } // UI loop


        } // 3 patterns

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACVfyBasicFunc::subRateK285Test(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                          EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                          bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80];
        boolean status=true, loadOK=false, uiSecond=false;
        float primeFreq = 6.4e+9;   // 6.4GHz
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

        HsioDcvPattern HsioPat;
        
        // Need to get the first slot number for the delay WaitWithSlotWrite()
        pinInfoAll.Start();
        EV_Pgid currPin = pinInfoAll.Next();
        int32 hsioChan = currPin.GetTCResource(1);
        int slot= getDigitalSlotNum( hsioChan);
        //////

        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 7;
	tester->DLogTestSubtitle(tmpN);
    	for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
            if ( myOpt.enableUISweep ) {
                if ( uiSecond )
                    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                else freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
            }
            else {
                if ( uiSecond )
                uii = vfyUIs[uiIndex];
                else freqi = vfyFreq[uiIndex];
            }

            if ( ( uiIndex > 0 ) || ( pt > K285SUB1 ) )
   	        loadOK = HsioPat.dcvPatReload(tempPattern);
            else
   	        loadOK = HsioPat.dcvPatLoad(tempPattern);
            if ( false == loadOK ) {
                cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
                return DcvFail;
            }

            boolean freqStatus = Freq.setFreq(_pinId, (uiSecond)?1/uii:freqi);
            WaitWithSlotWrite(10000, slot);// wait 10mS for settling	

            //Change Subrate for UI loops SSUBRT    : 0x00-prime, 0x1-1/2, 0x2-1/4, 0x3-1/8, 0x4-1/16, 0x5-1/32
	    //Change Subrate for UI loops SYNTHCTRL : 0x80-prime, 0x9-1/2, 0xA-1/4, 0xB-1/8, 0xC-1/16, 0xD-1/32
            // It makes infinite loop.
            //subRateSynCtrl(pinInfoAll, synthCtrl[uiIndex], subRate[uiIndex]);

	    if ( myOpt.enableDCCouple )
                serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);

            int subRate = int(pow(2.0, (pt-K285SUB1)));
            double ffreq= (uiSecond)?1.0e-9/uii:freqi*1.0e-9;
            if ( HsioPat.dcvPatLaunch(false, 0))  // 0mS
            {
                if ( myOpt.hsioSpecialBreakPoint == 1 )  {
                    EV_BreakPoint("After launch .....");
                }
                // Check the ERROR status for each Rx channel - FMT016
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

		        if (!isDriverChannel(pinTC)) {
                            //printf("2.SSUBRT=0x%x, SYNTHCTRL=0x%x. \n", tr_read_int(0, SSUBRT, mypin, NULL), tr_read_int(0, SYNTHCTRL, mypin, NULL));
                            int readRxError = tr_read_int(0, SERRORST, mypin, NULL) & 0xAFFFFF;
	    		    //sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
	    		    sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		    sprintf(tmpF,"Freq %6.4f Gbps,SubRate=%d,FFreq %6.4f.", ffreq, subRate, ffreq/subRate);
			    status &=datalogCommon(pt, readRxError, mypin, realChannel, tmp, tmpF, slot, pinOnCard, readSDRAMdata, false);
                         }
	            } // Real HW ?
                } // Pin Loop
                patStop = HsioPat.dcvPatStop();
           }
           else {
              printf(" Couldn't launch HSIO pattern ...\n");
              return DcvFail;
           }
        } // SubRate

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACVfyBasicFunc::negativeBasicFunctionTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                          EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                          bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80];
        boolean status=true, loadOK=false, uiSecond=false;
        HsioDcvPattern HsioPat;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

        // Need to get the first slot number for the delay WaitWithSlotWrite()
        pinInfoAll.Start();
        EV_Pgid currPin = pinInfoAll.Next();
        int32 hsioChan = currPin.GetTCResource(1);
        int slot= getDigitalSlotNum( hsioChan);
        //////

        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 7;
	tester->DLogTestSubtitle(tmpN);
    	for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
            if ( myOpt.enableUISweep ) {
                if ( uiSecond )
                    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                else freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
            }
            else {
                if ( uiSecond )
                uii = vfyUIs[uiIndex];
                else freqi = vfyFreq[uiIndex];
            }

            if ( ( uiIndex > 0 ) || ( pt > NNORMALP ) )
   	        loadOK = HsioPat.dcvPatReload(tempPattern);
            else
   	        loadOK = HsioPat.dcvPatLoad(tempPattern);
            if ( false == loadOK ) {
                cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
                return DcvFail;
            }
            bool freqStatus = Freq.setFreq(_pinId, (uiSecond)?1/uii:freqi);  // 4GHz - 250pS
            WaitWithSlotWrite(10000, slot);// wait 10mS for settling	

            if ( !freqStatus )
                printf(" Can't set required frequency %6.3f Gbps.\n", (uiSecond)?(1.0e-9/uii):freqi*1.0e-9);

	    if ( myOpt.enableDCCouple )
               serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);

            if ( HsioPat.dcvPatLaunch(false, 0))  // 0mS
            {
                if ( myOpt.hsioSpecialBreakPoint == 1 ) {
                    EV_BreakPoint("After launch .....");
                }
                // Check the ERROR status for each Rx channel - FMT016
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
		        //int lane = getPinNumberOnCard(pinTC)/4;
		        int slot = getDigitalSlotNum(pinTC);

		        if (!isDriverChannel(pinTC)) {
                            int readRxError = tr_read_int(0, SERRORST, mypin, NULL) & 0xAFFFFF;
	    		    //sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
	    		    sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		    sprintf(tmpF,"Freq %6.4f Gbps", (uiSecond)?1.0e-9/uii:freqi*1.0e-9);
                            // FAIL then PASS
			    status &=datalogCommon(pt, readRxError, mypin, realChannel, tmp, tmpF, slot, pinOnCard, readSDRAMdata, true);
                         }
	            } // Real HW ?
                } // Pin Loop
                patStop = HsioPat.dcvPatStop();
           }
           else {
              printf(" Couldn't launch HSIO pattern ...\n");
              return DcvFail;
           }
        } // SubRate

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACVfyBasicFunc::multiTimeDomainTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                          EV_Pgid RxPins, const char* tmpN, double td1[], double td2[], double deNomMt[], int subRateMt[],
                          int synthCtrlMt[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80];
        boolean status=true, loadOK=false;
        float uiiTx, uiiRx;
        HsioDcvPattern HsioPat;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

	tester->DLogTestSubtitle(tmpN);
        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

	// subRate
        // MTD
	//          Tx                                       Rx
        //----------------------------------------------------------------------------------------
        // Case 0   Prime - 4G                               Prime - 4G
        // Case 1   Prime - 4G                               0x1   - 2G
        // Case 2   0x1   - 2G                               Prime - 4G
        // Case 3   Prime - 4G                               0x2   - 1G
        // Case 4   0x2   - 1G                               Prime - 4G
        // Case 5   Prime - 4G                               0x3   - 0.5G
        // Case 6   0x3   - 0.5G                             Prime - 4G
        // Case 7   Prime - 4G                               0x4   - 0.25G
        // Case 8   0x4   - 0.25G                            Prime - 4G
        // Case 9   Prime - 4G                               0x5   - 0.125G
        // Case 10  0x5   - 0.125G                           Prime - 4G
        // Tx  : 0 0 1 0 2 0 3 0 4 0 5
        //       8 8 9 8 a 8 b 8 c 8 d
        // Rx  : 0 1 0 2 0 3 0 4 0 5 0
        //       8 9 8 a 8 b 8 c 8 d 8
        // How to make 3:5 or 5:3 Ratio?
        for ( int uiIndex=0; uiIndex < 25; uiIndex++) {

            if ( ( uiIndex > 0 ) || ( pt > EPRBS7 ) )
   	        loadOK = HsioPat.dcvPatReload(tempPattern);
            else
   	        loadOK = HsioPat.dcvPatLoad(tempPattern);
            if ( false == loadOK ) {
                cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
                return DcvFail;
            }

            boolean freqStatus = Freq.setDualFreq(TxPins, td1[uiIndex], RxPins, td2[uiIndex]);
            //printf("SD1=%6.3f Gbps SD2=%6.3f Gbps.\n", td1[uiIndex]*1.0e-9, td2[uiIndex]*1.0e-9);
            if ( !freqStatus )
                printf(" Can't set required frequencies for Tx=%6.3f Gbps Rx=%6.3f Gbps.\n", td1[uiIndex]*1.0e-9, td2[uiIndex]*1.0e-9);

	    if ( myOpt.enableDCCouple )
                serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);
            if ( HsioPat.dcvPatLaunch(false, 0))  // 0mS
            {
                if ( myOpt.hsioSpecialBreakPoint == 1 )
                    EV_BreakPoint("After launch .....");
                // Check the ERROR status for each Rx channel - FMT016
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
		        //int lane = getPinNumberOnCard(pinTC)/4;
		        int slot = getDigitalSlotNum(pinTC);

		        if (!isDriverChannel(pinTC))  {
                            int readRxError = tr_read_int(0, SERRORST, mypin, NULL) & 0xAFFFFF;
	    		    //sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
	    		    sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
			    sprintf(tmpF,"TX-%6.2f MHz RX-%6.2f MHz Ratio : %5.4f ", td1[uiIndex]*1.0e-6, td2[uiIndex]*1.0e-6, td1[uiIndex]/td2[uiIndex]);
			    status &=datalogCommon(pt, readRxError, mypin, realChannel, tmp, tmpF, slot, pinOnCard, readSDRAMdata, false);
                         }
	     	    } // Real HW ?
                } // Pin Loop
                patStop = HsioPat.dcvPatStop();
           }
           else {
              printf(" Couldn't launch HSIO pattern ...\n");
              return DcvFail;
           }
	} // SubRate

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACVfyBasicFunc::embeddedTrackTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                          EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                          bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
        int realPhaseOffset=0, phaseBase=0;
	char tmp[80], tmpF[80], phaseChar[80];
        boolean status=true, loadOK=false, uiSecond = false;
        HsioDcvPattern HsioPat;
        EV_Pgid pgidSD1, pgidSD2;
        char subTestStr[128];
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

        // Need to get the first slot number for the delay WaitWithSlotWrite()
        pinInfoAll.Start();
        EV_Pgid currPin = pinInfoAll.Next();
        int32 hsioChan = currPin.GetTCResource(1);
        int slot= getDigitalSlotNum( hsioChan);
        //////


        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 7;
	tester->DLogTestSubtitle(tmpN);
    	for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
            if ( myOpt.enableUISweep ) {
                if ( uiSecond )
                    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                else freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
            }
            else {
                if ( uiSecond )
                uii = vfyUIs[uiIndex];
                else freqi = vfyFreq[uiIndex];
            }

            for ( int f=0; f < 2; f++) {
                if ( f == 0 )
                    sprintf (subTestStr," Positive Phase Offset");
                else
                    sprintf (subTestStr," Negative Phase Offset");
	        tester->DLogTestSubtitle(subTestStr);

            int failFlag=0;
	    for ( int phaseOffset = myOpt.startPhaseOffset; phaseOffset < myOpt.endPhaseOffset; phaseOffset +=myOpt.resolPhaseOffset )   // 0 ~ 0x3ff, 0x400 ~ 0x7ff
            {
            if ( ( uiIndex > 0 ) || ( pt > NORMALP ) || ( f > 0 ) || ( phaseOffset > 0 ))
   	        loadOK = HsioPat.dcvPatReload(tempPattern);
            else
   	        loadOK = HsioPat.dcvPatLoad(tempPattern);
            if ( false == loadOK ) {
                cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
                return DcvFail;
            }

            bool freqStatus = Freq.setFreq(_pinId, (uiSecond)?1/uii:freqi);  // 4GHz - 250pS
            WaitWithSlotWrite(10000, slot);// wait 10mS for settling	
 
            if ( !freqStatus )
                printf(" Can't set required frequency %6.3f Gbps.\n", (uiSecond)?(1/uii)*1.0e-9:freqi*1.0e-9);

	    if ( myOpt.enableDCCouple )
                serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);
	    // Increase Phase offset to check Embedded tracking mode
            // Positive Direction : 0 ~ 1023
            // Negative Direction : 1024 ~ 2047
            //int failFlag=0;
	    //for ( int phaseOffset = myOpt.startPhaseOffset+phaseBase; phaseOffset < myOpt.endPhaseOffset; phaseOffset +=myOpt.resolPhaseOffset )   // 0 ~ 0x3ff, 0x400 ~ 0x7ff
            //{
	        tr_write_int(LNPICTRL1, _pinId, 0x80 | 0x9, 0 );  // 0x80 : write+Serializer clocked from phase interpolated clock
                                                              // 0x9 : (0=freeze, 1=Load Offset, 2=Track Self, 3=Track Master, 4=Track self/master)
                realPhaseOffset = phaseOffset;
                if ( f == 0 )
                {
	            tr_write_int(LNPICTRL0, _pinId, 0xC00 | phaseOffset, 0 ); // Positive direction, offset = 0
		    strcpy(phaseChar,"+");
                }
	        else
                {
	            tr_write_int(LNPICTRL0, _pinId, 0x800 | phaseOffset, 0 ); // Negative direction, offset = 0
		    strcpy(phaseChar,"-");
                }

                if ( HsioPat.dcvPatLaunch(false, 0))  // 0mS
                {
                    if ( myOpt.hsioSpecialBreakPoint == 1 )
                        EV_BreakPoint("After launch .....");

                    failFlag = 0;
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

                            if (!isDriverChannel(pinTC)) {
	    		        //sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
                                int readRxError = tr_read_int(0, SERRORST, mypin, NULL);
                                if ( (tr_read_int(0, SFLCOUNT, mypin, NULL) & 0xFFFFFFFF) > 0 )
                                    failFlag++;
	    		        sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		        snprintf(tmpF, sizeof(tmpF), "Freq %6.4f Gbps, %sPhaseOffset %d,", (uiSecond)?(1.0e-9/uii):freqi*1.0e-9, phaseChar, realPhaseOffset);
			        status &=datalogCommon(pt, readRxError, mypin, realChannel, tmp, tmpF, slot, pinOnCard, readSDRAMdata, false);
                           }
	                } // Real HW ?
                    } // Pin Loop
                    // stop
                    patStop = HsioPat.dcvPatStop();
              }  // launch
              else {
                  printf(" Couldn't launch HSIO pattern ...\n");
                  return DcvFail;
              }
              if ( failFlag == 0 ) break;
	    } // phase offset - interpolater
            } // Positive or Negative Phase
        } // SubRate

        //EV_BreakPoint("After Test");

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACVfyBasicFunc::eyeMaskFunctionTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                              EV_Pgid TxPins, EV_Pgid RxPins, const char* tmpN,
                              double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80];
        bool status=true, loadOK=false, statusTemp = false, uiSecond = false;
        float Vswing = 1.5;  // Should be user programmable
        int maxEmIndex;
        HsioDcvPattern HsioPat;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

	tester->DLogTestSubtitle(tmpN);

        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];
	// Eye setup
        // SEMCTL, SEMFLCDA, SEMFLCIX, SEMFLST, SEMSTB0, SEMSTB1
        // load pattern - set UI - set Eye mask - start pattern - read fail or error -
        //                       - set or adjust Eye mask position - start pattern - read fail or error -

        int pinOnCard, realChannel, slot;
        char tmpem1[16], tmpem[128];
        const char* pChar="P";

        if ( myOpt.enableEyeMaskSweep )
            maxEmIndex = 3;
        else
            maxEmIndex = 1;

        int statusEmControl = tr_read_int(0, SEMCTL, RxPins, NULL);
        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 7;
    	for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
            if ( myOpt.enableUISweep ) {
                if ( uiSecond )
                    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                else freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
            }
            else {
                if ( uiSecond )
                uii = vfyUIs[uiIndex];
                else freqi = vfyFreq[uiIndex];
            }

            if ( ( uiIndex > 0 ) || ( pt > EPRBS7 ) )
   	        loadOK = HsioPat.dcvPatReload(tempPattern);
            else
   	        loadOK = HsioPat.dcvPatLoad(tempPattern);
            if ( false == loadOK ) {
                cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
                return DcvFail;
            }

            bool freqStatus = Freq.setFreq(_pinId, freqi);  // 4GHz - 250pS
            WaitWithSlotWrite(10000, slot);// wait 10mS for settling	

            if ( !freqStatus )
                printf(" Can't set required frequency %6.3f Gbps.\n", uiSecond?(1.0e-9)/uii:freqi*1.0e-9);

	    if ( myOpt.enableDCCouple )
                serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);

            //if ( statusEmControl&0x400 == 0 )  // Eye Mask Char was not aborted.
            if ( true )
            {
	        // enable Eye Mask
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
                    if ( emModeFinal == 2 )
                        tr_write_int(BDCRHREFD, RxPins, convertDCLeveltoIntger(Vswing/2), 0 );
                    else {
                        tr_write_int(BDCRHREFD, RxPins, convertDCLeveltoIntger((Vswing/2)-(Vswing*0.3)), 0 );
                        tr_write_int(BDCRHREFU, RxPins, convertDCLeveltoIntger((Vswing/2)+(Vswing*0.3)), 0 );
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
		        // For loop
	                // Do test
                        if ( HsioPat.dcvPatLaunch(false, 0))  // 0mS
                        {
                            if ( myOpt.hsioSpecialBreakPoint == 1 )
                                EV_BreakPoint("After launch .....");

                            // Get fail status - Per Pin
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
                                    pinOnCard = getPinNumberOnCard(pinTC);
		       		    realChannel = getChanNum(pinTC);
		                    slot = getDigitalSlotNum(pinTC);
                                    if (!isDriverChannel(pinTC)) {

                                    int readFailStatus = tr_read_int(0, SEMFLST, mypin, NULL);
                                    if ( ( readFailStatus & 0xFFF ) > 0 )
                                    //if ( false )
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
			                printf("PASS ---Current Location : %s\n", tmpem);
                                        // PASS then break and report current setup-----
                                        break;
                                    }

                                    // Data log
	    	                    sprintf(tmpF,"Freq %6.4f Gbps", (uiSecond)?(1.0e-9/uii):freqi*1.0e-9);
                                    if ( statusTemp ) {
                                        snprintf(tmp,sizeof(tmp),"%s,%s,%s,%s Tx-%d",tmpN,emModeStr[emModeFinal/2-1],tmpem,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
                                        for(int n=0; n < 12; n++) {
                                            status &= tester->DLog (40000+n+1, tmp, failCountEm[n], 0, 0, U_HEX32,tmpF, slot, pinOnCard );
                                        }
                                    }
                                    else {
		        		int stb0 = tr_read_int(0,SEMSTB0, mypin, NULL );   // t1 : Max   t0 : 0
		        		int stb1 = tr_read_int(0,SEMSTB1, mypin, NULL );   // t3 : Max   t2 : 0
                                        // TODO  -  Meaningful output for reEnter and Strobe location
                                        //sprintf(tmp,"%s,%s,RE-0x%x,S0-0x%x,S1-0x%x,%s Tx-%d",tmpN,emModeStr[emModeFinal/2-1],emReEnter[reEnter],stb0,stb1,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
                                        snprintf(tmp,sizeof(tmp),"%s,%s,RE-0x%x,S0-0x%x,S1-0x%x,%s Tx-%d",tmpN,emModeStr[emModeFinal/2-1],emReEnter[reEnter],stb0,stb1,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
                                        status &= tester->DLog (40000+realChannel+1, tmp, 0, 0, 0, U_HEX32,tmpF, slot, pinOnCard );
                                    }

                                } // Rx Pins
 			    } // Valid pins
		        } // Per Pin
		      }  // Launch
                      else {
                          printf(" Couldn't launch HSIO pattern ...\n");
                          return DcvFail;
                      }

                    } // Re-Enter 0-1-2-3
                } //  Eye Mask Mode - 2-4-6
            } // Eye Mask
            else {   // Aborted Eye Mask Characterization
               printf("Can't perform Eye mask Characterization.... Do Normal test.\n");

               if ( HsioPat.dcvPatLaunch(false, 100))  // 100mS
               {
                   if ( myOpt.hsioSpecialBreakPoint == 1 )
                       EV_BreakPoint("After launch .....");

                   // Check the ERROR status for each Rx channel - FMT016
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
                           pinOnCard = getPinNumberOnCard(pinTC);
		           realChannel = getChanNum(pinTC);
		           slot = getDigitalSlotNum(pinTC);

                           if (!isDriverChannel(pinTC)) {
                               int readRxError = tr_read_int(0, SERRORST, mypin, NULL) & 0xAFFFFF;
	    	               //sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
	    		       sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		       sprintf(tmpF,"Freq %6.4f Gbps", (1/uii)*1.0e-9);
			       status &=datalogCommon(pt, readRxError, mypin, realChannel, tmp, tmpF, slot, pinOnCard, readSDRAMdata, false);
                           }
	               } // Real HW ?
                   } // Pin Loop
               } // Launch
            } // Normal test
            // stop
            patStop = HsioPat.dcvPatStop();

        } // SubRate

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

boolean ACVfyBasicFunc::doTest(const char* tempPattern, EV_Pgid myPin, bool uiSecond, double uii, double freqi,
                               double vihLevel, double compareLevels, int vilh)
{
    bool sFailStatus = false;
    int sFailCount = 0;
    bool loadOK = false;
    HsioDcvPattern HsioPat;

    // Need to get the first slot number for the delay WaitWithSlotWrite()
    evPinIterator pinInfo(myPin);
    pinInfo.Start();
    EV_Pgid currPin = pinInfo.Next();
    int32 hsioChan = currPin.GetTCResource(1);
    int slot= getDigitalSlotNum( hsioChan);
    //////
    

    if ( vilh == 0 )  { // Vil
        serdes_levels(myPin, vihLevel, 1.5, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,myOpt.startPEFloat/*emphasis*/,
                      compareLevels/*Vod*/, vihLevel/2/*vref*/, myOpt.startPEFloat /*equalization*/);
    }
    else if ( vilh == 1 ) { // Vih
        serdes_levels(myPin, 0.0, vihLevel, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,myOpt.startPEFloat/*emphasis*/,
                      compareLevels/*Vod*/, vihLevel/2/*vref*/, myOpt.startPEFloat /*equalization*/);
    }

    WaitWithSlotWrite(1000, slot);// wait 1mS for settling	


    if ( vihLevel > myOpt.startVswing )
        loadOK = HsioPat.dcvPatReload(tempPattern);
    else
        loadOK = HsioPat.dcvPatLoad(tempPattern);
    if ( false == loadOK ) {
        cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
        return DcvFail;
    }

    bool freqStatus = Freq.setFreq(_pinId, (uiSecond)?1/uii:freqi);  // 4GHz - 250pS
    WaitWithSlotWrite(10000, slot);// wait 10mS for settling	

    if ( !freqStatus )
        printf(" Can't set required frequency %6.3f Gbps.\n", (uiSecond)?(1.0e-9)/uii:freqi*1.0e-9);

    // runPat
    if ( HsioPat.dcvPatLaunch(false, 0))  // 0mS
    {
        if ( myOpt.hsioSpecialBreakPoint == 1 )
            EV_BreakPoint("After launch .....");

        // read error
        WaitWithSlotWrite(10000, slot);// wait 10mS for settling	
        sFailCount = tr_read_int(0, SFLCOUNT, myPin, NULL) & 0xFFFFFFFF;
    }
    else {
        printf(" Couldn't launch HSIO pattern ...\n");
        return DcvFail;
    }
    // stop
    patStop = HsioPat.dcvPatStop();


    if ( sFailCount )
        sFailStatus = true;

    return sFailStatus;

}

double ACVfyBasicFunc::binaryLevelSearch(const char* tempPattern, EV_Pgid myPin, bool uiSecond, double uii, double freqi,                                                          double vihValue, double lowV, double highV, bool lowFail, bool highFail, int vilh)
{
    double midValue, testResults = 0.0;
    double resolmeasure = 0.012;  // 12/65536 = 183.10546875uV   - BDRHREF, 244.140625uV - BDCRHREF
    bool sFail = false;

    if ( lowFail == highFail )
        return highV;
    do {
        midValue = ( highV + lowV )/2;
        bool sFail = doTest( tempPattern, myPin, uiSecond, uii, freqi, vihValue, midValue, vilh );
        if ( !sFail) {
            testResults = midValue;
            if ( lowV == highV )
                break;
        }
        if ( sFail == lowFail) {
            lowV = midValue;
        } else {
            highV = midValue;
        }
    } while( (fabs(highV-lowV) > resolmeasure ) || ((fabs(midValue) == 0.0) && (lowV != highV)) );

    return testResults;
}

DcvStatus ACVfyBasicFunc::outOfBandFunctionTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                              EV_Pgid TxPins, EV_Pgid RxPins, const char* tmpN,
                              double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80];
        boolean status=true, loadOK=false, uiSecond=false;
        double setOOBLevels[] = { 0.0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5};  // 11 cases
        double vihLevels = 1.5, testRange = 0.2, testlimit = 0.05;
        double startValue, endValue, expectValue;
        HsioDcvPattern HsioPat;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();

	tester->DLogTestSubtitle(tmpN);
        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 7;

        // Before Vih/Vil = 1.5/0.0V
        // LOTXOOBCTL bit-2 and bit-6 are write mask bits.
        // bit-5 and bit-4 : Dynamic Shift ON, bit-3 : polarity of TERM P/N signal
        // bit-1  bit-0  TERM P/N  DATA P/N   Tx_P           Tx_N
        //-----------------------------------------------------------------
        //   0      0        X       L/H     (0.0)1.5+vis     1.5
        //   0      0        X       H/L      1.5            (0.0)1.5 + vis
        //   0      1       L/H      L/H     (0.0)1.5+vis     1.5                  ALLZERO
        //   0      1       L/H      H/L      1.5            (0.0)1.5 + vis        ALLONE ------------------- DEFAULT ?
        //   0      1       H/L       X       1.5            1.5
        //   1      X        X        X       1.5            1.5                         -- Tri-State (Dinh)
        // bit-5  bit-3  Term P/N  SHIFT Tx-P    bit-4   bit-3   TERM P/N  SHIFT Tx_N
        //-----------------------------------------------------------------
        //   1      -        -       vshift_p      1       -         -     vshift_n      -- Static Shift
        //   0      1      H/L       0             0       1       H/L     0             -- Dynamic Shift
        //   0      1      L/H       vshift_p      0       1       L/H     vshift_n
        //   0      0      H/L       vshift_p      0       0       H/L     vshift_n
        //   0      0      L/H       0             0       0       L/H     0             --

        for( int pnIndex = 0; pnIndex < 1; pnIndex++)     // 2
        {
            // 2 cases : LOTXOOBCTL 0x45 ( w-1,pshifton-0,mshifton-0,shiftpol-0,w-1,dinh_on-0,dinh_en-1 )  - Vt < VIH
            //           LOTXOOBCTL 0x4D ( w-1,pshifton-0,mshifton-0,shiftpol-1,w-1,dinh_on-0,dinh_en-1 )  - Vt > VIH
            if ( pnIndex == 0 )
            {
                tr_write_int(LOTXOOBCTL, TxPins, 0x45, 0 );    // Vt < VIH
            }
            else
            {
                tr_write_int(LOTXOOBCTL, TxPins, 0x4D, 0 );    // Vt > VIH
            }

            for ( int oobIndex=0; oobIndex < 1; oobIndex++ )    // 11
	    {
                if ( pnIndex == 0 ) {
                    expectValue =  vihLevels - setOOBLevels[oobIndex];
                    startValue = expectValue - testRange;
                    endValue = expectValue + testRange;
                }
                else {
                    expectValue =  vihLevels;
                    startValue = expectValue  - testRange;
                    endValue = expectValue + testRange;
                }
                // Pattern already set OOB enable
                // STXSADA  - OOB enable 0x8 or Pattern attribute
                //     Tx_P : BVSFTP, Tx_N : BVSFTN
                //          { 0.0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5};  // 11 cases
                // Case 1 Vih 1.5  1.5   1.5  1.5   1.5  1.5   1.5  1.5   1.5  1.5   1.5
                //        Vil 0.0  0.0   0.0  0.0   0.0  0.0   0.0  0.0   0.0  0.0   0.0
                //        Vt  0.0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5
                //        OOB 1.5  1.45  1.4  1.35  1.3  1.25  1.2  1.15  1.1  1.05  1.0
                // Case 2 Vih 1.5  1.45  1.4  1.35  1.3  1.25  1.2  1.15  1.1  1.05  1.0
                //        Vil 0.0  0.0   0.0  0.0   0.0  0.0   0.0  0.0   0.0  0.0   0.0
                //        Vt  0.0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5
                //        OOB 1.5  1.5   1.5  1.5   1.5  1.5   1.5  1.5   1.5  1.5   1.5
                tr_write_int(BVSFTP, TxPins, convertDCLeveltoIntger(setOOBLevels[oobIndex]), 0 );
                tr_write_int(BVSFTN, TxPins, convertDCLeveltoIntger(setOOBLevels[oobIndex]), 0 );

    	        for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
                    if ( myOpt.enableUISweep ) {
                        if ( uiSecond )
                            uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                        else freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
                    }
                    else {
                        if ( uiSecond )
                        uii = vfyUIs[uiIndex];
                        else freqi = vfyFreq[uiIndex];
                    }

#if 0
                    if ( ( uiIndex > 0 ) || ( pt > ALLZEROOOB ) )
   	                loadOK = HsioPat.dcvPatReload(tempPattern);
            	    else
   	                loadOK = HsioPat.dcvPatLoad(tempPattern);
                    if ( false == loadOK ) {
                        cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
                        return DcvFail;
                    }

                    bool freqStatus = Freq.setFreq(_pinId, (uiSecond)?1/uii:freqi);  // 4GHz - 250pS
                    WaitWithSlotWrite(10000, slot);// wait 10mS for settling	

                    if ( !freqStatus )
                        printf(" Can't set required frequency %6.3f Gbps.\n", (uiSecond)?(1.0e-9)/uii:freqi*1.0e-9);
#endif

	            if ( myOpt.enableDCCouple )
                        serdes_connect_pins(_pinId, EV_SERDES_DCL, 0.001);
                    // Check the ERROR status for each Rx channel - FMT016l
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
		             //int lane = getPinNumberOnCard(pinTC)/4;
		             int slot = getDigitalSlotNum(pinTC);

                             if (!isDriverChannel(pinTC)) {
                                 // How to terminate Tx_N or Tx_P pin?
                                 // All '1' Pattern for Tx_P - Tx_N =0.0V
                                 // All '0' Pattern for Tx_N - Tx_P =0.0V
                                 int txP_pinOnCard = ((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14));
                                 int txP_pinTC = ((iodirection == ZEROTOFOUR)?( pinTC-18):( pinTC+14));
                                 if ( pt == ALLONEOOB ) // for TxP, TxN=GND
                                 {
                                     //printf(" pinOnCard=%d, pinTC=%d. pinOnCard_TxP=%d. pinTCTxP=%d. pinOnCard_TxN=%d. pinTCTxN=%d.\n",pinOnCard, pinTC, txP_pinOnCard, txP_pinTC,txP_pinOnCard+1, txP_pinTC+1 );
                                     // terminate txP_pinOnCard+1, txP_pinTC+1
                                 }
                                 else 			// for TxN, TxP=GND
                                 {
                                     //printf(" pinOnCard=%d, pinTC=%d. pinOnCard_TxP=%d. pinTCTxP=%d. pinOnCard_TxN=%d. pinTCTxN=%d.\n",pinOnCard, pinTC, txP_pinOnCard, txP_pinTC,txP_pinOnCard+1, txP_pinTC+1 );
                                     // terminate txP_pinOnCard, txP_pinTC
                                 }

                                 // Binary level search
                                 bool lowFail = doTest( tempPattern, mypin, uiSecond, uii, freqi, vihLevels, startValue, 1 );
                                 bool highFail = doTest( tempPattern, mypin, uiSecond, uii, freqi, vihLevels, endValue, 1 );

                                 double finalLevelsValue = binaryLevelSearch(tempPattern, mypin, uiSecond, uii, freqi, vihLevels,
                                                                             startValue, endValue, lowFail, highFail, 1);

	    		         //sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14)));
	    		         sprintf(tmp,"%s,%s Tx-%d",tmpN,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		         sprintf(tmpF,"VT=%4.3fV,Freq %6.4f Gbps", setOOBLevels[oobIndex],(uiSecond)?(1.0e-9/uii):freqi*1.0e-9);
			         status &=datalogCommonDC(mypin, finalLevelsValue, expectValue, testlimit, realChannel, tmp, tmpF, slot, pinOnCard, false);
                             }
	                } // Real HW ?
                    }

                } // SubRate

            } // 11 Vshift levels
        } // Tx_P and Tx_N

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACVfyBasicFunc::dynamicVilLoopbackTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                              EV_Pgid TxPins, EV_Pgid RxPins, const char* tmpN,
                              double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80];
        boolean status=true, loadOK=false, uiSecond=false;
        double setOOBLevels[] = { 0.0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5};  // 11 cases
        double testlimit = 0.05;
        double startValue, endValue, expectValue;
        //HsioDcvPattern HsioPat;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();
        EV_Pgid pg = EV_Pgid(_pinId);


	tester->DLogTestSubtitle(tmpN);
        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 7;

    	for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
            if ( myOpt.enableUISweep ) {
                if ( uiSecond )
                    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                else freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
            }
            else {
                if ( uiSecond )
                    uii = vfyUIs[uiIndex];
                else freqi = vfyFreq[uiIndex];
            }

            for(float vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue += myOpt.resolVswing )
            {
                // Vih move 0.1V to 1.4V at VIH=1.5V
    	        serdes_levels(pg, vihValue, 1.5, 0.0/*vob*/, 0.0/*vcom*/, myOpt.startPEFloat,
                              (1.5-vihValue)/2 /*Vod*/, (1.5-vihValue)/2/*vref*/, myOpt.startPEFloat);
                startValue = (vihValue-1.5)/2-myOpt.resolVod;
                endValue = (vihValue-1.5)/2+myOpt.resolVod;
                expectValue = (vihValue-1.5)/2;  // termination

	        if ( myOpt.enableDCCouple )
                    serdes_connect_pins(pg, EV_SERDES_DCL, 0.001);
                // Check the ERROR status for each Rx channel - FMT016l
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
                            int txP_pinOnCard = ((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14));
                            int txP_pinTC = ((iodirection == ZEROTOFOUR)?( pinTC-18):( pinTC+14));
                            if ( pt == ALLONEOOB )  { }// for TxP, TxN=GND
                            else {  } 			// for TxN, TxP=GND

                            // Binary level search
                            bool lowFail = doTest( tempPattern, mypin, uiSecond, uii, freqi, vihValue, startValue, 0 );
                            bool highFail = doTest( tempPattern, mypin, uiSecond, uii, freqi, vihValue, endValue, 0 );
                            double finalLevelsValue;
                            if ( lowFail == highFail ) {
                                if ( expectValue < 0 )
                                   finalLevelsValue = expectValue - testlimit*2;
                                else finalLevelsValue = expectValue + testlimit*2;
                            }
                            else {
                                finalLevelsValue = binaryLevelSearch(tempPattern, mypin, uiSecond, uii, freqi, vihValue,
                                                                        startValue, endValue, lowFail, highFail, 0);
                            }

	    		    sprintf(tmp,"%s,%s Tx-%d",tempPattern,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		    sprintf(tmpF,"VIL=%4.3fV,Freq %6.4f Gbps", vihValue,(uiSecond)?(1.0e-9/uii):freqi*1.0e-9);
			    status &=datalogCommonDC(mypin, finalLevelsValue, expectValue, testlimit, realChannel, tmp, tmpF, slot, pinOnCard-2, false);
                       }
	           } // Real HW ?
               }

           } // Vih or vil loop
        } // UI

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

DcvStatus ACVfyBasicFunc::dynamicVihLoopbackTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                              EV_Pgid TxPins, EV_Pgid RxPins, const char* tmpN,
                              double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase)
{
	int32 pinTC;
	char tmp[80], tmpF[80];
        boolean status=true, loadOK=false, uiSecond=false;
        double setOOBLevels[] = { 0.0, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.45, 0.5};  // 11 cases
        double testlimit = 0.05;
        double startValue, endValue, expectValue;
        //HsioDcvPattern HsioPat;
        int firstHsioRes = UTL_GetFirstHsioResource();
        int lastHsioRes = UTL_GetLastHsioResource();
        EV_Pgid pg = EV_Pgid(_pinId);

	tester->DLogTestSubtitle(tmpN);
        if ( myOpt.hsioSpecialBreakPoint == 999 )
            tempPattern = myOpt.patternName;
        else tempPattern = txPatternName[pt];

        if ( myOpt.enableUISweep ) {
            if ( enableUISecondG ) {
                uiSecond = true;
                maxUIIndex = int(((myOpt.endUI - myOpt.startUI)/myOpt.resolUI)) + 1;
            }
            else
                maxUIIndex = int(((myOpt.endFrequency - myOpt.startFrequency)/myOpt.resolFrequency)) + 1;
        }
        else
            maxUIIndex = 7;

    	for ( int uiIndex=0; uiIndex < maxUIIndex; uiIndex++) {
            if ( myOpt.enableUISweep ) {
                if ( uiSecond )
                    uii = uiIndex*myOpt.resolUI + myOpt.startUI;
                else freqi = uiIndex*myOpt.resolFrequency + myOpt.startFrequency;
            }
            else {
                if ( uiSecond )
                    uii = vfyUIs[uiIndex];
                else freqi = vfyFreq[uiIndex];
            }

            for(float vihValue = myOpt.startVswing; vihValue <=myOpt.endVswing; vihValue += myOpt.resolVswing )
            {
    	        serdes_levels(pg, 0.0/*vil*/, vihValue, 0.0/*vob*/, 0.0/*vcom*/, myOpt.startPEFloat,
                              vihValue/2/*Vod*/, vihValue/2/*vref*/, myOpt.startPEFloat);
                startValue = vihValue/2-myOpt.resolVod;
                endValue = vihValue/2+myOpt.resolVod;
                expectValue = vihValue/2;  // termination

#if 0
                if ( ( uiIndex > 0 ) || ( pt > ALLZEROOOB ) || ( vihValue > myOpt.startVswing ) )
   	            loadOK = HsioPat.dcvPatReload(tempPattern);
                else
   	            loadOK = HsioPat.dcvPatLoad(tempPattern);
                if ( false == loadOK ) {
                    cout << " Couldn't load HSIO pattern " <<  tempPattern << endl;;
                    return DcvFail;
                }

                bool freqStatus = Freq.setFreq(_pinId, (uiSecond)?1/uii:freqi);  // 4GHz - 250pS
                WaitWithSlotWrite(10000, slot);// wait 10mS for settling	

                if ( !freqStatus )
                    printf(" Can't set required frequency %6.3f Gbps.\n", (uiSecond)?(1.0e-9)/uii:freqi*1.0e-9);
#endif

	        if ( myOpt.enableDCCouple )
                    serdes_connect_pins(pg, EV_SERDES_DCL, 0.001);
                // Check the ERROR status for each Rx channel - FMT016l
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
                            int txP_pinOnCard = ((iodirection == ZEROTOFOUR)?( pinOnCard-18):( pinOnCard+14));
                            int txP_pinTC = ((iodirection == ZEROTOFOUR)?( pinTC-18):( pinTC+14));
                            if ( pt == ALLONEOOB )  { }// for TxP, TxN=GND
                            else { int dummy = 1; } 			// for TxN, TxP=GND

                            // Binary level search
                            bool lowFail = doTest( tempPattern, mypin, uiSecond, uii, freqi, vihValue, startValue, 1 );
                            bool highFail = doTest( tempPattern, mypin, uiSecond, uii, freqi, vihValue, endValue, 1 );
                            double finalLevelsValue;
                            if ( lowFail == highFail ) {
                                if ( expectValue < 0 )
                                   finalLevelsValue = expectValue - testlimit*2;
                                else finalLevelsValue = expectValue + testlimit*2;
                            }
                            else {
                                finalLevelsValue = binaryLevelSearch(tempPattern, mypin, uiSecond, uii, freqi, vihValue,
                                                                       startValue, endValue, lowFail, highFail, 1);
                            }

	    		    sprintf(tmp,"%s,%s Tx-%d",tempPattern,testTitle.c_str(),((pinOnCard<17)?( pinOnCard+14):( pinOnCard-18)));
	    		    sprintf(tmpF,"VIH=%4.3fV,Freq %6.4f Gbps", vihValue,(uiSecond)?(1.0e-9/uii):freqi*1.0e-9);
			    status &=datalogCommonDC(mypin, finalLevelsValue, expectValue, testlimit, realChannel, tmp, tmpF, slot, pinOnCard-2, false);
                       }
	           } // Real HW ?
               }

           } // Vih or vil loop
        } // UI

	if ( status == true ) return DcvPass ;
	else return DcvFail ;
}

/*********************************************************************/
DcvStatus ACVfyBasicFunc::Test()
{
    DcvStatus status = DcvPass ;  //pass
    EV_Pgid currPinPair;
    int totalTests = 0;
    int totalFails = 0;
    int ionumber = 0;
    int32 pinTC;
    char tmp[80], tmpF[80], tmpN[100];

    HsioDcvPattern HsioPat;

    const char* pinGroupType[] ={"HSIO_All_TXL","HSIO_All_RXH","HSIO_All_TXH","HSIO_All_RXL"};
    bool readSDRAMdata =  false;
    bool enableUISecondG =  false;
    if ( DiagSupportLib::GetTaskParameter("ReadSDRAMData", readSDRAMdata, "_NO_TASK_")) {}
    if ( DiagSupportLib::GetTaskParameter("EnableUISecondGlobal", enableUISecondG, "_NO_TASK_")) {}

    // Init Pins
    utl = UTL_RESOURCE_MANAGER::instance();
    DiagLoaders loadPat;
    DiagNormalRun runPat(NULL, NULL);
    clearPatternTimingfileNames();

    double deNom[6] = {1, 0.5, 0.25, 0.125, 0.0625, 0.03125};
    int subRate[6] = {0x0, 0x1, 0x2, 0x3, 0x4, 0x5};
    int synthCtrl[6] = {0x8, 0x9, 0xA, 0xB, 0xC, 0xD};
    //double td1[13] = {250, 250, 500, 250, 1000, 250, 2000, 250, 4000, 250, 8000, 250, 10000 };   // pS
    //double td2[13] = {250, 500, 250, 1000, 250, 2000, 250, 4000, 250, 8000, 250, 10000, 250 };   // pS
    double td1[25] = {4.0e+9, 4.0e+9, 2.0e+9, 4.0e+9, 1.0e+9, 4.0e+9, 0.5e+9, 4.0e+9, 0.25e+9, 4.0e+9, 0.125e+9, 4.0e+9, 0.1e+9,
                      0.1e+9, 3.3e+9, 1.1e+9, 2.912e+9, 1.456e+9, 1.650e+9, 3.4e+9, 1.234e+9, 0.9e+9, 1.0e+9, 2.6e+9, 3.9e+9};
    double td2[25] = {4.0e+9, 2.0e+9, 4.0e+9, 1.0e+9, 4.0e+9, 0.5e+9, 4.0e+9, 0.25e+9, 4.0e+9, 0.125e+9, 4.0e+9, 0.1e+9, 4.0e+9,
                      0.1e+9, 1.1e+9, 3.3e+9, 1.456e+9, 2.912e+9, 3.4e+9, 1.650e+9, 3.124e+9, 1.0e+9, 0.9e+9, 3.9e+9, 2.6e+9};
    double deNomMt[12] = {1, 1.0, 0.5, 1.0, 0.25, 1.0, 0.125, 1.0, 0.0625, 1.0, 0.03125, 1.0 };
    int subRateMt[12] = {0x0, 0x0, 0x1, 0x0, 0x2, 0x0, 0x3, 0x0, 0x4, 0x0, 0x5, 0x0 };
    int synthCtrlMt[12] = {0x8, 0x8, 0x9, 0x8, 0xA, 0x8, 0xB, 0x8, 0xC, 0x8, 0xD, 0x8 };


    EV_Pgid currTxPgId = ev_PG_Allocate(BASE_SHMINFO);
    EV_Pgid currRxPgId = ev_PG_Allocate(BASE_SHMINFO);
    HsioPinGroupFilter filtByPair(_pinId, 1); //16 per board
    evPinIterator pinInfoAll(filtByPair.DlogGroup());
    HsioPinGroupFilter filtByLane(_pinId, 2); //8 per board  1-5-9-13-17-21-25-29
    evPinIterator pinInfoTx(filtByLane.DlogGroup());
    evPinIterator pinInfoRx(filtByPair.DlogGroup());
    int hsioChant;
    int idx=0;
    pinInfoAll.Start();
    for (currPinPair = pinInfoAll.Next(); !pinInfoAll.Done(); currPinPair = pinInfoAll.Next()) {
        int hsioChan1 = currPinPair.GetTCResource(1);
        if (isDriverChannel(hsioChan1)) //for driver resources
	    currTxPgId +=currPinPair; // ch0,4,8,12,16,20,24,28 Tx
        else currRxPgId +=currPinPair;    // ch2,6,10,14,18,22,26,30 Rx
        if ( idx==0 ) hsioChant = hsioChan1;
        idx++;
    }

    charUtils hwsetup(currTxPgId, currRxPgId);

    EV_Pgid pg = _pinId;
    setDefaultCal(hsioChant);
    dcv_load_hsio_cal(false); // it will have better results.
    serdes_voltage_ppmu(pg, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 0.1);
    waitForBpestBusy(pg, BPEST_ANY_BUSY);

    if ( myOpt.hsioSpecialBreakPoint == 8 )
        EV_BreakPoint("Before serdes_levels() .....");
    // Level Setup: Vih=1.5V, Vswing=1.5V, Voh=0.75V
    // Use Levels Block then don't need this
    serdes_levels(pg, 0.0, myOpt.startVswing, TR_NO_FLOAT/*vob*/, TR_NO_FLOAT/*vcom*/,myOpt.startPEFloat/*emphasis*/,
                  myOpt.startVod /*Vod*/, myOpt.startVswing/2/*vref*/, myOpt.startPEFloat /*equalization*/);
    if ( myOpt.hsioSpecialBreakPoint == 8 )
        EV_BreakPoint("After serdes_levels() .....");

    PatternType ptStart, ptEnd;
    switch( enableTest ) {
        case hsioEmbeddedTrackEnable:
            ptStart = NORMALP;
            ptEnd = K285SUB1;
            break;
        case hsioEmbeddedPatternEnable:    // DONE
            ptStart = EPRBS7;
            ptEnd = EALLZERO;
            break;
        case hsioSubRateK285Enable:        // DONE
            ptStart = K285SUB1;
            ptEnd = K285SUB32;
            break;
        case hsioNegativeBasicFuncEnable:  // DONE
            ptStart = NNORMALP;
            ptEnd = NK285SUB1;
            //ptEnd = NK285SEGLNOTRAN1;
            break;
        case hsioMultiTimeDomainEnable:    // DONE
            //ptStart = NORMALP;
            //ptEnd = NORMALP;
            ptStart = EPRBS7;
            ptEnd = K285SUB1;
            break;
     	case hsioThermalFullTxRxPpmuEnable:  // DONE
            ptStart = NORMALP;
            ptEnd = NORMALP;
            //ptStart = TNOMSDBR;
            //ptEnd = TNOMSDSDBRBR;
            break;
        case hsioEyeMaskEnable:
            ptStart = EPRBS7;
            ptEnd = EALLZERO;
            break;
        case hsioOutOfBandEnable:
            ptStart = ALLZEROOOB;
            ptEnd = ALLONEOOB;
            break;
        case hsioDynamicVilEnable:
            ptStart = DYNAMICDIFFVIL;
            ptEnd = DYNAMICDIFFVIL;
            break;
        case hsioDynamicVihEnable:
            ptStart = DYNAMICDIFFVIH;
            ptEnd = DYNAMICDIFFVIH;
            break;
        case hsioBasicFuncEnable:       // DONE
        default:
            ptStart = NORMALP;
            //ptEnd = NORMALP;
            ptEnd = K285SUB1;
            break;
    }

    // For debug
    if ( ( myOpt.hsioSpecialBreakPoint == 999 ) || ( myOpt.hsioSpecialBreakPoint == 9999 ) )
        ptEnd = ptStart;

    //for (PatternType pt = EPRBS7; pt <= /*EALLZERO*/ NK285SUB1; pt = PatternType(pt+1)) {
    //for (PatternType pt = ptStart; pt <= NORMALP /*EALLZERO ptEnd */; pt = PatternType(pt+1)) {
    totalFails = 0;
    for (PatternType pt = ptStart; pt <= ptEnd ; pt = PatternType(pt+1)) {
        for ( IODirection iodirection = ZEROTOFOUR; iodirection <= ZEROTOFOUR /*FOURTOZERO*/; iodirection = IODirection(iodirection+1)) {
	    ionumber = ((iodirection==ZEROTOFOUR)?0:2);

	    sprintf(tmpN,"%s-%s",testName[pt],((iodirection==ZEROTOFOUR)?"LtoU":"UtoL"));
            // 01 or 10
            //if ( ( pt >= ETOGGLE01 ) && ( pt <= ETOGGLE10 ) )
	    //        hwsetup.SetEmbeddedPat(pt);

            if ( enableTest == hsioEmbeddedTrackEnable )
         	status = embeddedTrackTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);
     	    if ( enableTest == hsioBasicFuncEnable )
         	status = basicFunctionTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);
     	    if ( enableTest == hsioThermalFullTxRxPpmuEnable )
         	status = thermalFullTxRxPpmuTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);
     	    if  ( enableTest == hsioEmbeddedPatternEnable )
         	status = basicFunctionTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);
     	    if ( enableTest == hsioSubRateK285Enable )
         	status = subRateK285Test(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);
     	    if ( enableTest == hsioNegativeBasicFuncEnable )
         	status = negativeBasicFunctionTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, true);
     	    if ( enableTest == hsioMultiTimeDomainEnable )
                status = multiTimeDomainTest(pt,iodirection,pinInfoAll,currTxPgId,currRxPgId,tmpN,td1,td2,deNomMt,subRateMt,synthCtrlMt,readSDRAMdata, enableUISecondG, false);
     	    if ( enableTest == hsioEyeMaskEnable )
         	status = eyeMaskFunctionTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);
     	    if ( enableTest == hsioOutOfBandEnable )
         	status = outOfBandFunctionTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);

     	    if ( enableTest == hsioDynamicVilEnable )
         	status = dynamicVilLoopbackTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);
     	    if ( enableTest == hsioDynamicVihEnable )
         	status = dynamicVihLoopbackTest(pt, iodirection, pinInfoAll, currTxPgId, currRxPgId, tmpN, deNom, subRate, synthCtrl, readSDRAMdata, enableUISecondG, false);
            if ( status == DcvFail )
	        totalFails +=1;
         }
     }
     ev_PG_Deallocate((int)currTxPgId);   // deallocate
     ev_PG_Deallocate((int)currRxPgId);   // deallocate
     if ( totalFails > 0 )
         status = DcvFail;

     return (status);
}
