//
//*******************************************************************
//
//	$Workfile: BPMSpiInterfaceImp.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
//-------------------------------------------------------------------

#if !defined( __BPM_SPI_INTERFACE_IMP_H__ )
#define __BPM_SPI_INTERFACE_IMP_H__ 

#include <sstream>
#include <vector>
#include <map>

#include "CSCBasicTypes.h"

#include "BPMRegDef.h"
#include "BPMInterface.h"
#include "BPMSpiRegCache.h"
#include "testerbus/hwaccess/RegisterBus.h"

#include <cassert>


namespace CSC {
    namespace Services {
	    
	enum eThmbPresentType {
	    eThmbPresentUnIntialized,
	    eThmbPresentUnknown,
	    eThmbPresent,
	    eThmbNotPresent,
	};

	enum eDmcPresentType {
	    eDmcPresentUnIntialized,
	    eDmcPresentUnknown,
	    eDmcPresent,
	    eDmcNotPresent,
	};

	enum eLogicType {
	    eAndLogic,
	    eOrLogic
	};

	//-------------------------------------------------------------------
	//
	typedef std::vector<unsigned int>   EventList;
	    
	typedef std::map<unsigned int /* event */, bool /* true == synchronus */ > EventsSyncModeMap;

	// a map of what is routed to one instruments input event
	// the key is the instruments inout event
	//
	typedef std::map<unsigned int /* input event */, 
	    unsigned int /* source event */ > OneInstEventsRoutingMap;

	class OneEventRouting {
	public:
	    OneEventRouting ( unsigned int targetEvent, 
			      unsigned int sourceInst, 
			      unsigned int sourceEvent );
	    unsigned int targetEvent ( ) const { return m_targetEvent; }
	    unsigned int sourceInst ( )  const { return m_sourceInst; }
	    unsigned int sourceEvent ( ) const { return m_sourceEvent; }
	private:
	    unsigned int m_targetEvent;
	    unsigned int m_sourceInst;
	    unsigned int m_sourceEvent;
	};

	class OneInstEventRouting {
	public:
	    OneInstEventRouting ( unsigned int module, unsigned int instrumentNumber );
	    void setInstrumentNumber ( unsigned int module, unsigned int instrumentNumber );
	    unsigned int getModule (  );


	    void addEvent ( unsigned int targetEvent, 
			    unsigned int sourceInst,
			    unsigned int sourceEvent );
	    unsigned int numberOfRouting ( ) const;
	    unsigned int targetEvent ( unsigned int eventRouteNumber ) const;
	    unsigned int sourceInst ( unsigned int eventRouteNumber ) const;
	    unsigned int sourceEvent ( unsigned int eventRouteNumber ) const;


	private:
	    unsigned int                 m_instrumentNumber;
	    unsigned int                 m_module;
	    std::vector<OneEventRouting> m_eventRoutings;
	};

	class BpmLogicalEvent {

	public:
	    BpmLogicalEvent ( unsigned int logicalEventNumber,
			      bool isSynchronous );

	    ~BpmLogicalEvent ( );

	    unsigned int  eventNumber ( ) const { return m_logicalEventNumber; }

	    void addAndEventFromInst ( unsigned int instrumentNum, unsigned int eventNum );

	    const EventList& getAndEventsFromInst ( unsigned int instrumentNum );

	    void addOrEventFromInst ( unsigned int instrumentNum, unsigned int eventNum );

	    const EventList& getOrEventsFromInst ( unsigned int instrumentNum );

	    bool isSynchronous ( ) const { return m_synchronous; }

	    void display ( ) const;

	    void displayAnEventList ( const EventList* eventList ) const;
		
	    static bool isValidInstrumentEvent ( unsigned int instrumentNum, 
						 unsigned int eventNum );

	private:
	    BpmLogicalEvent ( );

	private:
	    unsigned int  m_logicalEventNumber;

	    bool m_synchronous;

