#ifndef INCLUDE_EXEUTIL_CMDINTCOLLECTION_H_HEADER_INCLUDED_C000D30B
#define INCLUDE_EXEUTIL_CMDINTCOLLECTION_H_HEADER_INCLUDED_C000D30B
#include "CmdResult.h"
#include <vector>

class CSCCmdIntCollection : public CSCCmdResult
{
 public:
   void add(unsigned long data);

   CSCCmdIntCollection();

   CSCCmdIntCollection(const std::string &command);
	CSCCmdIntCollection(const CSCCmdIntCollection& source)
	  : m_result(source.m_result) {}
	CSCCmdIntCollection& operator=(const CSCCmdIntCollection& source) {
		if (this != &source) {
			m_result = source.m_result;
		}
		return *this;
	}

   virtual ~CSCCmdIntCollection();

   void marshal(DOMElement *parent);
   void unmarshal(DOMElement *parent);
   std::vector <unsigned long > getResult() const ;
   cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdIntCollection;}

private:
    std::vector <unsigned long> m_result;


};


#endif /* INCLUDE_EXEUTIL_CMDINTCOLLECTION_H_HEADER_INCLUDED_C000D30B */
