#include "CInstrumentManager.h"
#include "CSCRM_ResMap.h"
#include "UT_InstCollect.h"
#include "UT_ServicesUtil_def.h"

UT_InstCollect::UT_InstCollect():
  m_uiResBrdNum(0),
  m_bInitResMap(false),
  m_uiResCount(0),
  m_uiMaxResCount(0)
{
  for (csc::UINT32 i = 0; i < csc::keInstrumentType_NumberOfInstruments; ++i) {
    m_bResCreate[i] = false;
  }
  memset(m_uiSlotCreate, 0, sizeof(csc::UINT32) * csc::KMAX_MODULE * csc::KMAX_SLOT);
  memset(m_uiMaxBrdOffsetByInstType, 0, sizeof(csc::UINT32) * csc::keInstrumentType_NumberOfInstruments);

  m_pMsg = CSCOutputImpl::getInstance();
  //m_pStreamHandler = new CSCStreamHandler;
  //m_pMsg->addHandler(m_pStreamHandler);
}

UT_InstCollect::~UT_InstCollect()
{
  //if( m_pStreamHandler ) {
  //  delete m_pStreamHandler;
  //  m_pStreamHandler = 0;
  //}
}

bool UT_InstCollect::testHeadResourceCheck(int module, int slot, csc::teInstrumentType insType)
{
  typedef std::vector<CSCTHConfigMap::SlotConfigMap> SlotConfigMapList;
  SlotConfigMapList configMaps;
  CSCMessageDriverInterface::getInstance()->getTestHeadConfig(configMaps);

  for (SlotConfigMapList::const_iterator itr(configMaps.begin()), itrEnd(configMaps.end()); itr != itrEnd; ++itr) {
    if (slot    == static_cast<int>(itr->get_m_slot()) &&
        module  == static_cast<int>(itr->get_m_module()) &&
        insType == static_cast<csc::teInstrumentType>(itr->get_m_instrumentType())) {
      return true;
    }
  }
  return false;
}

bool UT_InstCollect::impInitResMap(csc::UINT32 res_count)
{
  try {
    if( !m_bInitResMap ) {
        CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
        csc::UINT32 site_count   = 1;
        csc::UINT32 module_count = 4;
        csc::UINT32 slot_count   = csc::KMAX_SLOT; // Max of Slot
        m_uiMaxResCount = res_count;
        pResMap->init(m_uiMaxResCount, site_count, module_count, slot_count);
        m_bInitResMap = true;
    }

  }catch (CSCErrorException &e ){
    //CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    //msg->output(csc::Error_T, e.getMessage().c_str());
    std::cerr << e.getMessage().c_str() << std::endl;
    return false;
  }
  return true;
}

bool UT_InstCollect::impCreateInstTypeInResMap(csc::teInstrumentType instType, csc::UINT32 startSigGrp, csc::UINT32 offsetSigGrp)
{
  if (m_bResCreate[instType]) {
    std::cerr << getInstrumentName(instType)  << " instrument type has been created" << std::endl;
    return false;
  }
  m_bResCreate[instType] = true;

  try {
    CSCRM_ResMap *pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMap();
    switch(instType ) {
    case csc::keInstrumentType_DPS16:
      pResMap->addInstrumentType(instType, offsetSigGrp, startSigGrp, DPS16CHANNEL_COUNT);
      break;
    case csc::keInstrumentType_DPin96:
      pResMap->addInstrumentType(instType, offsetSigGrp, startSigGrp, DPIN96CHANNEL_COUNT);
      break;
    case csc::keInstrumentType_VIS16:
      pResMap->addInstrumentType(instType, offsetSigGrp, startSigGrp, VIS16CHANNEL_COUNT);
      break;
    case csc::keInstrumentType_MULTI_WAVE:
      pResMap->addInstrumentType(instType, offsetSigGrp, startSigGrp, MULTIWAVECHANNEL_COUNT);
      break;
    case csc::keInstrumentType_DIBU:
      pResMap->addInstrumentType(instType, offsetSigGrp, startSigGrp, DPIN96CHANNEL_COUNT);
      break;
    default:
      std::cerr << "Error: unsupport instrument ID " << instType << std::endl;
      return false;
      break;
    }
  }catch (CSCErrorException &e ){
    //CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    //msg->output(csc::Error_T, e.getMessage().c_str());
    std::cerr << e.getMessage().c_str() << std::endl;
    return false;
  }
  return true;
}

