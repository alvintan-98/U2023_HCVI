#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPS16CardImp.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	July 16, 2003
//
// Author: Karen Shi
//
// Description: This is the implementation class for DPS16 instrument. 
//              Each Instnace represents one DPS16 board.
//
// Revision
//
// 07/07/03 KS Created.
// 11/17/03 RT Implemented
//-------------------------------------------------------------------

#ifndef INCLUDE_SERVICES_DPS16CARDIMP_H_HEADER_INCLUDED_C0EA0C4C
#define INCLUDE_SERVICES_DPS16CARDIMP_H_HEADER_INCLUDED_C0EA0C4C

#include "CSCMessageDriverInterface.h"
#include "CSCRM_ServicesResMapInterface.h" 
#include "CSCDps16CalContainer.h"

#include <cassert>

//##ModelId=3F15BEE402A0
//##Documentation
//## This class implements all operations of DPS16 instrument.
class CSCDPS16CardImp: public CSCCardImpBase
{

    typedef std::vector<csc::Channel> VectorOfChannels;

 private:
   //##ModelId=3F15BF6E02AB
   CSCDPS16CardImp();

 public:

   //##ModelId=3FBD6FA60138
   CSCDPS16CardImp (
       LTXC::Core::InstrumentInfo const * instInfo,
       csc::UINT32 slot,
       std::string resName
   );

   //##ModelId=3F15C090036B
   ~CSCDPS16CardImp();

   // CSC00036457
   // clear m_InternalSigGroupIdToVirtualChnlsMap map
   // call this function after last using of CSCDPS16CardImp class instance
   static void clearVirtualChnlsMap();
   
   // Board initialization 
   // . Reset FPGA U82 and U112
   // . Load configuration to activate DPS element 0 to 15
   // . Load a default signal group 0 that assocaites with DPS element 0 to 15
   // . Load a default site map on site 0 that corresponds to DPS element 0 to 15
   // . Set qualified site 0 
   // . The following are operated against channel 0 to 15 
   //    - Zero the voltage
   //    - Set default current limit to be 1mA.
   // . Reset ADC timing parameter from location 0 to 15
   // . Load Cal data
   //##ModelId=3FA0519E0329
   void init();


   //##ModelId=3FA93D81004D
   // set voltage to 0
   // set I clmap to 1mA
   // turn off DPS 
   void sot();

   //##ModelId=3F15C0D802B6
   //##Documentation
   // set voltage to 0
   // set I clmap to 1mA
   // turn off DPS 
   void eot();

   // based on the user defined signals
   // set voltage to 0
   // set I clmap to 1mA
   // set I measure range to 1mA
   // turn measure filter off
   // set measure source to I measure
   // turn off DPS 
   //##ModelId=4035690C03C8
   void loadInit();

   void initCommon();

   // This function intends to perform board reset. 
   // It shuts off power, clears the temperature and power fault
   // flags, and resets the memory write control logic.
   //##ModelId=3FAC3A5F0011
   void hardwareReset();
    
   // -------------------------------------------------------------------
   // NAME
   // 
   //      setConfiguration
   // 
   // RETURN VALUE
   // 
   //      void 
   // 
   // ARGUMENTS
   // 
   //    IN  UINT32            configuration - the 30 bit information
   //                          that indicates which dps channel is activated
   //                          if the corresponding bit is true
   // 
   // DESCRIPTIONS:
   //  
   //       This method sets the DPS16 board configuration
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------
   //##ModelId=4035690C03DC
   void setConfiguration(csc::UINT32 configuration);


   // -------------------------------------------------------------------
   // NAME
   // 
   //      setSigGrpMap
   // 
   // RETURN VALUE
   // 
   //      void 
   // 
   // ARGUMENTS
   // 
   //    IN  UINT32            sigGroup - signal group number
   //    IN  UINT32            data - the corresponding DPS channels from
   //                          bit 0 to 29. The LSB associates with DPS 0.
   // 
   // DESCRIPTIONS:
   //  
   //       This method loads the signal group to the memory 
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------
   //##ModelId=4035690D0030
   void setSigGrpMap(csc::UINT32  signalGrp,
		     int          umOfGroups,
		     csc::UINT32* sigGroupTable,
		     bool         loadSysInternalSectionOk = false);

   // -------------------------------------------------------------------
   // NAME
   // 
   //      setSiteMap
   // 
   // RETURN VALUE
   // 
   //      void 
   // 
   // ARGUMENTS
   // 
   //    IN  UINT32            siteNum  - site number
   //    IN  UINT32            data - the corresponding DPS channels from
   //                          bit 0 to 29. The LSB associates with DPS 0.
   // 
   // DESCRIPTIONS:
   //  
   //       This method loads the site map to the memory
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------
   //##ModelId=4035690D008A
   void setSiteMap( csc::UINT32   siteNum,
		    int           numOfSites,
		    csc::UINT32*  data,
		    bool          loadSysInternalSectionOk = false);

