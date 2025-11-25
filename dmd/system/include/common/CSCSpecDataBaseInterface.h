#ifndef _CSC_SPEC_DATA_BASE_INTERFACE_HEADER_
#define _CSC_SPEC_DATA_BASE_INTERFACE_HEADER_

#include "SpecBlockCol.h"
#include "CSCSpecSymbolTableMgr.h"
#include "SpecDependVarCol.h"

class CSCSpecDataBaseInterface {

public:
    static void setInstance(CSCSpecDataBaseInterface *instance); 
    static CSCSpecDataBaseInterface *getInstance();

    virtual void setSpecBlockCol(CSCSpecBlockCol *specBlockCol) = 0;
    virtual CSCSpecBlockCol *getSpecBlockCol() =0;
    virtual void setSymbolTableMgr(CSCSpecSymbolTableMgr *tblMgr) = 0;
    
    virtual void createSpecSymbolTables(CSCSpecBlockCol *specBlockCol) =0;

    virtual ~CSCSpecDataBaseInterface() { }

    virtual void unload() =0;
    // create selector objects.
    virtual void createSelectorObjs(CSCSpecBlockCol *specBlockCol)= 0;
    // get depends.
    virtual void getDepends(std::vector<CSCSpecSymbolTableEntry *> &list,std::vector<unsigned long> &activeSites,  CSCSpecDependVarCol *dependCol)=0;
    // set spec value type. fill the depend list.
    virtual void setSpecValueType(const std::string &selectorName, const std::string &name, CSC::DMD::CSCSpecValueType type, std::vector<CSCSpecSymbolTableEntry *> &entryList)=0;
    virtual void setSpecValueType(const std::string &timing, const std::string &dcLevels, const std::string &name, CSC::DMD::CSCSpecValueType type, std::vector<CSCSpecSymbolTableEntry *> &entryList)=0;
    // get the depend info. the result will be filled.
    virtual void getDependInfo(std::vector<CSCSpecSymbolTableEntry *> &entryList,  std::vector<unsigned long> &activeSites, void *result)=0;
    virtual void setupSelectors(CSCSpecSymbolTable *table, std::vector<std::string> &selectorNames) = 0;
    virtual std::string getSpecBlockName(const std::string &catName) = 0;
protected:
    CSCSpecDataBaseInterface() {}
private:
    static CSCSpecDataBaseInterface *m_instance;
};

#endif