	    std::map< unsigned int, EventList*> m_andInstrumentEvents;
	    std::map< unsigned int, EventList*> m_orInstrumentEvents;
	};

	//-------------------------------------------------------------------
	//
	class BPMSpiInterfaceImp : public BPMInterface {
	public:

	    BPMSpiInterfaceImp ( LTXC::Core::InstrumentInfo const * instInfo,
				 csc::UINT32       module,
				 csc::UINT32       slot );
		    
	    ~BPMSpiInterfaceImp ( );

	    static void setupVersionDependentVariables ( );

	    static void setupAdrsMap ( );

	    static bool isThmbPresent ( bool spiInterfaceAvailable );


	    bool isThmbPresent (  );

	    void init ( unsigned int module, unsigned int slot );

	    bool getVersionInfo (  unsigned int  module,
				   unsigned int& versionInfo );

	    eBpmType getBpmType ( ) { return ebpmVer2; }

	    void getTheNonSerialEventNumbers ( std::vector<unsigned int>& eventsVector );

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
	    bool setInstrumentFailMask ( unsigned int module,
					 unsigned int slot,
					 bool         instrumentMaskStateOn ) { return false; }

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
	    bool setInstrumentFailMask ( unsigned int                     module,
					 const std::vector<unsigned int>& moduleSlot,
					 bool                             instrumentFailGroup )
		{ return false; }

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
	    bool getInstrumentFailMask ( unsigned int module,
					 unsigned int slot,
					 bool&        instrumentMaskStateOn )
		{ return false; }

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
	    bool setInstrumentFailGroup ( unsigned int module,
					  unsigned int slot, 
					  unsigned int groupNumber )
		{ return false; }

	    bool setModuleNumber ( unsigned int module,
				   unsigned int moduleNumber )
		{ return false; }

	    bool getModuleNumber ( unsigned int  module,
				   unsigned int& moduleNumber )
		{ return false; }

	    bool setInterModuleTriggerMask ( unsigned int module,
					     bool         allowInterModuleTrigger )
		{ return false; }

	    bool getInterModuleTriggerMask ( unsigned int module,
					     bool&        allowInterModuleTrigger )
		{ return false; }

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
	    bool setInstrumentFailGroup ( unsigned int                     module,
					  const std::vector<unsigned int>& moduleSlot,
					  unsigned int                     groupNumber )
		{ return false; }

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
	    bool getInstrumentFailGroup ( unsigned int module,
					  unsigned int slot, 
					  unsigned int& groupNumber )
		{ return false; }

	    bool setSfailTestDiag ( unsigned int module,
				    unsigned int slot, 
				    bool         sFail )
		{ return false; }

	    bool setSfailTestDiag ( unsigned int module,
				    unsigned int sFail )
		{ return false; }

	    bool getSfailTestDiag ( unsigned int  module,
				    unsigned int slot, 
				    bool&        sFail )
		{ return false; }

	    bool getSfailTestDiag ( unsigned int  module,
				    unsigned int& sFail )
		{ return false; }

	    bool getInstrumentSfail ( unsigned int module,
				      unsigned int slot, 
				      bool&        sFail )
		{ return false; }

	    bool getInstrumentSfail ( unsigned int  module,
				      unsigned int& sFail )
		{ return false; }

	    bool setPfailTestDiag ( unsigned int module,
				    unsigned int slot, 
				    bool         pFail )
		{ return false; }

	    bool setPfailTestDiag ( unsigned int module,
				    unsigned int pFail )
		{ return false; }

	    bool getPfailTestDiag ( unsigned int  module,
				    unsigned int slot, 
				    bool&        pFail )
		{ return false; }

	    bool getPfailTestDiag ( unsigned int  module,
				    unsigned int& pFail ) 
		{ return false; }

	    bool getInstrumentPfail ( unsigned int module,
				      unsigned int slot, 
				      bool&        pFail )
		{ return false; }