   // -------------------------------------------------------------------
   // NAME
   // 
   //   setQualifySite
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //    IN csc::UINT32   *qualifiedSiteBits - qualified site bits. It is a
   //                     pointer to an array of size 8.
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method talks to the DPS16 board to set the qualify site
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D00EF
   void setQualifySite(int siteCount, csc::UINT32 *qualifiedSiteBits);
   void updateQualifySite(int siteCount, int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits);
   
   // -------------------------------------------------------------------
   // NAME
   // 
   //     turnOn
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   // 
   // 
   // DESCRIPTIONS:
   //  
   //     This method turns on the DPS by given the signal ID
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D0121
   void turnOn(csc::SignalID sigID,
	       unsigned int dpsCmdToSeqMemFlag = 0x0,
	       unsigned int dpsSeqOperandModifier= 0x0 ); 


   // -------------------------------------------------------------------
   // NAME
   // 
   //     turnOn
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   // 
   // 
   // DESCRIPTIONS:
   //  
   //     This method connects the output of the dps associated to sigID
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   void connectOutPut( csc::SignalID sigID );

   void normalIddqFet ( csc::UINT32 signalGrp, bool setIrange = true );

   void disConnectIddqFet ( csc::UINT32 signalGrp, bool setIrange = true );

   void connectIddqFet ( csc::UINT32 signalGrp, bool setIrange = true );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     turnOn
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   // 
   // 
   // DESCRIPTIONS:
   //  
   //     This method disconnects the output of the dps associated to sigID
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   void disConnectOutPut( csc::SignalID sigID );

    // -------------------------------------------------------------------
    // NAME
    // 
    //     getOutPutConnectStatus
    // 
    // RETURN VALUE
    // 
    //   CSCConnectStatus one of
    //             DISCONNECT  if the dps is not connected
    //             CONNECT     if the dps is connected
    // 
    // ARGUMENTS
    // 
    //     IN csc::SignalID signalID  -  the signal ID
    // 
    // 
    // DESCRIPTIONS:
    //  
    //     This method returns the conection status of the dps associated with sigID
    //
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
   CSC::DMD::CSCConnectStatus getOutPutConnectStatus(csc::SignalID sigID);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     turnOff
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   // 
   // 
   // DESCRIPTIONS:
   //  
   //     This method turns off the DPS by given the signal ID
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D015D
   void turnOff(csc::SignalID sigID);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     setVForce
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   //     IN double        vForce - the voltage
   // 
   // DESCRIPTIONS:
   //  
   //       This method sets up the force voltage by given the signal ID
   //       and the voltage value. 
   //       The method does not do any validation at all. The valid
   //       vForce is from 0 to 6.
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D0199
   void setVForce(csc::SignalID sigID, double vForce, 
		  unsigned int dpsCmdToSeqMemFlag = 0x0,
		  unsigned int dpsSeqOperandModifier = 0x0 );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     setIRange
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   //     IN IRangeHexCode IRange - the measure current range
   // 
   // DESCRIPTIONS:
   //  
   //       This method sets up the measure current range by given the
   //       signal ID and the range value .
   //       The method does not do any validation at all
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D01FD
   void setIRange(csc::SignalID sigID, dps16::IRangeHexCode IRange,
		  unsigned int dpsCmdToSeqMemFlag = 0x0,
		  unsigned int dpsSeqOperandModifier = 0x0 );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     setIddqIRange
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   //     IN IRangeHexCode IRange - the measure current range
   // 
   // DESCRIPTIONS:
   //  
   //       This method sets up the measure current range by given the
   //       signal ID and the range value .
   //       The method does not do any validation at all
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   void setIddqIRange( csc::SignalID sigID, dps16::IRangeHexCode IRange,
		       unsigned int dpsCmdToSeqMemFlag = 0x0,
		       unsigned int dpsSeqOperandModifier = 0x0 );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     setIClamp
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   //     IN double        ILimit - the current limit
   // 
   // DESCRIPTIONS:
   //  
   //       This method sets up the current limit by given the signal ID
   //       and the current limit.
   //       If it is gang DPS mode, the limit should multiply the number
   //       of ganged DPS.
   //       The method does not do any validation at all. The valid current
   //       limit is from 244uA up to 16A.
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D0261
   void setIClamp(csc::SignalID sigID, double ILimit,
		  unsigned int dpsCmdToSeqMemFlag = 0x0,
		  unsigned int dpsSeqOperandModifier = 0x0 );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     setMeasFilter
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   //     IN MeasFilterHexCode filter  -  filter hex code
   // 
   // DESCRIPTIONS:
   //  
   //       This method selects measure filter by given the signal ID
   //       and the filter hex code. 
   //       
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D02C5
   void setMeasFilter(csc::SignalID sigID, dps16::MeasFilterHexCode filter);


