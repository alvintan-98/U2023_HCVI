#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 2/28/03 4:30p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CBoardInfo.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:    1.0
//
// Date:       Feb, 19, 2003
//
// Author:        KLadwig
//
// Description:   This header contains the declarations for the class
//                CSCBoardInfo.
//
//
//_____________________________________________________________________________
//


#ifndef  CSCBoardInfo_h
#define  CSCBoardInfo_h

//#include <typeinfo>
#include "CRegInfo.h"


//##ModelId=3E1CD3130379
class CSCBoardInfo {
   public:
      //##ModelId=3E1CD31400FB
      CSCBoardInfo(){}




      //##ModelId=3E94AA4B02E4
      enum e_brdType{
                     emptyType,
                     sdcBoardType,
                     scanClockBoardType,
                     dpsBoardType,
                     dcBoardType,
                     dPin128BoardType,
                     dPin96BoardType, 
                     vis16BoardType }; //SDC, DPS ...etc


	  	        //##ModelId=3F3A65670352
      e_brdType m_brdType;

      //##ModelId=3E1CD31400EF
      int      m_slotNum;
      //##ModelId=3E4D817D019C
      void *   m_psrvaddress;       //instrument level access
      //##ModelId=3E4D817D01B0
      void *   m_pdrvaddress;    //low level driver access

   //##ModelId=4011D16C030E
      int      m_devID; 

   //##ModelId=4011D16C03A5
      int      m_venID; 

   //##ModelId=4011D16C03C3
      std::string     m_frmWareRev; 


      //##ModelId=3E1CD31400FC
      CSCBoardInfo( e_brdType brdType,
                     unsigned int slotNum,
                     void * pSrvAddress,
                     void * pDrvAddress,
                    unsigned int devID,
                    unsigned int venID,
                    std::string frmWareRev ){ m_brdType     = brdType;
                                          m_slotNum     = slotNum;
                                          m_psrvaddress = pSrvAddress;
                                          m_pdrvaddress = pDrvAddress;
                                          m_devID       = devID;
                                          m_venID       = venID;
                                          m_frmWareRev  = frmWareRev; }

       //##ModelId=3E1CD3140104
      ~CSCBoardInfo()
      {};





      //##ModelId=3F3A65670366
      BOARDREGLIST m_boardList;
};

//##ModelId=3E1CD314004E
typedef std::vector < CSCBoardInfo > DIAGLIST;

//##ModelId=3E4D817D00CA
enum e_brdType { emptyType,
                 sdcBoardType,
                 scanClockBoardType,
                 dpsBoardType,
                 dcBoardType,
                 dPin128BoardType,
                 dPin96BoardType,
                 vis16BoardType };

#endif   //CSCBoardInfo_h
