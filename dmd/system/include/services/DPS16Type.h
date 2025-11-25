#pragma once
//******************************************************************o
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPS16Type.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: July 16, 2003
//
// Author: Karen Shi
//
// Description: This class is to represent DPS16 type instrument.
//             
// History:
//
// 07/16/03 KS: Created.
// 10/30/03 RT: Design all DPS functions
//
//-------------------------------------------------------------------
#ifndef __DPS16TYPE_H__
#define __DPS16TYPE_H__


#include "DPS16TypeHelper.h"

// This class is to support DPS16 instrument type. It is the child of
// CInstrumentType base class. It provides the access to DPS16 type boards
// to users. Board specific parameters will be checked at this class. On 
// this level, it searches for board list to operate from resource map
// associated with the qualified sites and given system signal ID. 
//##ModelId=3F15BAED02B0
class CSCDPS16Type : public CSCInstrumentType
{

 private:
   
    // Private constructor
    //##ModelId=3F15BAEF0172
    CSCDPS16Type();

 public:
    // Constructor, it is instantiated by CSCInsturmentManager 
    // The parameter is to pass in the resource map object in order to
    // easily access resource map information in this class
    //##ModelId=3F28460E0248
    CSCDPS16Type( CSCRM_ResMapInterface* pRsMap );

    // Desctructor, clean up any memory allocated by this class
    //##ModelId=3F15BAEF017D
    ~CSCDPS16Type();

    
    // This function will be called at the system init, when dmd_exe 
    // being brought up. It loops thru individual DPS16CardImpl::init()
    // routine to do the board initialization
    //##ModelId=3FA0519E03AC
    void initInstruments();

    // The function will be called at the load time init. It loops
    // thru all the available DPS16 boards 
    //##ModelId=4035690E02F9
    void loadInit() ;

    // The function will be called at the start of test (SOT). It loops
    // thru individual DPS16CardImpl::sot() routine
    //##ModelId=3FA93D810089
    void sot();

    // The function will be called at the end of test (EOT). It loops
    // thru individual DPS16CardImpl::eot() routine
    //##ModelId=3F15BAEF017C
    void eot();

    // -------------------------------------------------------------------
    // NAME
    // 
    //     enrollDriver
    // 
    // RETURN VALUE
    // 
    //    bool 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot     slot number
    //     IN Core::InstrumentInfo - pointer to the TesterBus instrumentinfo.
    // 
    // DESCRIPTIONS:
    //  
    //       This method instantiates the CSCDPS16CardImpl class and does
    //       the enrollment of device driver for each CSCDPS16CardImp class.
    //       One board associates with one device driver. It can be invoked
    //       by CSCInstrumentManager at the load time and system init time.
    // -------------------------------------------------------------------
    //##ModelId=3FAC389F009E
    bool enrollDriver(csc::UINT32 slotNum,
			LTXC::Core::InstrumentInfo const * instInfo);
    
    // -------------------------------------------------------------------
    // NAME
    //
    //      generateTables
    //
    // RETURN VALUE
    // 
    //    bool 
    // 
    // ARGUMENTS
    // 
    //    IN  csc::UINT32       sigGroupCount - number of signal group
    //    IN  csc::UINT32       siteCount - number of site
    //    IN  csc::UINT32       channelCount - number of channel
    //    IN  CSCRM_SigSiteMapImpl *pSigSiteMapImpl - the object pointer 
    //                          which generates the SigMap and SiteMap
    // 
    // DESCRIPTIONS:
    //  
    //       This method generates the signal map table and site map table.
    //       It is invoked at load time by CSCRM_ServicesResMapInterfaceImpl.
    // -------------------------------------------------------------------
    //##ModelId=3F28460E0254
    virtual bool generateTables(csc::UINT32 sigGroupCount,
                                csc::UINT32 siteCount, 
                                csc::UINT32 channelCount,
                                CSCRM_SigSiteMap* pSigSiteMap);

    // -------------------------------------------------------------------
    // NAME
    //
    //      setTableInfo
    //
    // RETURN VALUE
    // 
    //    bool 
    // 
    // ARGUMENTS
    // 
    //    IN  csc::SignalID     sigGroupID
    //    IN  csc::Site         site
    //    IN  csc::Channel      channel
    //    IN  CSCRM_SigSiteMapImpl *pSigSiteMapImpl - the object pointer 
    //                          which holds the SigMap and SiteMap
    // 
    // DESCRIPTIONS:
    //  
    //       This method setup the bit map for signal map and site map table.
    //       It is invoked at load time by CSCRM_ServicesResMapInterfaceImpl.
    // -------------------------------------------------------------------
    //##ModelId=3F28460E0261
    virtual bool setTableInfo( csc::SignalID sigGroupID,
                               csc::Site site,
                               csc::Channel channel,
                               CSCRM_SigSiteMap* pSigSiteMap,
                               bool bGroup, 
                               CSC::DMD::CSCSignalType sigType);