	    bool getInstrumentPfail ( unsigned int module,
				      unsigned int pFail )
		{ return false; }

	    bool setGlobalFailTestMask ( unsigned int module,
					 bool         failTestMask )
		{ return false; }

	    bool setTestPointFailGroup ( unsigned int module,
					 int         failGroupNumber )
		{ return false; }

	    //-------------------------------------------------------------------
	    //
	    // setEventsOutDelay set the delay of all the evnets going out of 
	    //                the bpm
	    //
	    // [in]   unsigned int   module
	    // [in]   unsigned int   line
	    // [in]   unsigned int   delayCount
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void setEventsOutDelay(unsigned int module, 
				   unsigned int line, 
				   unsigned int delayCount);

	    void setEventsOutDelay(unsigned int module, 
				   unsigned int instrument, 
				   unsigned int event, 
				   unsigned int delayCount);

	    //-------------------------------------------------------------------
	    //
	    // getEventsDelay gets the delay of all the evnets going out of 
	    //                the bpm
	    //
	    // [in]   unsigned int   module
	    // [in]   unsigned int   line
	    // [in]   unsigned int&  delayCount
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void getEventsOutDelay(unsigned int module, unsigned int line, unsigned int& delayCount);

	    void getEventsOutDelay(unsigned int  module, 
				   unsigned int  instrument, 
				   unsigned int  event, 
				   unsigned int& delayCount);
	    //-------------------------------------------------------------------
	    //
	    // getAlogicalEventsOrSources gets the events that are ored together 
	    //      to create a given logical event. The output is in a vector.
	    //      Each entry in the vector corresponds to an instrument. Thus 
	    //      EventEnables[ 0 ] is a bit field that indecates which of 
	    //      the 10 events from the instrument in slot 0 are used to create
	    //      the logical event.
	    //
	    // [in]  unsigned int       module
	    // [in] unsigned int               eventNumber
	    // [in] std::vector<unsigned int>& eventEnable
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void getAlogicalEventsOrSources ( unsigned int       module,
					      unsigned int               eventNumber,
					      std::vector<unsigned int>& eventEnables);

	    //-------------------------------------------------------------------
	    //
	    // getAlogicalEventsAndSources gets the events that are anded together 
	    //      to create a given logical event. The output is in a vector.
	    //      Each entry in the vector corresponds to an instrument. Thus 
	    //      EventEnables[ 0 ] is a bit field that indecates which of 
	    //      the 10 events from the instrument in slot 0 are used to create
	    //      the logical event.
	    //
	    // [in] unsigned int               module,
	    // [in] unsigned int               eventNumber,
	    // [in] std::vector<unsigned int>& eventEnable
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void getAlogicalEventsAndSources ( unsigned int               module,
					       unsigned int               eventNumber,
					       std::vector<unsigned int>& eventEnables);

	    //-------------------------------------------------------------------
	    //
	    // getAlogicalEventsSources this is the routine that actually does 
	    //     the work for the two routines getAlogicalEventsAndSources and
	    //     getAlogicalEventsOrSources. See the note on these routines.
	    //
	    // [in] unsigned int               module
	    // [in] eLogicType                 logicType
	    // [in] unsigned int               eventNumber
	    // [in] std::vector<unsigned int>& eventEnable
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void getAlogicalEventsSources ( unsigned int               module,
					    eLogicType                 logicType,
					    unsigned int               eventNumber,
					    std::vector<unsigned int>& eventEnables);

	    //-------------------------------------------------------------------
	    //
	    // clearAllEventsSetup clears all the events
	    //     1) clears all the events going to the instruments
	    //           this is done by grounding them.
	    //    2) all of the logical events sources are cleared.
	    //    3) all the events are set to synchronous mode
	    //
	    // [in]   unsigned int module
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void clearAllEventsSetup ( unsigned int module );