bool UT_InstCollect::impGenerateDiagonalChannelMap( int mod, 
                                                    int slot, 
                                                    csc::teInstrumentType instType, 
                                                    int boardOffset)
{
    if (!testHeadResourceCheck(mod, slot, instType)) {
        std::cerr << "ERROR: Mod " << mod << " SLOT " << slot;
        std::cerr << " Instrument Type " << instType;
        std::cerr << " doesn't match Test Head Configuration" << std::endl;
        return false;
    }
    if (m_uiResBrdNum > m_uiMaxResCount) {
        std::cerr << "max resource count = " << m_uiMaxResCount;
        std::cerr << ", current resource count = " << m_uiResCount << std::endl;
        return false;
    }
    if (!updateSlotResourceMap(mod, slot)) {
        std::cerr << "ERROR:: Mod " << mod << " SLOT " << slot;
        std::cerr << " has been used to create the diagonal Channel Map" << std::endl;
        return false;
    }

    try {
        CSCRM_ResMap *pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMap();
        csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(instType, 0);
        csc::UINT32 resource_ID = (instrumentType_ID & 0xFFFF) << 16;
        csc::UINT32 res_module = mod, res_slot = slot;
        resource_ID |= ((res_module & 0x0F) << 12) | ((res_slot & 0x0F) << 8) | m_uiResBrdNum;
        csc::UINT32 uiSignalID = 0;
        csc::UINT32 uiSigPos = 0;
        csc::UINT32 allGroupID = 0;

        switch (getInstrumentType(instrumentType_ID)) {
        case csc::keInstrumentType_DPS16: {
            // add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
            pResMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_module, res_slot);

            // create diagonal signal map
            // DPS only allow to use the first 16 channel count
            // Note DPS16 has only 16 physical channels and 30 logical channels
            uiSigPos = (DPS16CHANNEL_PHY_COUNT + 1) * boardOffset;
            allGroupID = (instrumentType_ID << 16) | (uiSigPos + DPS16CHANNEL_PHY_COUNT);
            for (csc::UINT32 channel = 0; channel < DPS16CHANNEL_PHY_COUNT; ++channel) {
                uiSignalID = (instrumentType_ID << 16) | uiSigPos;
                pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
                ++uiSigPos;
                // add ALL signals group for physical channels
                pResMap->addSignalGroup(allGroupID, SITE, resource_ID, channel);
            }
            break;
        }
        case csc::keInstrumentType_DPin96: {
            // add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
            pResMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_module, res_slot);
            // create diagonal signal map and all channel
            // Note: DPIN96 User Signal Map start at 4096
            //       It specifies at systemdef.txt
            uiSigPos = (DPIN96CHANNEL_COUNT + 1) * boardOffset;
            allGroupID = (instrumentType_ID << 16) | (uiSigPos + DPIN96CHANNEL_COUNT);
            for (csc::UINT32 channel = 0; channel < DPIN96CHANNEL_COUNT; ++channel) {
              uiSignalID = (instrumentType_ID << 16) | uiSigPos;
              pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
              ++uiSigPos;
              // add ALL signals group
              pResMap->addSignalGroup(allGroupID, SITE, resource_ID, channel);
            }
            break;
    }
    case csc::keInstrumentType_VIS16: {
      // at instrumentType for one time only
      // add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
      pResMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_module, res_slot);
      // create diagonal signal map
      // VIS16 has 16 physical channel and 24 logical channel
      uiSigPos = (VIS16CHANNEL_PHY_COUNT + 1) * boardOffset;
      allGroupID = (instrumentType_ID << 16) | (uiSigPos + VIS16CHANNEL_PHY_COUNT);
      for (csc::UINT32 channel = 0; channel < VIS16CHANNEL_PHY_COUNT; ++channel) {
        uiSignalID = (instrumentType_ID << 16) | uiSigPos;
        pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
        ++uiSigPos;
        // add ALL signals group
        pResMap->addSignalGroup(allGroupID, SITE, resource_ID, channel);
      }
      break;
    }
    case csc::keInstrumentType_MULTI_WAVE: {
      // add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
      pResMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_module, res_slot);
      // create diagonal signal map and all channel
      uiSigPos = (MULTIWAVECHANNEL_COUNT + 1) * boardOffset;
      csc::UINT32 awgGroupID = (instrumentType_ID << 16) | (uiSigPos + MULTIWAVECHANNEL_COUNT);
      csc::UINT32 digGroupID = awgGroupID + 1;
      allGroupID = digGroupID + 1;
      for (csc::UINT32 channel = 0; channel < MULTIWAVECHANNEL_COUNT; ++channel) {
        // add each signal
        uiSignalID = (instrumentType_ID << 16) | uiSigPos;
        pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
        ++uiSigPos;
        if (channel % 2) // add all DIG signals group
          pResMap->addSignalGroup(digGroupID, SITE, resource_ID, channel);
        else             // add all AWG signals group
          pResMap->addSignalGroup(awgGroupID, SITE, resource_ID, channel);
        // add ALL signals group
        pResMap->addSignalGroup(allGroupID, SITE, resource_ID, channel);
      }
      break;
    }
    case csc::keInstrumentType_DIBU: {
      // add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
      pResMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_module, res_slot);
      // create signal map
      uiSigPos = (DIBUCHANNEL_COUNT + 1) * boardOffset;
      allGroupID = (instrumentType_ID << 16) | (uiSigPos + DIBUCHANNEL_COUNT);
      for (csc::UINT32 channel = 0; channel < DIBUCHANNEL_COUNT; ++channel) {
        uiSignalID = (instrumentType_ID << 16) | uiSigPos;
        pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
        ++uiSigPos;
        // add ALL signals group
        pResMap->addSignalGroup(allGroupID, SITE, resource_ID, channel);
      }
      break;
    }
    default:
      std::cerr << "Error unsupport instrument " << std::endl;
      return false;
      break;
    }
    ++m_uiResBrdNum;
  }
  catch (CSCErrorException &exc) {
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    msg->output(csc::Error_T, exc.getMessage().c_str());
    return false;
  }
  return true;
}

