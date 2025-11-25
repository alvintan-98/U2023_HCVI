// ApgDcmMuxDoc.h: interface for the CSCApgDcmMuxDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(_APGDCMMUXDOC_H_)
#define _APGDCMMUXDOC_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractDoc.h"

#define SCRAM_DATA_MC0 0x8 
#define SCRAM_DATA_MC1 0x9 

class CSCInstDpin96;
class CSCCounterGroupToDcm;
class CSCDcmMux;

class CSCApgDcmMuxDoc : public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCApgDcmMuxDoc);

  public:
    CSCApgDcmMuxDoc(){};
    CSCApgDcmMuxDoc(CSCInstDpin96 * pInstDpin96);
    virtual ~ CSCApgDcmMuxDoc();

    void Init();

	virtual void HwToTable();

	virtual void TableToHw();

	CSCCounterGroupToDcm* getCounterGroupToDcm0(){return m_pCounterGroupToDcm0;}; 
	CSCCounterGroupToDcm* getCounterGroupToDcm1(){return m_pCounterGroupToDcm1;}; 
	CSCDcmMux* getDataToDatabus(){return m_pDataToDatabus;}; 
	CSCDcmMux* getContextToDatabus(){return m_pContextToDatabus;}; 

	void setBypassScramble0( bool bData);
	bool getBypassScramble0();

	void setBypassScramble1( bool bData);
	bool getBypassScramble1();

	void setScramDataSrc( unsigned int uiSrc);
	unsigned int getScramDataSrc();

  private:
	  int m_iPG_ECR_ADD_MX;
	  int m_iIC_DCM_TRANSFER_CSR0;
	  int m_iIC_DCM_SCRAM_PSB_ENABLE;
	  int m_iIC_DCM_SCRAM_PSB_ENABLE2;
	  int m_iIC_DCM_SCRAM_REMAP_VALUE;
	  int m_iIC_DCM_SCRAM_REMAP_VALUE2;
	  int m_iIC_DCM_SCRAM_CSR1;


	  CSCCounterGroupToDcm* m_pCounterGroupToDcm0;
	  CSCCounterGroupToDcm* m_pCounterGroupToDcm1;

	  CSCDcmMux* m_pDataToDatabus;
	  CSCDcmMux* m_pContextToDatabus;

	  int m_iBypassScramble0;
	  int m_iBypassScramble1;

	  int m_iIcSectInd;
};

#endif // !defined(_APGDCMMUXDOC_H_)