	    //-------------------------------------------------------------------
	    //
	    // clearAllLogicalEventsSource clears all the inputs to all 
	    //    the logical events.
	    //
	    // [in]   unsigned int module
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void clearAllLogicalEventsSource ( unsigned int module );

	    //-------------------------------------------------------------------
	    //
	    // clearAllLogicalEventsOrSource clears the source of the or logic 
	    //      for a given logical event. 
	    //
	    // [in]   unsigned int     module,
	    // [in] unsigned int     eventNumber
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void clearAllLogicalEventsOrSource ( unsigned int     module,
						 unsigned int eventNumber );

	    //-------------------------------------------------------------------
	    //
	    // clearAllLogicalEventsAndSource clears the source of the and logic 
	    //      for a given logical event.
	    //
	    // [in]   unsigned int     module,
	    // [in] unsigned int     eventNumber
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void clearAllLogicalEventsAndSource ( unsigned int     module,
						  unsigned int eventNumber );


	    //-------------------------------------------------------------------
	    //
	    // setupFastLogicTable sets up inputs for fast logic table. 
	    //
	    // [in]   unsigned int     module,
	    // [in]   vector<csc::Slot>   listInputSlots,
	    // [in]   unsigned int        eventLine,
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void setupFastLogicTable(const csc::UINT32             module,
				     const std::vector<csc::Slot>& listInputSlots, 
				     csc::UINT32                   eventLine);


	    //-------------------------------------------------------------------
	    //
	    // addAndEventsFromAnInstToAlogicalEvent adds events from a given 
	    //      instrument to the and logic of a logical event. The events
	    //       to be added are in the argument EventList 
	    //
	    // [in] unsigned int      module
	    // [in] int               logicalEventNumber
	    // [in] int               eventSrcInstrument
	    // [in] const EventList&  eventsToBeAnded
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void addAndEventsFromAnInstToAlogicalEvent ( unsigned int      module,
							 unsigned int      logicalEventNumber,
							 unsigned int      eventSrcInstrument,
							 const EventList&  eventsToBeAnded );

	    //-------------------------------------------------------------------
	    //
	    // addOrEventsFromAnInstToAlgicalEvent adds events from a given 
	    //      instrument to the or logic of a logical event. The events
	    //      to be added are in the argument EventList 
	    //
	    // [in] unsigned int      module
	    // [in] unsigned int      logicalEventNumber
	    // [in] unsigned int      eventSrcInstrument
	    // [in] const EventList&  eventsToBeOred
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void addOrEventsFromAnInstToAlgicalEvent ( unsigned int      module,
						       unsigned int      logicalEventNumber,
						       unsigned int      eventSrcInstrument,
						       const EventList&  eventsToBeOred );

	    //-------------------------------------------------------------------
	    //
	    // setLogicalEvent sets up the sources of the 'or' and 'and' logic of
	    //      a logical event. The argument BpmLogicalEvent contains which 
	    //      logical event is being setup and what instruments and which 
	    //      events from these instruments are used to generate the logical
	    //      event.
	    //
	    // [in] unsigned int      module,
	    // [in] BpmLogicalEvent&  bpmLogicalEvent
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void setLogicalEvent ( unsigned int      module,
				   BpmLogicalEvent&  bpmLogicalEvent );

	    //-------------------------------------------------------------------
	    //
	    // getLogicalEvent gets the sources of the 'or' and 'and' logic of
	    //      a logical event. The argument BpmLogicalEvent contains which 
	    //      logical event is being looked at. When the routine returns
	    //      BpmLogicalEvent will contain what instruments and which events
	    //      from these instruments are used to generate the logical event.
	    //
	    // [in] unsigned int      module
	    // [in] BpmLogicalEvent&  bpmLogicalEvent
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void getLogicalEvent ( unsigned int      module,
				   BpmLogicalEvent&  bpmLogicalEvent );

