//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCSystemImpl.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: May 20, 2004
//
// Author: Regine Tai
//
// History:
//
// 05/20/04 RT: Created.
// 08/02/06 EN: Add API loadCal() CRCSC00068087
//
//-------------------------------------------------------------------
#ifndef INCLUDE_CSCSYSTEMINTERFACE_H_HEADER_INCLUDED_BF52E20F
#define INCLUDE_CSCSYSTEMINTERFACE_H_HEADER_INCLUDED_BF52E20F

#include <vector>
#include "CscDmdApi.h"

/**
   This class is a pure abstract interface class that is exposed and
   included at the end of the user's test program in order to enable access to the set of
   System level APIs.
 */ 
//##ModelId=40AD49A00285
class CSCSystemInterface
{
 public:
     virtual ~CSCSystemInterface() {}

   //##ModelId=40AD49A10055
   /**
   Returns the tester mode, which is either TESTER_ONLINE or TESTER_OFFLINE.
   If the tester is on and connected to the host, the mode is 
   automatically set to be TESTER_ONLINE. If it is off or not connected to the host, the
   mode is automatically set to be TESTER_OFFLINE.
   \n If the environment variable DMD_TESTER_MODE has been set to offline 
   (by executing the command "setenv DMD_TESTER_MODE offline" in the shell before "dmd_exe" or "ite" is invoked), 
   the test mode will be set to TESTER_OFFLINE even if the tester is on and connected to the host.
   \n However, if the environment variable DMD_TESTER_MODE has been set to online 
   (by executing the command "setenv DMD_TESTER_MODE online" in the shell before "dmd_exe" or "ite" is invoked), 
   but the tester is off or not connected to the host, "dmd_exe" will throw and exception and exit immediately and
   this API can not be executed.
    \par Synopsis cscTester->System()->getTesterMode()
    \return CSCTesterModes -  enum CSCTesterModes
    \arg TESTER_ONLINE: tester mode is online
    \arg TESTER_OFFLINE: tester mode is offline
    \par Example 
    \code
    CSCTesterModes mode = cscTester->System()->getTesterMode(); 
    if (mode == TESTER_OFFLINE) {
      std::cout << "Tester is offline! Exiting from user_main()" << std::endl;
      return 0;
    }
    \endcode
   */ 
   virtual CSC::DMD::CSCTesterModes getTesterMode() = 0;

   /**
   Returns the specified environment variable if defined for the system.
   \par Synopsis cscTester->System()->getEnv(const std::string &name)
   \return std::string - value of the specified environment variable or empty if not set.
   \par Example 
   std::string lineFreq = cscTester->System()->getEnv("LineFreq"); 
    */ 
   virtual std::string getEnv(const std::string &name) = 0;

   /**
   Returns the fixture cal file name specified on the job file.
   \par Synopsis cscTester->System()->getFixtureCalFile()
   \return std::string - name of the fixture cal file name specified in the job file. If not specified, 
   returns "fixturecal.xml" 
   \par Example 
   std::string lineFreq = cscTester->System()->getFixtureCalFile(); 
    */ 
   virtual std::string getFixtureCalFile() = 0;

   /**
    Sets the process priority value of the Test Executive (dmd_exe).
    \n
    \n Use this API to increase or decrease the Linux OS priority that the test program runs with.
    \n It requires the daemon process dmd_nice (which should already be be running in the background)
    in order to change the priority of the dmd_exe process.
    \n
    \n Note: setPriority() only works in TESTER_ONLINE mode.
    \n
    \n PRIORITY_NORMAL always equals nice priority value zero (0).
    \n By default PRIORITY_HIGH equals nice priority value negative five (-5). 
    The PRIORIY_HIGH value can be modified by setting the environment variable DMD_PRIORITY 
    (by executing the command "setenv DMD_PRIORITY <value>" in the shell before invoking "dmd_exe" or "ite"), 
    where "value" is between negative twenty (-20 = highest priority) and nineteen (19 = lowest priority).
    \n 
    \n By default, in TESTER_ONLINE mode only, at start-of-test (SOT), dmd_nice will raise the 
    priority of the dmd_exe to PRIORITY_HIGH,  and at the end-of-test (EOT) it will lower
    the priority back to PRIORITY_NORMAL. Use this API to switch the priority of the test program between
    PRIORITY_HIGH and PRIORITY_NORMAL during execution of user_main().
    \par Synopsis cscTester->System()->setPriority(const CSC::DMD::CSCPriority &priority)
    \param[in] priority : can be high or normal
    \arg PRIORITY_HIGH: set to higher priority. 
    \arg PRIORITY_NORMAL: set to normal priority.
    \return void
    \pre Irregular Condition: if dmd_nice daemon process is not running, a warning message will be displayed.
    \par Example 
    \code
    cscTester->System()->setPriority(PRIORITY_NORMAL); 
    cscUtil->wait(1.5); // wait for 1.5 seconds
    cscTester->System()->setPriority(PRIORITY_HIGH); 
    ...
    \endcode
    */ 
   virtual void setPriority(const CSC::DMD::CSCPriority &priority) = 0;

