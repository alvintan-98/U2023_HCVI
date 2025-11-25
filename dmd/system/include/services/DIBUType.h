#pragma once
//*******************************************************************
//
//	$Workfile: DIBUType.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//
// 
// Description: This class represents DIBU type instrument.
//             
//-------------------------------------------------------------------
//

#if !defined( __DIBU_TYPE_H__ )
#define __DIBU_TYPE_H__



#include "DIBUCardImp.h"


// This class supports the DIBU instrument type. It is the child of
// CInstrumentType base class. It provides access to DIBU type boards
// to users. Board specific parameters will be checked at this class. On 
// this level it searches for board list to operate from resource map
// associated with the qualified sites and given system signal ID. 

namespace CSC {
    namespace Services {
	namespace Dibu {

	    class DIBUType : public CSCInstrumentType
		{

		    // this is a type that will be used to hold the resource types
		    // of the channels that we know off. Each channel has a type
		    // associated with it. The type of a channel is one of the ones
		    // given in CSC::DMD::CSCDIBUChannelType.
		    typedef std::map<csc::Channel, CSC::DMD::CSCDIBUChannelType>   ChannelToResTypeMap;

		    typedef std::vector<unsigned int>                  SlotVector;

		    // This type is used to hold all the DIBUCardimps the DIBUtype knows
		    // about. The key of the map is the absolute slot number of the dibu 
		    // instrument.
		    typedef std::map<unsigned int, DIBUCardImp *>      SlotDibuCardImpMap;

		    // This type is used to hold the signnal descriptors for each signal group.
		    // It is indexed by the signal number of the signal group.
		    // A signal descriptor is created the first time a signal group is uesd.
		    class SigIdDescriptor;
		    typedef std::map<csc::SignalID, SigIdDescriptor*>  SigIdDescriptorMap;
    

		    /* This is a helper class to DIBUType. For a given signal group
                     * it will hold all the channels associated with the group
                     * and the signal type of the group. The channels in the signal
                     * are conntained in maps. There is one map per dibu. The map
                     * is indexed by the absolute slot number of the dibu instrumnet.
		     */
		    class SigIdDescriptor {
		    public:
			SigIdDescriptor ( DIBUType* dibuType, csc::SignalID sigGroupID );

			~SigIdDescriptor ( );

			CSC::DMD::CSCDIBUChannelType resourceType ( ) { return m_resourceType; }


			// routine to get all the instruments that are 
			// associated with the signal group
			void getSlotVec(SlotVector &);

			// This routine returns the channels that are in a particular
			// instrument that are associated with the signal group.
			const VectorOfChannels &getChannelsInAnInstrument(unsigned int slot);

			// This routine is called once when the DIBUType is instantiated.
			// It creates the channels resource type map. The channels resource
			// type map contains the resourec type for each channel on a 
			// dibu instrument.
			static void createResourceTypeOfChannels ( );

			static CSC::DMD::CSCDIBUChannelType getResourceTypeOfChannel ( csc::Channel chnlNumber ) {
                            if ( chnlNumber == csc::NIL_CHANNELID) return CSC::DMD::DIBU_HAS_NO_RESOURCE;
			    return m_channelToResTypeMap[ chnlNumber ];
			}

		    private:
			SigIdDescriptor ( );
			SigIdDescriptor ( const SigIdDescriptor& );
			SigIdDescriptor& operator== ( const SigIdDescriptor& rhs );
			
			void clearSlotChannelsMap();

			void setTheResourceTypeOfTheChannels ( );

			CSC::DMD::CSCDIBUChannelType getResourceTypeOfChannels ( const VectorOfChannels& channels );

			void setResourceType ( CSC::DMD::CSCDIBUChannelType ressourceType ) {
			    m_resourceType = ressourceType; 
			}
			
			static void createResourceTypeOfChannels ( csc::Channel startChnlNum,
								   csc::Channel endChnlNum,
								   CSC::DMD::CSCDIBUChannelType resourceType );
		    private:
			// the signal id of the group this descriptor is associated with
			csc::SignalID                m_sigID;
			
			// The resource type of the signal group
			CSC::DMD::CSCDIBUChannelType m_resourceType;

			// A container for all of the channels that are associated with 
			// the signal group
			SlotChannelsMap m_slotChannelsMap;
			