	    //-------------------------------------------------------------------
	    //
	    // clearAlogicalEventsSource clears the source of the or logic for 
	    //    for a given logical event. 
	    //
	    // [in] unsigned int     module,
	    // [in] eLogicType       logicType,
	    // [in] unsigned int     eventNumber
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void clearAlogicalEventsSource ( unsigned int     module,
					     eLogicType       logicType,
					     unsigned int     eventNumber );

	    //-------------------------------------------------------------------
	    //
	    // clearSyncMode sets all the events to synchronous mode 
	    //
	    // [in]  unsigned int module
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void clearSyncMode ( unsigned int module );

	    //-------------------------------------------------------------------
	    //
	    // clearConnectionToAllInstrumentsInEvents connects all the events
	    //       going into all the instruments and THMB to ground. This
	    //       effectively disconnects the events going to the instruments 
	    //
	    // [in]   unsigned int module
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void clearConnectionToAllInstrumentsInEvents( unsigned int module );

	    //-------------------------------------------------------------------
	    //
	    // clearConnectionToAnInstrumentsInEvents connects the events that go
	    //       to the given instrument/THMB to ground. Thus effectively 
	    //       disconnecting the events.  
	    //
	    // [in]   unsigned int      module,
	    // [in] unsigned int               instrument,
	    // [in] std::vector<unsigned int>& eventsToClea
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void clearConnectionToAnInstrumentsInEvents( unsigned int      module,
							 unsigned int               instrument,
							 std::vector<unsigned int>& eventsToClear);

	    //-------------------------------------------------------------------
	    //
	    // makeCompatableToOldBackPlane makes the new back plane look like 
	    //      the old back plane
	    //
	    // [in]   unsigned int       module
	    // [in] std::vector<unsigned int>& slotsUsed
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void makeCompatableToOldBackPlane ( unsigned int       module,
						std::vector<unsigned int>& slotsUsed,
						int                        numberOfTriggers = -1);

	    //-------------------------------------------------------------------
	    //
	    // routeOneInstrumentsEvents routs the events that come into the BPM
	    //      to the events that go to a given instrument. The argument
	    //      OneInstEventRouting contains how the events that are going 
	    //      to an instrument should be routed. It indecats which incoming 
	    //      events of a given instrument should be connected to which
	    //      instruments outgoing event.
	    //
	    // [in] unsigned int                   module,
	    // [in] unsigned int                   instrument,
	    // [in] const OneInstEventsRoutingMap& logicalEventToInEventMap
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void routeOneInstrumentsEvents ( unsigned int                module,
					     unsigned int                targetInstrument,
					     const OneInstEventRouting&  targetInstEventRouting );


	    //-------------------------------------------------------------------
	    //
	    // routeOneEvent routs one output event from one instrument to the 
	    //               input event of another instrument. Both instruments
	    //               are in the same module
	    //
	    // [in] unsigned int module,
	    // [in] unsigned int sourceInst,
	    // [in] unsigned int sourceEvent,
	    // [in] unsigned int targetInst,
	    // [in] unsigned int targetEvent
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void routeOneEvent ( unsigned int module,
				 unsigned int sourceInst,
				 unsigned int sourceEvent,
				 unsigned int targetInst,
				 unsigned int targetEvent,
				 bool         bInSync = true, 
				 bool         bOutSync = true);

	    //-------------------------------------------------------------------
	    //
	    // getOneEventsSource returns the source of on outgoing event. The 
	    //                   source on an outgoing event can be any one of
	    //                   the events from any of the insturments or from the
	    //                   thmb or one of the logical evvents
	    //
	    // [in] unsigned int                   module,
	    // [in] unsigned int sourceInst,
	    // [in] unsigned int sourceEvent,
	    // [in] unsigned int targetInst,
	    // [in] unsigned int targetEvent
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void getOneEventsSource ( unsigned int module,
				      unsigned int  targetInst,
				      unsigned int  targetEvent,
				      unsigned int& sourceInst,
				      unsigned int& sourceEvent);

