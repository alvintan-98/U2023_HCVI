#include <iostream>
#include <cstring>
#include <stdlib.h>
#include <iomanip>
#include <string>
#include <unistd.h>

#include <vector>
#include "CPmuVForceMeasureDiag.h"
#include "CDCCalCommon.h"
#include "CDP96DiagUtil.h"
#include "CDiagUtil2.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "PhxUtils.h" // SPR_165915

#ifdef DIAMOND_LINUX
        #include <unistd.h>
#endif

#ifdef RHEL3
	#define fabs(v) abs(v)
#else
	#include <math.h>
#endif

using namespace std;
using namespace dpin96;
using namespace csc;

const unsigned int NUM_SAMPLES = 10;


//##ModelId=405B46360102
void CSCPmuVForceMeasureDiag::registerTest()
{
/*
setTestTarget(wxT("Dpin96"));
setCategory(wxT("Default"));
setTestType(cdmSpeTest::TestTypeDiagnostic);
setTestName(wxT("PMU_Force_Measure_Voltages_Diag"));
setSerialNumber(wxT("100100"));
setDescription(wxT("This_is_a_Description_of_the_PMU_Force_Measure_Voltages_Diag"));
setReleaseStatus(cdmSpeTest::StatusRelease);
setRevNumber(wxT("-001"));
        */
}


//CONSTRUCTOR
CSCPmuVForceMeasureDiag::CSCPmuVForceMeasureDiag(unsigned int slot, CTaskBase *ptrDCInterface)
    : m_diagDisplayUtil ( 0 )

{
   string  str = " ";
   p_slot   = slot;
   m_DCInterface = ptrDCInterface; 
   //*
   p_MsgIf = CSCMessageDriverInterface::getInstance();
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();

   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp(p_MsgIf->getInstInfoObj(p_slot), p_slot, str);
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
     m_dlog->DLogTestMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   p_srv->cd_setAdcParams(10,  // # samples
        20,        // inter-sample delay (usec)
        20);       // pre-sampling delay (usec)

   m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( ptrDCInterface );
}


//DESTRUCTOR
//##ModelId=405B463600F8
CSCPmuVForceMeasureDiag::~CSCPmuVForceMeasureDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

   delete m_diagDisplayUtil;
}

int CSCPmuVForceMeasureDiag::comparePrintData(unsigned int &id, int ch, std::string regName, double dVal, double dPmuf,double dPmus,
                               double dMon, int &hdrflag, double dExpec)
{

     double dMax = (dPmuf > dPmus ? dPmuf : dPmus),
            dMin = (dPmuf < dPmus ? dPmuf : dPmus);

     dMax = (dMax > dMon ? dMax : dMon);
     dMin = (dMin < dMon ? dMin : dMon);
     double dDiff = fabs(dMax - dMin); // difference*1000 for mV

    bool res = true;

     res &= m_dlog->DLog(id,     regName.c_str(), dPmuf, dVal - 500e-3, dVal + 500e-3, U_V, "PMUF", DiagSupportLib::GetSlotNumber(), ch);
     res &= m_dlog->DLog(id + 1, regName.c_str(), dPmus, dVal - 500e-3, dVal + 500e-3, U_V, "PMUS", DiagSupportLib::GetSlotNumber(), ch);
     res &= m_dlog->DLog(id + 2, regName.c_str(), dMon,  dVal - 500e-3, dVal + 500e-3, U_V, "MON",  DiagSupportLib::GetSlotNumber(), ch);
     res &= m_dlog->DLog(id + 3, regName.c_str(), dDiff,       -100e-3,        100e-3, U_V, "DIFF", DiagSupportLib::GetSlotNumber(), ch);


   int cResult = res  ? CSC::Diag::keCalDiagPass : CSC::Diag::keCalDiagFail;

   return cResult;

}



