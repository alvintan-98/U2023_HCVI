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
//   $Workfile: CSCRT_DPIN96PGCommRamRT.cpp $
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

#include <iostream>
#include "CSCRT_DPIN96PGCommRamRT.h"

DPIN96PGCommRamRT::DPIN96PGCommRamRT(DPIN96ReaderWriterRT* pReaderWriter){
  m_pReaderWriter = pReaderWriter;
}

STATUS
DPIN96PGCommRamRT::clearRam(unsigned int omni){
  unsigned int i;
  unsigned int pData[S_PG_COM_RAM0];
  
  if (!is_valid_omni(TRUE, omni, "pg_clear_comm_ram"))
    return ERROR;
  
  for (i=0; i<S_PG_COM_RAM0; i++) {
    pData[i] = 0;
  }
  
  m_pReaderWriter->K2burstwrite(omni, R_PG_COM_RAM0, 0, S_PG_COM_RAM0, pData);
  m_pReaderWriter->K2burstwrite(omni, R_PG_COM_RAM1, 0, S_PG_COM_RAM0, pData);
  
  return OK;
}

STATUS
DPIN96PGCommRamRT::getContent(unsigned int omni,
                              unsigned int startAddr,
                              unsigned int endAddr,
                              unsigned long long *content){
  
  unsigned int b39_32[S_PG_COM_RAM0], b31_0[S_PG_COM_RAM0];
  unsigned int num_elements, i/*, m_pg_com_ram0, m_pg_com_ram1*/;
  //unsigned long long mask_com_ram;;

  if (!is_valid_omni(FALSE, 
                     omni, 
                     "getCommRamContent")){
    return ERROR;
  }

  if (is_null_pointer((unsigned int*)content, 
                      "content", 
                      "getCommRamContent")){
    return ERROR;
  }
  
  if (!is_valid_ram_offsets(startAddr, 
                            endAddr, 
                            S_PG_COM_RAM0, 
                            "getCommRamContent")){
    return ERROR;
  }
  
  //m_pg_com_ram0 = M_PG_COM_RAM0;
  //m_pg_com_ram1 = M_PG_COM_RAM1;
  /* Combine M_PG_COM_RAM0 and M_PG_COM_RAM1 into one 64-bit integer. */
  //mask_com_ram = (unsigned long long)m_pg_com_ram1<<32 | (unsigned long long)m_pg_com_ram0;

  num_elements = endAddr - startAddr + 1;
 
  m_pReaderWriter->K2burstread(omni, R_PG_COM_RAM0, startAddr, num_elements, b31_0); 
  m_pReaderWriter->K2burstread(omni, R_PG_COM_RAM1, startAddr, num_elements, b39_32); 
  
  for (i=0; i<num_elements; i++) {
    content[i] = (unsigned long long)(b39_32[i]);
    content[i] <<= 32;
    content[i] |= (unsigned long long)(b31_0[i]);
    std::cout << "CommRAM[" << startAddr << "] = " << content[i] << std::endl;
  }
  
  return OK;

}

STATUS
DPIN96PGCommRamRT::setContent(unsigned int omni,
                              unsigned int startAddr,
                              unsigned int endAddr,
                              unsigned long long *content){
  
  unsigned int b39_32[S_PG_COM_RAM0], b31_0[S_PG_COM_RAM0];
  unsigned int num_elements, i/*, m_pg_com_ram0, m_pg_com_ram1*/;
  //unsigned long long mask_com_ram;
  
  if (!is_valid_omni(TRUE, omni, "setCommRamContent")){
    return ERROR;
  }
  if (is_null_pointer((unsigned int*)content, 
                      "content", 
                      "setCommRamContent")){
    return ERROR;
  }
  if (!is_valid_ram_offsets(startAddr, 
                            endAddr, 
                            S_PG_COM_RAM0, 
                            "setCommRamContent")){
    return ERROR;
  }

  //m_pg_com_ram0 = M_PG_COM_RAM0;
  //m_pg_com_ram1 = M_PG_COM_RAM1;
  /* Combine M_PG_COM_RAM0 and M_PG_COM_RAM1 into one 64-bit integer. */
  //mask_com_ram = static_cast<unsigned long long>(m_pg_com_ram1<<32) | 
  //  static_cast<unsigned long long>(m_pg_com_ram0);

  num_elements = endAddr - startAddr + 1;
#if 0
  for (i=0; i<num_elements; i++) {
    if (!is_valid_list_elem64(content, 
                              "content", 
                              i, 
                              mask_com_ram, 
                              "setCommRamContent"))
      return ERROR;
  }
#endif
  
  for (i=0; i<num_elements; i++) {
    b31_0[i] = static_cast<unsigned int>(content[i]);
    b39_32[i] = static_cast<unsigned int>(content[i] >> 32);
  }
  
  m_pReaderWriter->K2burstwrite(omni, R_PG_COM_RAM0, startAddr, num_elements, b31_0); 
  m_pReaderWriter->K2burstwrite(omni, R_PG_COM_RAM1, startAddr, num_elements, b39_32); 
  
  return OK;

}