	    //-------------------------------------------------------------------
	    //
	    // getAnInstrumentsRoutingMuxSetting gets the mux setting for all
	    //      the events of a given instrument. The mux setting selects
	    //      what events are routed to the given instrument.
	    //
	    // [in] unsigned int              module
	    // [in] unsigned int              instrument
	    // [in] std:vector<unsigned int>& oneInstEventsMuxSetting
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void getAnInstrumentsRoutingMuxSetting ( unsigned int                module,
						     unsigned int                instrument,
						     std::vector<unsigned int>& oneInstEventsMuxSetting );

	    //-------------------------------------------------------------------
	    //
	    // getAnInstrumentsInEventsSources gets what instruments and what 
	    //      events from those instruments where the source of the events
	    //      that are going to the given isntrument. // FIX comment
	    //
	    // [in] unsigned int                    module
	    // [in] unsigned int                    instrument
	    // [in] EventsSyncModeMap               evntSyncModeMap
	    // [in] std::vector<EventsSyncModeMap>& perSlotEventsSourcesAndSyncModeMap
	    // [in] EventsSyncModeMap               logicalEventsSyncMode
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void getAnInstrumentsInEventsSources ( unsigned int                    module,
						   unsigned int                    instrument, 
						   EventsSyncModeMap               evntSyncModeMap, 
						   std::vector<EventsSyncModeMap>& perSlotEventsSourcesAndSyncModeMap, 
						   EventsSyncModeMap               logicalEventsSyncMode );


	    //-------------------------------------------------------------------
	    //
	    // setEventsSynchronusMode sets the mode of the events given
	    //       in the argument to synchronous or asynchronous.
	    //       The argument perSlotSyncMode is a map of a slot number
	    //       to  EventsSyncModeMap. And EventsSyncModeMap is a map of
	    //       and event and its sync mode. 
	    //
	    //       Thus perSlotSyncMode is
	    //       std::map< slot, std::map< event, sync mode > 
	    //
	    // [in] unsigned int                            module
	    // [in] const std::map<unsigned int, EventsSyncModeMap>& perSlotSyncMode
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void setEventsSynchronusMode ( unsigned int                   module,
					   const std::map<unsigned int, EventsSyncModeMap>& perSlotSyncMode );



	    //-------------------------------------------------------------------
	    //
	    // setOneInstrumentsEventsSynchronusMode sets the sync mode of the
	    //        events of a given instrument to synchronous or asynchronous.
	    //        The argument EventsSyncModeMap is a map of an event and its 
	    //        sync mode. 
	    //         std::map< event, sync mode > 
	    //    
	    // [in]   unsigned int             module,
	    // [in] unsigned int                      instrument,
	    // [in] const EventsSyncModeMap& evntSyncModeMap
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void setOneInstrumentsEventsSynchronusMode ( unsigned int             module,
							 unsigned int             instrument,
							 const EventsSyncModeMap& evntSyncModeMap );

	    //-------------------------------------------------------------------
	    //
	    // displayEventsSetup 
	    //
	    // [in]   std::stringstream& strStrm,
	    // [in] unsigned int       module
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void displayEventsSetup ( std::stringstream& strStrm,
				      unsigned int       module );

	    //-------------------------------------------------------------------
	    //
	    // displayLogicalTableSetup 
	    //
	    // [in]   std::stringstream& strStrm,
	    // [in] unsigned int       module
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void displayLogicalTableSetup ( std::stringstream& strStrm,
					    unsigned int       module );

	    //-------------------------------------------------------------------
	    //
	    // displayInputEventsSetup 
	    //
	    // [in]   std::stringstream& strStrm,
	    // [in] unsigned int       module
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void displayInputEventsSetup ( std::stringstream& strStrm,
					   unsigned int       module );


	    //-------------------------------------------------------------------
	    //
	    // setFanCtrlRegister
	    //
	    // [in] unsigned int module,
	    // [in] unsigned int fan_speed;
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
            void setFanCtrlRegister ( unsigned int module,
				      unsigned int fan_speed );

