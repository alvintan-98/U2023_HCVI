#ifndef __TESTER_H__
#define __TESTER_H__
 
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//
//****************************************************************************
//
//   $Workfile: Tester.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001, 2002, 2003, 2004, 2005, 2006
//
//   Version:       1.0
//
//   Date:          May, 28, 2003
//
//   Description:   CSCTester class exposes the user API to the user
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//=============================================================================

#if defined(_MSC_VER)
#pragma warning( disable : 4290 )
#endif

#include <string>
#include <vector>
#include "CSCTM_TimingInterface.h"
#include "CSCDC_DCLevelsInterface.h"
#include "CSCSignalMapInterface.h"
#include "CSCVFMInterface.h"
#include "CSCDC_PinPMUInterface.h"
#include "CSCSequencerInterface.h"
#include "CSCPatternMemoryInterface.h"
#include "CSCDPSInterface.h"
#include "CSCDC_ADCInterface.h"
#include "CSCSystemInterface.h"
#include "CSCVISInterface.h"
#include "CSCDCMInterface.h"
#include "CSCDIGInterface.h"
#include "CSCAWGInterface.h"
#include "CSCDIBUInterface.h"
#include "CSCTMSInterface.h"
#include "CSCAPGResourceInterface.h"
#include "CSCAPGSteeringInterface.h"
#include "CSCAPGCaptureConfigInterface.h"
#include "CSCPG_APGCommRAMInterface.h"
#include "CSCEventRoutingInterface.h"
#include "CSCHR_HistRAMInterface.h"
#include "CSCMultiWaveApiAll.h"
#include "CSCHDVIInterface.h"
#include "CSCDSMInterface.h"

class CSCTester{
public:

#ifndef DOXYGEN_SHOULD_SKIP_THIS
  /**
     Gets an instance of the CSCTester class. 
     Only one instance of this class exists in a process. 
     \par synopsis cscTester->getInstance()
     \return CSCTester* -   Contains a reference to the CSCTester object 
     \par Example 
     \code
     CSCTester* theTester = CSCTester::getInstance(); 
     int patCount = theTester->PatternMemory()->getPatternCount(); 
     \endcode
  */
  static CSCTester* getInstance();
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
  
  // Creates a timing object and returns a reference to the newly created
  // timing object. 
  // The function creates a timing object with the specified name if the timing object
  // with the name does not already exist. 
  // Dependencies - None 
  // Description: The name of the timing object to create.
  // Direction: Pass-In
  // Unit: N/A
  //CSCTimingInterface* createTiming(const std::string& name);
  
  /**
     Fills the given container of strings with the names
     of the timing blocks in the STIL source code.
     This function clears the string vector parameter, if necessary, and adds
     the timing names to the list.
     \par synopsis cscTester->getTimingNames(std::vector<std::string>& nameList)
     \param [out] nameList - container to receive the names of the timing blocks.
     \return std::vector<std::string> - names of the timing blocks.
     \par Example 
     \code
     vector<string>::iterator iter; vector<string> myNameList; 
     cscTester->getTimingNames(myNameList); 
     for(iter = myNameList.begin(); iter != myNameList.end(); ++iter) { 
       //print out each name in a line by itself 
       cout << *iter;
     }
     cout << endl; 
     \endcode
    
     Output: MyTiming1 MyTiming2 ...
  */
  void getTimingNames(
                      // Description: List of the names of the timing objects
                      // Direction: Pass-Out
                      // Unit: N/A
                      std::vector<std::string>& nameList) const;
  
  /**
     Returns a reference to the CSCTimingInterface object for the specified timing block name.
     Use the returned pointer to access the functions under this API.
     \par synopsis cscTester->Timing(const std::string& name)
     \param [in] name - the name of the timing block from the STIL source code
     \return CSCTimingInterface* - a pointer to the a CSCTimingInterface object with the given name 
     \par Example 
     \code
     std::string name = "MyTimingName"; 
     CSCTimingInterface* timing = cscTester->Timing(name); 
     timing->showData(cout); 
     
     //or it can be used in combination as follows:
     cscTester->Timing(name)->showData(cout); 
     \endcode
  */
  CSCTimingInterface* Timing(const std::string& name) const;
  
  /**
     Returns a reference to the DCLevels object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->DCLevels()
     \return CSCDCLevelsInterface*
     \par Example
     \code
     CSCDCLevelsInterface *dclevels = cscTester->DCLevels();
     dclevels->->Signal("mySig")->enableComparator();
     
     //or it can be used in combination as follows:
     cscTester->DCLevels()->Signal("mySig")->enableComparator();
     \endcode
   */
     CSCDCLevelsInterface *DCLevels();

