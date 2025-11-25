#pragma once
//*******************************************************************
//
//	$Workfile: DIBUCardImp.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//
//-------------------------------------------------------------------

#if !defined( __DIBU_CARD_IMP_H__ )
#define __DIBU_CARD_IMP_H__ 


#include "CSCMessageDriverInterface.h"
#include "CSCRM_ServicesResMapInterface.h" 


#include "BPMSpiInterfaceImp.h"
#include "BPMI2cInterfaceImp.h"
#include "THMBInterfaceImp.h"


namespace CSC {
    namespace Services {
	namespace Dibu {

	    enum eBackPlaneTriggerLineType {
		eUnIntialized,
		eUnknown,
		eBusBackPlane,
		eStarBackPlane,
	    };

	    enum eDibuPowerSupply {
		DibuPowerSupplyP5V,
		DibuPowerSupplyN5V,
		DibuPowerSupplyR5V,
		DibuPowerSupplyP12V,
		DibuPowerSupplyF24V,
	    };

	    typedef std::vector<eDibuPowerSupply> DibuPowerSupplyVector;

	    class DIBUCardImp: public CSCCardImpBase
		{

		private:

		    DIBUCardImp();

		public:

		    DIBUCardImp ( LTXC::Core::InstrumentInfo const * instInfo,
				  csc::UINT32 slot,
				  std::string resName );


		    ~DIBUCardImp();

		    static bool bpTriggerLinesAreStar ( );


		    static bool isBpmInterfaceSpi ( );

		    static bool isThmbPresent ( );


		    // Board initialization 
		    void init ( );

		    void initBPM ( );

		    void sot ( );

		    void eot ( );

		    void loadInit ( );

		    void unload ( );

		    void hardwareReset ( );


		    unsigned int getBiVersion ( );

		    void turnTristateContrlOff ( );


		    eBpmType getBpmType ( );

		    CSC::Services::BPMInterface* getBpmInterface ( );

		    void enableCbits( );

		    void disableCbits( );

		    void enableScopeTestPoints ( );


		    CSC::Services::BPMSpiInterfaceImp* getSpiInterfaceImp ( );


		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    void
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  std::string&  string that holds the id for the prom
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    void setIDPromStr ( const std::string&  promId );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  std::string&  string that will get the id for the prom
		    // 
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    void getIDPromStr ( std::string&  promId );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    void
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool isBpmAccessable ( unsigned int module );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    void
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool setBpmInstrumentFailMask ( unsigned int module,
						    unsigned int slot,
						    bool         instrumentMaskStateOn );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    void
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool setBpmInstrumentFailMask ( unsigned int                     module,
						    const std::vector<unsigned int>& moduleSlot,
						    bool                             instrumentFailGroup );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    void
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool getBpmInstrumentFailMask ( unsigned int module,
						    unsigned int slot,
						    bool&        instrumentMaskStateOn );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    void
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool setBpmInstrumentFailGroup ( unsigned int module,
						     unsigned int slot, 
						     unsigned int groupNumber );


		    bool setInterModuleTriggerMask ( unsigned int module,
						     bool         allowInterModuleTrigger );


		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    void
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool setBpmInstrumentFailGroup ( unsigned int                     module,
						     const std::vector<unsigned int>& moduleSlot,
						     unsigned int                     groupNumber );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    void
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool getBpmInstrumentFailGroup ( unsigned int  module,
						     unsigned int  slot, 
						     unsigned int& groupNumber );



		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    // 
		    // ARGUMENTS
		    // 
		    //     
		    //    
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool getBpmVersionInfo (  unsigned int  module,
					      unsigned int& versionInfo );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    // 
		    // ARGUMENTS
		    // 
		    //     
		    //    
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    bool setBpmGlobalFailTestMask ( unsigned int module,
						    bool         failTestMask );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    //    
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    CSC::DMD::CSCDIBStatus getDIBStatus (  );

		    void armDibu( int blockNumber, int triggerNumber );

		    int getDibuArmTriggerNumber( int blockNumber );

		    bool getDibuArmState( int blockNumber );