    //##ModelId=411BF25F0009
    virtual bool chooseMaster();


    // -------------------------------------------------------------------
    // NAME
    // 
    //      isIddAvailable
    // 
    // RETURN VALUE
    // 
    //      bool 
    // 
    // ARGUMENTS
    // 
    //      N/A
    // 
    // DESCRIPTIONS:
    //  
    //       This method return true for DPPS16 Instrument Type
    //
    // -------------------------------------------------------------------
    //##ModelId=3FAC389F03B5
    virtual bool isIddAvailable();

    // -------------------------------------------------------------------
    // NAME
    // 
    //      getBrdList
    // 
    // RETURN VALUE
    // 
    //      bool 
    // 
    // ARGUMENTS
    // 
    //      N/A
    // 
    // DESCRIPTIONS:
    //  
    //      This method return the pointer list of DPS16 boards
    //      The brdList is the slot information
    //
    // -------------------------------------------------------------------
    //##ModelId=3FB2C4ED0127
    virtual void getBrdList(std::vector<csc::UINT32> &brdLst ) ;

    CSCDPS16CardImp* getDps16CardImp(csc::SignalID sigID )
	;


    //=====================================================================
    // Below are DPS16 general function support
    // The functions provided here are using Messaging method to communicate
    // to the DPS16 boards. 
    //=====================================================================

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
    //    IN  UINT32            slot
    //    IN  UINT32            configuration - the 30 bit information
    //                          that indicates which dps channel is activated
    //                          if the corresponding bit is true
    // 
    // DESCRIPTIONS:
    //  
    //       This method sets the individual DPS16 board configuration
    //       by given the slot.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------
    //##ModelId=3FAC38A00063
    virtual void setConfiguration(csc::UINT32 slot, csc::UINT32 configuration);

    // -------------------------------------------------------------------
    // NAME
    //
    //      loadResource
    //
    // RETURN VALUE
    // 
    //    bool 
    // 
    // ARGUMENTS
    // 
    //    IN  UINT32            slot
    //    IN  CSCRM_SigSiteMap  *pSigSiteMap - the object pointer which holds
    //        SigMap and SiteMap
    // 
    // DESCRIPTIONS:
    //  
    //       This method loads the Signal Map and Site Map information 
    //       to hardware. It is invoked at load time by CSCInstrumentManager.
    //       It is to load one DPS16 board at a time by given the slot.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------
    //##ModelId=3F21BDF20310
    bool loadResource(csc::UINT32 slot, CSCRM_SigSiteMap *pSigSiteMap);


    bool updateHWPinGrp(csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap *pSigSiteMap);
    // -------------------------------------------------------------------
    // NAME
    // 
    //      setSigGrpTable
    // 
    // RETURN VALUE
    // 
    //      void 
    // 
    // ARGUMENTS
    // 
    //    IN  UINT32            slot
    //    IN  unsigned ing      numOfSig - number of signal groups
    //    IN  UINT32            *data - a pointer to an array where each entry
    //                          specifies the corresponding DPS channels from
    //                          bit 0 to 29. The LSB associates with DPS 0.
    // 
    // DESCRIPTIONS:
    //  
    //       This method loads the signal group table to the memory by 
    //       given the slot
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------
    //##ModelId=3FBD6FA7003F
    virtual void setSigGrpTable(csc::UINT32 slot, 
				unsigned int numOfSignals,
				csc::UINT32 *data);

    // -------------------------------------------------------------------
    // NAME
    // 
    //      setSiteTable
    // 
    // RETURN VALUE
    // 
    //      void 
    // 
    // ARGUMENTS
    // 
    //    IN  UINT32            slot
    //    IN  unsigned ing      numOfSite - number of sites
    //    IN  UINT32            *data - a pointer to an array where each entry
    //                          specifies the corresponding DPS channels from
    //                          bit 0 to 29. The LSB associates with DPS 0.
    // 
    // DESCRIPTIONS:
    //  
    //       This method loads the site table to the memory by 
    //       given the slot
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------
    //##ModelId=3FBD6FA7023E
    virtual void setSiteTable(csc::UINT32 slot, 
			      unsigned int numOfSites,
			      csc::UINT32 *data);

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
    //    IN int           &siteCount  -  number of site are going to set
    //    IN csc::UINT32   *qualifiedSiteBits - qualified site bits
    // 
    // 
    // DESCRIPTIONS:
    //  
    //       This method talks to each DPS16 board to set the qualify site
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A0038E
    virtual bool setQualifySite(int siteCount,  csc::UINT32 *qualifiedSiteBits);
    virtual bool updateQualifySite(int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits);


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
    //##ModelId=3FAC38A101E1
    virtual void turnOn(csc::SignalID sigID );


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
    //##ModelId=3FAC38A10368
    virtual void turnOff(csc::SignalID sigID );

