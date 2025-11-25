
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
// $Workfile: CDPinRegInfo.h $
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
// CDPinRegInfo.h

//##ModelId=4096CBF30297
#ifndef  RegisterDescriptor_h
#define  RegisterDescriptor_h

#include <vector>
#include <string>

class RegisterDescriptor {
   public:

    
   //##ModelId=4096CBF5037F
    RegisterDescriptor () {  m_name = "";
    m_adr  = 0;
    m_mask = 0;
    m_size = 0;
    m_defaultValue = 0;
    }

	  

	  
  
   //##ModelId=4096CBF50380
      RegisterDescriptor(  const char* sName,
			   unsigned int iAddress, 
			   unsigned int iMask,
			   unsigned int iSize,
			   unsigned int iDefaultValue = 0) 
	  { m_name  = sName;
	  m_adr   = iAddress;
	  m_mask  = iMask;
	  m_size  = iSize;
	  m_defaultValue = iDefaultValue;
	  }

   //##ModelId=4096CBF5014E
      const char*   m_name;
   //##ModelId=4096CBF5036B
      unsigned int   m_adr;
   //##ModelId=4096CBF5036C
      unsigned int   m_mask;  
   //##ModelId=4096CBF50375
      unsigned int   m_size;
 
      unsigned int  m_defaultValue;

   //##ModelId=4096CBF50393
        virtual ~RegisterDescriptor()
      {};

};

//##ModelId=4096CBF4021F
typedef std::vector <RegisterDescriptor> DPBOARDREGLIST;
     
//list of registers for different board types
    //##ModelId=4096CBF40251
typedef std::vector <DPBOARDREGLIST> DPDIAGREGLIST;
   


#endif   //CDPinRegInfo_h
