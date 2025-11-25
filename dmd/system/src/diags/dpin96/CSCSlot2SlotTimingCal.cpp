/**********************************************************************
 *
 * Module:  CSCSlot2SlotTimingCal.cpp                                              
 *                                                                    
 * Author:  Mark Dahl   
 *          Copyright 2008, Credence Systems Corporation              
 *                                                                    
 * Purpose: This module contains the implemetation code for deskewing
 *          multiple DPIN96 instruments (slot to slot cal) using
 *          using the phase detector on the AC CAL load board.
 *                                                                     
 * Notes:   Developed from code by Ovi Chitayat which he derived
 *          from the Drive Side Wide skew validation tool, an earlier
 *          work co-developed by Belayneh Z. and M Kanyi.
 *
 **********************************************************************/

#include <iostream>
#include <stdlib.h>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <math.h>

#include <map>
#include <set>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <cstring>
#include "CSCSlot2SlotTimingCal.h"
#include "system/include/diags/dpin96/CSCDPIN96LoggingTdrEngine.h"
#include "CSCDibuDiagBaseClass.h"
#include <fstream>                           //    file stream
#include "LoadBoardAccalEeprom.h"
#include "CSCHostInfo.h"

// This it totally illegal to have a Diamond Diag for a DPin instrument 
//  to include a Phoenix SDU instrument.  How does this work on a Diamond system??
#include "XDB/Phoenix/derived/registers/SDU.h"  //For SDU registers


#include "instrument_generic/generic/InstrumentModule.h"
#include <numeric>

#include "cosmlib/numeric/Random.h"
#include "testerbus/manager/TesterBusIf.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif


// #define H_SLOT_LIMIT_NS 10.0
// #define L_SLOT_LIMIT_NS -10.0
#define H_SLOT_LIMIT 10.0e-9
#define L_SLOT_LIMIT -10.0e-9
#define OMNI_SPINUP_DELAY 1000


//------------------------------------------------------------------------------

using namespace csc;
using namespace std;
using namespace CSC::Services;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace dpin96;
using namespace csc_rt;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;
using namespace LTXC::SDU::SEG1::SDU;
using LTXC::Cosmos::MicroSecDelay;

#define DIS_EDGE ((RtTgFmt)0x40)

// static unsigned int period = 200019;
// static unsigned int refEdgeStart = 100000;
// static unsigned int refEdgeWidth = 100000;
static float        searchStartPoint = 180.0e-9;
// static float        slotCalReasonableLimit = 10.0e-9;
static float        ch0DeltaReasonableLimit = .500e-9;
static float        vernierLsb = 19.53125;
static float	    LoTincLimit = -10.0e-9;
static float	    HiTincLimit = 10.0e-9;

//------------------------------------------------------------------------------

CSCSlot2SlotTimingCal::CSCSlot2SlotTimingCal(CTaskBase *DCInterface)
   : Dpin96TimingTestBaseClass(c_allSlots), m_DCInterface(DCInterface)
{
   m_interActive = 1 ; //if non-zero, GetAnswer will prompt user for load board
   m_simulationMode = false;
   m_debug = true;
   m_parrTargets = 0;

    for (std::vector<CSCDPIN96CardImp *>::const_iterator itr(m_allDpin96CardImps.begin()), iEnd(m_allDpin96CardImps.end()); itr != iEnd; ++itr) {
      m_dPinCardImps.insert(DPIN96CardMap::value_type((*itr)->getSlot(), *itr));
    }
}

CSCSlot2SlotTimingCal::~CSCSlot2SlotTimingCal()
{
	delete []m_parrTargets;
}