	    //-------------------------------------------------------------------
	    //
	    // getFanCtrlRegister
	    //
	    // [in] unsigned int module,
	    // [in] unsigned int fan_speed;
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
            void getFanCtrlRegister ( unsigned int module,
			              unsigned int &fan_speed );

	    //-------------------------------------------------------------------
	    //
	    // getFanRateRegister
	    //
	    // [in] unsigned int module,
	    // [in] unsigned int fan_speed;
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
            void getFanRateRegister ( unsigned int module,
				      unsigned int &fan_speed );


	    void writeReg( unsigned int module,
			   unsigned int address,
			   unsigned int data,
			   double       time = -1 );

	    void readReg( unsigned int  module,
			  unsigned int  address,
			  unsigned int& data,
			  double        time = 0);

	private:
		
	    BPMSpiInterfaceImp ( );
	    BPMSpiInterfaceImp ( const CSC::Services::BPMSpiInterfaceImp& );
	    BPMSpiInterfaceImp operator= ( const CSC::Services::BPMSpiInterfaceImp& );


	    bool isMuxSettingForAlogicalEvent ( unsigned int muxSetting ) {
		return muxSetting >= c_eventRoutingSelectLogicalEventsStart &&
		    muxSetting < ( c_eventRoutingSelectLogicalEventsStart 
				   + c_NumberOfLogicalEvents );
	    }

	    unsigned int nextEnableAdrs ( unsigned int index ) { return index + ( 1 << 2 ); }

	    unsigned int enableIndexToEnableAdrs ( unsigned int index ) { 
		assert ( index >=0 && index < c_NumberOfEnableRregisters );
		return index << 2;
	    }

	    unsigned int logicalEventEnableBaseAdrs ( eLogicType logicType,
						      unsigned int  eventNumber ) {
		assert ( eventNumber >= 0 && eventNumber < c_NumberOfLogicalEvents );
		if ( eAndLogic == logicType ) return m_eventAndEnableStartAdrs[ eventNumber ];
		else return  m_eventOrEnableStartAdrs[ eventNumber ];
	    }

	    unsigned int logicalEventEnableAdrs ( eLogicType logicType,
						  unsigned int        eventNumber, 
						  unsigned int        index ) {
		return logicalEventEnableBaseAdrs ( logicType, eventNumber )
		    + enableIndexToEnableAdrs ( index );
	    }


	    unsigned int maxInstrumentEvents ( unsigned int module ) {
		return CSC::Services::Dibu::c_BpmThmbModuleNumber == module ? c_NumberOfThmbEvents
		    : c_NumberOfEventsPerInstrument;
	    }

	    unsigned int instrumentsInEventRoutingAdrs ( unsigned int module,
							 unsigned int instrument,
							 unsigned int eventNumber );

	    unsigned int instrumentsEventMask ( unsigned int intrumentNumber );
    
	    //-------------------------------------------------------------------
	    //
	    // getOneInstrumentsContributionToAlogicalEvent 
	    //     A logical event has two 115 bits of bit fields. One for each 
	    //     logical type. The bit field is used to mask which incoming 
	    //     events are used to generate the logical event. see the general 
	    //     not on events. This routine extracts the mask for a given 
	    //     instrument from the bit fileld and right justifies it.
	    //
	    // [in]   unsigned int      module,
	    // [in] unsigned int      srcInstrument,
	    // [in] eLogicType        logicType,
	    // [in] unsigned int      logicalEventNumbe
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    unsigned int
		getOneInstrumentsContributionToAlogicalEvent ( unsigned int      module,
							       unsigned int  srcInstrument,
							       eLogicType        logicType,
							       unsigned int logicalEventNumber);

