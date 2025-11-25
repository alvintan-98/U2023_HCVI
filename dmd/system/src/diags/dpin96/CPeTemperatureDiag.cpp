//*****************************************************************************
//
// Revision Information
//
// $Revision: 5 $
// $Date: 3/03/03 2:24p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CPeTemperatureDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:    1.0
//
// Date:       Mar, 19, 2004
//
// Author:        KLadwig
//
// Description:   
//_____________________________________________________________________________
// 03/10/04 kladwig created
//
///////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <stdlib.h>
#include <signal.h>
#include <sstream>
#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif
#include "CDiagDisplayUtil2.h"
#include "CPeTemperatureDiag.h"
#include "CDP96DiagUtil.h"
#include "UtilImpl.h"

#include "DcvDlogControl.h"

#define GRP_QTY 4

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif

///</SPR_128061>

using namespace std;
using namespace dpin96;
using namespace csc;

extern DiagRegistry* localRegistry;
//##ModelId=4092CE520258
void CSCPeTemperatureDiag::registerTest()
{
}


 //CONSTRUCTOR
CSCPeTemperatureDiag::CSCPeTemperatureDiag(unsigned int slot, CTaskBase *ptrDCInterface)
{
   string  str = " "; 
   p_slot   = slot;
   m_DCInterface = ptrDCInterface;
   //*  
   p_MsgIf = CSCMessageDriverInterface::getInstance();  
   

   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp ( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
       m_dlog->DLogTestMessage(1,  "\n Invalid Part Number or FPGA Revision\n");
   }
   m_numChannels = DP96_MAX_PINS;
   

}


//DESTRUCTOR
//##ModelId=4092CE52024E
CSCPeTemperatureDiag::~CSCPeTemperatureDiag()
{
     
   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }
       
}


////////////////////////////////////////////////////////////////////////////////
// 
// CSCPeTemperatureDiag::runTest( )
//
// Description:  This Diag calculates temperature within the VS100 per pin
//                
//          
//
// Arguments:
//    INPUT:   void
//
//    OUTPUT:   
//
//
// Return Value: void
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////