    // -------------------------------------------------------------------
    // NAME
    // 
    //     connectToOutPut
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
    //     This method connects the output of the dps associated with sigID
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    void connectOutPut ( csc::SignalID sigID );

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
    //     This method disconnects the output of the dps associated with sigID
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    void disConnectOutPut (csc::SignalID sigID );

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
    //     setVForce
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN csc::SignalID signalID  -  the signal ID
    //     IN double        vRange - is fixed 6.0, not used for DPS16  
    //                               but required for consistency with
    //                               other instrument type
    //     IN double        vForce - the voltage
    // 
    // DESCRIPTIONS:
    //  
    //       This method sets up the force voltage by given the signal ID
    //       and the voltage value. 
    //       A maximum forcing voltage for DPS16 is 6v. The validation will be done
    //       here and exception will be thrown if the given voltage is higher
    //       than the maximum value. The measure voltage range could be 8V or
    //       4V could be determined and automatic selected by the given voltage
    //       value. 
    //       ************************
    //       The default hardware slew rate is 1V/100us. if forceing 2V, the 
    //       settling time is approx 200us (voltage/slew rate) + 500us = 700us
    //       after delay 700us, then start to check the over current status, if
    //       up to 10ms still not stablize, it is failed and the exception will
    //       be thrown. 
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A20106
    virtual void setVForce(csc::SignalID sigID, double vRange, double vForce )
			   ;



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
    //     IN double        IRange - the measure current range
    // 
    // DESCRIPTIONS:
    //  
    //       This method sets up the measure current range by given the
    //       signal ID and the range value .
    //       The valid current range table will be build up for Single DPS
    //       , Dual DPS, Quad DPS and Octal DPS mode, each mode has itsown
    //       valid current range. If the given range is not a valid one,
    //       it would automatic pick one which is closest and higher than it.  
    //       The validation will be done here and exception will be thrown
    //       if the given current range is higher than the maximum.
    //       The valid range:
    //       Single DPS mode - 2A, 200mA, 20mA, 200uA
    //       Dual DPS mode - 4A, 400mA, 20mA, 200uA
    //       Quad DPS mode - 8A, 800mA, 20mA, 200uA
    //       Octal DPS mode - 16A, 1.6A, 20mA, 200uA
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A20373
    virtual void setIRange(csc::SignalID sigID, double IRange )
	;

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
    //     IN double        IRange - the measure current range
    // 
    // DESCRIPTIONS:
    //  
    //       This method sets up the measure current range for iddq given the
    //       signal ID and the range value .
    //       The valid current range table will be build up for Single DPS
    //       , Dual DPS, Quad DPS and Octal DPS mode, each mode has itsown
    //       valid current range. If the given range is not a valid one,
    //       it would automatic pick one which is closest and higher than it.  
    //       The validation will be done here and exception will be thrown
    //       if the given current range is higher than the maximum.
    //       The valid range:
    //       Single DPS mode - 2A, 200mA, 20mA, 200uA
    //       Dual DPS mode - 4A, 400mA, 20mA, 200uA
    //       Quad DPS mode - 8A, 800mA, 20mA, 200uA
    //       Octal DPS mode - 16A, 1.6A, 20mA, 200uA
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    virtual void setIddqIRange(csc::SignalID sigID, double IRange ) ;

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
    //     IN double        range - not used for DPS16, but required
    //                              for consistency with other instrument
    //                              type
    //     IN double        ILimit - the current limit
    // 
    // DESCRIPTIONS:
    //  
    //       This method sets up the current limit by given the signal ID
    //       and the current limit.
    //       A maximum current limit table will be build up for Single DPS
    //       , Dual DPS, Quad DPS and Octal DPS mode, each mode has itsown
    //       maximum current limit. The validation will be done here and 
    //       exception will be thrown if the given current limit is higher
    //       than the maximum value.
    //       The maximum current limit from hardware (not acurate yet) 
    //       Single DPS mode - 2.0A
    //       Dual DPS mode - 4.0A
    //       Quad DPS mode - 8.0A
    //       Octal DPS mode - 16.0A
    //       DPS16 only has one current limit range and is auto selected
    //       based on the DPS mode
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A301F8
    virtual void setIClamp(csc::SignalID sigID, double range, 
			   double ILimit ) ;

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
    //     IN double filter  - a time constant
    // 
    // DESCRIPTIONS:
    //  
    //       This method selects measure filter by given the signal ID
    //       and the filter time constant. If time is less then and equal
    //       to 0, short the filter, if the time is greater than 0 and 
    //       less than 15us, use the fast filter (15us), if the time is
    //       greater than 15us and less than 80us, use the medium filter
    //        (80us), otherwise use the 270us filter.
    //
    //       DPS16 has 4 different filters
    //       Short the filter - 0us
    //       Fast filter - 15us
    //       Medium filter -  80us
    //       Slow filter - 270us 
    //       
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A4009B
    virtual void setMeasFilter(csc::SignalID sigID, double filter);

