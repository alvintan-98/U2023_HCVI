//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCRT_DPIN96PGCommRamRT.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          May, 19, 2006
//
//   Author:        Hanna Cai
//
//   Description:   CSCDPIN96PGCommRamRT implements functions necessary to
//                  provide acess functionalities to the communication RAM
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   05/19/06 1.0	   hcai    Created
//
//=============================================================================

#ifndef __CSCRT_DPIN96PGCOMMRAMRT_H__
#define __CSCRT_DPIN96PGCOMMRAMRT_H__

#include "CSCRT_DPIN96ReaderWriterRT.h"

class DPIN96PGCommRamRT : public DPIN96MiscServicesRT{
public:
  DPIN96PGCommRamRT(DPIN96ReaderWriterRT* m_pReaderWriter);
  ~DPIN96PGCommRamRT(){}
  //reset the content of the RAM
  STATUS clearRam(unsigned int omni);
  
  //get the content at a particular address
  //of the Ram
  STATUS getContent(unsigned int omni,
                    unsigned int startAddr,
                    unsigned int endAddr,
                    unsigned long long* content);

  STATUS setContent(unsigned int omni,
                    unsigned int startAddr,
                    unsigned int endAddr,
                    unsigned long long *content);

  
private:
  //May need some functions in this object.
  //DPIN96MiscServicesRT* m_pMiscRT;
  //need this to read and write to device driver
  DPIN96ReaderWriterRT* m_pReaderWriter;
  
};

#endif