   /**
    Returns the current process priority value of the dmd_exe Test Executive process.
    For reference, this function invokes Linux's system call to determine the current
    'nice value' rather than returning values remembered by the Test Executive.
    This is because some external control, which the Test Executive does not govern, may 
    also be able to modify the "nice value".
    \par Synopsis cscTester->System()->getPriority(signed int &niceValue)
    \return CSCPriority - the current priority setting
    \arg PRIORITY_HIGH
    \arg PRIORITY_NORMAL
    \param[out] niceValue - the actual nice priority value
    \arg -20 - the highest priority
    \arg 19 - the lowest priority
    \par Example 
    \code
    signed int niceValue;
    CSCPriority priority = cscTester->System()->getPriority(nice_value); 
    std::cout << "Default Priority = " << nice_value << std::endl;
    cscTester->System()->setPriority(PRIORITY_NORMAL); 
    priority = cscTester->System()->getPriority(nice_value); 
    std::cout << "Normal Priority = " << nice_value << std::endl;
    cscTester->System()->setPriority(PRIORITY_HIGH); 
    priority = cscTester->System()->getPriority(nice_value); 
    std::cout << "High Priority = " << nice_value << std::endl;
    \endcode
    Output:
    \n Default Priority = -5
    \n Normal Priority = 0
    \n High Priority = -5
   */ 
   virtual CSC::DMD::CSCPriority getPriority(signed int &niceValue) = 0;

  /**
    Loads the specified fixture calibration file.
    \n
    \n Note: It is recommended that this API be called from the user_load() callback routine.
    However, it may be called from anywhere in the test program.
    \par Synopsis cscTester->System()->loadCal(const std::string& filename)
    \param[in] filename : calibration filename
    \arg CONDITION - absolute path, otherwise, the file name will be made relative to the directory containing the loaded job file.
    \return void
    \pre Exception:
    \n If the specified file is not found, an error exception will be thrown.
    \par Example 
    \code
int user_load() {
  // Create the fixture cal file in the current working directory
  ...
  // Now load it
  cscTester->System()->loadCal("fixtureCal.xml"); 
  ...
}
    \endcode
   */ 
   virtual void loadCal(const std::string& filename) = 0;

  /**
     Loads the system calibration values without fixture calibration.
     \n
     \n Note: It is recommended that this API be called from the user_fixture_cal() callback routine.
     However, it may be called from anywhere in the test program.
     \par Synopsis cscTester->System()->loadSystemCal()
     \return void
     \par Example
see example in measurePathLengths()
  */
  virtual void loadSystemCal() = 0;

  /**
     Calculate the fixture calibration path lengths.
     \n
     \n Note: It is recommended that this API be called from the user_fixture_cal() callback routine.
     However, it may be called from anywhere in the test program.
     \par Synopsis cscTester->System()->measurePathLengths(std::vector<std::string> &signalNames, std::vector<double> &pathLengths, double vih, double vil)
     \param[in] signalNames : list of digital signal names
     \arg CONDITION - signalNames should exclusively contain digital signals
     \param[in] vih : VIH voltage to apply to the fixture calibration
     \param[in] vil : VIL voltage to apply to the fixture calibration
     \param[out] pathLengths : measured path lengths per signal per site
     \return void
     \par Example
     \code
// excerpt from user_fixture_cal() code in sample/fixtureCal/FixtureCal.cpp
int user_fixture_cal() {
  // for all loaded DPIN signals (all sites), load all cals except fixture cal
  cscTester->System()->loadSystemCal();

  // for all user provided signals, run TDR to calculate path lengths, defaulted to all loaded DPIN signals
  std::vector<double> pathLengths;
  StringList sigNames;
  double const vih = 2.0, vil = 0.0;
  // returned pathLengths will be of same size as sigNames
  // single site:
  //   sigNames[n  ] ==> pathLengths[n  ]
  //   sigNames[n+1] ==> pathLengths[n+1]
  // multi-site: (loaded sites are site0, site1, ... sitem)
  //   sigNames[n  ] ==> pathLengths[n   site0]
  //                     pathLengths[n   site1]
  //                     ...
  //                     pathLengths[n   sitem]
  //   sigNames[n+1] ==> pathLengths[n+1 site0]
  //                     ...
  //                     pathLengths[n+1 sitem]
  cscTester->System()->measurePathLengths(sigNames, pathLengths, vih, vil);

  // for all user provided signals, overwrite path length, default is no overwrite
  // insert code here to overwrite values in pathLengths

  // store fixture cal path length values into xml file
  std::string const filename("fixturecal.xml");
  CSC_WriteFixtureCalToFile(sigNames, pathLengths, filename);

  // for all loaded DPIN signals (all sites), load fixture cal onto HW
  cscTester->System()->loadCal(filename);

  return 0;
}
     \endcode
  */
  virtual void measurePathLengths(std::vector<std::string> &signalNames, std::vector<double> &pathLengths, double vih, double vil) = 0;

    /**
     Checks new timing cal.
     \n
     \n Function returns true if and only if all boards in the loaded job have new timing cal. 
     \par Synopsis cscTester->System()->isTimingCalNew()
     \return bool

  */
  virtual bool isTimingCalNew() = 0;
  
  /**
     Checks new timing cal.
     \n
     \n Function returns true if and only if all boards in the loaded job have new timing cal. 
     \par Synopsis cscTester->System()->isTimingCalNew()
     \return bool

  */
  virtual bool isTimingCalOld() = 0;

  /**
     Get instrument revision.
     \n
     \n Function returns the final two digits of the part number for passing slot.
     \par Synopsis cscTester->System()->getInstrumentRevision(unsigned int slot)
     \return string

  */
  virtual std::string getInstrumentRevision(unsigned int slot) = 0;      
  
  /**
     Get instrument revision.
     \n
     \n Function returns board serial number for passing slot.
     \par Synopsis cscTester->System()->getInstrumentSerNumber(unsigned int slot)
     \return string

  */
  virtual std::string getInstrumentSerNumber(unsigned int slot) = 0;


};
#endif
