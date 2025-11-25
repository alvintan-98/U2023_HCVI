#ifndef _CSC_CMD_SCAN_MEM_COL_H_
#define _CSC_CMD_SCAN_MEM_COL_H_

    
#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdScanEntry.h"

//##ModelId=41E8136D001B
class CSCCmdScanMemCol : public CSCCmdResult
{

 public:
    //##ModelId=41E8136E0352
	CSCCmdScanMemCol();
    //##ModelId=41E8136E0353
    ~CSCCmdScanMemCol();



    //##ModelId=41E8136E035D
	CSCCmdScanMemCol &operator=(const CSCCmdScanMemCol& source);	
    //##ModelId=41E8136E0366
	virtual void marshal(DOMElement *parent);
    //##ModelId=41E8136E0369
	virtual void unmarshal(DOMElement *parent);
    //##ModelId=41E8136E0372
	virtual cscCmdData::eXMLObjectType getObjType() const; 
    //##ModelId=41E8136E037B
    bool addScanEntry( CSCCmdScanEntry *pScanEntry ); 

    //##ModelId=41E8136E037D
    std::vector<CSCCmdScanEntry *> getVecScanEntry() const;

    virtual std::string toString();        

private:

    //##ModelId=41E8136E033F
    std::vector<CSCCmdScanEntry *> m_vecScanEntry;
    //##ModelId=41E8136E0348
    std::map<std::string,CSCCmdScanEntry *>m_mappedScanEntry;

    
};


#endif //_CSC_CMD_SCAN_MEM_COL_H_


