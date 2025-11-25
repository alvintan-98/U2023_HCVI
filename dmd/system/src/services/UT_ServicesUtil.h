#ifndef UT_SERVICES_UTIL_H
#define UT_SERVICES_UTIL_H

#include "CSCRM_ResMap.h"                    //    CSCRM_ResMap class     
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class 
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo clas
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentManager.h"              //    CSCInstrumentManager cl
#include "CInstrumentType.h"
#include "OutputImpl.h"
                                                                          
#include "CSCMessageDriverInterface.h"
#include "CInstrumentException.h"
#include "idTranslations.h"                  //    ID translations
#include "UT_ServicesUtil_def.h"
#include "UT_InstCollect.h"
#include "/vobs/dmd/system/include/common/CSCStreamHandler.h"

#include "testerbus/hwaccess/RegisterBus.h"

#include <stdexcept>
#include <iostream>                          //    cout, cin, cerr        
#include <vector>
#include <fstream>                           //    file stream            
#include <sys/stat.h>                        //    for mkdir()            
#include <sys/types.h>                       //    for mkdir()    
#include <unistd.h>                          //    for usleep()

class UT_ServicesUtil{

public:
  
  /**
     Default constructor
  */
  UT_ServicesUtil();

  /**
     Destructor
  */
  ~UT_ServicesUtil();

  /**
   * API to determinate the current tester operation in online mode
   \arg N/A
   \par Example
   UT_ServicesUtil::isOnline();
   */
  static bool isOnline();

  /**
   * API to determinate the current tester operation in simulation mode
   \arg N/A
   \par Example
   UT_ServicesUtil::isSimulation();
  */
  static bool isSimulation();
  //static void loadCurrConfigResMap() throw (domain_error);
  //static void loadDiagonalResMap()throw (domain_error);


  /**
     API to wait DPIN96 instruction FIFO be empty
   \arg RegisterBus & dmdBus reference to RegisterBus
   \par Example:
   UT_ServicesUtil::waitDPIN96CleanInstFifo( dmdBus );
  */
  static bool waitDPIN96CleanInstFIFO( LTXC::Core::RegisterBus & dmdBus ) 
      throw ( std::domain_error);

  /**
     
  */
  static csc::UINT32 getDPIN96InstFIFOBuffDepth(LTXC::Core::RegisterBus & dmdBus);

  /**
     API reads the register value by given page, address and pointer driver
     \arg pageSel: user given page number
     \arg addr   : user given address number
     \arg data   : return data
     \arg dmdBus : given reference to RegisterBus
     \par example
     UINT32 data;
     UT_ServicesUtil::readPageReg( 4, 0, data, dmdBus );
  */
  static bool readPageReg( csc::UINT32 pageSel, csc::UINT32 addr,csc::UINT32 &data, LTXC::Core::RegisterBus & dmdBus);

  /**
     API writes to user given page register
     \arg pageSel: user given page
     \arg addr   : user given address
     \arg data   : user given data
     \arg dmdBus : user given reference to RegisterBus
     \par example
     UT_ServicesUtil::writePageReg(4, 0,  0x1, dmdBus );
  */
  static bool writePageReg(csc::UINT32 page,csc::UINT32 addr,csc::UINT32 data, LTXC::Core::RegisterBus & dmdBus);


  /**
     API gets current Test Head Config Map 
     \arg vec_mod: vector of module
     \arg vec_slot: vector of slot
     \arg vec_instType: vector of instrument type
  */
  bool getTestHeadConfigMap( std::vector<csc::UINT32> &vec_mod,
                             std::vector<csc::UINT32> &vec_slot, 
                             std::vector<csc::teInstrumentType> &vec_insType );

  /**
     API gets the current Test Head Configuration 
     \arg N/A
     \par example
     UT_ServicesUtil util;
     UINT32 resCnt =util.getTestHeadResCount();
  */
 csc::UINT32 getTestHeadResCount();

  /**
     API gets the current Test Head Configuration by given instrument type
     \arg instType: given instrument type
     \arg vec_mod: std::vector of module
     \arg vec_slot: std::vector of slot
     \par example

     std::vector<UINT32> vec_mod;
     std::vector<UINT32> vec_slot;
     UT_ServicesUtil util;
     UT_ServicesUtil.getTestHeadConfigMapByInstType( csc::keInstrumentType_DPin96, vec_mod, vec_slot );
  */
  bool getTestHeadConfigMapByInstType( csc::teInstrumentType instType, 
                                       std::vector<csc::UINT32> &vec_mod, 
                                       std::vector<csc::UINT32> &vec_slot );

  /**
     API gets the current Test Head Configuration Count by given instrument type
     \arg instType: given instrument type
     \par example
     UT_ServicesUtil util;
    csc::UINT32 resCount =util.getTestHeadResCountByInstType( csc::keInstrumentType_DPin96 );        
  */
 csc::UINT32 getTestHeadResCountByInstType( csc::teInstrumentType instType);

  /**
     API creates Resouce Map
     \arg vec_mod: std::vector of module number
     \arg vec_slot: std::vector of slot number
     \arg vec_instType: std::vector of instrument type
     \arg vec_offset: offset of diagonal instrument
     \par exampel
     DPIN96: create a walking 96 diagonal channels and all channels
     DPS16:  create a walking 16 diagonal channels and all channels
     VIS16:  create a walking 16 diagoanl channels and all channels
     DIBU:   create a walking 256 diagoanl channels and all channels
  */
  bool createDiagonalResMap( std::vector<csc::UINT32> &vec_mod, 
                             std::vector<csc::UINT32> &vec_slot, 
                             std::vector<csc::teInstrumentType> &vec_instType,
                             std::vector<csc::UINT32> &vec_offset );
  
 
  
  bool updateResMap( csc::UINT32 uiMod,
                     csc::UINT32 uiSlot,
                     csc::teInstrumentType uiInstType,
                     csc::UINT32 uiGrpIdx              );

private:

  UT_ServicesUtil( UT_ServicesUtil &src);
  UT_ServicesUtil& operator=(UT_ServicesUtil &src );

  UT_InstCollect *m_pInstCollect;

};



#endif