//##ModelId=4092CE520262
int CSCPeTemperatureDiag::runTest()                   
{                                    
   int            result    = CSC::Diag::keCalDiagPass;
   int            brdResult = keTR_PASSED; //set for initial PASS
   string         brdtype; 
   STI_UNITS      unit      = U_deg_C;
   char           buf2[20];
   double         measValue = 0;
   double         tValue    = 0;
   double         valA      = 0;
   double         valB      = 0;
   double         expectData = 50.0;
   // string         regName = "";
   std::string         brdType;
   std::string         btype;
   char           slot[5];
   CSCDPIN96PlanetATE   diagPate;
   UINT32 addr   = 0x00;
   UINT32 data           = 0x00;
   //UINT32   grpNum;
   int   avgNum = 10; //take 10 measurements for averaging
   UINT32 offset = 0;
   stringstream  sout;
   // Record statistics for both temp sensors.
   double        minJa;
   double        maxJa;
   double        minJb;
   double        maxJb;
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;

   int id_gap = 10;
   /***/
        
         
      m_dlog->useRegistry(localRegistry);
      //*** reset HARDWARE
      CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

      //this also loads VPM defaults
      //temporary use this
      p_srv->init( offset ); ///NEED TO DETERMINE OFFSET!!!!!!!!!?
      p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
   
      brdResult = keTR_PASSED; //reset status flag
      

      btype = "     ";
      snprintf(slot,    sizeof(slot)," s%-3u", CSCPeTemperatureDiag::p_slot);//32_to_64_porting
      // SPR 129711:  Cast all as std::string, to avoid Purify FMR error if
      // you try to concatenate mixed types.
      brdType = btype + std::string(slot);   //build name
      // regName = "VS100 Temperature Check";


      /*{
         sout<<endl<<" +++ The VS100 Temperature diag measures the voltages of two internal "<<endl
             <<" +++ nodes of the VS100 to calculate the temperature of each pin."<<endl
             <<" +++ All node voltages are measured by the ADC via the test&Cal mux."<<endl
             <<" +++ The average of ten measurements are made and the resulting temperature"<<endl
             <<" +++ is calculated."<<endl<<endl;
         m_DCInterface->LogMessage(1,sout);
      }*/
      CSCDP96DiagUtil::disableMonitorAllChan(  p_srv );
      //close ADC Relay mux to monitor bus
      CSCDP96DiagUtil::dp96SetAdcMuxSelect( DP96_MONITOR, p_srv );

      //need to set range 1 - all dac references
      //set all DACs for range 1 

      p_srv->loadPateDataByBrdAll( A_PE_PPMU_VR,
                                   PATE_DRIVE_VR1
                                   | PATE_CMP_VR1 
                                   | PATE_FV_VR1 
                                   | PATE_PPMU_VR1 );


      unsigned int maxPins = getNumChannels();
      double readings [DP96_MAX_PINS];
      Sums sigma[GRP_QTY];

	  // SPR143949
	  // The Limits are changed to tighter to cause the low Cpk value. Since the report of PE absolute 
	  // temperature reading of each channel is used for reference information only, we dot not care its
	  // Cpk value.
      DCV::DcvDlogControl::SetStdfEnable(false); //don't log these temperature values in the STDF

      CSC::DMD::teVenusType venusType;
      p_srv->visibleVenus3R8(true);  // Allow Venus 3R8 be visible
    
      for( csc::UINT32 testPin = 0; testPin < maxPins ; testPin++){

         if ( testPin < 10 ){
	    brdType =  brdType + "0";
	    sprintf(buf2, "%-3u", testPin );//32_to_64_porting
	 }else{
	    sprintf(buf2, "%-3u ", testPin );//32_to_64_porting
	}
         //regName = brdType + buf2 + " " +  "      ";
         //grpNum = testPin + 1 << 16;
         // close PMU cal bus/monitor relays- each relay connects 16 channels
         CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );
         CSCUtilImpl::DMD_wait(0.001);
         //0x63 connect Monitor bus to Vsense of test pin(test&Cal or MeasureMVMI)

         CSCDP96DiagUtil::connectTestNCalToMonitor( testPin, p_srv );
         CSCUtilImpl::DMD_wait(0.001);
            addr = A_PE_PPMU_DIAG;            //read temperature from 2 junctions

            // reset the min/max values for each channel
            minJa =  9.9e+99;
            maxJa = -9.9e+99;
            minJb =  9.9e+99;
            maxJb = -9.9e+99;

            for(int junction = 0; junction < 2; junction++){
               if(junction)
                  data = PATE_MU0_DIAG_VB_TJ | PATE_MU0_DIAG_WE;         
               else
                  data = PATE_MU0_DIAG_VA_TJ | PATE_MU0_DIAG_WE;      
               p_srv->loadPateDataByPin( testPin, addr, data );

               // Wait for settling
               if (!p_srv->hardware_Busy(dpin96::HardwareBusyMask))
                   return keTR_ABORTED;
               CSCUtilImpl::DMD_wait(100.0E-06);

               tValue = 0;//reset

               for(int measNum = 0; measNum < avgNum; measNum++){
                  double measV = 0;
               
                  //take 10 measurements
                  CSCUtilImpl::DMD_wait(10.0E-06);
                  p_srv->startADCConversion();
                  CSCUtilImpl::DMD_wait(100.0E-06);
                  p_srv->getADCMeasResult( measV );
                  tValue += measV; //add measurements

                  if (junction == 1)  {
                     if (measV < minJb) {
                        minJb = measV;
                     }
                     if (measV > maxJb) {
                        maxJb = measV;
                     }
                  }
                  else if (junction == 0) {
                     if (measV < minJa) {
                        minJa = measV;
                     }
                     if (measV > maxJa) {
                        maxJa = measV;
                     }
                  }
                  else {
                     cerr << "Unknown junction number!! " << junction << endl;
                  }
               }
                          //*** compare result/Display
               if(junction){
                  valB = tValue/avgNum;
               }else{
                  valA = tValue/avgNum;
               }
            }//junction temperature 0 & 1
         
            venusType = p_srv->getVenusType(testPin).getType ( );
            
            //convert voltages to temperature in degrees C
            if (venusType == CSC::DMD::keVenus3R8) // Rev.8 Venus uses different equation to calculate temperature 
            {
                readings[testPin] = measValue = ( ( (valA) - (valB) ) * 1634 ) - 234;
            }
            else
            {
                readings[testPin] = measValue = ( ( (valA) - (valB) ) * 1637 ) - 221;
            }
            sigma[pinGroup(testPin)].add(testPin, measValue);
         
            result = CSCDiagDisplayUtil2::compareTempData( 0,//-id_gap ,
                                                           testPin,
                                                           "Absolute Temperature",
                                                           unit,
                                                           expectData,
                                                           measValue,
                                                           guardBandHigh,
                                                           guardBandLow,
                                                           15, 200,
                                                           m_DCInterface);
	    brdType = btype + slot;	    
#if defined(INFO_FOR_HAROLD)
            sout << "minA " << setw(12) << minJa
                 << "  maxA " << setw(12) << maxJa
                 << "  minB " << setw(12) << minJb
                 << "  maxB " << setw(12) << maxJb
                 << endl;
            m_DCInterface->LogMessage(1,sout);
#endif

            if (result != CSC::Diag::keCalDiagPass) {
               brdResult = keTR_FAILED; //reset status flag
            }
			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );
				str += " Interrupted by User\n";
				m_dlog->DLogTestMessage(1,  str.c_str());
				return keTR_ABORTED;
			}
          //disable VS-100 from montitor bus before going to next device
           CSCDP96DiagUtil::disableMonitorAllChan(  p_srv );
      }//channel

      p_srv->visibleVenus3R8(false);	// Disable Venus 3R8 visibility

	  // SPR143949
	  // The following section is used to determine whether the channel temperature is in the working range.
	  // The datalog to STDF is resumed.
      DCV::DcvDlogControl::SetStdfEnable(true); //Enable datalog to the STDF

      int j;
      for (j = 0; j < GRP_QTY; ++j)
          sigma[j].generate();

      for (j = 0; j < maxPins; ++j)
          m_DCInterface->m_dlog->DLog
				(1, "Temperature Difference", 
				readings[j]-sigma[pinGroup(j)].expect(j), 
				-15, 15, unit, "", DiagSupportLib::GetSlotNumber(), j);

	  // Since the limits are wide open, this set of datalog has no chance to fail.
	  // This part of data will be datalogged into stdf file, it is purely used for reference information only.
      for (j = 0; j < maxPins; ++j)
          m_DCInterface->m_dlog->DLog
				(2, "Absolute Temperature for Reference", readings[j], 
				-50, 200, unit, "", DiagSupportLib::GetSlotNumber(), j);

      CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
   return(brdResult);
}
CSCPeTemperatureDiag::Sums::Sums (void)
{
    m_x = m_y = m_xy = m_x2 = m_n = 0;
}
CSCPeTemperatureDiag::Sums::~Sums(void)
{
}
void   CSCPeTemperatureDiag::Sums::add(int pin, double y)
{
    m_x += pin;
    m_y += y;
    m_xy += pin * y;
    m_x2 += pin * pin;
    ++m_n;
}
void   CSCPeTemperatureDiag::Sums::generate (void)
{
    m_slope = (m_xy - m_x * m_y / m_n) / (m_x2 - m_x * m_x / m_n);
    m_icpt = (m_y - m_slope * m_x) / m_n;
}
double CSCPeTemperatureDiag::Sums::expect (int pin)
{
    return m_icpt + pin * m_slope;
}
//
// FIX_ME for 16 meg boards it will work better if, the row of venuses next to the 
// VHDM connectors belong to their own group.  KRB 1/3/2012
// 

int CSCPeTemperatureDiag::pinGroup (int pin)
{
 return (GRP_QTY * pin) / DP96_MAX_PINS;
}

