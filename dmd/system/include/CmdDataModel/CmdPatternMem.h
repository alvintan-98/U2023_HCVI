#ifndef _CSC_CMD_PATTERN_MEM_H_
#define _CSC_CMD_PATTERN_MEM_H_

    
#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdScanMemCol.h"
#include "CmdPatternBlkCol.h"

//##ModelId=41E8136C0268
class CSCCmdPatternMem : public CSCCmdResult
{

 public:

    //##ModelId=41E8136E01AD
	CSCCmdPatternMem();
    //##ModelId=41E8136E01B7
    ~CSCCmdPatternMem();



    //##ModelId=41E8136E01C1
	CSCCmdPatternMem &operator=(const CSCCmdPatternMem& source);	
    //##ModelId=41E8136E01C3
	virtual void marshal(DOMElement *parent);
    //##ModelId=41E8136E01CD
	virtual void unmarshal(DOMElement *parent);
    //##ModelId=41E8136E01D7
	virtual cscCmdData::eXMLObjectType getObjType() const; 
    //##ModelId=41E8136E01E0
    bool setScanCol( CSCCmdScanMemCol *pScanCol ); 
    //##ModelId=41E8136E01E2
    bool setPatternBlkCol( CSCCmdPatternBlkCol *pPatternBlkCol);

    //##ModelId=41E8136E01EA
    CSCCmdScanMemCol * getScanMemCol() const;
    //##ModelId=41E8136E01F3
    CSCCmdPatternBlkCol * getPatternBlkCol() const;
    
    virtual std::string toString();
        
private:
    //##ModelId=41E8136E0190
    CSCCmdScanMemCol    *m_pScanMemCol;
    //##ModelId=41E8136E01A4
    CSCCmdPatternBlkCol  *m_pPatternBlkCol;
    
};


#endif //_CSC_CMD_PATTERN_MEM_H_