bool UT_InstCollect::impLoadResMap()
{
  try {
    CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();

    //  instantiate instrument manager
    CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
    //  set qualified sites
    pResMap->getResMapInterface()->setQualifiedSite(SITE, true);
    //  introduce Resource Map to Instrument Manager
    std::vector<csc::UINT32> failModeVec, failSlotVec, failInstVec;
    pIManager->initResourceMap(pResMap, failModeVec, failSlotVec, failInstVec);
    // generate signal/site map memory images
    pResMap->generateTables();
    pIManager->loadResource();

    // set qualified sites, only site 0 is qualified
    csc::UINT32 siteBits[8] = {1, 0, 0, 0, 0, 0, 0, 0};
    csc::UINT32 site_count  = 1;
    pIManager->setQualifySite(site_count, siteBits);
  }
  catch (CSCErrorException &exc) {
    //CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    //msg->output(csc::Error_T, e.getMessage().c_str());
    std::cerr << exc.getMessage().c_str() << std::endl;
    return false;
  }
  return true;
}

bool UT_InstCollect::impCreateDiagonalResMap(std::vector<csc::UINT32> &vec_mod,
                                             std::vector<csc::UINT32> &vec_slot,
                                             std::vector<csc::teInstrumentType> &vec_instType,
                                             std::vector<csc::UINT32> &vec_boardOffset)
{
    std::vector<csc::UINT32>::const_iterator modItr(vec_mod.begin());
    std::vector<csc::UINT32>::const_iterator const modEnd(vec_mod.end());
    std::vector<csc::UINT32>::const_iterator slotItr(vec_slot.begin());
    std::vector<csc::teInstrumentType>::const_iterator typeItr(vec_instType.begin());
    std::vector<csc::teInstrumentType>::const_iterator const typeEnd(vec_instType.end());

    // check again Test Head Resources
    for (; modItr != modEnd; ++modItr, ++slotItr, ++typeItr) {
        if (!testHeadResourceCheck(*modItr, *slotItr, *typeItr)) {
            std::cerr << "ERROR: Mod " << *modItr << " SLOT " << *slotItr;
            std::cerr << " Instrument Type " << *typeItr << " doesn't match Test Head Configuration" << std::endl;
            return false;
        }
    }

    std::vector<csc::UINT32>::const_iterator offsetItr(vec_boardOffset.begin());
    // searching the max offset number by instrument type
    for (typeItr = vec_instType.begin(); typeItr!= typeEnd; ++typeItr, ++offsetItr) {
        if (*offsetItr > m_uiMaxBrdOffsetByInstType[*typeItr]) {
            m_uiMaxBrdOffsetByInstType[*typeItr] = *offsetItr;
        }
    }

    if (!impInitResMap(vec_mod.size())) {
        return false;
    }

    for (typeItr = vec_instType.begin(); typeItr != typeEnd; ++typeItr) {
        csc::UINT32 startSigGrp  = 0;
        csc::UINT32 offsetSigGrp = 0;

        if (!m_bResCreate[*typeItr]) {
            // Note: Each signal map has walking diagonal mapping plus all channel at end
            //       board offset is 0 base
            switch (*typeItr) {
            case csc::keInstrumentType_DPS16:
                offsetSigGrp = (DPS16CHANNEL_PHY_COUNT + 1) * (m_uiMaxBrdOffsetByInstType[*typeItr] + 1);
                break;
            case csc::keInstrumentType_DPin96:
                //startSigGrp  = DPIN96UserSignalMapStart;
                offsetSigGrp = (DPIN96CHANNEL_COUNT + 1) * (m_uiMaxBrdOffsetByInstType[*typeItr] + 1);
                break;
            case csc::keInstrumentType_VIS16:
                offsetSigGrp = (VIS16CHANNEL_PHY_COUNT + 1) * (m_uiMaxBrdOffsetByInstType[*typeItr] + 1);
                break;
            case csc::keInstrumentType_MULTI_WAVE:
                offsetSigGrp = (MULTIWAVECHANNEL_COUNT + 3) * (m_uiMaxBrdOffsetByInstType[*typeItr] + 3);
                break;
            case csc::keInstrumentType_DIBU:
                offsetSigGrp = (DIBUCHANNEL_COUNT + 1) * (m_uiMaxBrdOffsetByInstType[*typeItr] + 1);
                break;
            default:
                std::cerr << "Error unsupported instrument type" << *typeItr << std::endl;
                return false;
            }
            if (!impCreateInstTypeInResMap(*typeItr, startSigGrp, offsetSigGrp)) {
                std::cerr << "ERROR: impCreateInstTypeInResMap(type=" << *typeItr;
                std::cerr << ", start=" << startSigGrp << ", offset=" << offsetSigGrp << ")" << std::endl;
                return false;
            }
        }
    }

  slotItr = vec_slot.begin();
  typeItr= vec_instType.begin();
  offsetItr = vec_boardOffset.begin();
  // check again Test Head Resources
  for(modItr = vec_mod.begin(); modItr != modEnd; ++modItr, ++slotItr, ++typeItr, ++offsetItr) {
    if (!impGenerateDiagonalChannelMap(*modItr, *slotItr, *typeItr, *offsetItr)) {
      std::cerr << "Error:GenerateDiagoanlChannelMap" << std::endl;
      return false;
    }
  }

  if (!impLoadResMap()) {
    std::cerr << "Error:Load Resource Map " << std::endl;
    return false;
  }
  return true;
}

