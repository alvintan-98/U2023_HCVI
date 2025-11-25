#include "DPIN96TGImpl.h"
#include "idTranslations.h"
#include "rt_common.h"
using namespace std;
using namespace csc;
using namespace LTXC;

//#define GET_LOGIC_RAM_DEBUG
#ifdef GET_LOGIC_RAM_DEBUG
	fstream fLRout0;
#endif

std::string CSCDPIN96TGImpl::m_arrKalosNMemonicFormats[65]=
{
  "Disabled",	
	
  // Drive Formats 
  "DL",		"DH",		"DADDR_M",	"DADDR_N",	"DDG_M",	
  "DDG_N",	"DDG_O",	"DDG_P",	"DLV_M",	"DLV_N",
  "DLV_O",	"DLV_P",	"DSRC1",	"DSRC2",	"DZ",
  "DDF",		"DVHH",		"DADDR_M_",	"DADDR_N_",	"DDG_M_",
  "DDG_N_",	"DDG_O_",	"DDG_P_",	"DLV_M_",	"DLV_N_",
  "DLV_O_",	"DLV_P_",	"DSRC1_",	"DSRC2_",	"LVM_HIZ",
  
  // Compare Formats 
  "EL",		"EH",		"EADDR_M",	"EADDR_N",	"EDG_M",
  "EDG_N",	"EDG_O",	"EDG_P",	"ELV_M",	"ELV_N",
  "ELV_O",	"ELV_P",	"ESRC1",	"ESRC2",	"OW",	
  "DC",		"EM",		"EADDR_M_",	"EADDR_N_",	"EDG_M_",
  "EDG_N_",	"EDG_O_",	"EDG_P_",	"ELV_M_",	"ELV_N_",
  "ELV_O_",	"ELV_P_",	"ESRC1_",	"ESRC2_",	"ELVN_MLO",	
  "EDMDUT",	"MASK_M",	"MASK_N",	"EV"
};

inline UINT32 getByteOffs(UINT32 uiBit)
{
    //  return uiBit / BYTE_SIZE
    return (uiBit >> 3);
}   
    
inline UINT32 getBitOffs(UINT32 uiBit)
{
    return (uiBit & 0x07);
}   

inline void getDataBitByPos(unsigned char *pSrcData,unsigned char *pDesData, UINT32 uiBitPos )
{
  UINT32 uiOffset = getByteOffs( uiBitPos );
  UINT32 uiMask   = ( 1 << getBitOffs(uiBitPos));

  // 
  *pDesData =  pSrcData[uiOffset] & uiMask;
  *pDesData = *pDesData >> getBitOffs(uiBitPos);
}

CSCDPIN96TGImpl::CSCDPIN96TGImpl( Core::InstrumentInfo const * instInfo,
                                  UINT32 vpOffset,
                                  UINT32 uiSlot):
  m_uiVPOffset( vpOffset),
  m_uiSlot( uiSlot )
{
  m_pTGFmtLogRam = new CSCDPIN96TGFmtLogRam( instInfo, m_uiVPOffset );
  m_pTGFsRam     = new CSCDPIN96TGFsRam( instInfo, m_uiVPOffset );
  m_pTGTsetRam   = new CSCDPIN96TGTsetRam( instInfo, m_uiVPOffset );
  m_pTGPerRam    = new CSCDPIN96TGPerRam( instInfo );
}

CSCDPIN96TGImpl::CSCDPIN96TGImpl(  CSCDPIN96TGImpl & src )
{
  m_uiVPOffset   = src.m_uiVPOffset;
  //m_pTGFmtLogRam = src.m_pTGFmtLogRam; 
  m_pTGFmtLogRam = new CSCDPIN96TGFmtLogRam(*src.m_pTGFmtLogRam);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
  //m_pTGFsRam     = src.m_pTGFsRam;
  m_pTGFsRam = new CSCDPIN96TGFsRam(*src.m_pTGFsRam);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
  //m_pTGTsetRam   = src.m_pTGTsetRam;
  m_pTGTsetRam = new CSCDPIN96TGTsetRam(*src.m_pTGTsetRam);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
  //m_pTGPerRam    = src.m_pTGPerRam;
  m_pTGPerRam = new CSCDPIN96TGPerRam(*src.m_pTGPerRam);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
  m_uiSlot       = src.m_uiSlot;
}


CSCDPIN96TGImpl::~CSCDPIN96TGImpl()
{
  delete m_pTGFmtLogRam;
  delete m_pTGFsRam;
  delete m_pTGTsetRam;
  delete m_pTGPerRam;
}

void CSCDPIN96TGImpl::updateFromHardware()
{
  m_pTGFmtLogRam->updateFromHardware();
  m_pTGFsRam->updateFromHardware();
  m_pTGTsetRam->updateFromHardware();
  m_pTGPerRam->updateFromHardware();
}

void CSCDPIN96TGImpl::updateFromHardware( vector<csc::Channel> &vecChannel)
{
  m_pTGFmtLogRam->updateFromHardware(vecChannel);
  m_pTGFsRam->updateFromHardware(vecChannel);
  m_pTGTsetRam->updateFromHardware(vecChannel);
  m_pTGPerRam->updateFromHardware();
}

double CSCDPIN96TGImpl::getTGResolution()
{
    return RtActivePeriod::Instance()->getActivePeriodLSB();
}

