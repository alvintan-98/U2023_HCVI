
#ifndef _CSC_CMD_PATTERN_LABEL_COL_H_
#define _CSC_CMD_PATTERN_LABEL_COL_H_

    
#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdPatternLabel.h"

//##ModelId=41E8136C01F0
class CSCCmdPatternLabelCol : public CSCCmdResult
{

 public:
    //##ModelId=41E8136E013F
	CSCCmdPatternLabelCol();
    //##ModelId=41E8136E0140
    ~CSCCmdPatternLabelCol();

          
    //##ModelId=41E8136E0149
	CSCCmdPatternLabelCol &operator=(const CSCCmdPatternLabelCol& source);	
    //##ModelId=41E8136E014B
	virtual void marshal(DOMElement *parent);
    //##ModelId=41E8136E0155
	virtual void unmarshal(DOMElement *parent);
    //##ModelId=41E8136E015D
	virtual cscCmdData::eXMLObjectType getObjType() const;	


    //##ModelId=41E8136E0172
    bool addPatternLabel( CSCCmdPatternLabel *pPatLabel );
    //##ModelId=41E8136E017B
    std::vector<CSCCmdPatternLabel *> getVecPatternLabel() const;

    virtual std::string toString();     
private:
    //##ModelId=41E8136E0135
    std::vector<CSCCmdPatternLabel *> m_vecPatLabel;

         
};


#endif //_CSC_CMD_PATTERN_LABEL_H_

