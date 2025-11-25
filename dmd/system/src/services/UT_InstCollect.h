#ifndef UT_INST_COLLECT_H_
#define UT_INST_COLLECT_H_

#include <vector>
#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"
#include "OutputImpl.h"

class UT_InstCollect {
public:

  UT_InstCollect();
  ~UT_InstCollect();
  bool testHeadResourceCheck(int module, int slot, csc::teInstrumentType inst );

  bool impCreateDiagonalResMap( std::vector<csc::UINT32> &vec_mod, 
                                std::vector<csc::UINT32> &vec_slot, 
                                std::vector<csc::teInstrumentType> &vec_instType,
                                std::vector<csc::UINT32> &vec_offset );
  
  bool impInitResMap(csc::UINT32 res_count );

  bool impCreateInstTypeInResMap(csc::teInstrumentType instType,
                                 csc::UINT32 startSigGrp, 
                                 csc::UINT32 offsetSigGrp       );

  bool impGenerateDiagonalChannelMap(int mod, 
                                     int slot, 
                                     csc::teInstrumentType instType, 
                                     int boardOffset );
    bool impLoadResMap();

    bool impUpdateResMapEven( csc::UINT32 uiMod,
                              csc::UINT32 uiSlot,
                              csc::teInstrumentType uiInstType,
                              csc::UINT32 uiGrpId               );

    bool impUpdateResMapOdd( csc::UINT32 uiMod,
                             csc::UINT32 uiSlot,
                             csc::teInstrumentType uiInstType,
                             csc::UINT32 uiGrpId               );


private:
  bool updateSlotResourceMap( int mod, int slot);
  csc::UINT32 m_uiResBrdNum;
  bool        m_bInitResMap; // tracking global resource map creation
  bool        m_bResCreate  [csc::keInstrumentType_NumberOfInstruments];  // track instrument creation
  csc::UINT32 m_uiSlotCreate[csc::KMAX_MODULE * csc::KMAX_SLOT]; // track module and slot has been used
  csc::UINT32 m_uiMaxBrdOffsetByInstType[csc::keInstrumentType_NumberOfInstruments];
  csc::UINT32 m_uiResCount;     //current resource has been generate 
  csc::UINT32 m_uiMaxResCount;  //max resource number that resource map will allocate

  CSCOutputImpl *m_pMsg;
  //CSCOutputHandler *m_pStreamHandler;

};


#endif