int CSCSlot2SlotTimingCal::slot2SlotCal(unsigned int z_slot)
{
   CSCDPIN96CardImp* dPin;
   bool slotOk, tdrOk;
   CSCKalosRT RT;
   char buf[100];
   double
       slotOffset = 0.0,
       firstBoardOffset = 0.0,
       clockOffset = 0.0;
   // int refSlot = 0;
   int target;
   Slot2SlotCalStruct slotCalEepromData;
   DeskewDriveStruct DeskewDriveCal;
   double temperature;
   // double incidentValues[N_BOARD_CHNL];
   // float eepromValues[N_BOARD_CHNL];
   bool acCalTypeLegacy ;

   static const char* loadBoardPrompt = "Please install the Timing Cal loadboard";
   static const char* firstBoardPrompt = "The first DPIN96 board must be selected for valid results\nDo you want to continue anyway?";
   static const char* firstBoardLegacy = "The first DPIN96 board must not be a Legacy Timing Cal";

   float d10SlotcalPathDeltas[MaxModules][MaxSlots] = {{0.0}};

  // debugMsg ("CSCSlot2SlotTimingCal::slot2SlotCal()\n");

   // Determine tester mode
   int testerMode = CSCTesterMode::getInstance()->getTesterMode();
   if(testerMode == csc::keOffline || testerMode == csc::keSimulation) {
   m_DCInterface->m_dlog->DLogTestMessage(1, "Tester is in simulation mode");
      m_simulationMode = true;
   }

   // Get system host name
   string host = CSCHostInfo::getHostName();
   strncpy(m_hostName, host.c_str(), 20);
   if(host.length() >= 20) {
      m_hostName[19] = '\0';
   }
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	m_parrTargets = new STargetLocation[vSlot.size()];
   // Obtain selected boards from smc
   if (!CSCMultiSlotLimitLogger::GetAllTargetsLocation(m_DCInterface, &m_numTargets, &m_parrTargets)) {
   m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), "No slot information provided");
      throw keTR_ABORTED;
   }
					
   // Get CardImps for selected boards
   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
   int module;
   int z_slotByModule(translator.systemSlot2physicalCageSlot(z_slot, module));
   for (target = 0; target < m_numTargets; ++target) {
       int mod, slot(m_parrTargets[target].slotID);
       int slotByModule(translator.systemSlot2physicalCageSlot(slot, mod));
       if (module == mod)
          if (!m_dPinCardImps[slot]->getFeature()->getisGoodADC()) {
            m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), "Invalid Part Number or FPGA Revision");
          }
   }

   // Check validity of prerequisite calibration steps
   checkCalPrerequisites();

   // Check for correct AC Cal Load board, prompt operator if not installed
   while  (!isSlotCalLoadboard(module)) {
      if (m_interActive) {

         switch (m_DCInterface->GetAnswer(loadBoardPrompt, keDlgType_OKCANCEL, keDC_OK)) {

            case keDC_OK:
			   break;
               break;

            case keDC_CANCEL:  
               for (target = 0; target < m_numTargets; target++) {
                  m_parrTargets[target].result = keTR_FAILED;
               }
               return(keTR_ABORTED); 
               break;

            default: 
               continue;
               break;
         } 
      }
      else {
         m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), "Timing Cal loadboard is not installed");
         return(keTR_ABORTED); 
      }
   }

   getSlotcalPathDeltas(d10SlotcalPathDeltas);

   enableLoadboard(module);
   levels();

   // Make TDR & slot offset cal measurements for all selected DPIN boards          
   for (target = 0; target < m_numTargets; ++target) {
      int mod, slot(m_parrTargets[target].slotID);
      int slotByModule(translator.systemSlot2physicalCageSlot(slot, mod));
      if (module == mod) {
          DiagSupportLib::SetSlotNumber(slot);
      m_DCInterface->ProcessModuleChange(module);

      // Check if first board is selected
      if (slot == z_slot)
      {
          bool ok = false;
          for (DPIN96CardMap::const_iterator itr(m_dPinCardImps.begin()), iEnd(m_dPinCardImps.end()); !ok && itr != iEnd; ++itr) {
              int mod;
              translator.systemSlot2physicalCageSlot(itr->first, mod);
              if (module == mod){
                if (slot != itr->first) {
                  if(m_DCInterface->GetAnswer(firstBoardPrompt, keDlgType_YESNO, keDC_YES) == keDC_NO)
                    throw keTR_ABORTED;
                  else ok = true;
                }
                else ok = true;
              }
          }
      }
      dPin = m_dPinCardImps[slot];
	  
	  //search for acCalTypeLegacy for all CSC00241006 related changes.
	  //In words, by default legacy cal boards will not get slot cal'ed.
	  //If SLOTCAL_ALLOW_LEGACY is set, legacy timing boards will get cal'ed
	  //and their average skew nvm number is replaced by 0.
	  //Setting SLOTCAL_ALLOW_LEGACY is highly discouraged as
	  //mixing legacy and one time factory cal dpin96s in the same system
	  //is not recommended and for tight timing jobs, the mix will probably generate
	  //erroneous results.
      if ( dPin->getNvm()->isAcCalTypeLegacyCommonNode ( ) ) {
		acCalTypeLegacy = true ;
#ifdef DEBUG_MODE
	  	sprintf(buf, "\nS%1d has Legacy Timing - skipping Slot Cal\n", slot);
		m_DCInterface->LogMessage(buf, keDCLOG_ALL);
#endif
		if(z_slot == slot){
			m_DCInterface->GetAnswer(firstBoardLegacy, keDlgType_OK, keDC_OK);
			return keTR_FAILED ;
		}
	    if(getenv("SLOTCAL_ALLOW_LEGACY") == NULL ) continue ;
	  }
	  else	acCalTypeLegacy = false ;
      dPin->getNvm()->initSlot2SlotCalData(slotCalEepromData) ;
      dPin->enableComparator(dpin96::SIG_SysAll);


      // Record & datalog on-board temperature sensors
      // do not overwrite sensor 0, eeprom location is actually used by vernier tempe. correction and content is really
      // Venus temp sensor for channels 6/7 OC 11/11/08
      m_calTemperatures[0] = slotCalEepromData.getTemp()[0];
      for (int i = 1 ; i < 4 ; i++) { //start from second sensor, see above comment
         CSCDP96DiagUtil::readPCBSensor(dPin, i, 10, temperature);
            m_calTemperatures[i] = temperature;
            sprintf(buf, "Temperature sensor %1d", i);
            m_DCInterface->m_dlog->DLog
                (
                    500 + i,                                    // testINumber,
                    DiagSupportLib::GetSlotNumber(), TR_NO_INT, // slot, channel,
                    temperature,                                // value,
                    40, 5, 85,                                  // expected, loLimit, hiLimit,
                    DLOG_SCALE_NONE, DLOG_UNIT_DEGREE,          // displayScaling, baseUnit,
                    buf, 2                                      // *comment, numDigits,
                    );
      }

      // Disable interslot correction so it doesn't interfere with slot cal
      dPin->disableInterslotCorrection();

// repeat_step:
      dPin->loadAcCal();
      levels();
      // Connect this board's Ch 0 to slotcal phase detector data input
      connectCh0Edge(slot);
      if (slot == z_slot)
      {
          if (PhxUtils::isPhoenixSystem())
          {
              setOMNIforParallelStarts(*m_dPinCardImps[z_slot], 20000);
              connectRefEdge(translator.physicalCageSlot2systemSlot(module, PhxUtils::clk50_ref));
              MicroSecDelay::wait(100000); // wait 100ms for everything to settle
              clockOffset = locateClock(*dPin->getNvm(), m_parrTargets[target], slotOk);
          }

          setOMNIforParallelStarts(*m_dPinCardImps[z_slot], 200000);
          // Connect first board's Utility pin to slotcal phase detector clock input
          connectRefEdge(z_slot);
      }

      MicroSecDelay::wait(100000); // wait 100ms for everything to settle

      // Measure timing offset of each board's Ch 0 drive start edge
      slotOffset = locateEdge(1000, 0, searchStartPoint, m_parrTargets[target], slotOk, 150000);

      // Compensate for offset between mean of all channels and Ch 0
      dPin->getNvm()->getDeskewDriveCalData(DeskewDriveCal);

      if (( acCalTypeLegacy == true ) || PhxUtils::isPhoenixSystem())
          slotOk = true;
      else
      {
          double ch0Delta = DeskewDriveCal.drvhs.getChnl0Delta();
          CSCMultiSlotLimitLogger log_ch0delta
              (m_DCInterface,this, -ch0DeltaReasonableLimit, ch0DeltaReasonableLimit, const_cast<char *> ("pSec"));

          slotOk = log_ch0delta.log
              (2000,"Channel 0 offset from mean\t", m_parrTargets[target], ch0Delta);
          if (slotOk)
              slotOffset += ch0Delta;
      }
      //TODO remove module?
      slotOffset -= (d10SlotcalPathDeltas[module][slotByModule] -
          d10SlotcalPathDeltas[module][z_slotByModule]);

      CSCMultiSlotLimitLogger log_pathDelta 
          (m_DCInterface, this, -500e-12, 500e-12, const_cast<char *> ("pSec"));
      slotOk = log_pathDelta.log
          (3000,"Timing Cal loadboard path delay delta\t", 
              m_parrTargets[target], d10SlotcalPathDeltas[module][slotByModule]) && slotOk;

      // Make offset relative to first board
      if(slot == z_slot) 
          if (PhxUtils::isPhoenixSystem())
          {
              firstBoardOffset = slotOffset - clockOffset;
              slotOffset = clockOffset;
          }
          else // First Diamond Slot
          {
              firstBoardOffset = slotOffset;
              slotOffset = 0;
          }
      else // remaining slots
          slotOffset -= firstBoardOffset;

      CSCMultiSlotLimitLogger log_slotOffset (m_DCInterface, this, L_SLOT_LIMIT, H_SLOT_LIMIT, const_cast<char *> ("nSec"));
      if (!log_slotOffset.log(4000,"Slot Offset\t",m_parrTargets[target], slotOffset))
      {
          slotOk = false;
          slotOffset = -1.0;  // indicate value as bogus 
      }
//       if (log_slotOffset.again())
//           goto repeat_step;

      // Save data to eeprom if either incident or slot cal steps passed
      if(m_parrTargets[target].result == keTR_PASSED) {
          saveSlotCalData(dPin, slot, slotOffset, slotOk, slotCalEepromData, acCalTypeLegacy );
      //    displayEpromData(dPin); // recover and display slot cal data from eeprom      
      }
      else {
         sprintf(buf,
         "\n  WARNING: Due to fail status slot cal data was NOT saved to eeprom\n");
         m_DCInterface->m_dlog->DLogTestMessage(1, buf);
      }
       }
    } // end for (target)

   // scope loop for verification if enabled
   if(getenv("SLOTCAL_SCOPE_LOOP")) {

      do {
         for (target = 0; target < m_numTargets; ++target) {
             int mod, slot(m_parrTargets[target].slotID);
             translator.systemSlot2physicalCageSlot(slot, mod);
             if (module == mod) {
            dPin = m_dPinCardImps[slot];
            dPin->enableInterslotCorrection();
            dPin->loadAcCal();
            levels();
         }
         }

         connectRefEdge(z_slot);

         setOMNIforParallelStarts(*m_dPinCardImps[z_slot], 200025);
         setTsetAll(100000, 150000);

         startOmniPatternRun(0); // Start address 0

         for (target = 0; target < m_numTargets; ++target) {
             int mod, slot(m_parrTargets[target].slotID);
             translator.systemSlot2physicalCageSlot(slot, mod);
             if (module == mod) {
            connectCh0Edge(slot);
            sprintf(buf, "Looping -- Slot %d connected, Click OK for next slot", slot);
            m_DCInterface->GetAnswer(buf, keDlgType_OK, keDC_OK); 
			//m_DCInterface->m_dlog->DLogTestMessage(1,buf);
         }
         }

         stopOmniPatternRun();

      } while(m_DCInterface->GetAnswer("Do them again?",
      keDlgType_YESNO, keDC_YES) == keDC_YES);
   }

   int pCurrTaskChainLoop(0), pCurrTaskRepeat(0);
   int pTotalTaskChainLoopNmb(0), pTotalCurrTaskRepeatNmb(0);
   m_DCInterface->GetCurrentLoop(&pCurrTaskChainLoop, &pCurrTaskRepeat);
   m_DCInterface->GetTotalLoopsNmb(&pTotalTaskChainLoopNmb, &pTotalCurrTaskRepeatNmb) ;
   if (pCurrTaskRepeat == (pTotalCurrTaskRepeatNmb - 1)) {
      disableLoadboard(module);
	  //m_DCInterface->m_dlog->DLogTestMessage(1,"Please remove Timing Cal loadboard");
      m_DCInterface->GetAnswer("Please remove Timing Cal loadboard",
      keDlgType_OK, keDC_OK) ;
   }

   disableLoadboard(module);

   return keTR_PASSED; // Ignored unless its Abort in multi-slot mode
}