csc::UINT32 CSCDPIN96TGImpl::getTset( UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge )
{
  UINT32 tsetVal;
  m_pTGTsetRam->getTsetValue(chanNum, offset, tgEdge, tsetVal);
  return tsetVal;
}

csc::UINT32 CSCDPIN96TGImpl::getTsetRaw( UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge )
{
  UINT32 tsetVal = 0;
  m_pTGTsetRam->getTsetRawValue(chanNum, offset, tgEdge, tsetVal );
  return tsetVal;
}

void CSCDPIN96TGImpl::getTset( csc::UINT32 chanNum, csc::UINT32 offset, 
			vector<csc::keTG_Edge> &edgeLst,
			vector<UINT32> &tsetValueLst )
{
  m_pTGTsetRam->getTsetValue(chanNum, offset, edgeLst, tsetValueLst );
}


csc::UINT32 CSCDPIN96TGImpl::getPeriodRawVal( csc::UINT32 offset )
{
  UINT32 perVal = 0x0;
  m_pTGPerRam->getPerValue(offset, perVal);
  return perVal;
}


dpin96::keTG_Fmt CSCDPIN96TGImpl::getFset_DD( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge )
{
  UINT32 index= m_pTGFsRam->getFsRamIndex( chanNum, offset, tgEdge );
  dpin96::keTG_Fmt tgFmt;
  m_pTGFmtLogRam->getFmt_DD( chanNum, index, tgFmt );
  return tgFmt;
}
 
dpin96::keTG_Fmt CSCDPIN96TGImpl::getFset_HIZ( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge )
{
  UINT32 index= m_pTGFsRam->getFsRamIndex( chanNum, offset, tgEdge );
  dpin96::keTG_Fmt tgFmt;
  m_pTGFmtLogRam->getFmt_HIZ( chanNum, index, tgFmt );
  return tgFmt;
}


dpin96::keTG_Fmt CSCDPIN96TGImpl::getFset_IgnFail( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge )
{
  UINT32 index= m_pTGFsRam->getFsRamIndex( chanNum, offset, tgEdge );
  dpin96::keTG_Fmt tgFmt;
  m_pTGFmtLogRam->getFmt_IgnFail( chanNum, index, tgFmt );
  return tgFmt;
}
dpin96::keTG_Fmt CSCDPIN96TGImpl::getFset_HiCmp( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge)
{
  UINT32 index= m_pTGFsRam->getFsRamIndex( chanNum, offset, tgEdge );
  dpin96::keTG_Fmt tgFmt;
  m_pTGFmtLogRam->getFmt_HiCmp( chanNum, index, tgFmt );
  return tgFmt;
}
dpin96::keTG_Fmt CSCDPIN96TGImpl::getFset_LoCmp( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge)
{
  UINT32 index= m_pTGFsRam->getFsRamIndex( chanNum, offset, tgEdge );
  dpin96::keTG_Fmt tgFmt;
  m_pTGFmtLogRam->getFmt_LoCmp( chanNum, index, tgFmt );
  return tgFmt;
}
dpin96::keTG_Fmt CSCDPIN96TGImpl::getFset_OpWnd( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge)
{
  UINT32 index= m_pTGFsRam->getFsRamIndex( chanNum, offset, tgEdge );
  dpin96::keTG_Fmt tgFmt;
  m_pTGFmtLogRam->getFmt_OpWnd( chanNum, index, tgFmt );
  return tgFmt;
}


csc::UINT32 CSCDPIN96TGImpl::getFset_DrvExp( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge )
{
  UINT32 index= m_pTGFsRam->getFsRamIndex( chanNum, offset, tgEdge );
  return (m_pTGFmtLogRam->getFmt_DrvExp( chanNum, index ));
}