   // -------------------------------------------------------------------
   // NAME
   // 
   //     setMeasMode
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   //     IN dps16::MeasSource source - V_MEAS_8V, V_MEAS_4V, I_MEAS,
   //                                   V_REF_8V, V_REF_4V, I_LOAD_OFFSET
   //     (TBD)
   // 
   // DESCRIPTIONS:
   //  
   //       This method selects the measure source range. Only the Diag 
   //       would use V_REF_8V, V_REF_4V and I_LOAD_OFFSET
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D0329
   void setMeasSource(csc::SignalID sigID, dps16::MeasSource source,
		      unsigned int dpsCmdToSeqMemFlag = 0x0,
		      unsigned int dpsSeqOperandModifier = 0x0 );


   // -------------------------------------------------------------------
   // NAME
   // 
   //     setMeasParam
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID
   //     IN csc::UINT32 location  -  the location from 0 to 15
   //     IN double delay - the ADC delay with 10us resolution
   //                       100us to 100ms valid range
   //     IN double rate - the ADC rate, i.e. the sample interval with
   //                      10us resolution and 10us to 100us range 
   //     IN UINT32 count - the ADC count, i.e. the number of samples
   //                       1 to 4095
   // 
   // DESCRIPTIONS:
   //  
   //       This method sets the ADC timing information. 
   //       16 different templates are allowed from address 0 to 15.
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690D038E
   void setMeasParam(csc::SignalID,
                             csc::UINT32 locationIndex,
                             double delay,
                             double sampleInterval,
                             csc::UINT32 numOfSamples);


   // -------------------------------------------------------------------
   // NAME
   // 
   //     startADCConversion
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN UINT32 ADCCtrl - the ADC Ctrl bit
   // 
   // DESCRIPTIONS:
   //  
   //       This method starts the ADC conversion.
   //       Bit 0..3 - template location, if loading a ADC template.
   //       Bit 4 - initiate an ADC conversion, the ADC data will be loaded
   //               into RAM (capture memory)
   //       Bit 5 - No delay for ADC
   //       Bit 8,9 - Bit 8 enables bus mastering of ADC data. Bit 9 disalbes
   //               it. It is the way to hold off data transfer until a test
   //               sequence is done. 
   //       Bit 10 - enables accumulate mode if bit 4 is true
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   //##ModelId=4035690E0082
   void startADCConversion(csc::UINT32 ADCCtrl,
			   unsigned int dpsCmdToSeqMemFlag = 0x0,
			   unsigned int dpsSeqOperandModifier = 0x0 );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     setIddqMeasureCmd
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     int loc : the adc control to be used during the iddq measurement
   //               for the adc control see startADCConversion
   //
   // 
   // DESCRIPTIONS:
   //  
   //       This method loads the iddq measure command to the sequencer
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------  
   virtual void setIddqMeasureCmd( int loc,
				   unsigned int dpsCmdToSeqMemFlag = 0x0,
				   unsigned int dpsSeqOperandModifier  = 0x0 )
       ;