void
CSCSlot2SlotTimingCal::setOMNIforParallelStarts(CSCDPIN96CardImp &refImp, unsigned int period)
{
   unsigned int uramStartaddr = 0;
   setPeriod(SigAllChannel, 0, period);
   setFset(SigAllChannel, 0, RT_FMT_DH, RT_FMT_DL, DIS_EDGE, DIS_EDGE);
   setTsetAll(period / 4, period / 2);
   setUpUram(Page_Omni_All, uramStartaddr);
   setOmniStartAddress (SigAllChannel, uramStartaddr);

   unsigned int
       fs [] = {RT_FMT_DH, RT_FMT_DL, DIS_EDGE, DIS_EDGE},
       ts [] = {period /2 , period, 0, 0};

   setUtilityTsetFsetTpt(ts, fs, refImp);
}

int
CSCSlot2SlotTimingCal::setUpUram(unsigned int pageData, unsigned int uramaddr)
{
   vector<string> instructions;
   instructions.push_back("L1:    eset=0");
   instructions.push_back("    eset=0  goto L1");
   instructions.push_back("    stop");
   int stats = setupUram(SigAllChannel, uramaddr, instructions);
   
   return stats;
}

// The module number for the SDU is the same as the instument being calibrated.
// PhxUtils::MsSduReadReg() and MsSDUWriteReg() know which slot the SDU is in
// The only thing they need is the module number.
static int g_current_module = 0;