void CSCDPIN96TGImpl::convVecDataToDrvData( CSCCP_VecDataCol *pVecDataCol, 
					    CSCCP_DrvDataCol *pDrvDataCol)
{
  std::map<csc::VecMemAddr, CSCCP_VecData*> mapVecAddrToData;
  std::map<csc::VecMemAddr, CSCCP_VecData*>::iterator mapIter;
  pVecDataCol->getVecData( mapVecAddrToData );


  for( mapIter  = mapVecAddrToData.begin();
       mapIter != mapVecAddrToData.end();
       ++mapIter ) {
    UINT32 tSetOffset = mapIter->second->getTSet();
    UINT32 fSetOffset = mapIter->second->getFSet();
    UINT32 dataBitLen = mapIter->second->getBuffSizeInBit();
    UINT32 dataByteLen= mapIter->second->getBuffSizeInByte();
    
    unsigned char *pSrcDataM = new unsigned char[dataByteLen + 1 ];
    unsigned char *pSrcDataN = new unsigned char[dataByteLen + 1 ];
    unsigned char *pSrcDataO = new unsigned char[dataByteLen + 1 ];

    unsigned char dataM;
    unsigned char dataN;
    unsigned char dataO;

    UINT32 data_DD;
    UINT32 data_HiZ;

    mapIter->second->getBuffA( pSrcDataM, dataBitLen );
    mapIter->second->getBuffB( pSrcDataN, dataBitLen );
    mapIter->second->getBuffC( pSrcDataO, dataBitLen );
    
    
    csc::UINT32 tSetVal;
    csc::UINT32 drvExp;
    dpin96::keTG_Fmt HiZ_Fmt;
    dpin96::keTG_Fmt DD_Fmt;
    
    std::vector<csc::Channel> vecChannel;
    std::vector<csc::Channel>::iterator iterChan;
    UINT32 uiBitPos;
    bool DD_prev_neg_flag  = true;
    bool HIZ_prev_neg_flag = true;
 
    pDrvDataCol->getVecChannel( vecChannel );

    CSCCP_DrvData *pDrvData = new CSCCP_DrvData( ); 
    pDrvDataCol->insertDrvData( mapIter->first , pDrvData ); 

    for( iterChan  = vecChannel.begin(), uiBitPos =0;
	 iterChan != vecChannel.end();
	 ++iterChan, ++uiBitPos ) {
      CSCCP_DrvData_Chan *pDataChan = new CSCCP_DrvData_Chan();
      pDrvData->insert( *iterChan, pDataChan );

      pDataChan->setChan( *iterChan );
      
      getDataBitByPos( pSrcDataM, &dataM, uiBitPos );
      getDataBitByPos( pSrcDataN, &dataN, uiBitPos );
      getDataBitByPos( pSrcDataO, &dataO, uiBitPos );
      
      csc::keTG_Edge tgEdge;
      for( tgEdge = csc::keTG_Edge_First; tgEdge <= csc::keTG_Edge_Last; ) {
	
	tSetVal = getTsetRaw( *iterChan,  tSetOffset, tgEdge );
	HiZ_Fmt = getFset_HIZ( 0, fSetOffset, tgEdge );
	DD_Fmt  = getFset_DD(  0, fSetOffset, tgEdge );
	drvExp  = getFset_DrvExp( *iterChan, fSetOffset, tgEdge );
	CSCCP_DrvData_Edge *pDataEdge = new CSCCP_DrvData_Edge();
	//pDataEdge->setTsetTime( tSetVal );
	if( drvExp ) {
	  // drive
	  DD_prev_neg_flag  = convDD_Fmt( dataM, dataN, dataO, DD_Fmt, data_DD );
	  HIZ_prev_neg_flag = convHIZ_Fmt( dataM, dataN, dataO, HiZ_Fmt, data_HiZ );
	  
	 
	  if( DD_prev_neg_flag == false &&
	      HIZ_prev_neg_flag == false ) {
	    //skip do noting
	    delete pDataEdge;
	    pDataEdge = 0;
	    
	  } else if ( DD_prev_neg_flag == true &&
		      HIZ_prev_neg_flag == true   ) {
	    // DL  DH 
	    pDataEdge->setDD_data( (char) data_DD );
	    pDataEdge->setHIZ_data( (char)data_HiZ);
	    
	  } else if ( DD_prev_neg_flag == true &&
		      HIZ_prev_neg_flag == false ) {
	    // DLVN or DLVN_
	    
	    // Non First Edge for previous event
	    //if( tgEdge != dpin96::keTG_Edge_First ) {
	    //  keTG_Edge tgTempEdge = (dpin96::keTG_Edge )(tgEdge + 1);
	    //  HiZ_Fmt = getFset_HIZ( 0, fSetOffset, tgTempEdge ); 
	    //  HIZ_prev_neg_flag = convHIZ_Fmt( dataM, dataN, dataO, HiZ_Fmt, data_HiZ );
	    //  pDataEdge->setHIZ_data( (char) data_HiZ );
	    //} else {
	    //  pDrvDataCol->getPreviousEvent( mapIter->first, *iterChan, tgEdge, pDataEdge );
	    //}

	    if( pDrvDataCol->getPreviousEvent( mapIter->first, *iterChan, 
					       tgEdge, pDataEdge) == false ) {
	      pDataEdge->setHIZ_data( (char) 0 );
	    }
	    pDataEdge->setDD_data( (char) data_DD );
	   

	    //pDataEdge->setHIZ_data( (char) data_HiZ);	   
	  } else if ( DD_prev_neg_flag == false &&
		      HIZ_prev_neg_flag == true ) {
	    // LVM_HZ

	    // Non First Edge for previous event
	    //if( tgEdge != dpin96::keTG_Edge_First ) {
	    //  keTG_Edge tgTempEdge = (dpin96::keTG_Edge )(tgEdge + 1);
	    //  DD_Fmt = getFset_DD( 0, fSetOffset, tgTempEdge ); 
	    //  DD_prev_neg_flag = convDD_Fmt( dataM, dataN, dataO, DD_Fmt, data_DD );
	    //  pDataEdge->setDD_data( (char) data_DD );
	    // } else {
	    //  pDrvDataCol->getPreviousEvent( mapIter->first, *iterChan, tgEdge, pDataEdge );
	    //  pDataEdge->setDD_data( (char) data_DD );
	    //}


	    if( pDrvDataCol->getPreviousEvent( mapIter->first, *iterChan,
					       tgEdge, pDataEdge ) == false ){
	      pDataEdge->setDD_data( (char) 0 );
	    }
	    pDataEdge->setHIZ_data( (char) data_HiZ);


	   
	  }

	 
	  pDataEdge->setTsetTime( tSetVal );
	  pDataChan->insert( tgEdge, pDataEdge );

	  
	} else {

	  // strobing
	  delete pDataEdge;
	  pDataEdge = 0;
	  
	}

	
	tgEdge = (csc::keTG_Edge )(tgEdge + 1);


	
	
      } // end of edge
    //pDrvData->insert( *iterChan, pDataChan );
    } // end of iterChan
    



    delete []pSrcDataM;
    delete []pSrcDataN;
    delete []pSrcDataO;
    //pDrvDataCol->insertDrvData( mapIter->first , pDrvData ); 
  } // end of dataCol

  updateSeqVecDataToDrvData( pVecDataCol, pDrvDataCol );
}

