#include "UT_ServicesUtil.h"
#include "Util.h"
#include "dmd_addr.h"
#include "UtilImpl.h"

#include "DPIN96_BI.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo
#include "testerbus/hwaccess/RegisterBus.h"

using namespace csc;
using namespace std;
using namespace LTXC;
                               
UT_ServicesUtil::UT_ServicesUtil():
  m_pInstCollect(0)
{
  m_pInstCollect = new UT_InstCollect();

}

UT_ServicesUtil::UT_ServicesUtil(UT_ServicesUtil &src)
{
  // copy cnstructor
  // private method. Do not allow caller to call
}


UT_ServicesUtil& UT_ServicesUtil::operator = (UT_ServicesUtil &src )
{
  // assigment operator overloading
  // private method. Not allow caller to call

  return *this;
}

UT_ServicesUtil::~UT_ServicesUtil()
{
  if(m_pInstCollect ) {
    delete m_pInstCollect;
    m_pInstCollect = 0;
  }

}

bool UT_ServicesUtil::isOnline()
{
    CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    csc::teOnlineMode thOnLineMode       = pTHConfig->get_THConfigMode();
    if( thOnLineMode == csc::keOnline ){
        return true;
    }
    return false;
}

bool UT_ServicesUtil::isSimulation()
{
    CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    csc::teOnlineMode testerMode         = pTHConfig->get_THConfigMode();
    if( testerMode == csc::keSimulation ){
        return true;
    }
    return false;
}



bool UT_ServicesUtil::waitDPIN96CleanInstFIFO( Core::RegisterBus & dmdBus )
    throw ( std::domain_error )
{
    UINT32 biBufferDepth = 0x0;
    UINT32 timeOut = 0x0;

    CSCUtilImpl::DMD_wait(0.00001);
    biBufferDepth = getDPIN96InstFIFOBuffDepth(dmdBus);

    if( biBufferDepth > 0 ){
        cout << "BI_bufferDepth = " << biBufferDepth << endl;
        for( timeOut =0; timeOut < 1000; timeOut++ ){
            CSCUtilImpl::DMD_wait(0.00001);
            biBufferDepth = getDPIN96InstFIFOBuffDepth(dmdBus);
            if( biBufferDepth == 0 ){
                break;
            }
        }
        if (timeOut >= 1000) {
            // Time out
            cerr << "timeOut = " << timeOut << endl;
            throw domain_error("UT_ServicesUtil waitDPIN96CleanInstFIFO time out.\n");
            return false; 
        }
    }
    return true;
}

UINT32 UT_ServicesUtil::getDPIN96InstFIFOBuffDepth(Core::RegisterBus & dmdBus)
{
    UINT32 data;
    UINT32 addr= A_BI_FF_DPTH;
    UINT32 page= dpin96::Page_IC_0;

    readPageReg( page, addr, data, dmdBus );
    data = data & M_BI_FF_DPTH;
    return data;
}

bool UT_ServicesUtil::readPageReg(  UINT32 pageSel, 
                                    UINT32 addr, 
                                    UINT32 &data, 
                                    Core::RegisterBus & dmdBus)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, pageSel);
    data = reg.read(addr);
    return true;
}

bool UT_ServicesUtil::writePageReg(UINT32 page, UINT32 addr, UINT32 data, Core::RegisterBus & dmdBus)
{
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, page);
    reg.write(addr, data);
    return true;
}
bool UT_ServicesUtil::getTestHeadConfigMap( vector<UINT32> &vec_mod, 
                                            vector<UINT32> &vec_slot, 
                                            vector<teInstrumentType> &vec_instType )
{

    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;
    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );  


    vec_mod.clear();
    vec_slot.clear();
    vec_instType.clear();

    for( configIter= slotConfigMapVec.begin();
         configIter != slotConfigMapVec.end();
         configIter++){

        vec_mod.push_back( configIter->get_m_module() );
        vec_slot.push_back( configIter->get_m_slot()  );
        vec_instType.push_back( configIter->get_m_instrumentType() );
    
    }

    return true;
}

UINT32 UT_ServicesUtil::getTestHeadResCount() 
{
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );  
    return (pTHConfig->get_m_configMapSize());  

}

bool UT_ServicesUtil::getTestHeadConfigMapByInstType( csc::teInstrumentType instType_in,  
                                                      vector<UINT32> &vec_mod, 
                                                      vector<UINT32> &vec_slot )
{

    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;
    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );  


    vec_mod.clear();
    vec_slot.clear();

    for( configIter= slotConfigMapVec.begin();
         configIter != slotConfigMapVec.end();
         configIter++){

        csc::teInstrumentType instType = configIter->get_m_instrumentType();
        if( instType_in == instType ) {
            vec_mod.push_back( configIter->get_m_module() );
            vec_slot.push_back( configIter->get_m_slot()  );
        }
    }
    return true;
}

UINT32  UT_ServicesUtil::getTestHeadResCountByInstType( teInstrumentType instType_in )
{

  CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
  vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
  vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;
  pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );  
  UINT32 instCnt =0;

  for( configIter= slotConfigMapVec.begin();
       configIter != slotConfigMapVec.end();
       configIter++){

    csc::teInstrumentType instType = configIter->get_m_instrumentType();
    if( instType_in == instType ) {
      instCnt++;
    }
  }
  return instCnt;
}




bool UT_ServicesUtil::createDiagonalResMap( vector<UINT32> &vec_mod, 
                                            vector<UINT32> &vec_slot, 
                                            vector<teInstrumentType> &vec_instType,
                                            vector<UINT32> &vec_offset )
{
    if( (vec_mod.size() != vec_slot.size()) ||  (vec_instType.size() != vec_offset.size())
        || (vec_mod.size() != vec_instType.size()) ){
        cerr << "Error: inconsistent passing parameter" << endl;
        return false;
    }

    if( vec_mod.size() == 0 ) {
        cerr << "Error: vector size can not be 0 " << endl;
        return false;
    }

    if (m_pInstCollect->impCreateDiagonalResMap( vec_mod, 
                                                 vec_slot, 
                                                 vec_instType, 
                                                 vec_offset )== false ) {
        return false;
    }
    return true;
}


bool UT_ServicesUtil::updateResMap( UINT32 uiMod,
                                    UINT32 uiSlot, 
                                    csc::teInstrumentType uiInstType,
                                    UINT32 uiGrpIdx )
 
{
    return (m_pInstCollect->impUpdateResMapEven(uiMod,
                                                uiSlot,
                                                uiInstType,
                                                uiGrpIdx ) );


} 