  /**
     Returns a reference to the PinPMU object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->PinPMU()
     \return CSCPatternMemoryInterface*
     \par Example
     \code
     CSCPinPMUInterface* ppmu = cscTester->PinPMU();
     ppmu->Signal("mySig")->connect();
     
     //or it can be used in combination as follows:
     cscTester->PinPMU()->Signal("mySig")->connect();
     \endcode
   */
   CSCPinPMUInterface* PinPMU() const ;

  /**
     Returns a reference to the SignalMap object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->SignalMap()
     \return CSCSignalMapInterface*
     \par Example
     \code
     CSCSignalMapInterface *signalMap = cscTester->SignalMap();
     int sigCount = signalMap()->getSignalCount();
     
     //or it can be used in combination as follows:
     int sigCount = cscTester->SignalMap()->getSignalCount();
     \endcode
   */
   CSCSignalMapInterface* SignalMap() const;


  /**
     Returns a reference to the VFM (Vector Fail Memory) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->VFM()
     \return CSCVFMInterface*
     \par Example
     \code
     CSCVFMInterface *vfm = cscTester->VFM();
     vfm->acquireFailStatus();

     //or it can be used in combination as follows:
     cscTester->VFM()->acquireFailStatus();
     \endcode
   */
    CSCVFMInterface* VFM() const ; 

  /**
     Returns a reference to the pattern memory object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->PatternMemory()
     \return CSCPatternMemoryInterface*
     \par Example
     \code
     CSCPatternMemoryInterface* patMem = cscTester->PatternMemory();
     int patCount = patMem->getPatternCount(); 

     //or it can be used in combination as follows:
     int patCount = cscTester->PatternMemory()->getPatternCount(); 
     \endcode
   */
   CSCPatternMemoryInterface* PatternMemory() const;

  /**
     Returns a reference to the Sequencer object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->Seq()
     \return CSCSequencerInterface*
     \par Example
     \code
     CSCSequencerInterface* seq = cscTester->Seq();
     seq->start();

     //or it can be used in combination as follows:
     cscTester->Seq()->start();
     \endcode
   */
   CSCSequencerInterface* Seq() const ;

   /**
     Returns a reference to the the DPS (Device Power Supply) object. Use the returned
     pointer to access the functions under this API.
     \par Synopsis cscTester->DPS();
     \return CSCDPSInterface*   
     \par Example
     \code
     void main(){
     double vRange = 6.0;
     double vForce = 1.0;
     CSCDPSInterface* DPS = cscTester->DPS();
     DPS->setVForce(vRange, vForce);

     //or it can be used in combination as follows:
     cscTester->DPS()->setVForce(vRange, vForce);
     \endcode
   */
     CSCDPSInterface* DPS() const; 

  /**
     Returns a reference to a CSCADCInterface (ADC) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->ADC()
     \return CSCADCInterface*
     \par Example 
     \code     
     CSCADCInterface* adc = cscTester->ADC(); 
     adc->Signal("AnalogInput01"); 

     //or it can be used in combination as follows: 
     cscTester->ADC()->Signal("AnalogInput01")->connect(); 
     \endcode      
  */
   CSCADCInterface* ADC() const; 

  /**
     Returns a reference to the System object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->System()
     \return CSCSystemInterface*
     \par Example
     \code
     CSCSystemInterface *sys = cscTester->System();
     std::string mode = sys->getEnv("DMD_TESTER_MODE");

     //or it can be used in combination as follows: 
     std::string mode = cscTester->System()->getEnv("DMD_TESTER_MODE");
     \endcode
   */
   CSCSystemInterface* System() const; 

  /**
     Returns a reference to the VIS (Voltage/Current Source) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->VIS()
     \return CSCVISInterface*
     \par Example
     \code
     CSCVISInterface *vis = cscTester->VIS();
     vis->gateOn();

     //or it can be used in combination as follows: 
     cscTester->VIS()->gateOn();
     \endcode
   */
   CSCVISInterface* VIS() const;

  /**
     Returns a reference to the DCMInterface (Data Capture Memory) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->DCMInterface()
     \return CSCDCMInterface*
     \par Example
     \code
     CSCDCMInterface *dcm = cscTester->DCMInterface();
     dcm->disable();

     //or it can be used in combination as follows: 
     cscTester->DCMInterface()->disable();
     \endcode
   */
   CSCDCMInterface* DCM() const; 