void CSCDPIN96TGImpl::updateSeqVecDataToDrvData( CSCCP_VecDataCol *pVecDataCol,
				CSCCP_DrvDataCol *pDrvDataCol )
{
  std::map<csc::VecMemAddr, CSCCP_VecData*> mapVecAddrToData;
  std::map<csc::VecMemAddr, CSCCP_VecData*>::iterator mapIter;
  pVecDataCol->getVecData( mapVecAddrToData );
  csc::UINT32 period;

  pDrvDataCol->setPeriodResolution( getTGResolution() );
  for( mapIter  = mapVecAddrToData.begin();
       mapIter != mapVecAddrToData.end();
       ++mapIter ) {

    // get period data from hardware
    period = getPeriodRawVal( mapIter->second->getTSet() );
    pDrvDataCol->insertPeriod( mapIter->first, period );
  }

}

void CSCDPIN96TGImpl::convVecDataToWaveScheme( csc::UINT32 siteNum,
					       CSCCP_VecDataCol *pVecDataCol,
					       vector<SignalID> &vecElementalSigID,
					       vector<csc::Channel> &vecChannel,
					       CSCWaveSchemePerSite *pSchemePerSite )
{

#ifdef GET_LOGIC_RAM_DEBUG
	fLRout0.open("LogicRam.txt", fstream::out);
#endif
  pSchemePerSite->setSite( siteNum );
  CSCWaveSchemeCycleCollection *pCycleCollection = pSchemePerSite->getCycleCollection();
  //pSchemePerSite->setCycleCollection( pCycleCollection );
  pSchemePerSite->setPeriodResolution( getTGResolution() );
  construct_cycleCollection( pVecDataCol,
			     vecElementalSigID,
			     vecChannel,
			     pSchemePerSite,
			     pCycleCollection  );



#ifdef GET_LOGIC_RAM_DEBUG
	fLRout0.close();
#endif
}


bool CSCDPIN96TGImpl::construct_cycleCollection( CSCCP_VecDataCol *pVecDataCol,
						 vector<SignalID> &vecElementalSigID,
						 vector<csc::Channel> &vecChannel,
						 CSCWaveSchemePerSite *pSchemePerSite, 
						 CSCWaveSchemeCycleCollection *pCycleCollection)

{

  std::map<csc::VecMemAddr, CSCCP_VecData*> mapVecAddrToData;
  std::map<csc::VecMemAddr, CSCCP_VecData*>::iterator mapIter;
  pVecDataCol->getVecData( mapVecAddrToData );
  CycleCount cycCnt =0;
  for( mapIter  = mapVecAddrToData.begin(), cycCnt = mapIter->first;
       mapIter != mapVecAddrToData.end();
       ++mapIter ) {
    
    CSCWaveSchemePerCycle *pSchemeCycle = pCycleCollection->getPerCycle( cycCnt );
    if( pSchemeCycle ) {
      if( construct_cycle( mapIter->second,
			   cycCnt,
			   vecElementalSigID,
			   vecChannel,
			   pSchemePerSite,
			   pSchemeCycle) == false ) {
	
	pCycleCollection->remove( cycCnt );
//#define ERROR_DEBUG
#ifdef ERROR_DEBUG
	cout << "Error::DPIN96TGImpl::construct_cycleCollection" << cycCnt << endl;
#endif
	return false;
      }
    }else {
#ifdef ERROR_DEBUG
      cout << "Error::DPIN96TGImpl::construct_cycleCollection can not find cycle" << cycCnt << endl;
#endif
    }
    cycCnt++;            
  }
  return true;
}


bool CSCDPIN96TGImpl::construct_cycle( CSCCP_VecData *pVecData,
				       CycleCount currCyc,
				       vector<SignalID> &vecSignal,
				       vector<Channel> &vecChannel,
				       CSCWaveSchemePerSite *pSchemePerSite, 
                                       CSCWaveSchemePerCycle *pSchemeCycle)
{

  UINT32 tSetOffset = pVecData->getTSet();
  UINT32 dataBitLen = pVecData->getBuffSizeInBit();
  UINT32 dataByteLen= pVecData->getBuffSizeInByte();
  
  unsigned char *pSrcDataM = new unsigned char[dataByteLen + 1 ];
  unsigned char *pSrcDataN = new unsigned char[dataByteLen + 1 ];
  unsigned char *pSrcDataO = new unsigned char[dataByteLen + 1 ];
  
  unsigned char dataM;
  unsigned char dataN;
  unsigned char dataO;
  
  
  pVecData->getBuffA( pSrcDataM, dataBitLen );
  pVecData->getBuffB( pSrcDataN, dataBitLen );
  pVecData->getBuffC( pSrcDataO, dataBitLen );

  vector<SignalID>::const_iterator sig_iter;
  vector<Channel>::const_iterator chan_iter;
  
  UINT32 uiBitPos =0;
  for( sig_iter = vecSignal.begin(), chan_iter = vecChannel.begin();
       sig_iter != vecSignal.end();
       ++sig_iter, ++chan_iter ) {
    
    //CSCWaveSchemePerSignals *pSchemeSignals = new CSCWaveSchemePerSignals;
    //pSchemeCycle->insert( *sig_iter, pSchemeSignals );
    getDataBitByPos( pSrcDataM, &dataM, uiBitPos );
    getDataBitByPos( pSrcDataN, &dataN, uiBitPos );
    getDataBitByPos( pSrcDataO, &dataO, uiBitPos );
    
    CSCWaveSchemePerSignals *pSchemeSignals = pSchemeCycle->getPerSignal( *sig_iter );
    if( pSchemeSignals ) {
      if( construct_signals(pVecData,
			    currCyc,
			    *sig_iter,
			    dataM,
			    dataN,
			    dataO,
			    *sig_iter,
			    *chan_iter,
			    pSchemePerSite,
			    pSchemeSignals ) == false ) {
	
	pSchemeCycle->remove( *sig_iter );    
#ifdef ERROR_DEBUG
	cout << "Error::DPIN96TGImpl::construct_cycle signals resul Sig ID " << *sig_iter << endl;
#endif
	return false;
      }
    }else {
#ifdef ERROR_DEBUG
      cout << "Error::DPIN96TGImpl::construct_cycle can not find sig ID " << *sig_iter << endl;
#endif      
    }
    uiBitPos++;
  }

  
  delete []pSrcDataM;
  delete []pSrcDataN;
  delete []pSrcDataO;    

  UINT32 period = getPeriodRawVal(  tSetOffset );
  pSchemeCycle->setPeriod( period );  

  return true;

}