	    //-------------------------------------------------------------------
	    //
	    // setOneInstrumentsContributionToAlogicalEvent 
	    //     A logical event has two 115 bits of bit fields. One for each 
	    //     logical type. The bit field is used to mask which incoming 
	    //     events are used to generate the logical event. see the general 
	    //     not on events.
	    //     This routine places the given mask for the logical event at the 
	    //     appropriate place and writes it out.
	    //
	    // [in]   unsigned int      module,
	    // [in] unsigned int      srcInstrument,
	    // [in] eLogicType        logicType,
	    // [in] unsigned int      logicalEventNumber,
	    // [in] unsigned int      oneIstrumentsEventEnable
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void 
		setOneInstrumentsContributionToAlogicalEvent ( unsigned int      module,
							       unsigned int   srcInstrument,
							       eLogicType        logicType,
							       unsigned int   logicalEventNumber,
							       unsigned int      oneIstrumentsEventEnable );

	    //-------------------------------------------------------------------
	    //
	    // addBpmLogicalEventSourceToPerSlotSyncModeMap 
	    //
	    // [in] unsigned int               module,
	    // [in] unsigned int               logicalEventNumber,
	    // [in] bool                       isSynchronous,
	    // [in] std::vector<EventsSyncModeMap>& perSlotEventsSourcesAndSyncModeMa
	    //
	    // return void  
	    //-------------------------------------------------------------------
	    //
	    void addLogicalEventSourceToPerSlotSyncModeMap ( unsigned int               module,
							     unsigned int               logicalEventNumber,
							     bool                       isSynchronous,
							     std::vector<EventsSyncModeMap>& perSlotEventsSourcesAndSyncModeMap);

	    void addEventsFromAnInstToAlogicalEvent ( unsigned int      module,
						      eLogicType        logicType,
						      unsigned int      eventNumber,
						      unsigned int      eventSrcInstrument,
						      const EventList&  eventsFromAmInstrument );

	    unsigned int getTwoEventEnableRegValues ( unsigned int module,
						      eLogicType   logicType,
						      unsigned int eventNumber,
						      unsigned int startIndex );

	    void setTwoEventEnableRegValues ( unsigned int module,
					      eLogicType   logicType,
					      unsigned int eventNumber,
					      unsigned int startIndex,
					      unsigned int evntEnableValue);


	    void setLogicalBlockSynchronousState ( unsigned int              module,
						   const EventsSyncModeMap& logicalEventSyncStateMap );

	    void setEventsComingIntoBpmSynchronousState ( unsigned int              module,
							  unsigned int              instrument,
							  const EventsSyncModeMap& inputToBpmEventSyncStateMap );

	    void setEventsGoingOutOfBpmSynchronousState ( unsigned int              module,
							  unsigned int              instrument,
							  const EventsSyncModeMap& eventOutToSyncStateMap );

	    void setPageRegister ( unsigned int module,
				   unsigned int pageNumber );


	private:

	    LTXC::Core::InstrumentInfo const *m_pInstInfo;
	    LTXC::Core::RegisterBus &     m_dmdBus;

	    unsigned int                  m_module;

	    unsigned int                  m_slot;

	    unsigned int                  m_versionInfo;

	    bool                          m_bpmAccessAble;

	    static eDmcPresentType       s_dmcPresent;

	    static eThmbPresentType       s_thmbPresent;

	    static unsigned int           m_eventOrEnableStartAdrs[ c_NumberOfLogicalEvents ];

	    static unsigned int           m_eventAndEnableStartAdrs[ c_NumberOfLogicalEvents ];

	    // the start addrs of each module in the DIBU
	    static std::map<unsigned int, unsigned int> s_moduleSpiStartAdrs;
	    
        bool                          m_regCacheEnabled; // B.Heibler 14.11.07 

        BPMSpiRegCache m_bmpSpiCache[CSC::Services::Dibu::c_BpmThmbModuleNumber+1];

	};

    } // namespace Services
} // namespace CSC

#endif // __BPM_SPI_INTERFACE_IMP_H__ 