  /**
     Returns a reference to the CSCDIGInterface (Digitizer) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->Digitizer()
     \return CSCDIGInterface*
     \par Example
     \code
     CSCDIGInterface* digitizer = cscTester->Digitizer(); 
     digitizer->Signal("AnalogInput01"); 

     //or it can be used in combination as follows:
     cscTester->Digitizer()->Signal("AnalogInput01")->ArmCtrl()->Arm();
     \endcode
  */
  CSCDIGInterface* Digitizer() const;

  /**
     Returns a reference to a CSCAWGInterface (AWG) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->AWG()
     \return CSCAWGInterface*
     \par Example 
     \code
     CSCAWGInterface* awg = cscTester->AWG(); 
     awg->Signal("AnalogInput01"); 

     //or it can be used in combination as follows:
     cscTester->AWG()->Signal("AnalogInput01")->ArmCtrl()->Arm(); 
     \endcode
  */
  CSCAWGInterface* AWG() const;
  
  /**
     Returns a reference to the DIBU (DUT Interface Board Utility) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->DIBU()
     \return CSCDIBUInterface*
     \par Example 
     \code
     CSCDIBUInterface* dibu = cscTester->DIBU(); 
     dibu->Signal("Supply"); 

     //or it can be used in combination as follows:
     cscTester->DIBU()->Signal("Supply")->connect(); 
     \endcode
  */
  CSCDIBUInterface* DIBU() const; 

  /**
     Returns a reference to the TMS (Time Measure System) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->TMS()
     \return CSCTMSInterface*
     \par Example 
     \code
     CSCTMSInterface* tms = cscTester->TMS(); 
     tms->Signal("clock")->clear(); 

     //or it can be used in combination as follows:
     cscTester->TMS()->Signal("clock")->clear();
     \endcode
  */
  CSCTMSInterface* TMS() const;

  /**
     Returns a reference to the APGResource (Algorithmic Pattern Generator) object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->APGResource()
     \return CSCAPGResourceInterface*
     \par Example 
     \code
     CSC::DMD::CSCAPGLoopCounter lc=CSC::DMD::APG_LC0;
     unsigned long loopcnt;
     CSCAPTResourceInterface* apgRes = cscTester->APGResource(); 
     apgRes->Signal("Signame")->getAPGLoopCounter(lc, loopcnt); 
     
     //or it can be used in combination as follows:
     cscTester->APGResource()->Signal("Signame")->getAPGLoopCounter(lc, loopcnt);
     \endcode
  */
  CSCAPGResourceInterface* APGResource() const;

  /**
     Fills the given container of strings with the names
     of the APGSteering blocks in the STIL source code.
     This function clears the string vector parameter, if necessary, and adds
     the APGSteering names to the list.
     \par synopsis cscTester->getAPGSteeringNames(std::vector<std::string>& nameList)
     \param [out] nameList - container to receive the names of the APGSteering blocks.
     \return std::vector<std::string> - names of the APGSteering blocks.
     \par Example 
     \code
     vector<string>::iterator iter; vector<string> myNameList; 
     cscTester->getAPGSteeringNames(myNameList); 
     for(iter = myNameList.begin(); iter != myNameList.end(); ++iter) { 
       //print out each name in a line by itself 
       cout << *iter;
     }
     cout << endl; 
     \endcode
    
     Output: MyAPGSteering1 MyAPGSteering2 ...
  */
  void getAPGSteeringNames(
                      // Description: List of the names of the APGSteering objects
                      // Direction: Pass-Out
                      // Unit: N/A
                      std::vector<std::string>& nameList) const;



  /**
     Returns a reference to the APG steering object. 
     Use the returned pointer to access the functions under this API.
     \par synopsis cscTester->APGSteering(const std::string &name)
     \return CSCAPGSteeringInterface*
     \par Example
     \code
     CSCAPGSteeringInterface* apg = cscTester->APGSteering("FlashMem1");
     apg->apply();

     // Or it can be used in combination as follows:
     cscTester->APGSteering("FlashMem1")->apply();
     \endcode
  */
  CSCAPGSteeringInterface *APGSteering(const std::string &name) const;


  /**
     Returns a reference to the APG Capture Config object. 
     Use the returned pointer to access the functions under this API.
     \par synopsis cscTester->APGCaptureConfig(const std::string &name)
     \return CSCAPGCaptureConfigInterface*
     \par Example
     \code
     CSCAPGCaptureConfigInterface* apgCC = cscTester->APGCaptureConfig("Mem1");
     apgCC->apply();

     // Or it can be used in combination as follows:
     cscTester->APGCaptureConfig("Mem1")->apply();
     \endcode
  */
  CSCAPGCaptureConfigInterface *APGCaptureConfig(const std::string &name) const;

