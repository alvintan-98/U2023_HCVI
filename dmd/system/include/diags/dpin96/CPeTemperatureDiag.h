#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision:1 $
// $Date: 1/1/04 8:15a $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CDcRefDriverDiag.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:       1.0
//
// Date:          Mar, 1, 2004
//
// Author:        KLadwig
//
// Description:   This header contains the declarations for the class 
//                CSCPeTemperatureDiag.
//                                        
//             
//_____________________________________________________________________________
//
// CDcRefDriverDiag

#ifndef CPeTemperatureDiag_h
#define CPeTemperatureDiag_h


#include "CDiagBaseClass.h"

//##ModelId=4092CE50029B
class CSCPeTemperatureDiag  : public CSCDiagBaseClass
{
   public:

      CSCPeTemperatureDiag(unsigned int slot, CTaskBase *ptrDCInterface);
   
   //##ModelId=4092CE52024E
      ~CSCPeTemperatureDiag( void );
 
   //##ModelId=4092CE520258
      void registerTest(void);
   //##ModelId=4092CE520262
      int runTest(void);
   //##ModelId=4092CE52026C
      void loadResourceMap(void) {}
   //##ModelId=4092CE520276
      void calibrate(csc::UINT32 slot) {}

   //##ModelId=41FA8A2B01A9
      void setNumChannels(int n) {m_numChannels = n;};
   //##ModelId=41FA8A2B01B3
      int getNumChannels(void) {return m_numChannels;};
   
   //##ModelId=4096E7120338
        CSCDPIN96CardImp *p_srv;

   
   private:
       int pinGroup (int pin);
       class Sums
       {
           double m_x, m_y, m_xy, m_x2, m_slope, m_icpt;
           int m_n;
       public:
           Sums (void);
           virtual ~Sums(void);
           void add(int pin, double y);
           void generate (void);
           double expect (int pin);
       };
   
   //##ModelId=4096E7120356
       CSCTHConfigMap *p_THConfig;
   //    CSCDP96Type *p_DP96Type;
       //##ModelId=4096E7120374
   CSCMessageDriverInterface * p_MsgIf ;
   
   //##ModelId=4096E71203B1
       csc::UINT32 p_slot;
   
   //##ModelId=4096E713000F
       csc::UINT32 p_currentSlot;
   
   //##ModelId=4096E713002D
       csc::UINT32 p_currentBoard;

   //##ModelId=41FA8A2B0195
       int m_numChannels;

       CTaskBase  *m_DCInterface;
       
};
#endif   //CPeTemperatureDiag_h