		    void disarmDibu( int blockNumber );

		    void disConnectDibuTrigger( );

		    void connectDibuTrigger( int triggerNumber );

		    void sendDibuTrigger( int triggerNumber );


		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    // 
		    // ARGUMENTS
		    // 
		    //    
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    void setCBits ( unsigned long long value,
				    unsigned int       startBit,
				    unsigned int       numberOfBits );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    // 
		    // ARGUMENTS
		    // 
		    //    
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    void setCBits ( unsigned long long mask,
				    unsigned long long cBitValue );

		    unsigned long long getCBits ( );

		    unsigned long long getCBits ( unsigned int       startBit,
						  unsigned int       numberOfBits );

		    unsigned long long readCBits ( );
		    //    
		    // DESCRIPTIONS:
		    //  Gpio bus access
		    //
		    // -------------------------------------------------------------------
            void setGpioDirection (unsigned mask);
            unsigned readGpio (void);
		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    void connectCalBusRly ( ) 
			;

		    void disconnectCalBusRly ( ) 
			;

		    CSC::DMD::CSCConnectStatus getCalBusRlyConnectStatus ( )
			;

		    // -------------------------------------------------------------------
		    // NAME closeBackPlanePwrRly
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    //     none
		    //    
		    // 
		    // ARGUMENTS
		    //    none
		    // 
		    // DESCRIPTIONS:
		    //  Closes the back plane power relay which will apply power to the 
		    //  back plane.
		    // -------------------------------------------------------------------
		    void closeBackPlanePwrRly (  );

		    void openBackPlanePwrRly (  );

		    // -------------------------------------------------------------------
		    // NAME turnOnSupply 
		    // 
		    //     
		    // 
		    // RETURN VALUE
		    //     none
		    //    
		    // 
		    // ARGUMENTS 
		    //      DibuPowerSupplyVector a vector of power supplies that are 
		    //                            to be turned on
		    //     CSCSupplyMode supplyMode a flag to endicate if the supply is 
		    //                            to be turned off at eot automatically 
		    // 
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    void turnOnSupply ( const DibuPowerSupplyVector& powerSupplies, 
					CSC::DMD::CSCSupplyMode      supplyMode );

		    void turnOnSupply ( eDibuPowerSupply        ePowerSupply,
					CSC::DMD::CSCSupplyMode supplyMode );

		    void turnOffSupply ( const DibuPowerSupplyVector& powerSupplies) ;

		    void turnOffSupply ( eDibuPowerSupply ePowerSupply ) ;

		    CSC::DMD::CSCSupplyStatus getSupplyStatus ( const DibuPowerSupplyVector& ) ;

		    // -------------------------------------------------------------------
		    //
		    // NAME setForceUtilPowerSupplyEnable
		    // 
		    //     
		    // RETURN VALUE
		    //    void
		    //
		    // ARGUMENTS none
		    // 
		    // 
		    // DESCRIPTIONS:
		    //
		    //     This routine sets the force util power supply enable bit.
		    //     The utility power supplies will normally turn on only if the 
		    //     load board is present. Setting ForceUtilPowerSupplyEnable will
		    //     allow the power supplies to be turned on even if the load board
		    //     is not present.
		    //
		    // -------------------------------------------------------------------
		    void setForceUtilPowerSupplyEnable ( );

		    void clearForceUtilPowerSupplyEnable ( );
		    
		    void getTheNonSerialEventNumbers ( std::vector<unsigned int>& eventsVector );

		    int maxTriggerNumber ( );

 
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

		    void readReg( csc::UINT32  address,
				  csc::UINT32& data,
				  double       time = 0);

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
		    void writeReg( csc::UINT32 address,
				   csc::UINT32 data,
				   double time = -1);

		    //-------------------------------------------------------------------
		    //
		    // routeEvents routes event lines to event resources on a particular board.
		    //
		    // [in]  const set<const CSCEvent, csc::RouteID, CSCEvent>&  mapEvents - map events to their route IDs
		    // [in]  const set<UINT32>&  setEventLines - set of available event lines
		    //
		    // [out] multimap<UINT32, const CSCEvent*>&   mapConnections - map event lines to events
		    //        after routing
		    //
		    // return void  
		    //-------------------------------------------------------------------
		    //
		    virtual void routeEvents(const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
					     const std::set<csc::UINT32>& setEventLines, 
					     std::multimap<csc::UINT32, const CSCEvent*>& mapConnections);