bool UT_InstCollect::updateSlotResourceMap( int mod, int slot)
{
    int index = mod * csc::KMAX_SLOT + slot;
    if (!m_uiSlotCreate[index]) {
        ++m_uiSlotCreate[index];
        return true;
    }
    return false;
}

bool UT_InstCollect::impUpdateResMapEven( csc::UINT32 uiMod,
                                          csc::UINT32 uiSlot,
                                          csc::teInstrumentType uiInstType,
                                          csc::UINT32 uiGrpId               )
{
    
    if (updateSlotResourceMap(uiMod, uiSlot)) {
        std::cerr << "ERROR:: Mod " << uiMod << " SLOT " << uiSlot;
        std::cerr << " hasn't been created Res Map" << std::endl;
        return false;
    }

    uiGrpId = uiGrpId & 0xffff;
    if( uiGrpId > (DPIN96CHANNEL_COUNT + 1 ) ) {
        std::cerr << "ERROR:: Mod " << uiMod << " SLOT " << uiSlot;
        std::cerr << "Signal Grp ID out of range" << std::endl;
    }

    try {
        CSCRM_ResMap *pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMap();
        csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(uiInstType, 0);
        csc::UINT32 resource_ID = (instrumentType_ID & 0xFFFF) << 16;
        csc::UINT32 res_module = uiMod, res_slot = uiSlot;
        csc::UINT32 uiResBrdNum= 0;  // assume first borad
        resource_ID |= ((res_module & 0x0F) << 12) | ((res_slot & 0x0F) << 8) | uiResBrdNum;
        csc::UINT32 uiSignalID = 0;

        switch (getInstrumentType(instrumentType_ID) ) {
        case csc::keInstrumentType_DPin96: {
            // update specific Sig Grp to all even channels
            for (csc::UINT32 channel = 0; 
                 channel < DPIN96CHANNEL_COUNT; 
                 channel = channel + 2) {

                uiSignalID = (instrumentType_ID << 16) | uiGrpId;
                pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
            }
            break;
        }
        case csc::keInstrumentType_VIS16: {
            // update specific Sig Grp to all even channels
            for (csc::UINT32 channel = 0; 
                 channel < VIS16CHANNEL_PHY_COUNT; 
                 channel = channel + 2 ) {

                uiSignalID = (instrumentType_ID << 16) | uiGrpId;
                pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
            }
            break;
        }
 

        default:
            break;
        }
    } 
    catch (CSCErrorException &exc) {
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Error_T, exc.getMessage().c_str());
        return false;
    }

    try {

        CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
        CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
        pResMap->getResMapInterface()->setQualifiedSite(SITE, true);
        //  introduce Resource Map to Instrument Manager
        std::vector<csc::UINT32> failModeVec, failSlotVec, failInstVec;
        pIManager->initResourceMap(pResMap, failModeVec, failSlotVec, failInstVec);
        // generate signal/site map memory images
        pResMap->generateTables();
        csc::UINT32 siteBits[8] = {1, 0, 0, 0, 0, 0, 0, 0};
        csc::UINT32 site_count  = 1;
        pIManager->setQualifySite(site_count, siteBits);
    }
    catch (CSCErrorException &exc) {
        std::cerr << exc.getMessage().c_str() << std::endl;
        return false;
    }





    return true;

}

