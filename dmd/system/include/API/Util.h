//*****************************************************************************
//
//  $Workfile: Util.h $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
// All rights reserved
//
// @Version:
//*****************************************************************************
//##ModelId=3F721BBB01D9
#ifndef INCLUDE_UTIL_H
#define INCLUDE_UTIL_H

#include <string>
#include <map>

/**
//     This class provides utility functions.
//
 */ 
 
class CSCUtil {
  public:

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   //##ModelId=3F721BBC0113
   ~CSCUtil();
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

   /**
      Returns a string in engineering notation for the specified double value and units.
      \n The supported prefixes are:
      \n y (yocto-), z (zepto-), a (atto-), f (femto-),
      \n p (pico-), n (nano-), u (micro-), m (milli-), 
      \n k (kilo-), M (mega-), G (giga-), T (tera-),
      \n P (peta-), X (exa-), Z (zetta-), Y (yotta-)
      \n Note: If the value is out of the range, the returned string will be in scientific notation. 
      The minimum number of digits displayed is 4. 
      \par Synopsis cscUtil->dblToEng(const double value, const std::string &postfix, std::string & formattedString)
      \param[in] value: double value to be converted
      \param[in] postfix: the unit may be "V" for volts, "A" to amps, "S" or "Sec" for seconds, etc.
      \param[out] formattedString: the returned string value
      \par Example 
      \code 
      string resultStr;1
      string unit1 = "A";
      string unit2 = "Hz";
      cscUtil->dblToEng(0.0034, unit1, resultStr); //  resultStr = 3.400mA
      cscUtil->dblToEng(4001000, unit2, resultStr); // resultStr = 4.001MHz
      cscUtil->dblToEng(4000001, unit2, resultStr); // resultStr = 4.000MHz
      cscUtil->dblToEng(4000001, unit2, resultStr, 8, -6); // resultStr = 4.000001MHz
      \endcode
   */ 
   //##ModelId=4022A49302FF

   static void dblToEng(
      // Description: a double value
      // Direction: Pass In
      const double value,
      // Description: the unit can be for example "V" for volts, "A" to amps,
      // "S" for seconds,  or "Sec", and so on.
      // Direction: Pass In
      const std::string &postfix,
      // Description: the return string
      // Direction: Pass Out
      std::string &formattedString
      ); 

#if 0
  //These following function provides the same fucntionality as the functions
  //above but will return the results in more precise form
   //##ModelId=40AD4F4D035B
   static void dblToEngPrecise(
      // Description: a double value
      // Direction: Pass In
      double value,
      // Description: the unit can be for example "V" for volts, "A" to amps,
      // "S" for seconds,  or "Sec", and so on.
      // Direction: Pass In
      char *unit,
      // Description: The returned result
      // Direction: Pass Out
      char *result); 
   
   //##ModelId=40AD4F4E0117
   static void dblToEngPrecise(
      // Description: a double value
      // Direction: Pass In
      double value,
      // Description: the unit string
      // Direction: Pass In
      std::string &unit,
      // Description: the return string
      // Direction: Pass Out
      std::string &result); 
#endif

   /**
      Provides a delay in program execution to allow for tester
      settling time, such as that required for voltage settling or for closing/opening a relay switch.
      No range validation occurs. The suggested appropriate range is from 1us to seconds. 
      \par Synopsis cscUtil->wait(double time)
      \param [in] time
      \arg UNIT seconds 
      \par Example 
      \code
      cscUtil->wait(100.0e-6); // wait for 100us 
      \endcode
   */ 
   //##ModelId=407754F103A1
#if !defined(_MSC_VER)
   /**
      Provides a delay in program execution to allow for tester settling time, such as 
      that required for voltage settling or for closing/opening a relay switch.
      No range validation occurs. The accuracy of this timer is approximately +/-60us.
      For better accuracy use cscUtil->finewait.
      \par Synopsis cscUtil->wait(double time)
      \param [in] time
      \arg UNIT seconds 
      \par Example 
      \code
      cscUtil->wait(3.0e-3); // wait for 3ms
      \endcode
   */ 
  static void wait(// unit: seconds 
                   double time);

  static unsigned long long getNanoSecTime();

#endif

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   //##ModelId=3F721BBC0128
   CSCUtil();

  protected:
   static bool m_isTimerTurnOn;                 // Timer on/off flag
   
   static std::map<signed int, long long> m_timerMap;  // Map structure: 
                                                 // key, CPU start tick   
   //static CSCTstExecTimerOn* p_timerOnOff;     // Address of testexecutive 
                                                 // turnOnTimer command
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

};

#endif // INCLUDE_UTIL_H