			// a map that contains the resource type of each channel on a dibu
			// instrument.
			static ChannelToResTypeMap   m_channelToResTypeMap;

		    }; // end of SigIdDescriptor


		private:
   
		    // Private constructor
		    DIBUType();

		public:
		    // Constructor, it is instantiated by CSCInsturmentManager 
		    // The parameter is passed in is the resource map object
		    DIBUType( CSCRM_ResMapInterface* pRsMap );

		    // Desctructor, clean up any memory allocated by this class
		    ~DIBUType();
		 
		    csc::teInstrumentType getInstrumentTypeId ( );

		    bool isDibuPresent(unsigned int slot);

		    static bool bpTriggerLinesAreStar ( ) {
			return DIBUCardImp::bpTriggerLinesAreStar ( );
		    }

		    static bool isThmbPresent ( ) {
			return DIBUCardImp::isThmbPresent ( );
		    }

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
		    //       This method instantiates the DIBUCardImpl class and does
		    //       the enrollment of device driver for each DIBUCardImpl class.
		    //       One board is associated with one device driver. It can be invoked
		    //       by CSCInstrumentManager at the load time and system init time.
		    // -------------------------------------------------------------------
		    bool enrollDriver(csc::UINT32 slotNum, LTXC::Core::InstrumentInfo const * instInfo);

    
		    // This function will be called at the system init time, when dmd_exe 
		    // is being brought up. It requests each dibu in the system 
		    // to do board initialization
		    void initInstruments();

		    // This function will be called at load init, which is when a test
		    // program is being loaded
		    // It requests each dibu in the system do loadinit
		    void loadInit() ;

		    // This function will be called when the test program unloads
		    // It requests each dibu in the system do unload
		    void unload() ;

		    // The function will be called at the start of test (SOT). 
		    // It requests each dibu in the system do sot
		    virtual void sot();

		    // The function will be called at the end of test (EOT). 
		    // It requests each dibu in the system do eot
		    virtual void eot();

		    virtual bool loadResource(csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap);

		    virtual bool updateHWPinGrp(csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap* pSigSiteMap);


		    virtual bool generateTables(csc::UINT32 sigGroupCount,
						csc::UINT32 siteCount, 
						csc::UINT32 channelCount,
						CSCRM_SigSiteMap* pSigSiteMap);

		    virtual bool setTableInfo( csc::SignalID sigGroupID, 
					       csc::Site site,
					       csc::Channel channel,
					       CSCRM_SigSiteMap *pSigSiteMap, 
					       bool bGroup, 
					       CSC::DMD::CSCSignalType sigType );

		    virtual bool getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits);

		    virtual bool setQualifySite(int siteCount,  csc::UINT32 *qualifiedSiteBits);
		    virtual bool updateQualifySite(int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits);

		    virtual bool isFuncTestAvailable() { return false; }

		    virtual bool isIddAvailable() { return false; }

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
		    //     IN  csc::SignalID              sigGroupID
		    //     IN  std::vector<std::string>&  a vector of strings that hold 
		    //                                    the ids from the prom
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    virtual void setIDPromStr ( csc::SignalID                    sigGroupID, 
						const std::vector<std::string>&  promId );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE none
		    // 
		    //    
		    // 
		    // ARGUMENTS
		    // 
		    //     IN   csc::SignalID              sigGroupID
		    //     OUT  std::vector<std::string>&  a vector of strings that will accept
		    //                                    the ids from the prom
		    // 
		    // 
		    // DESCRIPTIONS:
		    //  
		    //
		    // -------------------------------------------------------------------
		    virtual void getIDPromStr ( csc::SignalID              sigGroupID, 
						std::vector<std::string>&  promId );