   /**
     Returns the current APG Capture Config name. 
     Returns empty string if there is no current capture config.
     Use after calling  APGCaptureConfig->apply()
     \par synopsis cscTester->getCurrentAPGCaptureConfig(const std::string &name)
     \return std::string - name of the current APG capture config.
     \par Example
     \code
     vector<string>::iterator iter; vector<string> myNameList; 
     cscTester->getCurrentAPGCaptureConfig(myNameList); 
     cout << "Current APG Capture Config name: ";
     if (!myNameList.empty())
       cout << myNameList << endl;
     else
       cout << "<null>" << endl;
     \endcode
  */
  void getCurrentAPGCaptureConfigName(std::string& configName) const ;

   /**
     Returns the list of  APG Capture Config names
     Returns empty array if there is no capture config.
     \par synopsis cscTester->getAPGCaptureConfigNames(std::vector<std::string>& configNames)
     \return std::vector<std::string> - names of all the APG capture configs.
     \par Example
     \code
     vector<string> arrNames;
     cscTester->getAPGCaptureConfigNames(arrNames);
     cout << "APG Capture Config names: " << endl;
     for(iter = arrNames.begin(); iter != arrNames.end(); ++iter) { 
       //print out each name in a line by itself 
       cout << *iter << endl;
     }
     \endcode
  */
  void getAPGCaptureConfigNames(std::vector<std::string>& configNames) const ;


  /**
     Returns a reference to the APG Communication RAM object. 
     Use the returned pointer to access the functions under this API.
     \par synopsis cscTester->APGCommRAM()
     \return CSCAPGCommRAMInterface*
     \par Example 
     \code
     CSCAPGCommRAMInterface* pCommRAM = cscTester->APGCommRAM(); 
     pCommRAM->Signal("APGSig0")->clear(); 

     // Or it can be used in combination as follows:
     cscTester->APGCommRAM()->Signal("APGSig0")->clear(); 
     \endcode
  */
  CSCAPGCommRAMInterface* APGCommRAM() const;

 /**    	MultiWave    */   
  CSCMultiWaveInterface* MultiWave() const; 

  /**
     Returns a reference to the HDVI object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->HDVI()
     \return CSCHDVIInterface*
     \par Example
     \code
     CSCHDVIInterface *hdvi = cscTester->HDVI();
     hdvi->readReg(0x38);

     //or it can be used in combination as follows:
     cscTester->HDVI()->readReg(0x38);
     \endcode
   */
   CSCHDVIInterface* HDVI() const;

  /**
     Returns a reference to the DSM object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->DSM()
     \return CSCDSMInterface*
     \par Example
     \code
     CSCDSMInterface *dsm = cscTester->DSM();
     dsm->Config("config1")->apply();

     //or it can be used in combination as follows:
     cscTester->DSM()->Config("config1")->apply();
     \endcode
   */
   CSCDSMInterface* DSM() const;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
  /**
     Returns a reference to the EventRouting object. Use the returned
     pointer to access the functions under this API.
     \par synopsis cscTester->EventRouting()
     \return CSCEventRoutingInterface*
     \par Example
     \code
     CSCEventRoutingInterface* seq = cscTester->EventRouting();
     seq->start();

     //or it can be used in combination as follows:
     cscTester->EventRouting()->clear();
     \endcode
   */
   CSCEventRoutingInterface* EventRouting() const ;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

   /**
     Returns a reference to the History RAM object. 
     Use the returned pointer to access the functions under this API.
     \par synopsis cscTester->HistRAM()
     \return CSCHistRAMInterface*
     \par Example 
     \code
     CSCHistRAMInterface* pHistRAM = cscTester->HistRAM(); 
     pCommRAM->setStorageMode(CAPTURE_TAGGED_AND_FAILS); 

     // Or it can be used in combination as follows:
     cscTester->HistRAM()->setStorageMode(CAPTURE_TAGGED_AND_FAILS);
     \endcode
  */

  CSCHistRAMInterface* HistRAM() const;

private:
    CSCTester();
    
    CSCTester(
      // Description:
      // Direction:
      // Unit:
      CSCTester& tester);

    ~CSCTester();

   
    static CSCTester* m_pInstance;

}; 
#endif


