//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:        1.0
//
//   Date:           11/02/06
//
//   Author:         Hong Lin
//
//   Description:    stil information 
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_STIL_INFO_H
#define _CMDDATAMODEL_STIL_INFO_H

#include <string>
#include "CmdResult.h"
#include "CscDmdApi.h"
#include "CmdStringCollection.h"

class CSCStilInfo : public CSCCmdResult
{
 public:
	CSCStilInfo ();
	virtual ~ CSCStilInfo ();


	CSCStilInfo& operator=(const CSCStilInfo& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::StilInfo;}

	void setUserDSM(bool value) { m_userDSM = value; }
	bool hasUserDSM() const { return m_userDSM; }

	CSCCmdStringCollection* getSpecBlockNames() const {return 	m_specBlockNames;}
	void setSpecBlockNames(CSCCmdStringCollection* names){m_specBlockNames = names;}

	CSCCmdStringCollection* getCatBlockNames() const {return 	m_catBlockNames;}
	void setCatBlockNames(CSCCmdStringCollection* names){m_catBlockNames = names;}

	CSCCmdStringCollection* getSelectorBlockNames() const {return 	m_selectorBlockNames;}
	void setSelectorBlockNames(CSCCmdStringCollection* names){m_selectorBlockNames = names;}

	CSCCmdStringCollection* getDCLevelsBlockNames() const {return 	m_dclevelsBlockNames;}
	void setDCLevelsBlockNames(CSCCmdStringCollection* names){m_dclevelsBlockNames = names;}

	CSCCmdStringCollection* getTimingBlockNames() const {return 	m_timingBlockNames;}
	void setTimingBlockNames(CSCCmdStringCollection* names){m_timingBlockNames = names;}

	CSCCmdStringCollection* getPatternBurstBlockNames() const {return 	m_patternBurstBlockNames;}
	void setPatternBurstBlockNames(CSCCmdStringCollection* names){m_patternBurstBlockNames = names;}

	CSCCmdStringCollection* getPatternExecBlockNames() const {return 	m_patternExecBlockNames;}
	void setPatternExecBlockNames(CSCCmdStringCollection* names){m_patternExecBlockNames = names;}

	CSCCmdStringCollection* getPatternBlockNames() const {return 	m_patternBlockNames;}
	void setPatternBlockNames(CSCCmdStringCollection* names){m_patternBlockNames = names;}

	CSCCmdStringCollection* getApgSteeringBlockNames() const {return 	m_apgSteeringBlockNames;}
	void setApgSteeringBlockNames(CSCCmdStringCollection* names){m_apgSteeringBlockNames = names;}

	CSCCmdStringCollection *getAPGCaptureConfigNames() const {
		return 	m_apgCaptureConfigNames;
	}
	void setAPGCaptureConfigNames(CSCCmdStringCollection* names){
		delete m_apgCaptureConfigNames;
		m_apgCaptureConfigNames = names;
	}
	
	CSCCmdStringCollection* getScanChainBlockNames() const {return 	m_scanChainBlockNames;}
	void setScanChainBlockNames(CSCCmdStringCollection* names){m_scanChainBlockNames = names;}

	CSCCmdStringCollection* getScanStructureBlockNames() const {return 	m_scanStructureBlockNames;}
	void setScanStructureBlockNames(CSCCmdStringCollection* names){m_scanStructureBlockNames = names;}

	CSCCmdStringCollection* getMacroDefBlockNames() const {return 	m_macroDefBlockNames;}
	void setMacroDefBlockNames(CSCCmdStringCollection* names){m_macroDefBlockNames = names;}

	CSCCmdStringCollection* getProcedureBlockNames() const {return 	m_procedureBlockNames;}
	void setProcedureBlockNames(CSCCmdStringCollection* names){m_procedureBlockNames = names;}

	CSCCmdStringCollection* getSavedKeyBlockNames() const {return 	m_savedKeyBlockNames;}
	void setSavedKeyBlockNames(CSCCmdStringCollection* names){m_savedKeyBlockNames = names;}

	void removeAll();

	CSCCmdStringCollection* getDpsBlockNames() const {return 	m_dpsBlockNames;}
	void setDpsBlockNames(CSCCmdStringCollection* names){m_dpsBlockNames = names;}

	CSCCmdStringCollection* getVisBlockNames() const {return 	m_visBlockNames;}
	void setVisBlockNames(CSCCmdStringCollection* names){m_visBlockNames = names;}

	CSCCmdStringCollection* getPinPMUBlockNames() const {return 	m_pinPmuBlockNames;}
	void setPinPMUBlockNames(CSCCmdStringCollection* names){m_pinPmuBlockNames = names;}

	CSCCmdStringCollection* getHdviBlockNames() const {return 	m_hdviBlockNames;}
	void setHdviBlockNames(CSCCmdStringCollection* names){m_hdviBlockNames = names;}

 private:
	void copyData(const CSCStilInfo &source);

	bool m_userDSM;
	CSCCmdStringCollection*		m_specBlockNames;
	CSCCmdStringCollection*		m_catBlockNames;
	CSCCmdStringCollection*		m_selectorBlockNames;
	CSCCmdStringCollection*		m_dclevelsBlockNames;
	CSCCmdStringCollection*		m_timingBlockNames;
	CSCCmdStringCollection*		m_patternBurstBlockNames;
	CSCCmdStringCollection*		m_patternExecBlockNames;
	CSCCmdStringCollection*		m_patternBlockNames;
	CSCCmdStringCollection*		m_apgSteeringBlockNames;
	CSCCmdStringCollection *m_apgCaptureConfigNames;
	CSCCmdStringCollection*		m_scanChainBlockNames;
	CSCCmdStringCollection*		m_scanStructureBlockNames;
	CSCCmdStringCollection*		m_macroDefBlockNames;
	CSCCmdStringCollection*		m_procedureBlockNames;

	CSCCmdStringCollection*		m_savedKeyBlockNames;
	CSCCmdStringCollection*		m_dpsBlockNames;
	CSCCmdStringCollection*		m_visBlockNames;
	CSCCmdStringCollection*		m_pinPmuBlockNames;
	CSCCmdStringCollection*		m_hdviBlockNames;
};

#endif //_CMDDATAMODEL_STIL_INFO_H