		    // -------------------------------------------------------------------
		    // NAME
		    //     isBpmAccessable
		    //     
		    // 
		    // RETURN VALUE
		    // 
		    //    bool true if the back plane mezzanine is accessable 
		    //         else false.
		    // 
		    // ARGUMENTS 
		    // 
		    //     IN  unsigned int module 
		    //        
		    // 
		    // DESCRIPTIONS:
		    //  checks if the back plane mezzanine is accessable via i2c
		    //
		    // -------------------------------------------------------------------
		    bool isBpmAccessable ( unsigned int module );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //    setBpmInstrumentFailMask
		    // 
		    // RETURN VALUE
		    // 
		    //    bool  true if the request was carried out else false.
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  unsigned int  module,
		    //     IN  unsigned int  slot,
		    //     IN  bool          instrumentFailMaskState
		    // 
		    // DESCRIPTIONS:
		    //
		    // sets the fail mask for the instrument in module 'module' slot 'slot'
		    //
		    // if instrumentFailMaskState is false the fail from that insturmnet 
		    //                                      is masked off
		    //                               else the fail for that instrumen is enabled
		    //
		    // -------------------------------------------------------------------
		    bool setBpmInstrumentFailMask ( unsigned int module,
						    unsigned int slot,
						    bool         instrumentMaskState );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //    setBpmInstrumentFailMask
		    // 
		    // RETURN VALUE
		    // 
		    //    bool  true if the request was carried out else false.
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  unsigned int                     module,
		    //     IN  const std::vector<unsigned int>& vSlot,
		    //     IN  bool                             instrumentFailMaskState
		    // 
		    // DESCRIPTIONS:
		    //
		    // sets the fail mask for all the instruments in the slots given by vSlot
		    //      in module 'module' to instrumentFailMaskState
		    //
		    // if instrumentFailMaskState is false the fail from that insturmnet 
		    //                                      is masked off
		    //                               else the fail for that instrumen is enabled
		    //
		    // -------------------------------------------------------------------
		    bool setBpmInstrumentFailMask ( unsigned int                     module,
						    const std::vector<unsigned int>& vSlot,
						    bool                             instrumentFailMaskState );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     getBpmInstrumentFailMask
		    // 
		    // RETURN VALUE
		    // 
		    //    bool  true if the request was carried out else false.
		    // 
		    // ARGUMENTS
		    //
		    //     IN  unsigned int  module,
		    //     IN  unsigned int  slot,
		    //     out bool&          instrumentFailMaskState
		    // 
		    // DESCRIPTIONS:
		    //
		    // gets the fail mask for the instrument in module 'module' slot 'slot'
		    //
		    // the argument instrumentFailMaskState will be set to false 
		    //                               if the fail from that insturmnet is masked off
		    //                               else it will be set to true
		    //
		    // -------------------------------------------------------------------
		    bool getBpmInstrumentFailMask ( unsigned int module,
						    unsigned int slot,
						    bool&        instrumentFailMaskState );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     setBpmInstrumentFailGroup  
		    // 
		    // RETURN VALUE
		    // 
		    //    bool  true if the request was carried out else false.
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  unsigned int module,
		    //     IN  unsigned int slot,
		    //     IN  int          failGroupNumber
		    // 
		    // DESCRIPTIONS:
		    //
		    // sets the fail group number the instrument in slot 'slot'
		    //           module 'module' to failGroupNumber
		    //
		    // -------------------------------------------------------------------
		    bool setBpmInstrumentFailGroup ( unsigned int module,
						     unsigned int slot, 
						     unsigned int failGroupNumber );


		    bool setInterModuleTriggerMask ( unsigned int module,
						    bool         allowInterModuleTrigger );


		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     setBpmInstrumentFailGroup  
		    // 
		    // RETURN VALUE
		    // 
		    //    bool  true if the request was carried out else false.
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  unsigned int                           module,
		    //     IN  const std::vector<unsigned int>& vSlot slot,
		    //     IN  int                                    failGroupNumber
		    // 
		    // DESCRIPTIONS:
		    //
		    // sets the fail group number of the instruments in the slots given by vSlot
		    //      in module 'module' to failGroupNumber
		    // 
		    // -------------------------------------------------------------------
		    bool setBpmInstrumentFailGroup ( unsigned int                     module,
						     const std::vector<unsigned int>& vSlot,
						     unsigned int                   failGroupNumber );

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     getBpmInstrumentFailGroup
		    // 
		    // RETURN VALUE
		    // 
		    //    bool  true if the request was carried out else false.
		    // 
		    // ARGUMENTS
		    //
		    //     IN  unsigned int  module,
		    //     IN  unsigned int  slot,
		    //     out int&          failGroupNumber
		    // 
		    // DESCRIPTIONS:
		    //
		    // gets the fail group number for the instrument in module 'module' slot 'slot'
		    //
		    // -------------------------------------------------------------------
		    bool getBpmInstrumentFailGroup ( unsigned int module,
						     unsigned int slot, 
						     unsigned int& failGroupNumber );


		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     getBpmVersionInfo
		    // 
		    // RETURN VALUE
		    // 
		    //    bool  true if the request was carried out else false.
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  unsigned int  module,
		    //     IN  unsigned int& versionInfo,
		    // 
		    // 
		    // DESCRIPTIONS:
		    //  
		    // gets the version number of the back plane mezzanine
		    //
		    // -------------------------------------------------------------------
		    bool getBpmVersionInfo ( unsigned int  module,
					     unsigned int& versionInfo );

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
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    //     IN  csc::Site                        site
		    //    
		    // DESCRIPTIONS: 
		    //
		    //
		    // -------------------------------------------------------------------
		    virtual CSC::DMD::CSCDIBUChannelType
			getResourceTypeOfSignal ( csc::SignalID sigGroupID, csc::Site site);

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     
		    // 
		    // RETURN VALUE 
		    //
		    //        CSCDIBStatus one of DIB_PRESENT, DIB_ABSENT 
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    //    
		    // DESCRIPTIONS: 
		    //
		    //     This routine checks if a dut interface board is making
		    //     contact with the dibu instrument.
		    //
		    // -------------------------------------------------------------------
		    virtual CSC::DMD::CSCDIBStatus getDIBStatus ( csc::SignalID sigGroupID )
			;

