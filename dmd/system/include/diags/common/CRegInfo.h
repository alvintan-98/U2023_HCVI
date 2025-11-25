
//##ModelId=3DBF3F01025F
//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 2/28/03 4:27p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CRegInfo.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:       1.0
//
// Date:          Feb, 19, 2003
//
// Author:        KLadwig
//
// Description:   This header contains the declarations for the class 
//                CSCRegInfo.
//                                        
//             
//_____________________________________________________________________________
//
// CSCRegInfo.h

#ifndef  CSCRegInfo_h
#define  CSCRegInfo_h

#include <vector>

#include <string>
//#include <typeinfo>

class CSCRegInfo{
   public:

    //##ModelId=3DBF3F020332
      CSCRegInfo(){ m_adr_type = 0;
                    m_adr = 0;
                    m_name = "";
                    m_care_bits = 0; }

	  

	  
    //##ModelId=3DBF3F020333
      CSCRegInfo(  unsigned int iAddressType, 
                   unsigned int lAddress, 
                  std::string sName,  
                   unsigned int lCareBits ){ m_adr_type  = iAddressType;
                                             m_adr       = lAddress;
                                             m_name      = sName;
                                             m_care_bits = lCareBits; }

	  	 //##ModelId=3DBF3F020314
       unsigned int   m_adr_type;
    //##ModelId=3DBF3F02031E
       unsigned int  m_adr;
    //##ModelId=3DBF3F020328
      std::string         m_name;
    //##ModelId=3DBF3F020329
       unsigned int  m_care_bits;  

 
    //##ModelId=3DBF3F020347
      virtual ~CSCRegInfo()
      {};

};

 //##ModelId=3DBF3F0101FB
    typedef std::vector <CSCRegInfo > BOARDREGLIST;
     
//list of registers for different board types
//##ModelId=3DBF3F01024B
    typedef std::vector <BOARDREGLIST > DIAGREGLIST;
   


#endif   //CSCRegInfo_h
