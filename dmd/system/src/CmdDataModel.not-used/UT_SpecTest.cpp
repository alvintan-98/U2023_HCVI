#include <vector>
#include <string>
#include "iostream"
#include "CSCTstExecException.h"
#if !defined(_MSC_VER)
#include <sys/time.h>
#endif

#include "SpecBlockCol.h"
#include "PatternExecCol.h"

#ifdef CSC_BENCHMARK_EN
#include "CSCTracer.h"
CSCTracer specData("Spec_data");
#endif

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

int main(int argc, char *argv[])
{
    string doc;
    vector <string> data;
#ifdef CSC_BENCHMARK_EN
    double CPU_SPEED = 1977.421;
    CSCTRACER_SETCLKRATE( CPU_SPEED );
#endif
    XMLPlatformUtils::Initialize();
    try {
    CSCSpecBlockCol *specBlockCol = new CSCSpecBlockCol;
    // create patternExec collection.
    CSCPatternExecCol *patternExecCol = new CSCPatternExecCol;
    CSCPatternExec *patternExec = new CSCPatternExec("func1");
    patternExec->setTimingName("dpinTiming");
    patternExec->setDCLevelsName("dpinLevels");
    patternExec->setPatternBurst("burst1");
    vector<string> cats, selectors;
    cats.push_back("tmode_slow");
    cats.push_back("tmode");
    selectors.push_back("tmode_mix");
    selectors.push_back("tmode_min");
    patternExec->setCats(cats);
    patternExec->setSelectors(selectors);
    patternExecCol->addPatternExec(patternExec);
    CSCPatternBurst *patternBurst = new CSCPatternBurst("burst1");
    //>>
    //vector<string> patFiles;
    //patFiles.push_back("funcPat1");
    //patFiles.push_back("funcPat2");
    //patternBurst->setPatFiles(patFiles);
    CSCPatBurstPatList patList;
    CSCPatBurstPatListItemBase* pItem;

    pItem = new CSCPatBurstPatListItemBase();
    pItem->setPatternName( "funcPat1" );
    patList.addPatListItem( pItem );

    pItem = new CSCPatBurstPatListItemBase();
    pItem->setPatternName( "funcPat2" );
    patList.addPatListItem( pItem );

    patternBurst->addPatList( patList );
    //<<
    patternExecCol->addPatternBurst(patternBurst);
    CSCSpecBlock *specBlock = new CSCSpecBlock("Timing Block");
    CSCSpecCatCol  *specCatCol = new CSCSpecCatCol;
    CSCSpecCat *specCat;
    CSCSpecVarCol *specVarCol;
    CSCSpecVar *sp1, *sp2;
    // create spec selector .
    CSCSpecSelectorCol *specSelectorCol = new CSCSpecSelectorCol;
    CSCSpecSelector *specSelector;
    specSelector = new CSCSpecSelector("tmode_mix");
    CSCSpecValTypeCol *specValTypeCol ;
    specValTypeCol = new CSCSpecValTypeCol;
    CSCSpecValType *specValType;

    specValType = new CSCSpecValType("sp1");
    specValType->setValType(SPEC_TYP);
    specValTypeCol->addSpecValType(specValType);
    specValType = new CSCSpecValType("sp2");
    specValType->setValType(SPEC_MIN);
    specValTypeCol->addSpecValType(specValType);
    specValType = new CSCSpecValType("sp3");
    specValType->setValType(SPEC_MAX);
    specValTypeCol->addSpecValType(specValType);
    specValType = new CSCSpecValType("sp4");
    specValType->setValType(SPEC_MEAS);
    specValTypeCol->addSpecValType(specValType);

    specSelector->setSpecValTypeCol(specValTypeCol);
    specSelectorCol->addSpecSelector(specSelector);

    specSelector = new CSCSpecSelector("tmode_TYP");
    specValTypeCol = new CSCSpecValTypeCol;

    specValType = new CSCSpecValType("sp1");
    specValType->setValType(SPEC_TYP);
    specValTypeCol->addSpecValType(specValType);
    specValType = new CSCSpecValType("sp2");
    specValType->setValType(SPEC_TYP);
    specValTypeCol->addSpecValType(specValType);
    specValType = new CSCSpecValType("sp3");
    specValType->setValType(SPEC_TYP);
    specValTypeCol->addSpecValType(specValType);
    specValType = new CSCSpecValType("sp4");
    specValType->setValType(SPEC_TYP);
    specValTypeCol->addSpecValType(specValType);

    specSelector->setSpecValTypeCol(specValTypeCol);
    specSelectorCol->addSpecSelector(specSelector);

    specBlockCol->setSelectorCol(specSelectorCol);   

    //create category, vars.
    specCat = specCatCol->addSpecCat("tmode_slow");
    specVarCol = new CSCSpecVarCol;
    sp1 = new CSCSpecVar("sp1");
    sp1->setExpr("{ Min '10ns'; Max '400ns'; Typ '100ns'; }");
    sp1->setMinExpr("10ns");
    sp1->setMaxExpr("400ns");
    sp1->setTypExpr("100ns");
    sp1->setTypValue(100.0e-9, 0);
    sp1->setMinValue(10e-9, 0);
    sp1->setMaxValue(400e-9, 0);
    specVarCol->addSpecVar(sp1);
    sp2 = new CSCSpecVar("sp2");
    sp2->setExpr("{ Min '10ns'; Max '200ns'; Typ 'sp1+20ns'; }");
    sp2->setMinExpr("10ns");
    sp2->setMaxExpr("100ns");
    sp2->setTypExpr("sp1 + 10ns");
    //sp2->setTypValue(100.0e-9);
    specVarCol->addSpecVar(sp2);
    specCat->setSpecVarCol(specVarCol);
    //specCatCol->addSpecCat(specCat);
    specCat = new CSCSpecCat("tmode_fast");
    specVarCol = new CSCSpecVarCol;;
    sp1 = new CSCSpecVar("sp1");
    sp1->setExpr("{ Min '10ns'; Max '400ns'; Typ '100ns'; }");
    sp1->setMinExpr("20ns");
    sp1->setMaxExpr("200ns");
    sp1->setTypExpr("200ns");
    sp1->setTypValue(200.0e-9, 1);
    specVarCol->addSpecVar(sp1);
    sp2 = new CSCSpecVar("sp2");
    sp2->setExpr("{ Min '10ns'; Max '400ns'; Typ 'sp1+20ns'; }");
    sp2->setMinExpr("20ns");
    sp2->setMaxExpr("200ns");
    sp2->setTypExpr("sp1 + 20ns"); 
  //  sp2->setValue(200.0e-9); 
    specVarCol->addSpecVar(sp2); 
    specCat->setSpecVarCol(specVarCol);
    specCatCol->addSpecCat(specCat);
    specBlock->setSpecCatCol(specCatCol);
    specBlockCol->addSpecBlock(specBlock);
	specBlockCol->toXMLFile("specXML");
    delete specBlockCol;
    patternExecCol->toXMLFile("patternExecXML");
    delete patternExecCol;
    specBlockCol = new CSCSpecBlockCol;
    specBlockCol->parseXMLFile("specXML");
    std::string buf = specBlockCol->toString();
    std::cout<<buf<<std::endl;
    CSCSpecBlockCol *copySpecCol = new CSCSpecBlockCol;
    *copySpecCol = *specBlockCol;
    copySpecCol->toXMLFile("copySpec");
    delete specBlockCol;
    delete copySpecCol;
    patternExecCol = new CSCPatternExecCol;
    patternExecCol->parseXMLFile("patternExecXML");
    buf = patternExecCol->toString();
    std::cout<<buf<<std::endl;
    CSCPatternExecCol *copyPatExecCol = new CSCPatternExecCol;
    *copyPatExecCol = *patternExecCol;
    copyPatExecCol->toXMLFile("copyPatExec");
    delete copyPatExecCol;
    delete patternExecCol;

    CSCSpecVar *newVar = new CSCSpecVar;
    newVar->setSpecBlock("dpinTiming");
    newVar->setCat("tmode");
    newVar->setName("sp0");
    newVar->setSearchStart(100.0e-9);
    newVar->setSearchStop(500.0e-9);
    newVar->setSearchResolution(10.0e-9);
    newVar->toXMLFile("SpecSearchVar.xml");
    delete newVar;
    newVar = new CSCSpecVar;
    newVar->parseXMLFile("SpecSearchVar.xml");
    newVar->toXMLFile("CopySpecSearchVar.xml");
    }
    catch (CSCErrorException &e) {
        cout<<e.getMessage()<<endl;
        cout<<"unit test failed"<<endl;
        return 0;
    }
    cout<<"PASS"<<endl;
    CSCCmdResult::unsetXML();
    return 0;
}
