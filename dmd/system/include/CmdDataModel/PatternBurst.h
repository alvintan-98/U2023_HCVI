#ifndef INCLUDE_CSCPatternBurst_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CSCPatternBurst_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include <limits>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
//>>CSC00060398 
#include "CSCPatBurstPatList.h"
//<<

class CSCPatternBurst : public CSCCmdResult
{
 public:

	CSCPatternBurst()
	  : m_lineNumber(std::numeric_limits<unsigned int>::max()) {}
	CSCPatternBurst(const std::string &name)
	  : m_name(name),
		m_lineNumber(std::numeric_limits<unsigned int>::max()) {}


	CSCPatternBurst &operator=(const CSCPatternBurst &data);

    virtual std::string toString();

    virtual void marshal(DOMElement * rootElement);

    virtual void unmarshal(DOMElement * rootElement);

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

   // check if the var expression matches the current object.
    bool isMatch(CSCPatternBurst *patternBurst);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::PatternBurst; }

   void setName(const std::string &name) { m_name = name; }
    
   std::string  getName() const { return m_name; }


   virtual ~CSCPatternBurst();

   virtual std::string toSTILString()const;


    //>>CSC00060398 
    //void setPatFiles(std::vector<std::string> &patFiles) { m_patFiles = patFiles;}
    //void addPatFile(const std::string &name) {
    //  m_patFiles.push_back(name);
    //}
    //std::vector<std::string> getPatFiles() const { return m_patFiles; }
    void addPatList( const CSCPatBurstPatList& patList ){
        m_patBurstPatList = patList;
    }

    const std::vector<CSCPatBurstPatListItemBase*>& getPatList() const{
        return m_patBurstPatList.getPatList();
    }
    //<<

	void setLineNumber(unsigned int lineNo) { m_lineNumber = lineNo; }
	unsigned int getLineNumber() const { return m_lineNumber; }
    
  private: 
    void copyData(const CSCPatternBurst &inData);


   // output result buffer.
  
    std::string m_buffer;
    std::string m_name;
    //std::vector<std::string> m_patFiles;
    //>>CSC00060398 
    //the m_patFiles must be removed because the new CSCPatBurstPatList object contains patFile-info, 
    //which is actualy the pattern-name
    CSCPatBurstPatList m_patBurstPatList;
    //<<

	unsigned int m_lineNumber;  // NOT supported in marsharl or serialize.
};

extern std::ostream& operator<<(std::ostream& stream, const CSCPatternBurst&
  object);

#endif /* INCLUDE_CSCPatternBurst_H_HEADER_INCLUDED_C0009D2C */