		    virtual void armDibu( csc::SignalID sigGroupID, 
					  int blockNumber,
					  int triggerNumber );

		    virtual int getDibuArmTriggerNumber( csc::SignalID sigGroupID,
							 int blockNumber );

		    virtual bool getDibuArmState( csc::SignalID sigGroupID,
						  int blockNumber );

		    virtual void disarmDibu( csc::SignalID sigGroupID,
					     int blockNumber );

		    virtual void disConnectDibuTrigger( csc::SignalID sigGroupID );

		    virtual void connectDibuTrigger( csc::SignalID sigGroupID, 
						     int triggerNumber );

		    virtual void sendDibuTrigger( csc::SignalID sigGroupID,
						  int triggerNumber );

           //-------------------------------------------------------------------
           //
           // generates a soft trigger.
           //
           // [in]  csc::SignalID  sigGroupID - Signal ID
           // [in]  CSC::DMD::CSCEventType  trigType - Trigger source type
           //
           // return void  
           //-------------------------------------------------------------------
           //
           virtual void generateTrigger(csc::SignalID sigGroupID, CSC::DMD::CSCEventType trigType);

           //-------------------------------------------------------------------
           //
           // Resets a trigger monitor.
           //
           // [in]  csc::SignalID  sigGroupID - Signal ID
           // [in]  CSC::DMD::CSCEventType  trigType - Trigger monitor type
           //
           // return void  
           //-------------------------------------------------------------------
           //
           virtual void resetTriggerMonitor(csc::SignalID sigGroupID, CSC::DMD::CSCEventType trigType);

           //-------------------------------------------------------------------
           //
           // Checks a trigger monitor.
           //
           // [in]  csc::SignalID  sigGroupID - Signal ID
           // [in]  CSC::DMD::CSCEventType  trigType - Trigger monitor type
           //
           // return bool  
           //-------------------------------------------------------------------
           //
           virtual bool isTriggered(csc::SignalID sigGroupID, CSC::DMD::CSCEventType trigType);

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     setCBits
		    // 
		    // RETURN VALUE none
		    // 
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    //     IN const unsigned long long    cBitValue
		    //
		    // DESCRIPTIONS:
		    //  
		    //  This routine sets the cbits associated with the signal sigGroupID.
		    //  The cbits are set to the value that is passed in. The value is
		    //  distributed to the cbits in the order in which the cbits are 
		    //  defined in the sigGroupId by the user. 
		    //  For example if a user defines
		    //   CBITSA as being made up of the cbits 4 0 1 in that order and he 
		    //   passes in a value of 6 ie binary 0110
		    //   cbit  0 will be set to 1
		    //   cbit  1 will be set to 0
		    //   cbit  4 will be set to 1
		    // -------------------------------------------------------------------
		    virtual void setCBits ( csc::SignalID sigGroupID,
					    const unsigned long long cBitValue)
			;