double 
CSCSlot2SlotTimingCal::locateEdge
(const int id_inc, float low_end, float high_end, STargetLocation &targLoc, bool &ok, unsigned int width)
{
   bool loop = false;
   char buf[100];
   int i = 0;
   int j = 0;
   int detectorState = 0;
   int increment = 0;
   int approximation = (int)(low_end * 1e12);
   int start = (int)((high_end - low_end) * 500e9);
   int center = approximation + start;
   int samples = 0;
   int startSearch = 0;
   int stopSearch = 0;
   int position = 0;
   int searchStep = 0;
   int history[100];
   int latestOne = 0;
   int earliestZero = 0;
   int linearMidpoint = 0;
   float midpoint = 0.0;
   // stringstream histogram;
	int inc = 0;
	m_DCInterface->m_dlog->setTestID(id_inc);
	m_DCInterface->m_dlog->setTestIDIncrement(1);
  // Convert float time seconds to integer picoseconds
   //unsigned int seed = 0;

   if(m_simulationMode) {
      // Simulated results collected on the same day will be identical from run to run.
      time_t currTime;
      time(&currTime);
      struct tm gmtimeBuf;
      struct tm *time_data = gmtime_r(&currTime, &gmtimeBuf);
      //seed = time_data->tm_year * 200 + (time_data->tm_mon + 1) * 100 + time_data->tm_mday;
   }

   do {

      // Generate a simulated result between +/- 10ns
      if(m_simulationMode) {
         linearMidpoint = (unsigned int)(start + ((LTXC::Cosmos::rand_r() % 1000)  * 10)); 
      }
      else {

         // Perform successive approximation to find rising edge position 
         for(increment = start; increment > vernierLsb; increment /= 2) {

            // Set start edge time
            setTsetAll(approximation + increment, width);

            startOmniPatternRun(0); //start address 0
            MicroSecDelay::wait(OMNI_SPINUP_DELAY);

            // Test if edge is early or late relative to utility pin reference
            // when we get close make multiple readings to minimize noise
            samples = (increment < 500) ? 10 : 1;

            if(PhxUtils::isPhoenixSystem()) 
            {
               //For Phoenix the phase detector is read back on
               //the SDU from CBIT 42
               for(detectorState = 0, i = 1; i <= samples; i++) {
                  if(PhxUtils::MsSduReadReg(CBIT032_IN, g_current_module) &  0x0400) {
                     detectorState++;
                  }
               }
            }
            else
            {
               for(detectorState = 0, i = 1; i <= samples; i++) {
                  if((m_slot9Dibu->readCBits() & 0x10000)) { 
                     detectorState++;
                  }
               }
            }

            // If > 50% of samples were high include increment in approximation       
            if(detectorState > (samples / 2)) { 
               approximation += increment;
            }

            stopOmniPatternRun();
         }

         CSCMultiSlotLimitLogger log_approx
             (m_DCInterface, this, start *-900e-15, start * 900e-15, (char *) "nSec");
         ok = log_approx.log
             (m_DCInterface->m_dlog->getTestID(),"Binary search result\t", 
              targLoc, (approximation - center) * 1e-12) && ok;

         // Perform linear search to find rising edge position 
         samples = 10;
         startSearch = approximation - (int)(9 * vernierLsb);
         stopSearch = approximation + (int)(10 * vernierLsb);
         searchStep = 0;
         for(position = startSearch; position < stopSearch;
            position += (int)vernierLsb) {

            history[searchStep] = 0;

            // Set start edge time
            setTsetAll(position, width);

            startOmniPatternRun(0); // start address 0

            MicroSecDelay::wait(OMNI_SPINUP_DELAY);

            // Record detector output state for multiple samples

            for(i = 1; i <= samples; i++) {
               if(PhxUtils::isPhoenixSystem()) 
               {
                  //For Phoenix the phase detector is read back on
                  //the SDU from CBIT 42
                  if(PhxUtils::MsSduReadReg(CBIT032_IN, g_current_module) &  0x0400) {
                     history[searchStep]++;
                  }
               }
               else
               {
                  if((m_slot9Dibu->readCBits() & 0x10000)) { 
                     history[searchStep]++;
                  }
               }
            }

            stopOmniPatternRun();

            searchStep++;
         }

         // Create histogram of linear search samples
         //histogram << endl;
         stringstream ss;
         int inc_id = m_DCInterface->m_dlog->getTestID() + 1;
         //for(j = samples; j >= 0; j -= (samples / 10)) {
         //   histogram << "    " << setw(3) << j << "  ";
        for(i = 0; i < searchStep; i++) {
        //   histogram << ((history[i] >= j) ? "+" : " ");
            ss << "searchStep = "  << i ;
            m_DCInterface->m_dlog->DLog
                (
                m_DCInterface->m_dlog->getTestID(),         // testINumber,
                DiagSupportLib::GetSlotNumber(), TR_NO_INT, // slot, channel,
                history[i], TR_NO_FLOAT, 0, samples,        // value, expected, loLimit, hiLimit,
                DLOG_SCALE_AUTO, DLOG_UNIT_INT,             // displayScaling, baseUnit,
                ss.str().c_str(), 0                         // *comment, numDigits 
                );
            ss.str("");
        }
          //  histogram << endl;
         //}
         //histogram << "     ^ sample count vs Ch0 edge position >" << endl << endl;
         //m_DCInterface->LogMessage(1,histogram);

         // Find latest position where every sample was one
         for(latestOne = 0; latestOne < searchStep; latestOne++) {
            if(history[latestOne] != samples) {
               break;
            }
         }
         latestOne -= 1;

//          CSCMultiSlotLimitLogger log_late
//              (m_DCInterface, this, -0.5, searchStep - 1.5, " lsb");
//          ok = log_late.log(m_DCInterface->m_dlog->getTestID(),"Latest One\t", targLoc, latestOne) && ok;

         ok = m_DCInterface->m_dlog->DLog
             (
             m_DCInterface->m_dlog->getTestID(),             // testINumber,
             DiagSupportLib::GetSlotNumber(), TR_NO_INT,     // slot, channel,
             latestOne, TR_NO_FLOAT, -0.5, searchStep - 1.5, // value, expected, loLimit, hiLimit,
             DLOG_SCALE_AUTO, DLOG_UNIT_NONE,                // displayScaling, baseUnit,
             "Latest One", 1                                 // *comment, numDigits 
             ) && ok;
         // Find earliest position where every sample was zero
         for(earliestZero = searchStep - 1; earliestZero >= 0; earliestZero--) {
            if(history[earliestZero] != 0) {
               break;
            }
         }
         earliestZero += 1;

//          CSCMultiSlotLimitLogger log_early
//              (m_DCInterface, this, 0.5, searchStep - 0.5, " lsb");
//          ok = log_early.log(m_DCInterface->m_dlog->getTestID(),"Earliest Zero\t", targLoc, earliestZero) && ok;

         ok = m_DCInterface->m_dlog->DLog
             (
             m_DCInterface->m_dlog->getTestID(),         // testINumber,
             DiagSupportLib::GetSlotNumber(), TR_NO_INT, // slot, channel,
             earliestZero, TR_NO_FLOAT, 0.5, searchStep - 0.5,   // value, expected, loLimit, hiLimit,
             DLOG_SCALE_AUTO, DLOG_UNIT_NONE,            // displayScaling, baseUnit,
             "Earliest Zero", 1                             // *comment, numDigits 
             ) && ok;

         midpoint = (latestOne + earliestZero) / 2.0;
         linearMidpoint = (int)(midpoint * vernierLsb) + startSearch;  

//          sprintf(buf, "  Linear search result = %d, searchStep = %d, latestOne = %d @ %d, earliestZero = %d @ %d\n",
//          linearMidpoint, searchStep, latestOne, startSearch + (int)(latestOne * vernierLsb),
//          earliestZero, startSearch + (int)(earliestZero * vernierLsb));
//          m_DCInterface->m_dlog->DLogTestMessage(1, buf);

         ok = log_approx.log
             (m_DCInterface->m_dlog->getTestID(),"Linear search result\t", 
              targLoc, (linearMidpoint -center) * 1e-12) && ok;
      }

   } while(loop);

   return(linearMidpoint * 1e-12);
}
double CSCSlot2SlotTimingCal::locateClock
    (CSCSDPIN96Nvm &nvm, STargetLocation &targ, bool &slotOk)
{
    DeskewDriveStruct drv;
    double found, cals = 0;
    const double 
        bestFind = 23e-9,
        bestSum = 25e-9 + bestFind,
        approxSpread = 7e-9;
    const int
        testId = 2000,
        width = 10000;

      OneTimingEdgeTypeAcCalValues
          &dh = nvm.getDeskewDriveHCalData(drv).drvhs.getDrvH().calValues,
          &dl = nvm.getDeskewDriveLCalData(drv).drvls.getDrvL().calValues;

      for (int j = 0; j < NUM_CH_D96; ++j)
      {
          cals += std::accumulate(dh[j], &dh[j][NUM_TIMING_EDGES], 0);
          cals += std::accumulate(dl[j], &dl[j][NUM_TIMING_EDGES], 0);
      }
        cals *= 1e-12 / (2 * NUM_CH_D96 * NUM_TIMING_EDGES);
        found = locateEdge
            (testId, 
             bestSum - cals - approxSpread,
             bestSum - cals + approxSpread, 
             targ, slotOk, width);
        ;
        return found - bestFind;
}
void
CSCSlot2SlotTimingCal::levels()
{
   double vih = 2.4;
   double vil = 0.4;
   double range = 8.0;
   double voh, vol;
   voh = vol = (vih + vil) / 2.0 ;
   
   // Set levels for pin channels 
   csc::UINT32 signalId = signalIdFor(SigAllChannel);
   m_dpin96Type->setVIL(signalId, range, vil);
   m_dpin96Type->setVIH(signalId, range, vih);
   m_dpin96Type->setVOL(signalId, range, vol);
   m_dpin96Type->setVOH(signalId, range, voh);
}

