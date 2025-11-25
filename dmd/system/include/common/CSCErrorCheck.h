#ifndef INCLUDE_COMMON_CSCERRORCHECK_H_HEADER_INCLUDED_C0971D85
#define INCLUDE_COMMON_CSCERRORCHECK_H_HEADER_INCLUDED_C0971D85


// *********************************************************************************
// Name 
//     CSCErrorCheck
// Description
//     this is for the error check flag.
// **********************************************************************************
//##ModelId=3F68FC42032E
class CSCErrorCheck
{
 public:
   //##ModelId=3F68FDE2026F
   CSCErrorCheck(); 

   //##ModelId=3F68FDE3016C
   virtual ~CSCErrorCheck();

   //##ModelId=3F68FCD0029A
   static bool m_errorCheck;

};

//bool CSCErrorCheck::m_errorCheck = false;

#define errorCheckOn()  CSCErrorCheck::m_errorCheck

#endif /* INCLUDE_COMMON_CSCERRORCHECK_H_HEADER_INCLUDED_C0971D85 */