		    virtual void setCBits ( csc::SignalID sigGroupID,
					    const std::vector<unsigned long long>& cBitValue)
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     getCBits
		    // 
		    // RETURN VALUE none
		    // 
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    //
		    // DESCRIPTIONS:
		    //  
		    //  This routine gets the cbits that are  associated
		    //  with the signal group sigGroupID. This value is the
		    //  value the software wrote. 
		    //  The value of the signal group is formed by reading the raw 
		    //  cbits values from the dibu instrument and rearanging it  
		    //  in the order the chanels were defind by the user in the signal
		    //  group.
		    //  For example assume the following signal group is defined
		    //    CBITA   4 0 1
		    //    and the raw cbits data = 0xABCEF1 ( ie binary 001 )
		    //    the the value for the cbits for sigGroupId will then be 0x6.
		    //    Because the lsb of the raw data (1) is assigned to the right 
		    //    most cbit channel (1) in the signal group etc.
		    // -------------------------------------------------------------------
		    virtual unsigned long long getCBits ( csc::SignalID sigGroupID )
			;

		    virtual unsigned long long getCBits ( csc::SignalID sigGroupID, 
							  std::vector<unsigned long long>& cBitValue)
			;

		    // this is the same as get cbits except the raw data that is read from
		    // the dibu instrumnent is data that is at the pogo pin
		    virtual unsigned long long readCBits ( csc::SignalID sigGroupID )
			;

		    virtual unsigned long long readCBits ( csc::SignalID sigGroupID,
							   std::vector<unsigned long long>& cBitValue)
			;
    
		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     turnOnCBits
		    // 
		    // RETURN VALUE
		    // 
		    //    none
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    // 
		    // DESCRIPTIONS:
		    //  
		    // This routines sets the cbit channels associated with the signal group
		    // to 0. Note 0 turns the CBITS on.
		    //
		    // -------------------------------------------------------------------
		    virtual void turnOnCBits ( csc::SignalID sigGroupID )
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     turnOffCBits
		    // 
		    // RETURN VALUE
		    // 
		    //    none
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    // 
		    // DESCRIPTIONS:
		    //  
		    // This routines sets the cbit channels associated with the signal group
		    // to 1. Note 1 turns the CBITS off.
		    //
		    // -------------------------------------------------------------------
		    virtual void turnOffCBits ( csc::SignalID sigGroupID )
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     connect
		    // 
		    // RETURN VALUE
		    // 
		    //    none
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    // 
		    // DESCRIPTIONS:
		    //
		    //  This routine connects the relay associated with the signal group.
		    //
		    // -------------------------------------------------------------------
		    virtual void connect ( csc::SignalID sigGroupID ) 
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     disconnect
		    // 
		    // RETURN VALUE
		    // 
		    //    none
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    // 
		    // DESCRIPTIONS:
		    //
		    //  This routine disconnects the relay associated with the signal group.
		    //
		    // -------------------------------------------------------------------
		    virtual void disconnect ( csc::SignalID sigGroupID ) 
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     getConnectStatus
		    // 
		    // RETURN VALUE
		    // 
		    //   CSCConnectStatus one of CONNECT, DISCONNECT
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    // 
		    // DESCRIPTIONS:
		    //
		    //  This routine checks if the raly asscoiated the the signal group is 
		    //  connected.
		    //
		    // -------------------------------------------------------------------
		    virtual CSC::DMD::CSCConnectStatus getConnectStatus ( csc::SignalID sigGroupID )
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     turnOnSupply
		    // 
		    // RETURN VALUE
		    // 
		    //    none
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    //     IN CSCSupplyMode                supplyMode
		    // 
		    // DESCRIPTIONS:
		    //  
		    //  This routine turns on all the power supplies associated with the 
		    //  signal gorup.
		    //
		    // -------------------------------------------------------------------
		    virtual void turnOnSupply ( csc::SignalID sigGroupID, CSC::DMD::CSCSupplyMode supplyMode )
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     turnOffSupply
		    // 
		    // RETURN VALUE
		    // 
		    //    none
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    // 
		    // DESCRIPTIONS:
		    //  
		    //  This routine turns off all the power supplies associated with the 
		    //  signal gorup.
		    //
		    // -------------------------------------------------------------------
		    virtual void turnOffSupply ( csc::SignalID sigGroupID )
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     getSupplyStatus
		    // 
		    // RETURN VALUE
		    // 
		    //    CSCSupplyStatus one off SUPPLY_OFF, SUPPLY_ON
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    // 
		    // DESCRIPTIONS:
		    //  
		    //  This routine returns if status of the power supply 
		    //  associated wiht the signal gorup.
		    //
		    // -------------------------------------------------------------------
		    virtual CSC::DMD::CSCSupplyStatus getSupplyStatus ( csc::SignalID sigGroupID )
			;