		    //-------------------------------------------------------------------
		    //
		    // clearRoutes routes clears all allocated event routing resources on the board.
		    //
		    // return void  
		    //-------------------------------------------------------------------
		    //
		    virtual void clearRoutes();

		    // SPI control
		    void setSPITransferLength(csc::Channel channel, const unsigned int length);

		    unsigned int getSPITransferLength(csc::Channel channel);

		    void setSPIClockRate(csc::Channel channel, const double frequency, const unsigned int divider);

		    unsigned int getSPIClockRate(csc::Channel channel);

		    void setSPITransferOrder(csc::Channel channel, const CSC::DMD::CSCSPITransferOrder transferOrder);

		    CSC::DMD::CSCSPITransferOrder getSPITransferOrder(csc::Channel channel);

		    void writeSPI(csc::Channel channel, const unsigned int data);

		    unsigned int readSPI(csc::Channel channel);

		    void enableSPI(csc::Channel channel, bool enable);

		    bool isSPIEnabled(csc::Channel channel);

		    void setSPITimeout(csc::Channel channel, const double timeout);

		    double getSPITimeout(csc::Channel channel);


		private:

		    template< typename T >
			void copyBits ( T& dest, T src, T mask ) {
			dest = ( dest & ~mask ) | ( src & mask );
		    }

		    void createSpiInterface ( LTXC::Core::InstrumentInfo const * instInfo,
					      unsigned int      mod,
					      unsigned int      slot);

		    void createI2cInterface ( LTXC::Core::InstrumentInfo const * instInfo,
					      unsigned int      mod,
					      unsigned int      slot);

		    static void setBackPlaneTriggerLinesType ( );

		    void initCommon ( );

		    void sotEotCommon ( );

		    bool isPowerSupplyAutoOff ( eDibuPowerSupply powerSupply );

		    bool writeBpmReg ( unsigned int  module, 
				       unsigned int  adrs,
				       unsigned int  data );

		    bool readBpmReg ( unsigned int   module, 
				      unsigned int   adrs,
				      unsigned int& data );

		    bool waitForI2cEndOfDataTransfer ( unsigned int I2cCSRAdrs, 
						       csc::UINT32& csr );

		    bool I2cTransferInProgress ( unsigned int I2cCSRAdrs,
						 csc::UINT32& csr );

		    bool enableI2cCore ( unsigned int I2cCtrlAdrs );

		    bool disableI2cCore ( unsigned int I2cCtrlAdrs );

		    unsigned int armBlockAdrs ( int armBlockNumber ) ;

		private:

		    CSCMessageDriverInterface                            *m_MsgDrv;

		    CSCRM_ResMapInterface                                *m_pRsMap;

		    CSC::Services::BPMInterface                          *m_BpmInterface;

		    CSC::Services::THMB::THMBInterfaceImp                *m_thmbinterface;

		    std::map<eDibuPowerSupply, CSC::DMD::CSCSupplyMode>   m_powerSupplyMode;

		    unsigned int                                          m_DibuMaxTriggerNumber;

		    unsigned int                                          m_bkplTrigTristateStateCtrl;

		    // is the back plane mezzanine accesable through this dibu
		    bool                                                  m_bpmAccessAble;

		    static csc::UINT32                                    s_cbitsAddress[ NUM_OF_CBIT_REGS ];

		    static eBackPlaneTriggerLineType                      s_backPlaneTriggerLineType;
		    
		    //  SPI frequency
		    double m_spiFreq;

		    //  SPI transfer length
		    unsigned int m_spiXFerLen;

		    //  SPI operation timeout
		    double m_spiTimeout;		    
		};

	} // namespace Dibu
    } // namespace Services
} // namespace CSC

#endif // __DIBU_CARD_IMP_H__ 