void
CSCSlot2SlotTimingCal::setTsetAll(unsigned int offset, unsigned int width)
{
//   unsigned int width = static_cast<unsigned int>(.75 * period);
   setTset(SigAllChannel, 0, offset, offset + width, 0, 0);
}    


void
CSCSlot2SlotTimingCal::connectRefEdge(unsigned int slot)
{
   if(PhxUtils::isPhoenixSystem()) 
   {
      PhxUtils::connectMSReference(slot);
   }
   else
   {
      // Load board mux control lines are inverted so cbit state is active low
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));
      unsigned int bits = ~(((module & 0x3) << 4) | (slotByModule & 0xF));
      m_slot9Dibu->setCBits(bits, 8, 6);
   }
}


void
CSCSlot2SlotTimingCal::connectCh0Edge(unsigned int slot)
{
   if(PhxUtils::isPhoenixSystem()) 
   {
      PhxUtils::connectMSRelayTree(slot);
   }
   else
   {
      // Load board relays activated by setting cbit low 
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));
      unsigned int bits = ~(((module & 0x3) << 4) | (slotByModule & 0xF));
      m_slot9Dibu->setCBits(bits, 0, 6);
   }
}

void
CSCSlot2SlotTimingCal::enableLoadboard(int module)
{
   if(PhxUtils::isPhoenixSystem()) 
   {
      //Power up MainStreet board via SDU.
      PhxUtils::msLoadboardPower(module, true);
   }
   else
   {
      turnOnLbSupply(module, DibuPowerSupplyP5V,  KEEP_ON);
      turnOnLbSupply(module, DibuPowerSupplyR5V,  KEEP_ON);
      turnOnLbSupply(module, DibuPowerSupplyP12V, KEEP_ON);
      m_slot9Dibu->enableCbits();
      m_slot9Dibu->setCBits(0x1, 16, 1); // set bit 16 so detector readback works
   }
}

