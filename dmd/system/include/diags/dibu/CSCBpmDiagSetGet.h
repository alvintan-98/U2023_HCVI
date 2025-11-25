#pragma once
//
//*****************************************************************************
//
//    CSCBpmDiagSetGet.h
//
//-----------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2007
//
//-----------------------------------------------------------------------------
//

#if !defined( __BPM_DIAG_SET_GET_H__ )
#define __BPM_DIAG_SET_GET_H__


#include "DIBUCardImp.h"


namespace CSC {
    namespace Diag {
	namespace Dibu {

	    class CSCBpmDiagSetGet {

	    public:
		CSCBpmDiagSetGet(unsigned int slot);

		~CSCBpmDiagSetGet ( );

		static bool isBackPlaneStarBackPlane ( );

		static bool isThmbPresent ( );

		//
		//--------------------------------------------------------------
		//
		// set the events that contribute to the AND function of a logical
		// event.
		// args
		//     unsigned int   targetLogicalEvent        // the event number whose AND logic is
		//                                             // being set. Valid value is between 0 - 15
		//     unsigned int   srcInstrument             // the instrument that is contributing
		//                                             // to the event. Valid value is between 0 - 10.
		//                                             // 10 being the thmb or external events.
		//     unsigned int  oneIstrumentsEventEnables // a bit field one bit per event. a 1 a bit field
		//                                             // indecates that the event taht corresponds to that
		//                                             // contributes to the and logic. the allowed values
		//                                             // are 0x0 - 0x3FF for instruments 0-9
		//                                             //     0x0 - 0x7FFF for the thmb
		//
		//--------------------------------------------------------------
		//
		bool setAlogicalEnventsAndSources( unsigned int module,
						   unsigned int targetLogicalEvent,
						   unsigned int srcInstrument,
						   unsigned int oneIstrumentsEventEnables );


		//
		//--------------------------------------------------------------
		//
		// get the events that contribute to the AND function of a logical
		// event
		// args
		//     unsigned int   logicalEvent      // the event number whose AND logic is
		//                                     // being examined. Valid value is between 0 - 15
		//     unsigned int   srcInstrument     // the instrument that is contributing
		//                                     // to the event. Valid value is between 0 - 10.
		//                                     // 10 being the thmb or external events.
		//
		//
		//--------------------------------------------------------------
		//
		bool getAlogicalEnventsAndSources( unsigned int   module,
						   unsigned int   logicalEvent,
						   unsigned int   srcInstrument,
						   unsigned int&  oneIstrumentsEventEnables);



		//
		//--------------------------------------------------------------
		//
		// see the note for setAlogicalEnventsAndSources and replace AND witrh Or
		//
		//--------------------------------------------------------------
		//
		bool setAlogicalEnventsOrSources( unsigned int  module,
						  unsigned int  targetLogicalEvent,
						  unsigned int  srcInstrument,
						  unsigned int  oneIstrumentsEventEnables );



		//
		//--------------------------------------------------------------
		//
		// see the note for getAlogicalEnventsAndSources and replace AND witrh Or
		//
		//--------------------------------------------------------------
		//
		bool getAlogicalEnventsOrSources( unsigned int   module,
						  unsigned int   logicalEvent,
						  unsigned int   srcInstrument,
						  unsigned int&  oneIstrumentsEventEnables);


		//
		//--------------------------------------------------------------
		//
		// set the source of an event that is going out of the bpm
		//
		// args
		//     unsigned int   targetInst      // the instrument the event going out of
		//                                   // the bpm goes to. Valid values is 0 - 10
		//                                   // 10 being the thmb
		//     unsigned int   targetEvent     // the event number whose source is being set.
		//                                   // Valid value is between 0 - 9 for none
		//                                   // thmb targets and 0 - 15 for the thmb
		//     unsigned int   srcInstrument   // the instrument that is the source of the
		//                                   // event that is being routed out to the
		//                                   // target event. Valid value is between 0 - 11.
		//                                   // 10 being the thmb or external events.
		//                                   // 11 being logical events
		//     unsigned int   sourceEvent     // the event that is routed out through the
		//                                   // target event. Valied value is between
		//				     // 0 - 9 for none thmb sources
		//                                   // and 0 - 15 for the thmb

		//
		//--------------------------------------------------------------
		//
		bool setOneEventsRouting( unsigned int   module,
					  unsigned int   targetInst,
					  unsigned int   targetEvent,
					  unsigned int   sourceInst,
					  unsigned int   sourceEvent );