    // -------------------------------------------------------------------
    // NAME
    // 
    //     setSlewRate
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN csc::SignalID signalID  -  the signal ID
    //     IN double slew rate        - the desired slew rate
    // 
    // DESCRIPTIONS:
    //  
    //     This method is used to set the slew rate for the given signal ID.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    virtual void setSlewRate(csc::SignalID sigID, int slewRate)
	;
    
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
    //##ModelId=3FAC38A4033A
    virtual void setMeasSource(csc::SignalID sigID, dps16::MeasSource source );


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
    //##ModelId=3FAC38A501E7
    virtual void setMeasParam(csc::SignalID,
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
    //##ModelId=3FAC38A600A8
    virtual void startADCConversion(csc::Slot, csc::UINT32 ADCCtrl);

    void setADCConversionCmd ( csc::SignalID sigID, int loc,
			       int  ADCCtrl );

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
    // DESCRIPTIONS:
    //  
    //       This method loads the iddq measure command to the sequencer
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    virtual void setIddqMeasureCmd(csc::SignalID sigID, int  loc ) ;

                                                            
    // -------------------------------------------------------------------
    // NAME
    // 
    //     startMeas
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN csc::SignalID signalID  -  the signal ID
    //     IN csc::UINT32 location  -  the location from 0 to 15
    // 
    // DESCRIPTIONS:
    //  
    //       This method performs the ADC measurement
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FDE0D4903B8
    virtual void startMeas(csc::SignalID sigID, csc::UINT32 locationIndex);
   


    // -------------------------------------------------------------------
    // NAME
    // 
    //     getMeasData
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN csc::SignalID signalID  -  the signal ID, elemental signal ID
    //     IN csc::Site  siteNum -  the site number
    // 
    // DESCRIPTIONS:
    //  
    //       This method get the ADC measurement result by given the elemental
    //       signal ID and site number
    //
    // METHOD:
    //       Direct Access
    // -------------------------------------------------------------------  
    //##ModelId=4077582401FC
    virtual double getMeasData(csc::SignalID sigID, csc::Site siteNum);


    void getIRangeMode(csc::Slot slotNum, dps16::MeasSourceCal iRangeMode[dps16::numPhysicalDPS]);

    // -------------------------------------------------------------------
    // NAME
    // 
    //     getCurParamIndex
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN csc::SignalID signalID  -  the signal ID, elemental signal ID
    // 
    // DESCRIPTIONS:
    //  
    //       This method returns the parameter index from the first board by given
    //       the sigID. The parameter index is the current index that being selected
    //       by measure()
    //
    // METHOD:
    //       Direct Access
    // -------------------------------------------------------------------  
    //##ModelId=4077582500F9
    csc::UINT32 getCurParamIndex(csc::SignalID sigID);


    // -------------------------------------------------------------------
    // NAME
    // 
    //     checkOverCurrentSrcLatch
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
    //       This method send a request to check over current source 
    //       latch status. Only this one is needed to check, other
    //       flags or latches are ingored.
    //       The status can be read back by calling getOverCurrentSrcLatch()
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A6026B
    virtual void checkOverCurrentSrcLatch();

    // -------------------------------------------------------------------
    // NAME
    // 
    //     setTriggerSource 
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN UINT32 triggerSource - bit 0 to 2
    // 
    // DESCRIPTIONS:
    //  
    //       This method selects a source for triggers into the DPS
    //       command sequencer. The trigger source select is bit 0 to 2.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A60347
    virtual void setTriggerSource(csc::UINT32 triggerSource );

    // -------------------------------------------------------------------
    // NAME
    // 
    //     setArmSource 
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN UINT32 triggerSource - bit 0 to 2
    // 
    // DESCRIPTIONS:
    //  
    //       This method selects a source for triggers into the DPS
    //       command sequencer. The trigger source select is bit 0 to 2.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    virtual void setArmSource(csc::UINT32 armSource);

    virtual void enableArmedTriggering ( );

    virtual void disableArmedTriggering ( );

    virtual void waitForTrigger ( csc::SignalID sigID );

    virtual void sendTrigger ( csc::SignalID sigID );

    virtual void noOp ( csc::SignalID sigID );

    // -------------------------------------------------------------------
    // NAME
    // 
    //     setTriggerOutput
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN UINT32 triggerOutput - bit 0 to 2
    // 
    // DESCRIPTIONS:
    //  
    //       This method selects a output for triggers from the DPS
    //       command sequencer to the other instrument. 
    //       The trigger output select is bit 0 to 2.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A70136
    virtual void setTriggerOutput(csc::UINT32 triggerOutput);

    // -------------------------------------------------------------------
    // NAME
    // 
    //     wait
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN double time - with a resolution of 10us
    // 
    // DESCRIPTIONS:
    //  
    //       This method invokes a delay in Messaging. The resolution is
    //       10us. The maximum is 655.36 mS (16 bit filed)
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A7030C
    virtual void wait(double time );
   
    //=====================================================================
    // Below are DPS16 Calibration Control
    //=====================================================================
   
    // -------------------------------------------------------------------
    // NAME
    // 
    //     resetCalDac
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot -     slot number
    // 
    // DESCRIPTIONS:
    //  
    //       This method uses the Misc instruction to reset all Cal DACs
    //       The Misc Control Register bit 0 is to reset.
    //       The function needs to be called before loading Cal DACs
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A8010F
    virtual void resetCalDac(csc::UINT32 slot);
   
    // -------------------------------------------------------------------
    // NAME
    // 
    //     turnOnCalRelay
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot -     slot number
    // 
    // DESCRIPTIONS:
    //  
    //       This method uses the Misc instruction to turn on Cal relay.
    //       The Misc Control Register bit 2 is to connect to the back plane 
    //       Cal bus.
    //       The function needs to be called before doing the calibration.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A801EB
    virtual void turnOnCalRelay(csc::UINT32 slot);

    // -------------------------------------------------------------------
    // NAME
    // 
    //     turnOffCalRelay
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot -     slot number
    // 
    // DESCRIPTIONS:
    //  
    //       This method uses the Misc instruction to turn off Cal relay.
    //       The Misc Control Register bit 3 is to disconnect to the back plane 
    //       Cal bus.
    //       The function needs to be called before done with the calibration.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A802D2
    virtual void turnOffCalRelay(csc::UINT32 slot);

    // -------------------------------------------------------------------
    // NAME
    // 
    //     writeCalDacTable
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot -     slot number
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
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38A803B8
    virtual void writeCalDacTable(csc::UINT32 slot,
				  csc::UINT32 dpsNum,
				  dps16::CalDacType,
				  csc::UINT08 CalData);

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
    //     IN  UINT32 slot -     slot number
    // 
    // DESCRIPTIONS:
    //  
    //       This method is to load the Cal table from memory to the DACs.
    //       It uses the Misc instruction and set the Misc Control Register
    //       bit 4 to enable the dumping. The funciton should be called 
    //       after writeCalDacTable()
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38AA0003
    virtual void dumpCalDacTable(csc::UINT32 slot);


    // -------------------------------------------------------------------
    // NAME
    // 
    //     setCalCtrl
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot -     slot number
    //     IN csc::DPS16CalCtrl ctrlFunc -  Normal_DPS, Cal_Ref, Cal_Gnd, Cal_R1,
    //                           Cal_R2, Cal_R3, Cal_R4, HC_Bus, R1,
    //                           R2, R3, R4, Meter_Null
    // 
    // DESCRIPTIONS:
    //  
    //       This method uses the calibration control instrurction to select
    //       the calibration function.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38AA00F4
    virtual void setCalCtrl(csc::UINT32 slot, 
			    dps16::CalCtrlFunc ctrlFunc);
   
    // -------------------------------------------------------------------
    // NAME
    // 
    //     setHCCalBus
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot -     slot number
    //     IN UINT16 dpsBits - bit 0 is corresponding to DPS0, can be any
    //                         combinations
    // DESCRIPTIONS:
    //  
    //     This method is to connect any given DPS combination to the high
    //     current calibration load bus.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38AA0311
    virtual void setHCCalBus(csc::UINT32 slot,
			     csc::UINT16 dpsBits);
   
    // -------------------------------------------------------------------
    // NAME
    // 
    //     setLCCalBus
    // 
    // RETURN VALUE
    // 
    //     void 
    // 
    // ARGUMENTS
    // 
    //     IN  UINT32 slot -     slot number
    //     IN UINT16 dpsBits - bit 0 is corresponding to DPS0, can be any
    //                         combinations
    // DESCRIPTIONS:
    //  
    //     This method is to connect any given DPS combination to the low
    //     current calibration load bus.
    //
    // METHOD:
    //       Messaging
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38AB0163
    virtual void setLCCalBus(csc::UINT32 slot,
			     csc::UINT16 dpsBits);

    //=====================================================================
    // Below are DPS16 direct access read back support
    //=====================================================================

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
    //     IN  UINT32 slot  -   slot number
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
    //##ModelId=3FAC38AB039E
    virtual void readReg(csc::UINT32 slot,
			 csc::UINT32 address,
			 csc::UINT32 &data,
			 double time);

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
    //     IN  UINT32 slot  -   slot number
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
    //##ModelId=3FAC38AD02ED
    virtual void writeReg(csc::UINT32 slot,
			  csc::UINT32 address,
			  csc::UINT32 data,
			  double time);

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
    //
    //     IN  UINT32 slot  -   slot number
    //
    // DESCRIPTIONS:
    //  
    //     This method is used to reset the ADC to memory write pointer.
    //     It is only necessary if the mapping of ADC data to memory needs
    //     to be controlled as when data is to be read to the local bus.
    // 
    //
    // METHOD:
    //       Direct Access
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38AF0259
    virtual void resetADCPointer(csc::UINT32 slot);
   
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
    // -------------------------------------------------------------------  
    //##ModelId=3FAC38B00201
    virtual bool getQualifySite(int &siteCount,  csc::UINT32 *qualifiedSiteBits);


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
    //     IN  csc::SignalID   -   signal ID
    //     OUT double  -  vForce
    //
    // DESCRIPTIONS:
    //  
    //     This method is used to get voltage value by given the signal ID.
    //     It returns the value of first qualified site and the first channel
    //     in that signal ID
    //
    // METHOD:
    //       Direct Access
    // -------------------------------------------------------------------  
    //##ModelId=3FB58BD0014E
    void getVForce (csc::SignalID sigID, double &vForce)
	;
   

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
    //     IN  csc::SignalID   -   signal ID
    //     OUT double  -  iClamp
    //
    // DESCRIPTIONS:
    //  
    //     This method is used to get the current clamp value by given the signal ID.
    //     It returns the value of first qualified site and the first channel
    //     in that signal ID
    //
    // METHOD:
    //       Direct Access
    // -------------------------------------------------------------------  
    //##ModelId=3FB58BD10073
    void getIClamp (csc::SignalID sigID, double &iClamp)
	; 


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
    //     IN  csc::SignalID   -   signal ID
    //     OUT double  -  iRange
    //
    // DESCRIPTIONS:
    //  
    //     This method is used to get the current range value by given the signal ID.
    //     It returns the value of first qualified site and the first channel
    //     in that signal ID
    //
    // METHOD:
    //       Direct Access
    // -------------------------------------------------------------------  
    //##ModelId=3FB58BD10380
    void getIRange (csc::SignalID sigID, double &iRange); 

    void loadHardwareCalDAC(csc::UINT32 slot);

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
    //     IN  csc::SignalID   -   signal ID
    //     OUT csc::DPS16MeasSrc  - V_MEAS_8V, V_MEAS_4V, I_MEAS,
    //                               V_REF_8V, V_REF_4V, I_LOAD_OFFSET
    //
    // DESCRIPTIONS:
    //  
    //     This method is used to get the measure source by given the signal ID.
    //     It returns the value of first qualified site and the first channel
    //     in that signal ID
    //
    // METHOD:
    //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB58BD202AF
   void getMeasSource (csc::SignalID sigID, dps16::MeasSource &measSrc);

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
   //     IN  csc::SignalID   -   signal ID
   //     OUT double  - 0, 15us, 80 us, or 270us
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get the measure filter by given the signal ID.
   //     It returns the value of first qualified site and the first channel
   //     in that signal ID
   //     If the read back hex code is wrong, exception will be thrown
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB58BD301DE
   void getMeasFilter (csc::SignalID sigID, double &measFilter);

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
   //     IN  csc::SignalID   -   signal ID
   //     IN  csc::UINT32 - location index
   //     OUT double  - ADC delay
   //     OUT double  - ADC sample interval
   //     OUT csc::UINT32 - number of smaples 
   //
   // DESCRIPTIONS:
   //  
   //     This method is used to get the ADC measure parameters by given the
   //     signal ID and the location index.
   //     It returns the value of first board in that signal ID
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB58BD40118
   void getMeasParam (csc::SignalID sigID,
                      csc::UINT32 location,
                      double &delay,
                      double &sampleInterval,
                      csc::UINT32 &numOfSamples);
  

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
   //    IN  csc::UINT32   slot
   //    OUT std::vector<double>& data - ADC data
   //    OUT csc::UINT32   &templateID - the location index of ADC 
   //                      measurement timing information
   // 
   // 
   // DESCRIPTIONS:
   //  
   //       This method reads the ADC data from pci bus to access the
   //       ADC capture memroy by given the slot
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=3FB58E60000B
   void readADCDataViaRAM(csc::UINT32 slot, std::vector<double>& data);


   void waitForSequencer(csc::UINT32 slot);

   int loadSeqCommand ( csc::SignalID sigID,
			const dps16::SeqCommands& seqCmd );

   void getSeqCommandMem ( csc::SignalID sigID,
			   int cmdHandle,
			   std::vector<csc::UINT32>& addressVec,
			   std::vector<csc::UINT32>& opcodeVec,
			   std::vector<csc::UINT32>& argumentVec )
       ;


   void cmdOpcodeToNimonic ( const std::vector<csc::UINT32>& opcodeVec,
			     std::vector<std::string>& strOpcodeVec );

   void execSeqCommand ( csc::SignalID sigID, int cmdHandle )
       ;


   // -------------------------------------------------------------------
   // NAME
   // 
   //   getOverCurrentLatchStatus
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //     IN csc::SignalID signalID  -  the signal ID, elemental signal ID
   //     IN csc::Site  siteNum -  the site number
   // 
   // DESCRIPTIONS:
   //  
   //       This method returns the over current source latch status by given 
   //       the signal ID and site number. It returns true if latch happened.
   //
   // METHOD:
   //       Direct Access
   // -------------------------------------------------------------------  
   //##ModelId=4091A7C0013F
   virtual bool getOverCurrentLatchStatus(csc::SignalID sigID, csc::Site siteNum);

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
   //    IN  csc::UINT32   slot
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
   //##ModelId=3FB58E650243
   void getOverCurrentSrcLatchViaReg(csc::UINT32 slot,
                                     csc::UINT32 &data);


   // -------------------------------------------------------------------
   // NAME
   // 
   //   selectMeasMode
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //    IN  dps16::MeasSourceCal   mode
   // 
   // DESCRIPTIONS:
   //  
   //       This method is to select the measure mode which
   //       is used for ADC data read back and apply the
   //       corresponding calibration bit weight and offset
   //
   // -------------------------------------------------------------------  
   //##ModelId=3FDE0D4D0101
   void selectMeasMode(dps16::MeasSourceCal mode);

   //##ModelId=3FDE0D4D01B5
   static void getPhysicalChan(csc::Channel chanNum,
                                             std::vector<csc::Channel>& chanList);

   // The function is to return the master channel, i.e. the first physical
   // channel that shared by the given logical channel 
   //##ModelId=4035690E0353
   static csc::Channel getPhysicalMasterChan(csc::Channel chanNum);

   void setADCDelay(csc::SignalID sigID,
		    int locationIndex,
		    double delay )
       ;

   void setSeqInstructionPointer( csc::SignalID sigID,
				  int instructionNumber )
       ;

    void setADCNumOfSamples(csc::SignalID sigID,
			   int location,
                           int numOfSamples )
   ;

   void setADCSampleInterval(csc::SignalID sigID,
			     int location,
                             double sampleInterval )
       ;


   void setMeasMode (csc::SignalID sigID, CSC::DMD::CSCMeasMode mode) ;

   void getMeasMode (csc::SignalID sigID, CSC::DMD::CSCMeasMode &mode) ;
   
   void setMeasVRange (csc::SignalID sigID, double range);

   double getMeasVRange (csc::SignalID sigID);


   dps16::IRangeHexCode iRangeCode ( double currentRange,
				     const std::string& callerMsg )
				     ;

   //---------------------------------------------------------------------
   // Legacy sendMessage interface used exclusively by the DPS16.
   void sendMessage(int slot, // Board to talk to.
					int opcode, // HW operation opcode.
					int group,  // Signal group number.
					const csc::UINT32 *operand, // Data for operation.
					csc::UINT32 numData); // Num 32bit entries.

   void groupMessage( // Send message to all DPS16 instruments.
					 int opcode, // HW operation opcode.
					 int group,  // Signal group number.
					 const csc::UINT32 *operand, // Data for operation.
					 csc::UINT32 numData); // Num 32bit entries.

private:
   
   void init ( );

   int currentRangeIndex ( double current );

   // determine gang mode 
   //##ModelId=3FDE0D4D031D
   dps16::dpsGangMode DPSGangMode(csc::SignalID sigID);

   // set ADC delay
   //##ModelId=3FDE0D4E001C
   void setADCDelayBySlot(csc::Slot slot,
		    int location,
		    double delay )
       ;

   // set ADC number of samples
   //##ModelId=3FDE0D4E01FC
   void setADCNumOfSamplesBySlot(csc::Slot slot,
			   int locationIndex,
			   unsigned int numOfSamples )
       ;

   // set ADC sample interval
   //##ModelId=3FDE0D4E03DD
   void setADCSampleIntervalBySlot(csc::Slot slot,
			     int location,
                             double sampleInterval )
       ;
   
   // init gang mode for each channel
   //##ModelId=3FDE0D4F01E0
   void initGangModeTable();

   // Get the first channel and first borad index of the 
   // first qualified site by given the signalID
   //##ModelId=3FDE0D4F0244
   //bool getBrdChanBySigSite(csc::SignalID sigID,  
   //                         int &brdIndex,
   //                         csc::Channel &chanNum);


   // The function is to return the board list that associated with the
   // given signal ID
   //##ModelId=3FDE0D5003A4
   void getBrdListBySigID(csc::SignalID sigID,
                                        std::vector<csc::UINT32> &brdLst );

   void getBrdIndexListBySigId( csc::SignalID sigID, 
				std::vector<int>& brdIndexList );

   void initializeValidSeqCommands ( );

   void extractSequencerCmdModifiers ( const dps16::SeqCommands& seqCommands,
				      size_t& cmdIndex,
				      unsigned int& cmdMode );

   void loadOpCodeMap ( );
   

   void startLoadingSeqCmdMemory ( csc::SignalID sigID );

   void finishLoadingSeqCmdMemory ( csc::SignalID sigID,
				   int numberOfCommands );

   int loadTheSeqCmdMemory ( csc::SignalID sigID,
			     const dps16::SeqCommands& seqCommands );

   void intDefaultSeqCmdArguments ( std::map<std::string, double>& cmdArgMap );


public:
   //##ModelId=3F33F4890397
   static const csc::UINT32 m_iMaxTotalSlot = csc::KMAX_MODULE * csc::KMAX_SLOT;
   //##ModelId=3FBD6FA60252
   static const csc::teInstrumentType m_instrumentType = csc::keInstrumentType_DPS16;
   // The max number of channels for dps16
   //##ModelId=3FBD6FA6028E
   static const csc::UINT32 m_MaxChannel = dps16::numLogicalDPS;
   // The bit length for one word of Message
   //##ModelId=3FBD6FA602CA
   static const csc::UINT32 m_MsgWordBitLen = dps16::msgWordBitLen;

private:

    //##ModelId=4011976200CD
    // Move this to base class
    //CSCRM_ResMapInterface *m_pRsMap;

    //##ModelId=3F33F48903C9
    CSCDPS16CardImp *m_pDPS16CardImpArrayPtr[m_iMaxTotalSlot];
    
    //##ModelId=3F28460E020E
    std::vector<int> m_vecAllCardIndex;
    std::vector<int> m_vecEmptyCardIndex;

   //##ModelId=3FDE0D4801B8
    dps16::dpsGangMode m_gangModeTable[m_MaxChannel];

    int m_freeCmdHandle;

    // flag to indicate if a dps command should go to the sequencer
    // memory
    unsigned int m_dpsCmdToSeqMemFlag;

    // flag to indecate if the dps sequencer should
    // wait for trigger, send trigger and halt
    unsigned int m_dpsOperandModifier;

    typedef std::map<std::string, CSC::Services::Dps16::Dps16SeqCmd*> SeqCmdMap;
    SeqCmdMap  m_seqCmds;

	// Table of all DPS16 boards DMD Bus.  Used in groupMessage.
    std::vector<LTXC::Core::RegisterBus*> m_dpsBusTbl;

    ThreadTable threadedSiteUpdaters;
};


#endif // __DPS16TYPE_H__