bool CSCDPIN96TGImpl::construct_signals(CSCCP_VecData*  pVecData,
					csc::CycleCount currCyc,
					csc::SignalID elemSigID,
					csc::UINT08 dataM,
					csc::UINT08 dataN,
					csc::UINT08 dataO,
					csc::SignalID sigID,
					csc::Channel chanNum,
					CSCWaveSchemePerSite *pSchemePerSite,
					CSCWaveSchemePerSignals *pSchemeSignal )
{

  UINT32 tSetOffset = pVecData->getTSet();
  UINT32 fSetOffset = pVecData->getFSet();
  
  
  //CSCWaveSchemePerElemental *pSchemeElemental = new CSCWaveSchemePerElemental();
  //pSchemeSignal->insert( sigID, pSchemeElemental );
  CSCWaveSchemePerElemental *pSchemeElemental = pSchemeSignal->getElemental( elemSigID );
  if( pSchemeElemental ) {
    if( construct_elemental( currCyc,
			     elemSigID, 
			     chanNum,
			     dataM, 
			     dataN, 
			     dataO,
			     fSetOffset,
			     tSetOffset,
			     sigID,
			     pSchemePerSite,
			     pSchemeElemental) == false ) {
      pSchemeSignal->remove( sigID );
#ifdef ERROR_DEBUG
      cout << "Error::DPIN96TGImpl::construct_signals elemental signal ID " << elemSigID << endl;
#endif
      return false;
    }
  }else {
#ifdef ERROR_DEBUG
    cout << "Error::DPIN96TGImp can not find elemental ID" << elemSigID << endl;
#endif
  }

  return true;
}


bool CSCDPIN96TGImpl::construct_elemental(CycleCount currCyc,
					  SignalID elemSigID, 
					  UINT32 chanNum,
					  UINT08 dataM, 
					  UINT08 dataN, 
					  UINT08 dataO,
					  UINT32 fSetOffset,
					  UINT32 tSetOffset,
					  csc::SignalID sigID,
					  CSCWaveSchemePerSite *pSchemePerSite,
					  CSCWaveSchemePerElemental *pSchemeElemental)
{
  csc::keTG_Edge tgEdge;
  for( tgEdge = csc::keTG_Edge_First; tgEdge <= csc::keTG_Edge_Last; ) {
    //CSCWaveSchemePerEvent *pWaveEvent = new CSCWaveSchemePerEvent();
    //pSchemeElemental->insert( tgEdge, pWaveEvent );
    CSCWaveSchemePerEvent *pWaveEvent = pSchemeElemental->getEdgeData( tgEdge );
    pSchemeElemental->setChan( chanNum );
    pSchemeElemental->setElementalSig(sigID);

    ResID resID;
    setSlotInResID(resID, (UINT32) m_uiSlot);

    InstrumentTypeID typeID;
    setInstrumentType(typeID, keInstrumentType_DPin96);
    setInstrumentVersion(typeID, 0);
    setInstrumentIDInResID(resID,  typeID);
    
    pSchemeElemental->setResID( resID );
    if( pWaveEvent ) {
      if( construct_edge( currCyc,
			  elemSigID,
			  chanNum, 
			  dataM, 
			  dataN, 
			  dataO,
			  fSetOffset, 
			  tSetOffset, 
			  tgEdge,
			  pSchemePerSite,
			  pWaveEvent) == false ) {
	pSchemeElemental->remove( tgEdge );
	return false;
      }	  
      tgEdge = (csc::keTG_Edge )(tgEdge + 1);
    }
  }
  return true;
}