		    // -------------------------------------------------------------------
		    // NAME
		    // 
		    //     setForceUtilPowerSupplyEnable
		    // 
		    // RETURN VALUE
		    // 
		    //    
		    // 
		    // ARGUMENTS
		    // 
		    //     IN  csc::SignalID              sigGroupID
		    //     IN  bool                       forceOn 
		    // 
		    // DESCRIPTIONS:
		    //  
		    // This routine allows access to a control bit in the dibu to turn
		    // the power supplies on without a load board if forceOn is true 
		    // power can be set without a dibu else if forceOn is of the dibu has
		    // to be present to tunr power on
		    //
		    // -------------------------------------------------------------------
		    void setForceUtilPowerSupplyEnable ( csc::SignalID sigGroupID,
							 bool          forceOn);
    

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
		    //      N/A
		    // 
		    // DESCRIPTIONS:
		    //  
		    //      This method return the list of DPIBUCardImp assoicated with 
		    //      sigID
		    //
		    // -------------------------------------------------------------------
		    DIBUCardImp* getDibuCardImp(csc::SignalID sigID ) ;

		    DIBUCardImp* getDibuCardImpBySlot(csc::UINT32 slot);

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
		    //     IN  UINT32 slot  - slot number
		    //     IN UINT32 addr   - register address 
		    //     IN UINT32 &data  - data
		    //     IN double time   - the amount of time to wait after
		    //                        writting the data. If time is a
		    //                        negative number it means use the default delay.
		    //                        If time is zero no waiting.
		    //                        If time is a positive number, wait the given
		    //                        amount of time. The time unit is us.
		    //
		    // DESCRIPTIONS:
		    //  
		    //     This method is used to read a register from the dibu
		    //     insturmnet.
		    // 
		    //
		    // METHOD:
		    //       Direct Access
		    // -------------------------------------------------------------------  

		    virtual void readReg(csc::UINT32 slot,
					  csc::UINT32 address,
					  csc::UINT32 &data,
					  double time = -1);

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
		    //     IN  UINT32 addr - register address 
		    //     IN  UINT32 data - data
		    //     IN  double time - see the discription for readreg
		    //
		    // DESCRIPTIONS:
		    //  
		    //     This method is used to write to a register in the dibu instrument.
		    // 
		    //
		    // METHOD:
		    //       Direct Access
		    // -------------------------------------------------------------------  
		    virtual void writeReg(csc::UINT32 slot,
					   csc::UINT32 address,
					   csc::UINT32 data,
					   double time = -1);


           //-------------------------------------------------------------------
           //
           // routeEvents routes event lines to event resources on a particular board.
           //
           // [in]  csc::Slot       slot - Instrument slot
           // [in]  const set<const CSCEvent, csc::RouteID, CSCEvent>&  mapEvents - map events to their route IDs
           // [in]  const set<UINT32>&  setEventLines - set of available event lines
           //
           // [out] multimap<UINT32, const CSCEvent*>&   mapConnections - map event lines to events
           //        after routing
           //
           // return void  
           //-------------------------------------------------------------------
           //
          virtual void routeEvents(const csc::Slot slot, 
              const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
              const std::set<csc::UINT32>& setEventLines, 
              std::multimap<csc::UINT32, const CSCEvent*>& mapConnections);

           //-------------------------------------------------------------------
           //
           // clearRoutes routes clears all allocated event routing resources on the board.
           //
           // [in]  csc::Slot       slot - Instrument slot
           //
           // return void  
           //-------------------------------------------------------------------
           //
          virtual void clearRoutes(const csc::Slot slot);


            // SPI control
            virtual void setSPITransferLength(csc::SignalID sigGroupID, csc::Site site, const csc::UINT32 length);

            virtual csc::UINT32 getSPITransferLength(csc::SignalID sigGroupID, csc::Site site);

            virtual void setSPIClockRate(csc::SignalID sigGroupID, csc::Site site, const double frequency);

            virtual double getSPIClockRate(csc::SignalID sigGroupID, csc::Site site);

            virtual void setSPITransferOrder(csc::SignalID sigGroupID, csc::Site site, const CSC::DMD::CSCSPITransferOrder transferOrder);