bool UT_InstCollect::impUpdateResMapOdd( csc::UINT32 uiMod,
                                         csc::UINT32 uiSlot,
                                         csc::teInstrumentType uiInstType,
                                         csc::UINT32 uiGrpId               )
{

    if (updateSlotResourceMap(uiMod, uiSlot)) {
        std::cerr << "ERROR:: Mod " << uiMod << " SLOT " << uiSlot;
        std::cerr << " hasn't been created Res Map" << std::endl;
        return false;
    }

    uiGrpId = uiGrpId & 0xffff;
    if( uiGrpId > (DPIN96CHANNEL_COUNT + 1 ) ) {
        std::cerr << "ERROR:: Mod " << uiMod << " SLOT " << uiSlot;
        std::cerr << "Signal Grp ID out of range" << std::endl;
    }

    try {
        CSCRM_ResMap *pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMap();
        csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(uiInstType, 0);
        csc::UINT32 resource_ID = (instrumentType_ID & 0xFFFF) << 16;
        csc::UINT32 res_module = uiMod, res_slot = uiSlot;
        csc::UINT32 uiResBrdNum= 0;  // assume first borad
        resource_ID |= ((res_module & 0x0F) << 12) | ((res_slot & 0x0F) << 8) | uiResBrdNum;
        csc::UINT32 uiSignalID = 0;
        //csc::UINT32 allGroupID = 0;

        switch (getInstrumentType(instrumentType_ID)) {
        case csc::keInstrumentType_DPin96: {
            // update specific Sig Grp to all odd channels
            for (csc::UINT32 channel = 1; 
                 channel < DPIN96CHANNEL_COUNT; 
                 channel = channel + 2) {

                uiSignalID = (instrumentType_ID << 16) | uiGrpId;
                pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
            }
            break;
        }
        case csc::keInstrumentType_VIS16: {
            // update specific Sig Grp to all odd channels
            for (csc::UINT32 channel = 1; 
                 channel < VIS16CHANNEL_PHY_COUNT; 
                 channel = channel + 2 ) {

                uiSignalID = (instrumentType_ID << 16) | uiGrpId;
                pResMap->addSignal(uiSignalID, CSC::DMD::SIGTYPE_INOUT, SITE, resource_ID, channel);
            }
            break;
        }
        default:
            return false;
        }
        ++m_uiResBrdNum;
    } 
    catch (CSCErrorException &exc) {
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Error_T, exc.getMessage().c_str());
        return false;
    }


    try {

        CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
        CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
        pResMap->getResMapInterface()->setQualifiedSite(SITE, true);
        //  introduce Resource Map to Instrument Manager
        std::vector<csc::UINT32> failModeVec, failSlotVec, failInstVec;
        pIManager->initResourceMap(pResMap, failModeVec, failSlotVec, failInstVec);
        // generate signal/site map memory images
        pResMap->generateTables();
        csc::UINT32 siteBits[8] = {1, 0, 0, 0, 0, 0, 0, 0};
        csc::UINT32 site_count  = 1;
        pIManager->setQualifySite(site_count, siteBits);
    }
    catch (CSCErrorException &exc) {
        std::cerr << exc.getMessage().c_str() << std::endl;
        return false;
    }

    return true;
}