////////////////////////////////////////////////////////////////////////////////
//
// CSCPmuVForceMeasureDiag::runTest()
//
// Description: This diaglet will verify the SDC PPMU can FORCE VOLTAGE,
//              and MEASURE VOLTAGE.
//
//
//
// Arguments:
//    INPUT:
//
//    OUTPUT:
//
//
// Return Value;
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////
//##ModelId=405B4636010C
int CSCPmuVForceMeasureDiag::runTest()
{
        csc::UINT32 num_ch = DP96_MAX_PINS;
        //check channels
   if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;

      m_dlog->DLogTestMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  msg.c_str());
      return keTR_FAILED;
   }

        int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
   int      brdResult = keTR_PASSED; //set for initial PASS
   bool     continue_flag = true; // flag to stop test
   double   incSize;
   double   firstVoltage = 0;
   double   lastVoltage  = 0;
   double   voltage;
   double   dMeasValuePmuF  = 0;
        double   dMeasValuePmuS  = 0;
        double   dMeasValueMon  = 0;
   int      hdrflag    = 0;
   int      forceVoltage = 7;
   //CSC::Diag::teUseCalValues      calValues;
   stringstream   regName;
   string   btype = "";
   string   buf1 = "";
   string   testLevel;
   char     buf2[20];
   string   brdType;
   char     slot[5];
   int      fVRngArr = PATE_FV_VR1;
   string   VRngDisp = "VR1";
   double   vRngArr[2] = {  6.5, -1.0 };     //VR1 min-max
   double   pmuVRngArr[2] = { 8.0, 16.0 };
   CSCDPIN96PlanetATE  diagPate;

   //int id_gap;

   //setup broadcast items
   // set test detail here -STANDARD,EXHAUSTIVE,QUICK
   testLevel = "Quick";


   if(testLevel == "Quick"){
        incSize = 3.5;
        //id_gap = 20;
   }

   if(testLevel == "Standard"){
      incSize = 1.0;
	  //id_gap = 10;
   }

   if(testLevel == "Exhaustive"){
      incSize = 0.100;
	  //id_gap = 1;
   }

        //ALL card objects must have DISABLE START


   //*** RESET HARDWARE

        p_srv->init( m_boardOffset );
	p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
        CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

        ////////////////////////////////////////////////////////////////////////////////////////
        ////// Determine if CalDiag or NO_CalDiag  should be run
        ////// The default is to run-with-cal values  (gaurdband = 100%)
        ///////////////////////////////////////////////////////////////////////////////////////

   CSCDiagUtil2 util;
   /*calValues =*/ util.checkCalValues(m_DCInterface, p_srv);

   /*if( getenv("VERBOSE") != 0){
	   std::stringstream sout;
                sout<<endl<<" +++ The PMU Force Voltage diag walks a programmed voltage from the PMU"<<endl
                        <<" +++ (per channel) and ADC measures each voltage via PMU bus and then the Monitor bus."<<endl
                        <<" "<<endl<<endl;
				m_DCInterface->LogMessage(1,sout);
    }*/

   p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                PATE_PPMU_FORCE_VOLTAGE |   //0x2
                PATE_PPMU_MEAS_VOLTAGE  |   //0x8
                PATE_PPMU_CLAMP_DISABLE |   //0x800
                PATE_PPMU_DISABLE       |   //0x2000
                PATE_SEL_MV0            |   //0x200
                PATE_LOOP_SENSE );          //0x30

   PhxUtils::DmdBus_waitSecDly(p_slot, 120.0E-06); // SPR_165915 CSCUtilImpl::DMD_wait(100.0E-06); /////////////////////////////////
   //0xC000188 - wrt 0x80 select DAC inputs ALL PINS
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S, PPMU_SEL_EXT_DAC );

   PhxUtils::DmdBus_waitSecDly(p_slot, 20.0E-06); // SPR_165915 CSCUtilImpl::DMD_wait(10.0E-06);//////////////////////////////////
   //build board information

   {
	   //std::stringstream sout;
	   //sout<<endl<<" ==VForce on PMUF/PMUS/MON Diag"<<endl;
	   btype = " DP96 ";
	   sprintf(slot,   "s%-3u", CSCPmuVForceMeasureDiag::p_slot);//32_to_64_porting
	   //brdType = btype + slot;   //build name
	   //sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
	   //m_DCInterface->LogMessage(1,sout);
   }

   //0x800054 - connect  load resistor
   //CSCDP96DiagUtil::dp96ConnectLoadResToCalBus( CAL_BUS_FORCE_TO_4K, p_srv );
   //for pin# loop
   continue_flag = true;//reset flag

   //*** for(pin- first to last pin) must walk 1 thru pin group0
   //for( csc::UINT32 testPin = 0; testPin < DP96_MAX_PINS && continue_flag;testPin++){
   int selChnls = m_DCInterface->GetNumberOfSelectedChannels();
   int ch;
   //bool ch_pass;


	int iPinCounter = m_DCInterface->GetNumberOfSelectedChannels();
	double dChanNumber = double(iPinCounter ? iPinCounter : 96);
	iPinCounter = -1;
   //m_DCInterface->SetProgressText("Processing channels:");
   //m_DCInterface->SetProgressState(0.0);

	FOR_EACH_SEL_CH{

		iPinCounter++;

                if(!continue_flag)
                        break;

                //ch_pass = true;
                csc::UINT32 testPin = ch;

                csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);
                buf1 = brdType + "Ch";   //build name
      sprintf(buf2, "%-3u", testPin);//32_to_64_porting

      // Disable the driver   BJW, 2006-JUN-22
      p_srv->loadPateDataByPin( testPin, A_PE_DRV_CNTL, PATE_DR_MODE_0_0);
      p_srv->loadPateDataByPin( testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE);

      // close PMU cal bus/monitor relays- each relay connects 16 channels
      CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );

      //0xC000108 - CLOSE SV relay
      CSCDP96DiagUtil::dp96CloseCpuSvRelay( testPin, p_srv );

      //0xC000188 - wrt 0x3 connect pin(x) to external force (relay) bus ->(grpNum)
                CSCDP96DiagUtil::dp96PPmuSetExtForce(  testPin,  PPMU_EN_EXT_FORCE_ENABLE, p_srv );

                //0xC000188 - wrt 0x3 connect pin(x) to external sense (relay) bus ->(grpNum)
                CSCDP96DiagUtil::dp96PPmuSetExtForce(  testPin,  PPMU_EN_EXT_SENSE_ENABLE, p_srv );

                //0xC000184 - set current range (32ma)
                p_srv->loadPateDataByPin( testPin, A_PE_PPMU_IR, 0x180 ); /*PPMU_CURRENT_RANGE_7*/

                //connect pin(x) to monitor bus
                CSCDP96DiagUtil::connectMeasVtoMonitor( testPin, p_srv );
                //0xC000180 - ENABLE PMU
                p_srv->loadPateDataByPin(testPin,
                        A_PE_PPMU_CFG,
                        PATE_PPMU_ENABLE );
                // The PATE data sheet says there is a long settling time
                // when enabling the PMU force.
                PhxUtils::DmdBus_waitSecDly(p_slot, 30.0E-06); // SPR_165915 CSCUtilImpl::DMD_wait(20.0E-06);

                for( int vrange = 0; vrange < 1 && continue_flag; vrange++){
         //set PPMU FV range   CHANGE TO PER PIN!!!!
         p_srv->loadPateDataByBrdAll( A_PE_PPMU_VR,
                                fVRngArr );

         firstVoltage = vRngArr[0];
         lastVoltage = vRngArr[1];

         unsigned int id_inc = 1;
         //for voltage loop
         for( voltage = firstVoltage; voltage >= lastVoltage && continue_flag;
                        voltage-=incSize){
             regName << VRngDisp << ", Voltage: " << voltage << " ";

                                //*************  PMUF  *****************************
            //switch ADC input to CAL BUS
            CSCDP96DiagUtil::dp96SetAdcMuxSelect( CAL_FH_TO_ADCIN, p_srv );

            //set PMU Fvoltage (fixed)
            CSCDP96DiagUtil::dp96SetDAC( forceVoltage,
                                        pinGroup,
                                        voltage,
                                        pmuVRngArr[vrange],
                                        p_srv );

#if 0
            p_srv->startADCConversion();
            PhxUtils::DmdBus_waitSecDly(p_slot, 10.0E-06); // SPR_165915 CSCUtilImpl::DMD_wait(10.0E-06);
            p_srv->getADCMeasResult( dMeasValuePmuF );
#else
            dMeasValuePmuF = p_srv->cd_adcMeasVolt(NUM_SAMPLES);
#endif

            if(m_DCInterface->CheckState() == keCMD_STOP)
                   return Stop(brdResult, brdType, testPin);


                                //************  PMUS  ********************************
                                //switch ADC input to CAL BUS
            CSCDP96DiagUtil::dp96SetAdcMuxSelect( CAL_SH_TO_ADCIN, p_srv );

#if 0
                                p_srv->startADCConversion();
                                PhxUtils::DmdBus_waitSecDly(p_slot, 10.0E-06); // SPR_165915 CSCUtilImpl::DMD_wait(10.0E-06);
            p_srv->getADCMeasResult( dMeasValuePmuS );
#else
            dMeasValuePmuS = p_srv->cd_adcMeasVolt(NUM_SAMPLES);
#endif

            if(m_DCInterface->CheckState() == keCMD_STOP)
                   return Stop(brdResult, brdType, testPin);


                                //****************  MON  ***************************
                                //switch ADC input to MONITOR BUS
            CSCDP96DiagUtil::dp96SetAdcMuxSelect( MONITOR_TO_ADCIN, p_srv );

            //*** ADCMeas
#if 0
            p_srv->startADCConversion();
            PhxUtils::DmdBus_waitSecDly(p_slot, 10.0E-06); // SPR_165915 CSCUtilImpl::DMD_wait(10.0E-06);
            p_srv->getADCMeasResult( dMeasValueMon );
#else
            dMeasValueMon = p_srv->cd_adcMeasVolt(NUM_SAMPLES);
#endif

            if(m_DCInterface->CheckState() == keCMD_STOP)
                   return Stop(brdResult, brdType, testPin);


           // compare result/Display
            result = comparePrintData(id_inc, testPin, regName.str(), voltage,
                   dMeasValuePmuF, dMeasValuePmuS, dMeasValueMon, hdrflag);
            id_inc += 4;
            regName.str("");

				// Indicate progress
            //m_DCInterface->SetProgressState(100 * iPinCounter / dChanNumber);

/*            int ret = m_DCInterface->ReportMsrmntResult((result == CSC::Diag::keCalDiagPass)
							? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                   // Repeat last measurement ("Repeat" on "Pause on pass/fail"
                   // or "Loop on pass/fail")
                   voltage+=incSize;
                   m_dlog->DLogTestMessage(1, "Repeating the measurement\n");

                   continue;
            }
            else
                if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL)
                        return Stop(brdResult, brdType, testPin);
*/
			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );   // base class member func
				str += " Interrupted by User\n";
				m_dlog->DLogTestMessage(1,  str.c_str());
				return keTR_ABORTED;
		   }
                                //update fail info
            if(CSC::Diag::keCalDiagFail == result)
            {
                                        //keep track of fails
               brdResult = keTR_FAILED;
               //ch_pass = false;

               //*** check pause action
                                        if(m_DCInterface->CheckState() == keCMD_STOP)
                                                return Stop(brdResult, brdType, testPin);
               ////////////////////////////////////////////////////////////////////

            }
         }//for voltage
      }//for PPMU range

                p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                        PATE_PPMU_DISABLE );


      //DISABLE MONITOR
      p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                        PATE_MONITOR_OE_DISABLE );

      CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );
                CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_SENSE_DISABLE, p_srv );

      //m_DCInterface->SetChannelResult(ch_pass?keTR_PASSED:keTR_FAILED, testPin);

   }//for pin num

	//m_DCInterface->SetProgressState(100.0);

   //RESET
        CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   return(brdResult);
}

int CSCPmuVForceMeasureDiag::Stop(int &brdResult, string &brdType, csc::UINT32 &testPin)
{
        // Put the tester in a safe state and...
        brdResult = keTR_FAILED;
        p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                                PATE_PPMU_DISABLE );
        p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                                                PATE_MONITOR_OE_DISABLE );

        CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );
        CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_SENSE_DISABLE, p_srv );

        //RESET
        CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

        m_diagDisplayUtil->printDiagSummery( brdResult, brdType );

    //overallResult = false;
     string str ( DiagSupportLib::GetExternalName() );
     str += " : Aborted by User\n";
     m_dlog->DLogTestMessage(1,  str.c_str());

         return brdResult;
}