void
CSCSlot2SlotTimingCal::disableLoadboard(int module)
{
   if(PhxUtils::isPhoenixSystem()) 
   {
      //Power down MainStreet board via SDU.
      PhxUtils::msLoadboardPower(module, false);
   }
   else
   {
     turnOffLbSupply(module, DibuPowerSupplyP5V);
     turnOffLbSupply(module, DibuPowerSupplyR5V);
     turnOffLbSupply(module, DibuPowerSupplyP12V);
   }
}

bool
CSCSlot2SlotTimingCal::isSlotCalLoadboard(int module)
{
using namespace LTXC;
using namespace Cosmos;
// using namespace Core;
#define SLOT_CAL_DEBUG_PRINT 1

   if(PhxUtils::isPhoenixSystem()) 
   {
      //__FIX_ME__  Need to put in code to tell TesterBus to look for
      //MainStreet board if it isn't found, i.e. if we have to have the
      //loadboard removed for other DCV programs, then install if for
      //slot cal then TesterBus won't know about it.

      bool correctFbsFound = true;
      //Find MainStreet board and finger boards
      // Get loadboard instrument
      g_current_module = module;
      Core::Instrument *lbrd = PhxUtils::getMainStreet(module);

      if (!lbrd)
          return false;

      PhxUtils::setMSSduSlot(*lbrd);
      // Get list of modules for this instrument. Omit the bus module
      Core::Instrument::InstrModList modList(lbrd->getModules());
      map <int, std::string> fbsInstalled;
      // Iterate through all modules in LB object and find the names of
      // the installed fingerboards
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      for (Core::Instrument::InstrModList::iterator modIter(modList.begin()); modIter != modList.end(); modIter++)
      {
         Core::InstrumentId const &iId((*modIter)->getId());

         //Get fingerboard name
         std::string fbName = iId.getFullName();

         //This returns FingerSlot0, FingerSlot1, etc
         std::string modName = (*modIter)->getName();
         std::string modType = modName.substr(0, 10);
         if (modType == "FingerSlot")
         {
            //Parse module name to get slot number that the
            //fingerboard is installed in.
            int numLen = modName.length() - 10;
            std::string strNum = modName.substr(10, numLen);
            int slotNum = translator.physicalCageSlot2systemSlot(module, atoi(strNum.c_str()));

            fbsInstalled[slotNum] = fbName;

            if (SLOT_CAL_DEBUG_PRINT)
               cout << "Slot " << slotNum << " has finger board " << fbsInstalled[slotNum] << endl;
        }
      }  //Module iterator

      //Loop through all selected cards and see if they have
      //the appropriate fingerboard installed.
      for (int target = 0; target < m_numTargets; ++target) {
          int mod, slot(m_parrTargets[target].slotID);
          translator.systemSlot2physicalCageSlot(slot, mod);
          if (module == mod) {
         //m_parrTargets is class scope and contains which boards
         //have been selected from SMC

         //If this slot has no fingerboard installed, fail
         if (fbsInstalled.find(slot) == fbsInstalled.end())
         {
            cout << "Slot " << slot << " has been selectd for slot cal but no fingerboard found" << endl;
            return(false);
         }

         if (fbsInstalled[slot] != "LTXC_PHX_FINGER_DPIN96")
         {
            correctFbsFound = false;
            cout << "Slot " << slot << " has the incorrect finger board type for slot cal" << fbsInstalled[slot] << endl;
            cout << "    Expected LTXC_PHX_FINGER_DPIN96, found " << fbsInstalled[slot] << endl;
         }
      }
      }

      if (!correctFbsFound)
         return(false);

      //if we've made it this far, then we're OK.
      return(true);

   }  //if Phoenix system
   else
   {
      LdbdEeprom ldbd_eeprom;
      LoadBoardAccalEeprom AE;

      AE.read_Accal_Eeprom(LoadBoardAccalEeprom::PnSn, ldbd_eeprom);
      //ldbd_eeprom.partNumber = Accal4PnD10Native;
      switch (ldbd_eeprom.partNumber) {
         case Accal3PnNative:
         case Accal4PnD10FT00:
         case Accal4PnD10FT01:
         case Accal4PnD10Native:
         case Accal4PnD10WS:
         case Accal4PnD10WS01:
         case Accal4PnD40FT:
            return(true);
            break;
         default:
            return(false);
            break;
      } 
   }

   return(false);  //should never get here
}