bool CSCDPIN96TGImpl::construct_edge(CycleCount currCyc,
				     SignalID elemSigID,
				     UINT32 chanNum,
				     UINT08 dataM, 
				     UINT08 dataN, 
				     UINT08 dataO,
				     UINT32 fSetOffset,
				     UINT32 tSetOffset,
				     csc::keTG_Edge tgEdge,
				     CSCWaveSchemePerSite *pSchemePerSite,
				     CSCWaveSchemePerEvent *pSchemeEvent)
{
  bool DD_conv_flag  = true;
  bool HiZ_conv_flag = true; 

  UINT32 tempChanNum = chanNum;


  dpin96::keTG_Fmt HiZ_Fmt = getFset_HIZ( tempChanNum, fSetOffset, tgEdge );
  dpin96::keTG_Fmt DD_Fmt  = getFset_DD(  tempChanNum, fSetOffset, tgEdge );

  dpin96::keTG_Fmt HiCmp_Fmt= getFset_HiCmp( tempChanNum, fSetOffset, tgEdge);
  dpin96::keTG_Fmt LoCmp_Fmt= getFset_LoCmp( tempChanNum, fSetOffset, tgEdge);
  dpin96::keTG_Fmt IgnFail_Fmt= getFset_IgnFail( tempChanNum, fSetOffset, tgEdge);

  dpin96::keTG_Fmt OpWnd_Fmt= getFset_OpWnd( tempChanNum, fSetOffset, tgEdge);
  //dpin96::keTG_Fmt ClWnd_Fmt= getFset_ClWnd( tempChanNum, fSetOffset, tgEdge);

  UINT32 tSetVal = getTsetRaw( tempChanNum,  tSetOffset, tgEdge );
  UINT32 drvExp  = getFset_DrvExp( tempChanNum, fSetOffset, tgEdge );

#ifdef GET_LOGIC_RAM_DEBUG
if(currCyc <=40){
dpin96::keTG_Fmt ClWnd_Fmt= getFset_ClWnd( tempChanNum, fSetOffset, tgEdge);
UINT32 index= m_pTGFsRam->getFsRamIndex( chanNum, fSetOffset, tgEdge );
OMNI_TG_Fmt pOmniTGFmt;
fLRout0<< showbase << dec;
fLRout0 <<"Chan="<<chanNum<<",currCyc="<< currCyc<<",tset="<<tSetOffset<<",fset=" <<fSetOffset;
fLRout0 <<",edge="<<tgEdge<<",tSetVal="<<((tSetVal/512)*10)<<"ns"<<",LogRamindex="<< index <<endl;
fLRout0 << hex << showbase<<setw(8)<<"drvExp="<< drvExp <<"HiCmp_Fmt="<< HiCmp_Fmt <<",LoCmp_Fmt="<<LoCmp_Fmt<<", DD_Fmt="<< DD_Fmt<<",HiZ_Fmt="<<HiZ_Fmt;
fLRout0 <<",IgnFail="<<IgnFail_Fmt<<",ClWnd="<<ClWnd_Fmt<<",OpWnd="<<OpWnd_Fmt<<endl;

//getFset(chanNum, fSetOffset, tgEdge, &pOmniTGFmt );

}
#endif

  UINT08 data_DD=0;
  UINT08 data_HiZ=0;
  UINT08 prev_DD=0;
  UINT08 prev_HiZ=0;
  
  DD_conv_flag  = conv_Fmt( dataM, dataN, dataO, DD_Fmt, data_DD, prev_DD );
  HiZ_conv_flag = conv_Fmt( dataM, dataN, dataO, HiZ_Fmt, data_HiZ, prev_HiZ );
  
  if((DD_conv_flag == false) ||
     (HiZ_conv_flag == false) ) {
    cerr << "Cycle Event conversion error on edge="<<tgEdge << endl;
    return false;
  }
  
  CSCWaveSchemePerEvent *pPrevEvent;
  
  switch(prev_DD) {
  case 0:
    data_DD = data_DD & 0x1;
    pSchemeEvent->setForce( data_DD );
    break;
  case 1:
    // assign previous event
      pPrevEvent = pSchemePerSite->getLastEvent( currCyc, elemSigID, elemSigID, tgEdge);
      if( pPrevEvent ) {
	data_DD =pPrevEvent->getForce();
	data_DD = data_DD & 0x1;
      } else {
	data_DD = 0x0;
      }
      pSchemeEvent->setForce( data_DD );
      break;
  case 2:
    // assign reverse previous event
    pPrevEvent = pSchemePerSite->getLastEvent( currCyc, elemSigID, elemSigID, tgEdge);
    if( pPrevEvent ) {
      data_DD =pPrevEvent->getForce();
      data_DD = ~data_DD;
      data_DD = data_DD & 0x1;
    } else {
      data_DD = 0x0;
    }
    pSchemeEvent->setForce( data_DD );
    break;
  }
  
  switch(prev_HiZ) {
  case 0:
    pSchemeEvent->setInhibit( data_HiZ );
    break;
  case 1:
    // assign previous event
    pPrevEvent = pSchemePerSite->getLastEvent( currCyc, elemSigID, elemSigID, tgEdge);
    if( pPrevEvent ) {
      data_HiZ = pPrevEvent->getInhibit();
    } else {
	data_HiZ = 0;
    }

    pSchemeEvent->setInhibit( data_HiZ );
    break;
  case 2:
      // assign reverse prev
    pPrevEvent = pSchemePerSite->getLastEvent( currCyc, elemSigID, elemSigID, tgEdge);
    if( pPrevEvent ) {
      data_HiZ = pPrevEvent->getInhibit();
      data_HiZ = ~data_HiZ;
    } else {
      data_HiZ = 0;
    }
    pSchemeEvent->setInhibit( data_HiZ );
    break;
  }
  if( data_HiZ ) {
    pSchemeEvent->setInhibit( 0x1 );
    pSchemeEvent->setMask( 0x3 );
  }

  if( drvExp ) {
    // FICM defined table
    pSchemeEvent->setMask( 0x1 );
    
  } else {
    // strobing
    // DC
    // DLVM_MLO
    // EV
    // EM

    // FICM define table
    pSchemeEvent->setMask( 0x0 );
    pSchemeEvent->setInhibit( 0x1 );

    UINT08 data_CmpLow=0;
    UINT08 data_CmpHi=0;
    UINT08 data_CmpWndLow=0;
    UINT08 data_IgnFail=0;

    UINT08 prev_CmpLow=0;
    UINT08 prev_CmpHi=0;
    UINT08 prev_CmpWndLow=0;
    UINT08 prev_IgnFail=0;

    conv_Fmt( dataM, dataN, dataO, LoCmp_Fmt, data_CmpLow, prev_CmpLow );
    conv_Fmt( dataM, dataN, dataO, HiCmp_Fmt, data_CmpHi,  prev_CmpHi );
    conv_Fmt( dataM, dataN, dataO, OpWnd_Fmt, data_CmpWndLow, prev_CmpWndLow);
    conv_Fmt( dataM, dataN, dataO, IgnFail_Fmt, data_IgnFail, prev_IgnFail);

    if( data_IgnFail ) {
      // DC
      pSchemeEvent->setMask( 0x1 );
      pSchemeEvent->setInhibit( 0x3 );
    }

    if( (data_CmpLow == 0 ) && (data_CmpHi == 0 ) ) {
      // Compare low strobe
      pSchemeEvent->setCompare( 0x0 );
    } else if( (data_CmpLow != 0 ) && (data_CmpHi == 0 ) ) {
      // Compare Mid band
      pSchemeEvent->setCompare( 0x1 );
    } else if( (data_CmpLow == 0 ) && (data_CmpHi != 0 )){
      // Compare Valid
      pSchemeEvent->setCompare( 0x2);
    } else if((data_CmpLow != 0) && (data_CmpHi != 0)){
      // Compare High
      pSchemeEvent->setCompare( 0x3 );
    }

    //setFICM_mask( dataM, dataN, dataO, IgnFail_fmt, pSchemeEvent );
  }

  pSchemeEvent->setTG_Edge( tgEdge );
  pSchemeEvent->setTsetTime(tSetVal);

  return true;
}


