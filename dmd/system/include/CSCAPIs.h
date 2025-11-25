#ifndef INCLUDE_COMMON_CSCAPIS_H_HEADER_INCLUDED_C0429F8C
#define INCLUDE_COMMON_CSCAPIS_H_HEADER_INCLUDED_C0429F8C

#include <map>
#include <string>

// **********************************************************************
// Name
//         CSCAPIs
// Description
//          This class include API map which is the each layer interface
// class::method map to API hierarchy.
// Example,  APIMap[CSCWaveformTableInterface::setPeriod] =
// cscTester->Timing->Wft->setPeriod.
// *********************************************************************
//##ModelId=4075FBAD01CA
class CSCAPIs
{
 public:
   //##ModelId=4075FBAF0319
   CSCAPIs();

   //##ModelId=4075FBAF031A
   virtual ~CSCAPIs();
   
   static void unload() { delete m_instance; }


   //##ModelId=416EF7CB0323
   std::map <std::string, std::string>  getAPIMap() const {
      return m_APIKeyMap; }

 private:
   //##ModelId=4091A8F90376
   static CSCAPIs * m_instance;

   //##ModelId=4075FBAF0318
   std::map <std::string, std::string>  m_APIKeyMap;

};



#endif /* INCLUDE_COMMON_CSCAPIS_H_HEADER_INCLUDED_C0429F8C */
