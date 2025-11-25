#pragma once
#ifndef CPmuVForceMeasureDiag_h
#define CPmuVForceMeasureDiag_h


#include "CDiagBaseClass.h"
#include <vector>
#include<iostream>
#include <string>
#include <sstream>


//##ModelId=405B462F02A7
class CSCPmuVForceMeasureDiag : public CSCDiagBaseClass
{
   public:

      CSCPmuVForceMeasureDiag(unsigned int slot, CTaskBase *ptrDCInterface);

   //##ModelId=405B463600F8
      ~CSCPmuVForceMeasureDiag( void );


   //##ModelId=405B46360102
      void registerTest(void);


   //##ModelId=405B46360116
      void loadResourceMap(void) {}
   //##ModelId=405B46360121
      void calibrate(csc::UINT32 slot) {}
   //##ModelId=405B4636010C
   int runTest(void);

        int Stop(int &brdResult, std::string &brdType, csc::UINT32 &testPin);
        int comparePrintData(unsigned int &id, int ch, std::string regName, double dVal, double dPmuf,double dPmus,
                                      double dMon, int &hdrflag, double dExpec = 30);
   void  printHeader();

   private:

	int m_dummyStr;

   //##ModelId=405B46360013
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;
       //##ModelId=405B46360027
   CSCMessageDriverInterface * p_MsgIf ;

   //##ModelId=405B46360063
       csc::UINT32 p_slot;

      csc::UINT32 m_boardOffset;

   //##ModelId=405B4636009F
       csc::UINT32 p_currentSlot;
   //##ModelId=405B463600BD
       csc::UINT32 p_currentBoard;

       CTaskBase  *m_DCInterface;

       CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;

};

#endif   //CPmuVForceMeasureDiag_h