void
CSCSlot2SlotTimingCal::getSlotcalPathDeltas(float (*deltas)[MaxSlots])
{
    for(int module = 0 ; module < MaxModules; module++) 
       for(int slot = 0; slot < MaxSlots; slot++) 
          deltas[module][slot] = 0.0;
   if(PhxUtils::isPhoenixSystem()) 
       return; //__FIX_ME__  Do we need this for Phoenix??

   LdbdEeprom ldbd_eeprom;
   LoadBoardAccalEeprom AE;
 
   // if path delta data exists read and use it, else default to 0
   AE.read_Accal_Eeprom(LoadBoardAccalEeprom::RevDate, ldbd_eeprom);
   if(ldbd_eeprom.revision != AcCal4Rev) 
       return; // Did we ever implement this feature?
   AE.read_Accal_Eeprom(LoadBoardAccalEeprom::PathDeltas, ldbd_eeprom);
   for(int module = 0 ; module < MaxModules; module++) 
     for(int slot = 0; slot < MaxSlots; slot++) 
        deltas[module][slot] = ldbd_eeprom.pathDelayDelta[module][slot];
}
 

void 
CSCSlot2SlotTimingCal::saveSlotCalData(CSCDPIN96CardImp* dpin96Card,
                                       unsigned int slot,
                                       float val,
                                       bool valid,
				       Slot2SlotCalStruct& slotCalEepromData,
//				       float* incidentValues ,
					   bool acCalTypeLegacy )
{
   time_t calTime;
   time(&calTime);

   (dpin96Card->getNvm())->setInterSlotCal(val);
   (dpin96Card->getNvm())->setInterSlotCalValidState(valid);

   slotCalEepromData.setVersion(2);
   slotCalEepromData.setTimeDate(calTime);
   slotCalEepromData.setTimeValid(true);
   slotCalEepromData.setSystemID(m_hostName);
   slotCalEepromData.setCalSlot(slot);
   slotCalEepromData.setSlot2SlotCalValue(val);
   slotCalEepromData.setSlot2SlotFlag(valid);
   slotCalEepromData.setTemp(m_calTemperatures);
//   slotCalEepromData.setSlotCalIncident(incidentValues);

   dpin96Card->getNvm()->setSlot2SlotCalData(slotCalEepromData); // xfer from local struct to nvm's struct
   if ( acCalTypeLegacy == true ) dpin96Card->getNvm()->setAcCalTypeLegacyCommonNode() ;
   dpin96Card->getNvm()->saveAcCalibrationData(); // write cal data to nvm

}


