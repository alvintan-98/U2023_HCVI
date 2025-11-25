#pragma once

#include "CDiagBaseClass.h"


class CSCDPIN96CardImp;
class CSCTHConfigMap;
class CSCMessageDriverInterface;


//##ModelId=405B462E0260
#ifndef  CDcRefCompareDiag_h
#define  CDcRefCompareDiag_h


class CSCDcRefCompareDiag  : public CSCDiagBaseClass
{
   public:

   //##ModelId=405B463103D6
      CSCDcRefCompareDiag(std::string &slot, CTaskBase *ptrDCInterface = 0);

   //##ModelId=405B46320016
      ~CSCDcRefCompareDiag( void );

   //##ModelId=405B46320020
      void registerTest(void);

   //##ModelId=405B46320034
      int runTest(void);
   //##ModelId=405B46320048
      void loadResourceMap(void) {}
   //##ModelId=405B4632005C
      void calibrate(csc::UINT32 slot) {}

      //##ModelId=405B463102D3
      CSCDPIN96CardImp *p_srv;

    private:
      //##ModelId=405B463102E7
      CSCTHConfigMap *p_THConfig;

      //    CSCDP96Type *p_DP96Type;
      //##ModelId=405B46310305
      CSCMessageDriverInterface *p_MsgIf;

      //##ModelId=405B4631034B
      csc::UINT32 p_slot;

      csc::UINT32 m_boardOffset;

      //##ModelId=405B46310391
      csc::UINT32 p_currentSlot;

      //##ModelId=405B463103B9
      csc::UINT32 p_currentBoard;

      CTaskBase *m_DCInterface;


};
#endif   //CDcRefCompareDiag_h

