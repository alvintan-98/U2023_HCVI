//BPMLogicEventConfigDoc.h: interface for the CSCBPMLogicEventConfigDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifndef BPMLOGICEVENTCONFIG_DOC
#define BPMLOGICEVENTCONFIG_DOC

#include "wx/docview.h"
#include "wx/cmdproc.h"

#include "InteractDoc.h"
#include "InstDIBU.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/services/DIBUCardImp.h"
#include "system/include/services/DIBURegDef.h"
#include "system/include/services/CardImpBase.h"
#include "system/include/services/BPMInterface.h"
#include "system/include/services/BPMSpiInterfaceImp.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "system/include/common/idTranslations.h"
#include "system/include/services/BPMI2cInterfaceImp.h"

class CSCBPMLogicEventConfigGrid;
class CSCBPMLogicEventConfigGridTable;
class CSCBPMLogicEventAndOrDoc;

class CSCBPMLogicEventConfigDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCBPMLogicEventConfigDoc)

  public:
            enum EDataState
    {
        DATA_INIT,
        DATA_CHANGED,
        DATA_DIFFER,
        DATA_DISABLED
    };


    CSCBPMLogicEventConfigDoc(void){};
	CSCBPMLogicEventConfigDoc(CSCInstDIBU *m_pInstDIBU, unsigned int uiModule);
     ~CSCBPMLogicEventConfigDoc(void);

    void Init();
	void SetDiagDocPtrs_NULL();

    virtual void HwToTable();
    virtual void TableToHw();
    
    void setValue(unsigned int iFunc, unsigned int iEvent, unsigned int uiValue);
	void setDiagDoc(CSCBPMLogicEventAndOrDoc* pDiagDoc, int iFunc){m_pDiagDoc[iFunc] = pDiagDoc;};

	void ForceDataFromHW();
    void SetGridCellValue(unsigned int iFunc, unsigned int iSrc, unsigned int uiValue);
	unsigned int GetCurModule() { return m_uiModule; }
 
    static wxColour m_clrData[3][2];
private:
    
    CSCBPMLogicEventConfigGrid* m_pGrid ;
    CSCBPMLogicEventConfigGridTable* m_pTable;        
	bool m_bHwToDiag;
    
private:
  CSCBPMLogicEventAndOrDoc* m_pDiagDoc[DIBU_FUNCS_NUM];
  CSCInstDIBU *m_pInstDIBU;
  unsigned int m_iDibuEventsNum;
  unsigned int m_uiModule;
};

#endif //BPMLOGICEVENTCONFIG_DOC
