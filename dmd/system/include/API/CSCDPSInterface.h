//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDPSInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: Nov 12, 2003
//
// Author: Regine Tai
//
// History:
//
// 11/12/03 RT: Created.
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_CSCDPSINTERFACE_H_HEADER_INCLUDED_C04EC1A6
#define INCLUDE_RTOM_CSCDPSINTERFACE_H_HEADER_INCLUDED_C04EC1A6

#include "CSCDPSPerSignalInterface.h"

/**
 Description:  
 \n The DPS interface class defines the interfaces allowing users to access the DPS API's. 
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to the DPS API's.
 \n
 \n
 It is possible to gang physical channels 0 and 1 to logical channel 16, channels 2 and 3 to 
 logical channel 17, etc. as shown in the table below:
 <table border="1">
 <tr> <th>Physical DPS Channels</th> <th>Ganged to Logical DPS Channel</th> <th>Current Range</th> </tr>
 <tr> <td><b>0</b>,1</td> <td>16</td> <td>4A</td> </tr>
 <tr> <td><b>2</b>,3</td> <td>17</td> <td>4A</td> </tr>
 <tr> <td><b>4</b>,5</td> <td>18</td> <td>4A</td> </tr>
 <tr> <td><b>6</b>,7</td> <td>19</td> <td>4A</td> </tr>
 <tr> <td><b>8</b>,9</td> <td>20</td> <td>4A</td> </tr>
 <tr> <td><b>10</b>,11</td> <td>21</td> <td>4A</td> </tr>
 <tr> <td><b>12</b>,13</td> <td>22</td> <td>4A</td> </tr>
 <tr> <td><b>14</b>,15</td> <td>23</td> <td>4A</td> </tr>
 <tr> <td><b>0</b>,1,2,3</td> <td>24</td> <td>8A</td> </tr>
 <tr> <td><b>4</b>,5,6,7</td> <td>25</td> <td>8A</td> </tr>
 <tr> <td><b>8</b>,9,10,11</td> <td>26</td> <td>8A</td> </tr>
 <tr> <td><b>12</b>,13,14,15</td> <td>27</td> <td>8A</td> </tr>
 <tr> <td><b>0</b>,1,2,3,4,5,6,7</td> <td>28</td> <td>16A</td> </tr>
 <tr> <td><b>8</b>,9,10,11,12,13,14,16</td> <td>29</td> <td>16A</td> </tr>
 </table>
 \n Note: Vsense+ and Vsense- should be connected to the "master" physical channel (shown in bold)
 for each entry in the table above.
*/
//##ModelId=3FB170530372
class CSCDPSInterface
{
 public:
     virtual ~CSCDPSInterface() {}

   // After the measurement is done, use this API to do the data acquisition.
   // Because each DPS board may support multiple sites and a single site may
   // use different DPS boards, the measurement value needs to be consolidated
   // per site from each DPS capture memory. 
   // It has to be called before using getMeasData(), otherwise, users will get
   // a result from the previously called acquireMeasData().
   //virtual void acquireMeasData() = 0;

   /**
     Retrieves the per-signal DPS object with the given signal name or signal group. 
     \par Synopsis cscTester->DPS()->Signal(const std::string& name)
     \param[in] name specified signal name or signal group
     \return CSCDPSPerSignalInterface* - returns the pointer for the Per Signal DPS object. 
     \par Example 
     \code
     CSCDPSPerSignalInterface *dpsSig = cscTester->DPS()->Signal("Vdd"); 
     dpsSig->connect();

     //or it can be used in combination as follows:
     cscTester->DPS()->Signal("Vdd")->connect();
    \endcode
   */
   //##ModelId=3FB1727201F6
   virtual CSCDPSPerSignalInterface* Signal(
      // Description: The signal name.
      const std::string &name) = 0;

   /**
      Collects the hardware over current latch status and prepares it to be read back by getOverCurrentLatchStatus().
      When finished, it resets the over current latch. It should be called prior to the per-signal getOverCurrentLatchStatus(). 
      For any functional run, before starting the pattern burst, users can use this API to reset the over current latch. 
      After the pattern burst, they can use this API to get the status again. They would then use the per-signal
      getOverCurrentLatchStatus() API to see if any site was over current during the pattern burst.
      \n
      \n Note: The cscExec->Test()->func() API can be used to take care of this type of status checking.
      \par Synopsis cscTester->DPS()->Signal()->checkOverCurrentLatchStatus()
      \return void
      \par Example 
      \code
      // reset the over current latch status before a pattern run
      cscTester->DPS()->checkOverCurrentLatchStatus();
      // start a pattern burst
      cscTester->Seq()->start("Pattern1");
      ...
      // check if there is any site gets over current latch
      unsigned long siteCount = cscTester->SignalMap()->getSiteCount();		
      for (int siteNum = 0; siteNum <siteCount; siteNum++) {
          if (cscTester->DPS()->Signal("Vdd")->getOverCurrentLatchStatusBySite(siteNum)
	      == true) { // it gets over current latch 
	      // handle condition
	  }
      }
      \endcode
   */ 
   //##ModelId=3FB173180074
   virtual void checkOverCurrentLatchStatus() = 0;

};



#endif /* INCLUDE_RTOM_CSCDPSINTERFACE_H_HEADER_INCLUDED_C04EC1A6 */
