#ifndef __CGEM_CNX_CLASS_H_INCLUDED__

#include "gem_cell_IF.h"
typedef bool (*CGEM_DISPATCH_FUNC) (unsigned int, WPARAM, LPARAM, void *);

class dispatchFunction {
public:

	CGEM_DISPATCH_FUNC _f_;
	void *vParam;

	dispatchFunction() { vParam = NULL; _f_ = dispatchFunction::noDispatchFunc; }

	static bool noDispatchFunc(unsigned int msg, WPARAM wParam, LPARAM lp, void *pParam) { return false; }
};

class cgemDevInfo : public gem_cell_IF, public cnx_signalBack {
private:
	std::string m_emptyStr;
	StrPairVector m_emptyStrPairVec;

	simpleMutex& m_cnxMutex;


	uInt2uInt &m_masterMap;
	uInt2uInt m_localMap;

	dispatchFunction& m_masterDispatch;
	dispatchFunction m_localDispatch;

	bool m_usingMasterMap;
	bool m_usingMasterDispatch;
	std::string m_unknownProcStateStr;
	std::map<unsigned int, std::string> m_procStateLookup;

//	bool m_active;

	inline bool getDispatchValue(unsigned int lookup, unsigned int& dispatch);
	inline bool dispatchToController(unsigned int msg, WPARAM wParam, LPARAM lp);
	const std::string& getProcString(unsigned int lookup);


public:
	static bool cnx_OnUpdateEqList(cgemDevInfo *cell, CGEM_ATTACH_FUNC p_attach_func, void *pParam);

	bool OnAddToLog(const std::string &logText)       { return false; }
	bool OnUpdateInfo(void);
	bool OnUpdatePPList(void)                         { return false; }
	bool OnNotifyProductUpdate(bool success);
	bool NotifyEquipConstantInfo(void);
	bool EventReportUpdate(const std::string& evt, const StrPairVector& reportData);


public:
    cgemDevInfo(simpleMutex& simMut, const std::string & iniFile, const std::string & section, const std::string & xmlFile, uInt2uInt &masterMap, dispatchFunction& masterDispatch);
	~cgemDevInfo();
//	bool initCgemConnection(std::string & initDir, unsigned int ID = -1);
//	inline bool isActive(void) {return m_active; }
	bool activate(bool a);

	inline unsigned int nID(void) { return deviceID(); }

	inline const std::string & getEquipName(void) const { return hostName(false);} 

	inline bool resetUpdateStates(void) { return false; }
	bool updateProcState(void);
	bool requestProcState(void);
	bool updateCtrlState(void);
	bool updateCurrentPP(void);

	bool eConstUpdate   (StrVector& eVec);

	bool declare_message_map(uInt2uInt &newMap);

	void declare_dispatch_func(CGEM_DISPATCH_FUNC _f_, void * vP) { 
			if (NULL == _f_) m_usingMasterDispatch = true;
			else {
				m_localDispatch._f_ = _f_; 
				m_localDispatch.vParam = vP; 
				m_usingMasterDispatch = false;
			}
		}

	bool requestEquipConsts(StrVector& eC);
//	std::string &  get_eConst(std::string & eqConst);

	inline bool isLocalTester(void) { return isLocalHost(); }
};

typedef std::map<std::string, cgemDevInfo *, std::less<std::string> >	Str2cgemDevInfo;
// typedef std::map<int, cgemDevInfo *>	Int2cgemDevInfo;

////////////////////////////////////////////////////////////////////////


class cgemInterfaceInfo {
private:
	Str2cgemDevInfo ggs;
//	Int2cgemDevInfo ggi;
	const std::string m_noOpStr;

	uInt2uInt m_masterMap;
	dispatchFunction m_masterDispatch;

	std::string m_cgem_cnx_home;


	inline cgemDevInfo *cg(const std::string & ID) { Str2cgemDevInfo::iterator iter = ggs.find(ID); if (iter != ggs.end()) return iter->second; return NULL; } 


public:
	cgemInterfaceInfo();
	~cgemInterfaceInfo();
    int scanIniFile(const std::string & iniFile, const std::string &  attachTo, const std::string & xmlFile, CGEM_ATTACH_FUNC p_attach_func, void *pParam, simpleMutex& simMut);
	bool cleanupAll(void);

	inline bool isActive(const std::string & ID)         { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->isActive());    }
	inline bool isValidHost(const std::string & ID)      { cgemDevInfo *di = cg(ID); return (di == NULL ? false : true); }
	inline bool activate(const std::string & ID, bool a) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->activate(a));   }

    inline bool resetUpdateStates(const std::string & ID)                    { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->resetUpdateStates());    }

	
	inline bool eConstUpdate   (const std::string & ID, StrVector& eVec)     { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->eConstUpdate(eVec     ));}
	inline bool requestProcState(const std::string & ID)                     { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->requestProcState());     }

	bool declare_message_map(uIntPairVector &messageMap, const std::string & equipID);
	bool declare_dispatch_func(CGEM_DISPATCH_FUNC _func_, void * vParam, const std::string & ID);


	inline bool connect(const std::string & ID)  { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->activate(true));}
	inline bool disconnect(const std::string & ID)  { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->activate(false));}

	inline bool remote(const std::string & ID, bool ctrl)  { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->remote(ctrl));}

	inline bool start(const std::string & ID)  { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->start());}
	inline bool pause(const std::string & ID)  { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->pause());}
	inline bool resume(const std::string & ID) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->resume());}

	inline bool stop(const std::string & ID) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->stop());}
	inline bool startExec(const std::string & ID) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->StartExec());}
	inline bool stopExec(const std::string & ID) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->stopExec());}

	inline bool selectHandler(const std::string & ID, const std::string& handlerName, unsigned long numSites, bool equipSetsLot, const std::vector<unsigned long>& activeSites) {
		cgemDevInfo *di = cg(ID);
		return (di == NULL ? false : di->selectHandler(handlerName, numSites, equipSetsLot, activeSites));
	}


	inline bool addProduct(const std::string & ID, const std::string & p, const std::string & o) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->DownloadPP(p, o));};

	inline bool loadProduct(const std::string & ID, const std::string & p) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->cmdPPSelect(p));}

	inline bool setEquipmentConstant(const std::string & ID, const std::string & eF, const std::string & eV) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->setEquipmentConstant(eF, eV));}
	inline const std::string & getEquipConst(const std::string & ID, const std::string & eqConst) { cgemDevInfo *di = cg(ID); return (di == NULL ? m_noOpStr : di->get_equipConst(eqConst));}

	inline bool requestEquipConsts(const std::string & ID, StrVector& eC) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->requestEquipConsts(eC));}

	inline bool requestProductList(const std::string & ID, StrVector& productList) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->requestProductList(productList));}

	inline bool isLocalTester(const std::string & ID) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->isLocalTester()); }

//	inline bool checkLotStatus(const std::string & ID) {cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->checkLotStatus()); }
	inline bool setLotInfo(const std::string & ID, const std::string & lID, const std::string & wID) { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->setLotInfo(lID, wID)); }

	inline bool set_report_data(const std::string &  ID, const std::string &  CEID_report, const StrVector & reportData, bool normalReport)
		 { cgemDevInfo *di = cg(ID); return (di == NULL ? false : di->set_report_data(CEID_report, reportData, normalReport)); }

};

#define __CGEM_CNX_CLASS_H_INCLUDED__
#endif // __CGEM_CNX_CLASS_H_INCLUDED__