//void
//CSCSlot2SlotTimingCal::displayEpromData(CSCDPIN96CardImp* dpin96Card) {
//
//   Slot2SlotCalStruct slotCal ;
//   dpin96Card->getNvm()->getSlot2SlotCalData(slotCal);
//   char buf[100];
//   char* hostname;
//   float* calTemperatures;
//   hostname = slotCal.getSystemID();
//   time_t calTime = slotCal.getTimeDate();
//   int version = slotCal.getVersion();
//   int calSlot = slotCal.getCalSlot();
//   float value = slotCal.getSlot2SlotCalValue();
//   int flag = slotCal.isSlot2SlotFlagSet();
//   float interslot = (dpin96Card->getNvm())->getInterSlotCal();
//   bool valid = (dpin96Card->getNvm())->isInterSlotCalValid();
//
//   calTemperatures = slotCal.getTemp();
//
//   sprintf(buf, "\n  Slot Cal EEPROM Data\n");
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   sprintf(buf, "    System ID = %s\n", hostname);
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   struct tm tmBuf;
//   struct tm *timeinfo = localtime_r(&calTime, &tmBuf);
//   char asctimeBuf[32];
//   asctime_r(timeinfo, asctimeBuf);
//   sprintf(buf, "    Cal Time  = %s", asctimeBuf);
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   sprintf(buf, "    Version   = %d\n", version);
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   sprintf(buf, "    Slot      = %d\n", calSlot);
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   sprintf(buf, "    Value     = %.3f ns\n", value * 1e+9);
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   sprintf(buf, "    Flag      = %d\n", flag);
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   sprintf(buf, "    Interslot = %.3f ns\n", interslot * 1e+9);
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   sprintf(buf, "    Valid     = %d\n", valid);
//   m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//
//   for(int i = 0; i < 4; i++) {
//      sprintf(buf, "    Temp %1d  = %.1f C\n", i, calTemperatures[i]);
//      m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//   }
//}

void
CSCSlot2SlotTimingCal::checkCalPrerequisites() {

   CSCDPIN96CardImp* dPin96Card;
   VernierCalStruct vernierData;
   DeskewDriveStruct deskewData;

   int target = 0;
   // Check board calibration state in eeprom
   for (target = 0; target < m_numTargets; ++target) {
      int slot(m_parrTargets[target].slotID);
      dPin96Card = m_dPinCardImps[slot];
      
      (dPin96Card->getNvm())->getVernPicoNanoCalData(vernierData);
      (dPin96Card->getNvm())->getDeskewDriveCalData(deskewData);

      bool 
          vbad = !vernierData.isTimeValid(),
          tbad = !deskewData.drvhs.isTimeValid();
      const int verbose = 1;

      if (vbad)
          m_DCInterface->m_dlog->DLogTestMessage
            (verbose, "S%1d  WARNING: Vernier cal timestamp in eeprom is invalid", slot);
      if (tbad)
          m_DCInterface->m_dlog->DLogTestMessage
            (verbose, "S%1d  WARNING: Deskew cal timestamp in eeprom is invalid", slot);
      if (!vbad && !tbad && vernierData.getTimeDate() > deskewData.drvhs.getTimeDate())
          m_DCInterface->m_dlog->DLogTestMessage
            (verbose, "S%1d  WARNING: Vernier cal timestamp in eeprom is later than deskew cal timestamp", slot);
   }
}

//void
//CSCSlot2SlotTimingCal::debugMsg(const std::string &msg)
//{
//    if (m_debug){
//      m_DCInterface->m_dlog->DLogTestMessage(1, buf);
//    }
//}
