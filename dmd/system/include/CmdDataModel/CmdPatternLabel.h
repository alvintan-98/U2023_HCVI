#ifndef _CSC_CMD_PATTERN_LABEL_H_
#define _CSC_CMD_PATTERN_LABEL_H_

    
#include <string>
#include "CmdResult.h"

//##ModelId=41E8136C016E
class CSCCmdPatternLabel : public CSCCmdResult
{

 public:
    //##ModelId=41E8136E00EF
	CSCCmdPatternLabel();
    //##ModelId=41E8136E00F0
    ~CSCCmdPatternLabel();

         
   
    //##ModelId=41E8136E00F9
	CSCCmdPatternLabel& operator=(const CSCCmdPatternLabel& source);
	
    //##ModelId=41E8136E00FB
	virtual void marshal(DOMElement *parent);
    //##ModelId=41E8136E0105
	virtual void unmarshal(DOMElement *parent);
    //##ModelId=41E8136E010E
	virtual cscCmdData::eXMLObjectType getObjType() const;	   

  
    virtual std::string toString();
    
private:

    //##ModelId=41E8136E00DC
	std::string m_strLabelName;
    //##ModelId=41E8136E00E5
	unsigned long long m_uiAddr;
  
};


#endif //_CSC_CMD_PATTERN_LABEL_H_