   // -------------------------------------------------------------------
   // NAME
   // 
   //     writeStaticMemoryViaMsging()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   // DESCRIPTIONS:
   //  
   //     This method waits until the message fifo clears out.
   // 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   void writeStaticMemoryViaMsging( csc::UINT32  memSectionStartAddress,
				    csc::UINT32  startOffset,
				    int          numOfDataToWrite,
				    csc::UINT32* data);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     waitUntilMsgFifoClear()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   // DESCRIPTIONS:
   //  
   //     This method waits until the message fifo clears out.
   // 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   void waitUntilMsgFifoClear( );


   // -------------------------------------------------------------------
   // NAME
   // 
   //     getIcFpgaRev()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN UINT32 rev - the data to accept the rev level
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to read the local bus register from 0x0 
   //     or the registers that are thru the DPS FIFO with the base address
   //     0x1000. Detail address location please refer to DPS16 register
   //     description.
   // 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   void getIcFpgaRev ( csc::UINT32& rev );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     readReg()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN UINT32 addr - register address 
   //     IN UINT32 &data - data
   //     IN double time - wait a certern delay then return. if time is 
   //        a negative number, means use the default delay, if time is
   //        zero, no wait, if time is a positive number, wait the given
   //        time. The time unit is us.
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to read the local bus register from 0x0 
   //     or the registers that are thru the DPS FIFO with the base address
   //     0x1000. Detail address location please refer to DPS16 register
   //     description.
   // 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FAC3A5F004E
   void readReg(csc::UINT32 address,
                csc::UINT32 &data,
                int time);


   void readRegViaCmdSerializer ( int chanNum,
				  int itemToRead,
				  csc::UINT32 &data);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     writeReg()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN UINT32 addr - register address 
   //     IN UINT32 data - data
   //     IN double time - wait a certern delay then return. if time is 
   //        a negative number, means use the default delay, if time is
   //        zero, no wait, if time is a positive number, wait the given
   //        time. The time unit is us.
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to write the local bus register from 0x0 
   //     or the registers that are thru the DPS FIFO with the base address
   //     0x1000. Detail address location please refer to DPS16 register
   //     description.
   // 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FAC3A5F022E
   void writeReg(csc::UINT32 address,
                 csc::UINT32 data,
                 int time);


   // -------------------------------------------------------------------
   // NAME
   // 
   //     writeRAM()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     IN UINT32 addr - memory address 
   //     IN UINT16 &data - 16 bit information in static memory
   //     IN double time - wait a certern delay then return. if time is 
   //        a negative number, means use the default delay, if time is
   //        zero, no wait, if time is a positive number, wait the given
   //        time. The time unit is us.
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to read the static memory data 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FDE0D4702C5
   void readRAM(csc::UINT32 address,
                csc::UINT32 &data,
                int time);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     resetADCPointer()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //     N/A
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to reset the ADC to memory write pointer.
   //     It is only necessary if the mapping of ADC data to memory needs
   //     to be controlled as when data is to be read to the local bus.
   //     Normally, it should be called first before starting the ADC
   //     conversion.
   // 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FAC3A60004F
   void resetADCPointer();

   // -------------------------------------------------------------------
   // NAME
   // 
   //   setQualifySite
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   //    IN int           &siteCount  -  number of site 
   //    OUT csc::UINT32   *qualifiedSiteBits - qualified site bits
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method gets the qualify site from the first DPS16 board
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FAC3A6000BD
   bool getQualifySite(int siteCount,  csc::UINT32 *qualifiedSiteBits);


   // -------------------------------------------------------------------
   // NAME
   // 
   //   readADCDataViaRAM
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    OUT csc::UINT32   &numOfData  -  number of data element 
   //    OUT double        *&data - ADC data
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the ADC data from pci bus to access the
   //       ADC capture memroy
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FAC3A610000
   void readADCDataViaRAM( std::vector<double>& data );

   
   
   void readADCDataViaRAM ( std::vector<double>& caledData, 
			    std::vector<double>* uncaledData,
			    unsigned int dpssToRead = 0xFFFF );

   //##ModelId=411BF25E01F2
   void readADCDataViaRAM_NOSoftCaled( std::vector<double>& data);

   void readADCDataViaRAM_NOSoftCaled( std::vector<double>& data,
				       unsigned int dpssToRead );

   // -------------------------------------------------------------------
   // NAME
   // 
   //   getMeasData
   // 
   // RETURN VALUE
   // 
   //    double 
   // 
   // ARGUMENTS
   // 
   //    IN vector<csc::Channel>   &phyChanList - the DPS number list 
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the ADC data from ADC capture memroy by given
   //       the physical DPS numbers, the result is summed up. Before calling
   //       this function, the getIRangeMode() should be invoked.
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=4077582301C9
   double getMeasData(VectorOfChannels& phyChanList);

   // -------------------------------------------------------------------
   // NAME
   // 
   //   getIRangeMode
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    N/A 
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the second word of the ADC capture memroy to figure
   //       out the measure I range for each dps elements and assigned them to the
   //       member attribute m_iRangeMode. It would be used before getMeasData()
   //       and inside the readADCDataViaRAM()
   //       
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=40775823020F
   void getIRangeMode();

   void getIRangeMode( dps16::MeasSourceCal iRangeMode[dps16::numPhysicalDPS] );

   // -------------------------------------------------------------------
   // NAME
   // 
   //   getCurParamIndex
   // 
   // RETURN VALUE
   // 
   //    csc::UINT32
   // 
   // ARGUMENTS
   // 
   //    N/A 
   // 
   // DESCRIPTIONS:
   //  
   //       This method return the current paramter index that being selected
   //       by previous ADC converstion
   //       
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=407758230223
   csc::UINT32 getCurParamIndex();


   // -------------------------------------------------------------------
   // NAME
   // 
   //   getConfiguration
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    OUT csc::UINT32   &config - it is a 30 bit information 
   //                      LSB is dps channel 0
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads from the configuration register
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FAC3A61019B
   void getConfiguration(csc::UINT32 &config);

   // -------------------------------------------------------------------
   // NAME
   // 
   //   getSigGrpTable
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    OUT csc::UINT32   index - memory index
   //    OUT csc::UINT32   *&data - the associated channel mapping by given 
   //                               the index. The data has bit from 0 to 29
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the signal group table. The caller needs to
   //       free the memory. It is only for debug purpose 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FAC3A61029F
   void getSigGrpTable(csc::UINT32 index,
                       csc::UINT32 &data);

   // -------------------------------------------------------------------
   // NAME
   // 
   //   getSiteTable
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    OUT csc::UINT32   index - the memory index
   //    OUT csc::UINT32   &data - the associated channel mapping array
   //                               The width is bit from 0 to 29
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the site table. The caller needs to
   //       free the memory. It is only for debug purpose 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FAC3A620066
   void getSiteTable(csc::UINT32 index,
                     csc::UINT32 &data);

   // -------------------------------------------------------------------
   // NAME
   // 
   //   getOverCurrentSrcLatchStatus
   // 
   // RETURN VALUE
   // 
   //    bool - true/false 
   // 
   // ARGUMENTS
   // 
   //    IN csc::Channel   &dpsNum - the DPS number 
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the over current source latch status by given
   //       the DPS element number. It returns true if latch happened
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=4091A7BF0219
   bool getOverCurrentSrcLatchStatus(csc::Channel dpsNum);

   // -------------------------------------------------------------------
   // NAME
   // 
   //   getOverCurrentSrcLatchViaReg
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    OUT csc::UINT32   &data - Bit 0 to 15. Bit 0 is DPS0
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the over current source latch status by Register
   //       If the bit is 1, the corresponding DPS element gets over
   //       current latch 
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB283460297
   void getOverCurrentSrcLatchViaReg(csc::UINT32 &data);

   // -------------------------------------------------------------------
   // NAME
   // 
   //   getOverCurrentLatchViaMailBox
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    OUT csc::UINT32   &data - Bit 0 to 15. Bit 0 is DPS0
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the over current latch status by Status
   //       Mail Box.
   //       If the bit is 1, the corresponding DPS element gets over
   //       current latch 
   //
   // METHOD:
   //       Status Mail Box
   // -------------------------------------------------------------------  
   //##ModelId=3FB28346039C
   void getOverCurrentLatchViaMailBox(csc::UINT32 &data);


   // -------------------------------------------------------------------
   // NAME
   // 
   //     getVForce()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  channel number from 0 to 15 or 29 is TBD
   //     OUT double  -  vForce
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get voltage value by given the channel number
   //
   // METHOD:
   //       Direct Access
   //
   // NOTE: FPGA does not have such registers read back yet
   // -------------------------------------------------------------------  
   //##ModelId=3FB588E30168
   void getVForce (csc::UINT32 chanNum, double &vForce);
   

   // -------------------------------------------------------------------
   // NAME
   // 
   //     getIClamp()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  channel number from 0 to 15 or 29 is TBD
   //     OUT csc::UINT32 -  iClamp
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get the current clamp value by given the 
   //     channel number.
   //
   // METHOD:
   //       Direct Access
   //
   // NOTE: FPGA does not have such registers read back yet
   // -------------------------------------------------------------------  
   //##ModelId=3FB588E3030C
   void getIClamp (csc::UINT32 chanNum,
		   double&      iClamp );


   // -------------------------------------------------------------------
   // NAME
   // 
   //     getIRange()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  channel number from 0 to 29
   //     OUT csc::UINT32  -  iRange
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get the current range value by given the 
   //     channel number.
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB588E400A1
   void getIRange (csc::UINT32 chanNum, double &iRange);
   
   // -------------------------------------------------------------------
   // NAME
   // 
   //     getMeasSource()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  channel number from 0 to 29
   //     OUT csc::DPS16MeasSrc  - V_MEAS_8V, V_MEAS_4V, I_MEAS,
   //                               V_REF_8V, V_REF_4V, I_LOAD_OFFSET
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get the measure source value by given the 
   //     channel number.
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB588E40227
   void getMeasSource (csc::UINT32 chanNum, csc::UINT32 &measSrc);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     getMeasFilter()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  channel number from 0 to 29
   //     OUT csc::DPS16Filter  - NO_FLT=0 , FLT_10us=1, FLT_50us=2,
   //                             FLT_25us=3
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get the measure filter value by given the 
   //     channel number.
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB588E403AE
   void getMeasFilter (csc::UINT32 chanNum, csc::UINT32 &measFilter);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     getMeasParam()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  unsigned long - location index
   //     OUT double  - ADC delay
   //     OUT double  - ADC sample interval
   //     OUT unsigned long - number of smaples 
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get the ADC measure parameters
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB588E50160
   void getMeasParam (csc::UINT32 location,
                      csc::UINT32 &delay,
                      csc::UINT32 &sampleInterval,
                      csc::UINT32 &numOfSamples);




   // -------------------------------------------------------------------
   // NAME
   // 
   //     getDPSOnOff()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  channel number from 0 to 29
   //     OUT csc::UINT32  -   0 - off, 1 - on
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get DPS on/off by given the channel number
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FDE0D4703E7
   void getDPSOnOff (csc::UINT32 chanNum, csc::UINT32 &onOff);


   // -------------------------------------------------------------------
   // NAME
   // 
   //     saveNumOfSamples()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  location index from 0 to 15
   //     IN  csc::UINT32  -  number of samples
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to keep track of number of samples
   //     for each ADC timing parameter setup. The information is
   //     stored in the m_numOfSampleArray
   //
   // -------------------------------------------------------------------  
   //##ModelId=3FDE0D480045
   void saveNumOfSamples(csc::UINT32 locationIndex, csc::UINT32 numOfSamples);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     saveSampleInterval()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  location index from 0 to 15
   //     IN  double  -  sample Interval
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to keep track of sample interval
   //     for each ADC timing parameter setup. The information is
   //     stored in the m_numOfSampleArray
   //
   // -------------------------------------------------------------------  
   //##ModelId=407758230241
   void saveSampleInterval(csc::UINT32 locationIndex, double sampleInterval);

   // -------------------------------------------------------------------
   // NAME
   // 
   //     saveADCDelay()
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   //
   //     IN  csc::UINT32   -  location index from 0 to 15
   //     IN  double  -  ADC delay
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to keep track of ADC delay
   //     for each ADC timing parameter setup. The information is
   //     stored in the m_numOfSampleArray
   //
   // -------------------------------------------------------------------  
   //##ModelId=4077582302C3
   void saveADCDelay(csc::UINT32 locationIndex, double ADCDelay);


   // -------------------------------------------------------------------
   // NAME
   // 
   //   selectADCTemplate
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    IN  UINT32 templateID
   // 
   // DESCRIPTIONS:
   //  
   //       This method is to keep track of current template ID that being
   //       selected. 
   //       It is used for ADC data read back and apply the
   //       corresponding number of samples
   //
   // METHOD:
   //       Status Mail Box
   // -------------------------------------------------------------------  
   //##ModelId=4011976102A1
   void selectADCTemplate(csc::UINT32 templateID);

   // wait the ADC delay time
   //##ModelId=40775823033B
   void waitADCDelay(csc::UINT32 loc);

   // -------------------------------------------------------------------
   // NAME
   // 
   //   writeCalDacTable
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //     IN UINT32 dpsNum - from 0 to 15
   //     IN csc::DPS16CalDac - Ilimit_Offset, Vforce_Offset, Vforce_Gain,
   //                          Imeas_Gain
   //     IN UINT08 data - only use 8 bits
   // 
   // DESCRIPTIONS:
   //  
   //       This method is to write the Cal DAC value to a memory that is 
   //       64 deep by 8 bits. There are 4 different Cal DACs per DPS.
   //       They are current limit offset, Force voltage offset, force
   //       voltage gain and current load offset. 16 DPS per board, so total
   //       64 Cal DACs on each DPS16 board. 
   // METHOD:
   //       MESSAGING
   // -------------------------------------------------------------------  
   //##ModelId=4091A7BF027E
   void writeCalDacTable(csc::UINT32 dpsNum,
                         dps16::CalDacType dacType,
                         csc::UINT08 CalData);
   
   void writeCalDacTable ( csc::UINT32       dpsNum,
			   dps16::CalDacType dacType,
			   double            CalData );

   // -------------------------------------------------------------------
   // NAME
   // 
   //     dumpCalDacTable
   // 
   // RETURN VALUE
   // 
   //     void 
   // 
   // ARGUMENTS
   // 
   //     N/A
   //
   // DESCRIPTIONS:
   //  
   //       This method is to dump the Cal table from memory to the DACs.
   //       It uses the Misc instruction and set the Misc Control Register
   //       bit 4 to enable the dumping. The funciton should be called 
   //       after writeCalDacTable()
   //
   // METHOD:
   //       Messaging
   // -------------------------------------------------------------------
   //##ModelId=4091A7BF033C
   void dumpCalDacTable();

   // load Cal data from NVRAM 
   // a.The Cal data needs to be preloaded to NVRAM when the calibration is done. 
   // b.Load software calibration data to the CPU memory.
   // c.Read the hardware Cal data from NVRAM and then write them to the Calibration
   //   DAC table in the memory.
   // d.Dump the calibration DAC table to the hardware Cal DACs. It will take 
   //   roughly 100us to execute.
   //##ModelId=4035690E00DC
   void loadCalData();


   void setCalCtrl( dps16::CalCtrlFunc ctrlFunc);

   // load the Cal data from EPROM to CPU memory for software Cal
   //##ModelId=4091A7BF036E
   Dps16Cal::Dps16CalStatus loadCalDataFromEPROM();
   
   // write the Cal data to the Cal Table and dump to the Cal DAC
   //##ModelId=4091A7BF038C
   void loadHardwareCalDAC();
   
   // wait for sequencer not busy
   //##ModelId=4011976102F1
   void waitForSequencer();

   void issueRunSeqCmd (  );

   void setSeqWritePointer ( int address );

   void setSeqReadPointer ( int address,
			    unsigned int dpsCmdToSeqMemFlag = 0x0,
			    unsigned int dpsSeqOperandModifier = 0x0 );

   void setSeqInstructionPointer ( int instructionNumber,
				   unsigned int dpsCmdToSeqMemFlag = 0x0,
				   unsigned int dpsSeqOperandModifier = 0x0 );

   void startOfLoadSeqCommand ( int cmdHandle )
       ;

   void endOfLoadSeqCommand ( int cmdHandle,
			      int numberOfCommands )
       ;

   void execSeqCommand ( int cmdHandle )
       ;

   // set ADC delay
   //##ModelId=4035690E0104
   void setADCDelay(double delay,
		    unsigned int dpsCmdToSeqMemFlag = 0x0,
		    unsigned int dpsSeqOperandModifier = 0x0 );

   // set ADC number of samples
   //##ModelId=4035690E0154
   void setADCNumOfSamples(unsigned int numOfSamples,
			   unsigned int dpsCmdToSeqMemFlag = 0x0,
			   unsigned int dpsSeqOperandModifier = 0x0 );

   // set ADC sample interval
   //##ModelId=4035690E019A
   void setADCSampleInterval(double sampleInterval,
			     unsigned int dpsCmdToSeqMemFlag = 0x0,
			     unsigned int dpsSeqOperandModifier = 0x0 );

   void getSeqCmdHandles ( std::map<int, int>& seqCmdMap );

   void getSeqCommandMem ( int cmdHandle,
			   std::vector<csc::UINT32>& addressVec,
			   std::vector<csc::UINT32>& opcodeVec,
			   std::vector<csc::UINT32>& argumentVec );

   void getSeqCommandMem ( int start, int end,
			   std::vector<csc::UINT32>& addressV,
			   std::vector<csc::UINT32>& opcodeVec,
			   std::vector<csc::UINT32>& argumentV);

   csc::SignalID  internalSigIdFor ( unsigned int channel ) {
       assert ( m_virtualChnlToInternalSigGroupIdMap.find ( channel )
		!= m_virtualChnlToInternalSigGroupIdMap.end ( ) );
       return m_virtualChnlToInternalSigGroupIdMap [ channel ];
   }

   void loadSysInitResource();

   //---------------------------------------------------------------------
   // Legacy sendMessage interface used exclusively by the DPS16.
   void sendMessage(int opcode, // HW operation opcode.
					int group,  // signal group number.
					const csc::UINT32 *operand, // Data for operation
					csc::UINT32 numData); // Num 32bit entries.

 private:
  
   inline csc::SignalID sysInitSigID ( ) { 
       return internalSigIdFor ( dps16::allChnlsVirtualChannel );
   }

   void buildInternalSignalMaps ( );

   void buildVirtualChnlToCtrlingChnlMap ( );

   void buildInternalSysGroupMap ( );

   void loadInternalSysGroup ( );

   void initializeSampleArray ( );

   void setDefaultCal ( );

   void setBitWeightAndOffsetOfAdc ( csc::teOnlineMode thOnLineMode );

   
   void readVForceCal ( const CSCDps16CalContainer& calContainer, int dpsNum );

   void readVMeasureCal ( const CSCDps16CalContainer& calContainer, int dpsNum );

   void readCurrentClampCal ( const CSCDps16CalContainer& calContainer, int dpsNum );

   void readCurrentMeasureCal ( const CSCDps16CalContainer& calContainer,
				 int dpsNum );

   void readCurrentMeasureCal ( const CSCDps16CalContainer& calContainer,
				int dpsNum, dps16::MeasSourceCal calRange,
				int numOfSegment);

   void getLogicalChannelsForInternalSigGroupId ( const VectorOfChannels&     virtualChnlsVector,
						  std::vector<csc::SignalID>& signalIDs);

   const VectorOfChannels& getLogicalChannelsFromSigIdGroup( csc::SignalID sigID );

   const VectorOfChannels& getLogicalChannelsFromSigIdGroup( csc::SignalID     sigID,
							     VectorOfChannels& logicalChans );

   void clearSigIdToChannelsMap (  );

   //##ModelId=417037A90046
   void getPhyChanOfSigIdGroup( csc::SignalID     sigID, 
				VectorOfChannels& phyChans );

   void getControllingChnlsAndSigIdsOfSigIDGroup( csc::SignalID sigID, 
						  VectorOfChannels& ctrlingChnls,
						  std::vector<csc::SignalID>& signalIDs );


   void applayCalibration(int dpsNum, double &value);

   dps16::MeasSourceCal toMeasCalIindex ( dps16::MeasSource measureSource,
					  dps16::IRangeHexCode iRange );

   void cleanConfiguration ( csc::UINT32& config,
			     int startChannel,
			     int endChannel,
			     unsigned int mask,
			     int shit );

   void cleanConfiguration ( csc::UINT32& config );

   void displayOnChannels ( );
   
   double scaleRawAdcValue ( int dpsNum, double rawData ,
			     int numberOfSamples );

   const static int NUMBER_OF_MEM_LOC_PER_INSTRUCTION = 4;
   int offsetOfSeqInst ( int instructionNumber ) { 
       return instructionNumber * NUMBER_OF_MEM_LOC_PER_INSTRUCTION;
   }
  
   int addressOfSeqInst ( int instructionNumber ) { 
       int instructionOffset = offsetOfSeqInst ( instructionNumber );
       return dps16::dpsWRStaticMemCmdSeqMem 
	   + (instructionOffset * dps16::dpsMemAddrInc);
   }

   int nextSeqMemAdrs ( int address ) {
	// there are tow mem locations per data thus the 2 *
       return address + (2 * dps16::dpsMemAddrInc);
   }

 private:
   // The number of sample for each ADC timing parameter setup
    //##ModelId=3FDE0D470135
   csc::UINT32 m_numOfSampleArray[dps16::numOfADCParamSetup];
   
   // The sample interval for each ADC timing parameter setup
   //##ModelId=407758230100
   double m_sampleIntervalArray[dps16::numOfADCParamSetup];
   
   // The ADC delay for each ADC timing parameter setup
   //##ModelId=40775823013C
   double m_ADCDelayArray[dps16::numOfADCParamSetup];

   dps16::MeasSource m_measureSource[ dps16::numPhysicalDPS ];

   dps16::IRangeHexCode m_iRange [  dps16::numPhysicalDPS ];

   dps16::IRangeHexCode m_iddqIRange [  dps16::numPhysicalDPS ];
   
   bool m_ImeasureIsIddq;
   
   // The current range for each DPS elements
   //##ModelId=40E064900069
   dps16::MeasSourceCal m_iRangeMode[dps16::numPhysicalDPS];

   // The template ID applied when doing the measurement
   //##ModelId=401197610266
   csc::UINT32 m_templateID;
   csc::UINT32 m_BIMajorRev;
   
   //##ModelId=411BF25D02E1
   double m_ADCgain[dps16::numPhysicalDPS][dps16::MeasSrcCalEnd+1][dps16::maxSegment ];
   double m_ADCOffset[dps16::numPhysicalDPS][dps16::MeasSrcCalEnd+1][dps16::maxSegment ];
   double m_ADCBoundary[dps16::numPhysicalDPS][dps16::MeasSrcCalEnd+1][dps16::maxSegment ];
   

   //##ModelId=411BF25D036D
   //##ModelId=417037A803D1
   csc::UINT08 m_VForceCalDacGain[dps16::numPhysicalDPS];
   //##ModelId=417037A90008
   csc::UINT08 m_VForceCalDacOffset[dps16::numPhysicalDPS];

   double m_IClampDacGain[dps16::numPhysicalDPS];

   csc::UINT08 m_IClampDacOffset[dps16::numPhysicalDPS];

   //double m_VForceDacGain[dps16::numPhysicalDPS];

   //double m_VForceDacOffset[dps16::numPhysicalDPS];

   //##ModelId=417037A90028
   CSCRM_ResMapInterface *m_pRsMap;
 
   int  m_startOfFreeSeqInstruction;
   
   csc::UINT32 m_dpsConnectState;

   std::map<int /*cmdHandle*/, int /*cmdInstOffset*/> m_seqCommandMap;

   std::map<csc::SignalID, VectorOfChannels*> m_SigIdToChannelsMap;

   // Maps a virtual channel to its controlling dps number
   static std::map<csc::Channel,csc::Channel> m_virtualChnlToControlingChnlMap;

   // Maps a virtual channel to its internally system built Signal id.
   static std::map<csc::Channel,csc::SignalID> m_virtualChnlToInternalSigGroupIdMap;

   // Maps a signal id to a vector that holds the virtual channles that 
   // are associated with that signal id.
   static std::map<csc::SignalID, VectorOfChannels*> m_InternalSigGroupIdToVirtualChnlsMap;

   csc::UINT32 m_qualifiedSites[ dps16::QUALIFIED_SITES_MASK_TABLE_SIZE ];

   // The bit weight to calculate ADC raw data to be double
    //##ModelId=3FDE0D47026A
   static std::map<dps16::MeasSource,double> m_bitWeight;
    
    // The bit offset to calculate ADC raw data to be double
    //##ModelId=3FDE0D470293
   static std::map<dps16::MeasSource,double> m_bitOffset;

   static const csc::teInstrumentType m_instrumentType = csc::keInstrumentType_DPS16;
};
#endif /* INCLUDE_SERVICES_DPS16CARDIMP_H_HEADER_INCLUDED_C0EA0C4C */