bool CSCDPIN96TGImpl::convDD_Fmt( unsigned char dataM, unsigned char dataN, unsigned char dataO, 
				  dpin96::keTG_Fmt DD_Fmt, csc::UINT32 &resData )
{
 
  UINT32 mask    = 0x1;
  switch( DD_Fmt ){
  case dpin96::keTG_Fmt_L:
    resData = 0;
    break;
  case dpin96::keTG_Fmt_H:
    resData = 1;
    break;
  case dpin96::keTG_Fmt_ADDR_M:
  case dpin96::keTG_Fmt_ADDR_N:    
  case dpin96::keTG_Fmt_DG_M:    
  case dpin96::keTG_Fmt_DG_N:
  case dpin96::keTG_Fmt_DG_O:
  case dpin96::keTG_Fmt_DG_P:
    return false;
    break;
  case dpin96::keTG_Fmt_LV_M:
    resData = (UINT32) dataM & mask;
    break;
  case dpin96::keTG_Fmt_LV_M_:
    resData = (UINT32) ((~dataM) & mask);
    break;
  case dpin96::keTG_Fmt_LV_N:  
    resData = (UINT32) dataN & mask;
    break;
  case dpin96::keTG_Fmt_LV_N_:
    resData = (UINT32) ((~dataN) & mask);
    break;
  case dpin96::keTG_Fmt_LV_O:
    resData = (UINT32) dataO & mask;
    break;
  case dpin96::keTG_Fmt_LV_O_:
    resData = (UINT32) ((~dataO) & mask);
    break;
  case dpin96::keTG_Fmt_LV_P:
    
  case dpin96::keTG_Fmt_SRC1:
  case dpin96::keTG_Fmt_SRC2:
  case dpin96::keTG_Fmt_Fail_Mux:        
	    
  case dpin96::keTG_Fmt_L_:
  case dpin96::keTG_Fmt_H_:
  case dpin96::keTG_Fmt_ADDR_M_:
  case dpin96::keTG_Fmt_ADDR_N_:
    
  case dpin96::keTG_Fmt_DG_M_:     
  case dpin96::keTG_Fmt_DG_N_:
  case dpin96::keTG_Fmt_DG_O_:
  case dpin96::keTG_Fmt_DG_P_:
    
  case dpin96::keTG_Fmt_LV_P_:
    
  case dpin96::keTG_Fmt_SRC1_:
  case dpin96::keTG_Fmt_SRC2_:
  case dpin96::keTG_Fmt_Fail_Mux_:      
    break;
  case dpin96::keTG_Fmt_Previous:
  case dpin96::keTG_Fmt_Previous_:
    return false;
    break;
  case dpin96::keTG_Fmt_NumberOf_TG_Fmt:
    return false;
    break;

    
  }
  return true;
}

