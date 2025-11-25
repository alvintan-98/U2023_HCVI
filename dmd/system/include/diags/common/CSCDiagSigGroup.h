#pragma once
//**************************************************************
//
//  CSCDiagSigGroup.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:
//
//
//--------------------------------------------------------------
//
#ifndef __CSC_DPS_CSCDPSDIAGSIGGROUP_H__
#define __CSC_DPS_CSCDPSDIAGSIGGROUP_H__





#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentManager.h"              //    CSCInstrumentManager cl


namespace CSC {
    namespace Diag {

	    typedef std::vector<csc::teInstrumentType> InstrumentTypesVector;
	    typedef std::vector<csc::Slot> SlotList;

	    const unsigned int c_allSlots   = 0xFFFF;

	    enum SignalChannelIDs {
		SigAllChannel     = 0xFFF0,
		SigEvenChnls,     // 1
		SigOddChnls,      // 2
		SigAll4Amp,       // 3
		SigAll8Amp,       // 4
		SigAll16Amp,      // 5
		TwoSiteSigId,     // 6
		TwoSiteDibuSigId, // 7
		SigUtil_All,      // 8
		SigUtil_0,        // 9
		SigUtil_1,        // 10
		SigUtil_2,        // 11
		SigUtil_3,        // 12

		// note the value of SiglastEntry should not be allowed to
		// be more than 0xFFFF. Instade change the value of
		// SigAllChannel to be less than what it is now.

		SiglastEntry      // keep this as the last entry
	    };


	    class CSCDiagSigGroup {
	    public:
		CSCDiagSigGroup(csc::Slot slot,
				  csc::teInstrumentType instrumentTypeDesired,
				  unsigned int          numberOfSites = 3,
				  unsigned int          numberOfSgGroupPerInst = 256,
				  void*                 arg = 0);

		CSCDiagSigGroup ( const InstrumentTypesVector& instrumentTypes,
				  csc::Slot slot,
				  unsigned int                 numberOfSites = 3,
				  unsigned int                 numberOfSgGroupPerInst = 256,
				  void*                        arg = 0 );


		void loadResource ( );

		unsigned int numberOfSignals ( ) { return numebrOfInstruments ( ) *
						       m_numberOfSignalsPerInstrument; }

		unsigned int numebrOfInstruments ( ) { return m_slots.size(); }

		SlotList const &getAllSlots() { return m_slots; }

		csc::teInstrumentType getInstrumentTypeFor(csc::Slot slot);

		csc::UINT32 signalIdFor(unsigned int signal, csc::Slot slot);

		csc::UINT32 signalIdFor ( unsigned int signal );

		void setQualifiedSite ( const std::vector<int>& validSites );

	    protected:

	    private:

		CSCDiagSigGroup ( );

		CSCDiagSigGroup ( const CSCDiagSigGroup& );

		CSCDiagSigGroup& operator=(  const CSCDiagSigGroup& rhs );

		void init (const InstrumentTypesVector& instrumentTypes,
			    csc::Slot current_slot,
			    unsigned int                 numberOfSites,
			    unsigned int                 numberOfSgGroupPerInst,
			    void*                        arg );

		void createResource ( const InstrumentTypesVector& instrumentTypes,
				       csc::Slot current_slot,
				       void*                        arg);

		void getDesiredInstrumentsInSystem ( const InstrumentTypesVector& instrumentTypes,
						     SlotList &slot );

		// do not make SlotList a reference
		void createSignalIds(SlotList slots, void *arg);


		void addInstrumentToSystem ( bool&	           instrumentAdded,
					     csc::InstrumentTypeID instrumentType_ID,
					     unsigned int          userGroupStart, // where the signal group for the usesr starts
					     unsigned int          numOfSigGroup,
					     unsigned int          channCount );


		void createTwoMoreDps16Sites (  csc::UINT             resource_ID,
						csc::InstrumentTypeID instrumentType_ID,
						csc::Slot slot);

		void createDpin96SignalGroups(SlotList &slots,
						unsigned int                  site,
						csc::UINT32&                  numOfBrdsRegistered );

		void createDpin96signalIds ( csc::InstrumentTypeID instrumentType_ID,
					     csc::UINT32&          uiSignalIdAll,
					     csc::UINT32&          uiSignalIdEven,
					     csc::UINT32&          uiSignalIdOdd,
					     csc::UINT32&          uiSignalIdUtilAll,
					     csc::UINT32&          uiSignalIdUtil1,
					     csc::UINT32&          uiSignalIdUtil2,
					     csc::UINT32&          uiSignalIdUtil3,
					     csc::UINT32&          uiSignalIdUtil4 );

		void createDpin96SignalGroups ( csc::InstrumentTypeID instrumentType_ID,
						unsigned int          SITE,
						unsigned int          brdNum,
						csc::Slot             slot,
						csc::UINT32           uiSignalIAll,
						csc::UINT32&          uiSignalIdEven,
						csc::UINT32&          uiSignalIdOdd,
						csc::UINT32&          uiSignalIdUtilAll,
						csc::UINT32&          uiSignalIdUtil1,
						csc::UINT32&          uiSignalIdUtil2,
						csc::UINT32&          uiSignalIdUtil3,
						csc::UINT32&          uiSignalIdUtil4);

		void createDps16SignalGroups ( csc::InstrumentTypeID instrumentType_ID,
					       unsigned int SITE, unsigned int brdNum, csc::Slot slot);