		//
		//--------------------------------------------------------------
		//
		// get the source of an event that is going out of the bpm
		//
		// args
		//     unsigned int   targetInst      // the instrument the event going out of
		//                                   // the bpm goes to. Valid values is 0 - 10
		//                                   // 10 being the thmb
		//     unsigned int   targetEvent     // the event number whose source is being set.
		//                                   // Valid value is between 0 - 9 for none
		//                                   // thmb targets and 0 - 15 for the thmb
		//     unsigned int   srcInstrument   // the instrument that is the source of the
		//                                   // event that is being routed out to the
		//                                   // target event. Valid value is between 0 - 11.
		//                                   // 10 being the thmb or external events.
		//                                   // 11 being logical events
		//     unsigned int   sourceEvent     // the event that is routed out through the
		//                                   // target event. Valied value is between
		//				     // 0 - 9 for none thmb sources
		//                                   // and 0 - 15 for the thmb
		//----------------------------------------------------------------
		//
		bool getOneEventsRouting( unsigned int   module,
					  unsigned int   targetInst,
					  unsigned int   targetEvent,
					  unsigned int&  sourceInst,
					  unsigned int&  sourceEvent );

		//
		//--------------------------------------------------------------
		//
		// sets the delay of an event that is going out of the bpm
		//
		// args
		//     unsigned int   module         // the module the isntrument is in
		//
		//     unsigned int   instrument     // the target instrument that the
		//                                   // event is going to
		//                                   // target event. Valid value is between 0 - 11.
		//
		//     unsigned int   event          // the event number whose delay is being set.
		//                                   // Valid value is between 0 - 9 for none
		//                                   // thmb targets and 0 - 15 for the thmb
		//
		//     unsigned int   delayCount     // The dely count to be set
		//
		//----------------------------------------------------------------
		//
		bool setOneEventsDelay( unsigned int   module,
					unsigned int   instrumet,
					unsigned int   event,
					unsigned int   delayCount );

		//
		//--------------------------------------------------------------
		//
		// gets the delay of an event that is going out of the bpm
		//
		// args
		//     unsigned int   module         // the module the isntrument is in
		//
		//     unsigned int   instrument     // the target instrument that the
		//                                   // event is going to
		//                                   // target event. Valid value is between 0 - 11.
		//
		//     unsigned int   event          // the event number whose delay we are getting.
		//                                   // Valid value is between 0 - 9 for none
		//                                   // thmb targets and 0 - 15 for the thmb
		//
		//     unsigned int   delayCount     // The dely count to be set
		//
		//----------------------------------------------------------------
		//
		bool getOneEventsDelay( unsigned int   module,
					unsigned int   instrumet,
					unsigned int   event,
					unsigned int&  delayCount );

		//
		//--------------------------------------------------------------
		//
		// Sets the sync mode of the event going to an instrument
		//
		// args
		//     unsigned int   module         // the module the isntrument is in
		//
		//     unsigned int   instrument     // the target instrument that the
		//                                   // event is going to
		//                                   // target event. Valid value is between 0 - 11.
		//
		//     unsigned int   event          // the event number whose delay we are getting.
		//                                   // Valid value is between 0 - 9 for none
		//                                   // thmb targets and 0 - 15 for the thmb
		//
		//     bool          synchronous    // if true the event is set as synchronus
		//                                  // else it is asynchronus
		//
		//----------------------------------------------------------------
		//
		bool setSyncModeOfAnEventGoingToAnInstruemnt( unsigned int   module,
							      unsigned int   instrumet,
							      unsigned int   event,
							      bool           synchronous );

		//
		//--------------------------------------------------------------
		//
		// gets the sync mode of the event going to an instrument
		//
		// args
		//     unsigned int   module         // the module the isntrument is in
		//
		//     unsigned int   instrument     // the target instrument that the
		//                                   // event is going to
		//                                   // target event. Valid value is between 0 - 11.
		//
		//     unsigned int   event          // the event number whose delay we are getting.
		//                                   // Valid value is between 0 - 9 for none
		//                                   // thmb targets and 0 - 15 for the thmb
		//
		//     bool          synchronous    // if true the event is set as synchronus
		//                                  // else it is asynchronus
		//
		//----------------------------------------------------------------
		//
		bool getSyncModeOfAnEventGoingToAnInstruemnt( unsigned int   module,
							      unsigned int   instrumet,
							      unsigned int   event,
							      bool&          synchronous );

	    private:
		CSCBpmDiagSetGet ( );

	    private:
		CSC::Services::Dibu::DIBUCardImp*  m_dibuCardImp;

		int                                m_slot;

		CSC::Services::BPMInterface*       m_bpmInterface;

		CSC::Services::Dibu::BPMI2cInterfaceImp* m_bpmI2cInterface;

		CSC::Services::BPMSpiInterfaceImp* m_bpmSpiInterface;
	    };

	} // namespace Dibu
    } // namespace Diag
} // namespace CSC

#endif // __BPM_DIAG_SET_GET_H__