bool CSCDPIN96TGImpl::convHIZ_Fmt( unsigned char dataM, unsigned char dataN, unsigned char dataO, 
				   dpin96::keTG_Fmt HIZ_Fmt, csc::UINT32 &resData )
{
  UINT32 mask    = 0x1;
  switch( HIZ_Fmt ){
  case dpin96::keTG_Fmt_L:
    resData = 0;
    break;
  case dpin96::keTG_Fmt_H:
    resData = 1;
    break;
  case dpin96::keTG_Fmt_ADDR_M:
  case dpin96::keTG_Fmt_ADDR_N:
    
  case dpin96::keTG_Fmt_DG_M:    
  case dpin96::keTG_Fmt_DG_N:
  case dpin96::keTG_Fmt_DG_O:
  case dpin96::keTG_Fmt_DG_P:
    
  case dpin96::keTG_Fmt_LV_M:
    resData = (UINT32) dataM & mask;
    break;
  case dpin96::keTG_Fmt_LV_N:  
    resData = (UINT32) dataN & mask;
    break;
  case dpin96::keTG_Fmt_LV_O:
    resData = (UINT32) dataO & mask;
    break;
  case dpin96::keTG_Fmt_LV_P:
    return false;
    break;
  case dpin96::keTG_Fmt_SRC1:
  case dpin96::keTG_Fmt_SRC2:
  case dpin96::keTG_Fmt_Fail_Mux:      
    return false;
    break;
  case dpin96::keTG_Fmt_Previous:        
    return false;
    break;
  case dpin96::keTG_Fmt_L_:
    resData = 1;
    break;
  case dpin96::keTG_Fmt_H_:
    resData = 0;
    break;
  case dpin96::keTG_Fmt_ADDR_M_:
  case dpin96::keTG_Fmt_ADDR_N_:
    
  case dpin96::keTG_Fmt_DG_M_:     
  case dpin96::keTG_Fmt_DG_N_:
  case dpin96::keTG_Fmt_DG_O_:
  case dpin96::keTG_Fmt_DG_P_:
    return false;
    break;
  case dpin96::keTG_Fmt_LV_M_:
  case dpin96::keTG_Fmt_LV_N_:  
  case dpin96::keTG_Fmt_LV_O_:
  case dpin96::keTG_Fmt_LV_P_:
    break;
  case dpin96::keTG_Fmt_SRC1_:
  case dpin96::keTG_Fmt_SRC2_:
  case dpin96::keTG_Fmt_Fail_Mux_:      
    return false;
    break;
  case dpin96::keTG_Fmt_Previous_:
    return false;
    break;
  case dpin96::keTG_Fmt_NumberOf_TG_Fmt:
    return false;
    break;
  }
  return true;

}


bool CSCDPIN96TGImpl::conv_Fmt( unsigned char dataM, unsigned char dataN, unsigned char dataO, 
				dpin96::keTG_Fmt data_Fmt, csc::UINT08 &resData,
				UINT08& prev_flag)
{
 
  prev_flag      = 0;
  UINT32 mask    = 0x1;
  switch( data_Fmt ){
  case dpin96::keTG_Fmt_L:
    resData = 0;
    break;
  case dpin96::keTG_Fmt_H:
    resData = 1;
    break;
  case dpin96::keTG_Fmt_ADDR_M:
  case dpin96::keTG_Fmt_ADDR_N:    
  case dpin96::keTG_Fmt_DG_M:    
  case dpin96::keTG_Fmt_DG_N:
  case dpin96::keTG_Fmt_DG_O:
  case dpin96::keTG_Fmt_DG_P:
    return false;
    break;
  case dpin96::keTG_Fmt_LV_M:
    resData = (UINT32) dataM & mask;
    break;
  case dpin96::keTG_Fmt_LV_M_:
    resData = (UINT32) ((~dataM) & mask);
    break;
  case dpin96::keTG_Fmt_LV_N:  
    resData = (UINT32) dataN & mask;
    break;
  case dpin96::keTG_Fmt_LV_N_:
    resData = (UINT32) ((~dataN) & mask);
    break;
  case dpin96::keTG_Fmt_LV_O:
    resData = (UINT32) dataO & mask;
    break;
  case dpin96::keTG_Fmt_LV_O_:
    resData = (UINT32) ((~dataO) & mask);
    break;
  case dpin96::keTG_Fmt_LV_P:
    
  case dpin96::keTG_Fmt_SRC1:
  case dpin96::keTG_Fmt_SRC2:
  case dpin96::keTG_Fmt_Fail_Mux:        
	    
  case dpin96::keTG_Fmt_L_:
  case dpin96::keTG_Fmt_H_:
  case dpin96::keTG_Fmt_ADDR_M_:
  case dpin96::keTG_Fmt_ADDR_N_:
    
  case dpin96::keTG_Fmt_DG_M_:     
  case dpin96::keTG_Fmt_DG_N_:
  case dpin96::keTG_Fmt_DG_O_:
  case dpin96::keTG_Fmt_DG_P_:
    
  case dpin96::keTG_Fmt_LV_P_:
    
  case dpin96::keTG_Fmt_SRC1_:
  case dpin96::keTG_Fmt_SRC2_:
  case dpin96::keTG_Fmt_Fail_Mux_:
    return false;
    break;
  case dpin96::keTG_Fmt_Previous:
    prev_flag = 1;
    break;
  case dpin96::keTG_Fmt_Previous_:
    prev_flag = 2;
    break;
  case dpin96::keTG_Fmt_NumberOf_TG_Fmt:
    break;    
  }
  return true;
}
