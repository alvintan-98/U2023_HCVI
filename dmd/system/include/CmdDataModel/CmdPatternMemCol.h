#ifndef _CSC_CMD_PATTERN_MEM_COL_H_
#define _CSC_CMD_PATTERN_MEM_COL_H_

    
#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdPatternMem.h"

//##ModelId=41EC5E9C01BE
class CSCCmdPatternMemCol : public CSCCmdResult
{

 public:

    //##ModelId=41EC5EA00319
   	CSCCmdPatternMemCol();
   
    //##ModelId=41EC5EA00373
    ~CSCCmdPatternMemCol();

    
    //##ModelId=41EC5EA1002B
	CSCCmdPatternMemCol &operator=(const CSCCmdPatternMemCol& source);	
    //##ModelId=41EC5EA1008F
    virtual void marshal(DOMElement *parent);
    //##ModelId=41EC5EA1014D
    virtual void unmarshal(DOMElement *parent);
    //##ModelId=41EC5EA101C6
    virtual cscCmdData::eXMLObjectType getObjType() const; 
    
    void setPatternMem( CSCCmdPatternMem *pPatternMem );

    CSCCmdPatternMem * getPatternMem() const;

    virtual std::string toString();
        
private:
    
     CSCCmdPatternMem *m_pPatternMem;

 
};


#endif //_CSC_CMD_PATTERN_MEM_COL_H_