		void createDibuSignalGroups ( csc::InstrumentTypeID instrumentType_ID,
					      unsigned int SITE, unsigned int brdNum, csc::Slot slot);

		void createSignalIdForDibuCbit ( csc::UINT32 resource_ID,
						 csc::InstrumentTypeID instrumentType_ID,
						 unsigned int site, csc::Slot slot);

		void createTwoSiteSignalIdForDibuCbit ( csc::UINT32 resource_ID,
							csc::InstrumentTypeID instrumentType_ID,
							unsigned int site, csc::Slot slot);

		void createSignalIdForDibuPowerSupply ( csc::UINT32 resource_ID,
							csc::InstrumentTypeID instrumentType_ID,
							unsigned int site, csc::Slot slot);

		void createSignalIdForDibuDibSense (  csc::UINT32 resource_ID,
						      csc::InstrumentTypeID instrumentType_ID,
						      unsigned int site, csc::Slot slot);

		void createSignalIdForDibuCalBus ( csc::UINT32 resource_ID,
						   csc::InstrumentTypeID instrumentType_ID,
						   unsigned int site, csc::Slot slot);

		void createSignalIdForDibuGpio ( csc::UINT32 resource_ID,
						 csc::InstrumentTypeID instrumentType_ID,
						 unsigned int site, csc::Slot slot);

		void createSignalIdForDibuIdProm ( csc::UINT32 resource_ID,
						   csc::InstrumentTypeID instrumentType_ID,
						   unsigned int site, csc::Slot slot);

		void createSignalIdForDibuUserI2C ( csc::UINT32 resource_ID,
						    csc::InstrumentTypeID instrumentType_ID,
						    unsigned int site, csc::Slot slot);

		void createSignalIdForDibuSpi ( csc::UINT32 resource_ID,
						csc::InstrumentTypeID instrumentType_ID,
						unsigned int site, csc::Slot slot);

		void createSignalIdForDibuCommon ( csc::UINT32 resource_ID,
						   csc::InstrumentTypeID instrumentType_ID,
						   unsigned int site, csc::Slot slot,
						   unsigned int startRsrcNum, unsigned int endRsrcNum );

		void createDVis16SignalGroups ( csc::InstrumentTypeID instrumentType_ID,
						unsigned int SITE, unsigned int brdNum, csc::Slot slot);

		csc::UINT32 createResourceId ( csc::InstrumentTypeID instrumentType_ID,
					       csc::Slot slot, csc::UINT32 brdNum);

		void createSignalIdForAllDpsOnAnInstrument ( csc::UINT32 resource_ID,
							     csc::InstrumentTypeID instrumentType_ID,
							     unsigned int          site,
							     csc::Slot slot);

		void createSignalIdForEachDpsOnAnInstrument ( csc::UINT32 resource_ID,
							      csc::InstrumentTypeID instrumentType_ID,
							      unsigned int SITE,  csc::Slot slot);

		void createSignalIdForAll4AmpDps( csc::UINT32 resource_ID,
						  csc::InstrumentTypeID instrumentType_ID,
						  unsigned int SITE, csc::Slot slot);


		void createSignalIdForEach4AmpDps ( csc::UINT32 resource_ID,
						    csc::InstrumentTypeID instrumentType_ID,
						    unsigned int SITE, csc::Slot slot);

		void createSignalIdForAll8AmpDps( csc::UINT32 resource_ID,
						  csc::InstrumentTypeID instrumentType_ID,
						  unsigned int SITE, csc::Slot slot);


		void createSignalIdForEach8AmpDps ( csc::UINT32 resource_ID,
						    csc::InstrumentTypeID instrumentType_ID,
						    unsigned int SITE, csc::Slot slot);

		void createSignalIdForAll16AmpDps( csc::UINT32 resource_ID,
						   csc::InstrumentTypeID instrumentType_ID,
						   unsigned int SITE, csc::Slot slot);

		void createSignalIdForEach16AmpDps ( csc::UINT32 resource_ID,
						     csc::InstrumentTypeID instrumentType_ID,
						     unsigned int SITE, csc::Slot slot);

		unsigned int nextFreeSigGroupNumber ( ) { return m_freeSigGroupNumber++; }

		void  addToSignalMap(csc::UINT32 signalId, unsigned int signal, csc::Slot slot);

		CSCTHConfigMap::SlotConfigMap &getSlotConfigMap(csc::Slot slot);

		 csc::InstrumentTypeID getInstrumentTypeID(csc::Slot slot);

	    private:
		static CSCDiagSigGroup*            m_diagSigGroup;

		CSCInstrumentManager*              m_IManager;

		CSCMessageDriverInterface*         m_MsgIF;

		CSCTHConfigMap*                    m_THConfig;

		CSCDPS16Type*                      m_DPS16Type;

		CSCDPS16CardImp*                   m_DPS16CardImp;

		CSCRM_ServicesResMapInterfaceImpl* m_ResMapIfImpl;

		SlotList m_slots;

		std::map<int, csc::UINT32>         m_signalIdMap;

		unsigned int                       m_numOfInstruments ;

		unsigned int                       m_numSgrp;

		unsigned int                       m_numSite;

		unsigned int                       m_freeSigGroupNumber;

		unsigned int                       m_numberOfSignalsPerInstrument;
	    };

    } // name space Diag
} // name space CSC

#endif // __CSC_DPS_CSCDPSDIAGSIGGROUP_H__