            virtual CSC::DMD::CSCSPITransferOrder getSPITransferOrder(csc::SignalID sigGroupID, csc::Site site);

            virtual void writeSPI(csc::SignalID sigGroupID, csc::Site site, const csc::UINT32 data);

            virtual csc::UINT32 readSPI(csc::SignalID sigGroupID, csc::Site site);

            virtual void enableSPI(csc::SignalID sigGroupID, csc::Site site, bool enable);

            virtual bool isSPIEnabled(csc::SignalID sigGroupID, csc::Site site);

            virtual void setSPITimeout(csc::SignalID sigGroupID, csc::Site site, const double timeout);

            virtual double getSPITimeout(csc::SignalID sigGroupID, csc::Site site);

		private:
   
		    void init ( );

		    void clearSigIdDescriptorMap ( );

		    void clearSlotChannelsMap(SlotChannelsMap &slotMap);

		    void clearDibuCardImpMap ( );

		    // This routine returns the signal descriptor associated with a signal
		    // group. If the descriptor does not exist it will create it.
		    SigIdDescriptor* sigIdDescriptorFor ( csc::SignalID sigGroupID, 
							  bool doNotcreateIfNotPresent = false ) {
			if ( 0 == m_sigIdDescriptorMap[ sigGroupID ] && false == doNotcreateIfNotPresent ) {
			    m_sigIdDescriptorMap[ sigGroupID ] = makeNewSigIdDescriptor ( sigGroupID );
			}
			return m_sigIdDescriptorMap[ sigGroupID ];
		    }


		    SigIdDescriptor* makeNewSigIdDescriptor (csc::SignalID sigID );

		    // This routine is a helper function to turnOnOffCBitsCommon.
		    // It returns a long long that has the bits that correspond 
		    // to the signals that are associated with signalGroup set to 1.
		    // For example if sigGroupID has cbits
		    //    0 2 and 63 in it it will return a value
		    //   0x80000005LL.
		    long long createCBitsamsk ( csc::SignalID sigGroupID,
						unsigned int instrument );

		    // This is a helper routine, to turnOnCBits and turnOffCbits,
		    // It sets the cbits on each cbit pin that is in the
		    // signal group sigGroupID to the value given by cBitValue.
		    void turnOnOffCBitsCommon ( csc::SignalID sigGroupID,
						unsigned long long value)
			;

		    void  distributeCbits ( csc::SignalID sigGroupID,
					    const std::vector<unsigned long long>& cbitValues,
					    std::map<unsigned int, long long>&     slotCbitValue, 
					    std::map<unsigned int, long long>&     slotCbitMask );

		    void gatherCbits ( csc::SignalID sigGroupID,
				       std::vector<unsigned long long>&    cBitValues,
				       std::map<unsigned int, long long>&  slotCbitValue );

		    // This routine gets the power supplies that are 
		    // associated with the signals in sigGroupID in a particular
		    // instrument.
		    void getDibPowerSupplyVector ( csc::SignalID sigGroupID, 
						   unsigned int slot,
						   DibuPowerSupplyVector& supplyVector );


		    // This routine checks if all the signals that are associated 
		    // with the signal group signalGroupId are of the same resource 
		    // type as is expectedResType.
		    void assertSigGroupisValidResType( csc::SignalID                  sigGroupID, 
						       CSC::DMD::CSCDIBUChannelType   expectedResType,
						       const std::string&             msg )
			;

		    // This routine gets all the instruments that are associated
		    // with the signal sigGroupID
		    const SlotVector& getBrdListBySigID (csc::SignalID sigID,
							       SlotVector& brdList);
						  
		    // This routine gets the signals that are associated with 
		    // the signal sigGroupID on the given instrument
		    const VectorOfChannels& getSigGroupChannelsOnAnInstrument ( csc::SignalID sigGroupID, 
										unsigned int slot);

		public:

		    static const csc::teInstrumentType m_instrumentType = csc::keInstrumentType_DIBU;

		private:

		    CSCMessageDriverInterface *m_MsgDrv;

		    SlotDibuCardImpMap   m_DibuCardImpMap;

		    SigIdDescriptorMap         m_sigIdDescriptorMap;

		};

	} // namespace Dibu
    } // namespace Services
} // namespace CSC

#endif // __DIBU_TYPE_H__
