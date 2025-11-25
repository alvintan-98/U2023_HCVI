
//##ModelId=3FA2B4DC035D
#ifndef  CMemInfo_h
#define  CMemInfo_h

#include <vector>
#include <string>
#include "CRegInfo.h"

class CSCMemInfo : public CSCRegInfo {
   public:

   //##ModelId=3FA2B4E003B2
      CSCMemInfo():CSCRegInfo(){ m_size = 0; }

   //##ModelId=3FA2B4E003B3
      CSCMemInfo(  unsigned int iAddressType, 
                   unsigned int lStartAddress, 
                   unsigned int lSize, 
                   std::string sName,  
                   unsigned int lCareBits ) 
                   : CSCRegInfo( iAddressType, lStartAddress, sName, lCareBits )
                   { m_size = lSize;}

   //##ModelId=3FA2B4E0033A
      unsigned int  m_size;

   //##ModelId=3FA2B4E003C7
      ~CSCMemInfo()
      {};

};

//list of memories on a single board
//##ModelId=3FA8173500ED
typedef std::vector <CSCMemInfo > BOARDMEMLIST;
     
//list of memories for multiple boards
//##ModelId=3FA817350224
typedef std::vector <BOARDMEMLIST > DIAGMEMLIST;

#endif   //CMemInfo_h
