#ifndef INCLUDE_EXEUTIL_CMD_DCLevelsPerSignal_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_DCLevelsPerSignal_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdSignal.h"
#include "CscDmdApi.h"
#include "CmdValueSiteMap.h"

class CSCCmdDCLevelsPerSignal : public CSCCmdResult
{
  public:
        #define addToStilMap(data) { m_stilMap[data->getStilOrder()] = data; } 
	CSCCmdDCLevelsPerSignal();


	CSCCmdDCLevelsPerSignal(const CSCCmdDCLevelsPerSignal& source) {
		copyData(source);
	}
	virtual ~CSCCmdDCLevelsPerSignal();

	CSCCmdDCLevelsPerSignal& operator=(const CSCCmdDCLevelsPerSignal& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	void marshal(DOMElement *root);

	void unmarshal(DOMElement *root);

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDCLevelsPerSignal;}

	void setDCLevelsPerSignalName(const std::string &name) { m_dcName = name; }
	void setPatExecName(const std::string &name) { m_patExecName = name; }
	void setVih(CSCCmdValueSiteMap *vih) { m_vih = vih; addToStilMap(vih)}
	void setVil(CSCCmdValueSiteMap *vil) { m_vil = vil; addToStilMap(vil)}
	void setDriverVRange(double driverVRange) {m_driverVRange = driverVRange;}
	void setVoh(CSCCmdValueSiteMap *voh) {m_voh = voh; addToStilMap(voh)}
	void setVol(CSCCmdValueSiteMap *vol) {m_vol = vol; addToStilMap(vol)}
	void setComparatorVRange(double comparatorVRange) {m_comparatorVRange = comparatorVRange;}
	void setVforceMode(CSC::DMD::CSCVForceMode VforceMode) {m_VforceMode=VforceMode; }
	void setDriverEnable(CSC::DMD::CSCDriverStatus driverEnable) {m_driverEnable = driverEnable; }
	void setComparatorEnable(CSC::DMD::CSCCmpStatus comparatorEnable) {m_comparatorEnable = comparatorEnable; }
	void setDriveMode(CSC::DMD::CSCDriveMode driveMode) {m_driveMode = driveMode;}
	void setVihh(CSCCmdValueSiteMap *vihh){m_vihh = vihh; addToStilMap(vihh)}
	void setSignal(CSCCmdSignal *signal) {m_signal = signal; }
    //for LDI
	void setIol(CSCCmdValueSiteMap *iol) { m_iol = iol;}
	void setIoh(CSCCmdValueSiteMap *ioh) { m_ioh = ioh;}
	void setLoadVref0(CSCCmdValueSiteMap *cvoltage) { m_cvoltage = cvoltage;}
	void setLoadVref1(CSCCmdValueSiteMap *cvoltage) { m_cvoltage = cvoltage;}
    //
	std::string getDCLevelsPerSignalName() const { return m_dcName; }
	std::string getPatExecName() const { return m_patExecName; }
	CSCCmdValueSiteMap *getVih() const {return m_vih;} 
	CSCCmdValueSiteMap *getVil() const {return m_vil;}
	double getDriverVRange() const {return m_driverVRange;}
	CSCCmdValueSiteMap *getVoh() const {return m_voh;}
	CSCCmdValueSiteMap *getVol() const {return m_vol;}
	double getComparatorVRange() const {return m_comparatorVRange;}
	CSC::DMD::CSCVForceMode getVforceMode() const {return m_VforceMode; }
        CSC::DMD::CSCDriverStatus getDriverEnable() const {return m_driverEnable; }
        CSC::DMD::CSCCmpStatus  getComparatorEnable() const {return m_comparatorEnable; }
        CSC::DMD::CSCDriveMode getDriveMode() const {return m_driveMode;}
	CSCCmdValueSiteMap *getVihh() const {return m_vihh;}
	CSCCmdSignal  *getSignal() const {return m_signal; }
	bool isMatch(CSCCmdDCLevelsPerSignal *dcLevels); 
	void setStilOrder(int order) { m_stilOrder = order; }
	int getStilOrder() { return m_stilOrder; }
    //for LDI
	CSCCmdValueSiteMap *getIol() const {return m_iol;} 
	CSCCmdValueSiteMap *getIoh() const {return m_ioh;} 
	CSCCmdValueSiteMap *getLoadVref0() const {return m_cvoltage;} 
	CSCCmdValueSiteMap *getLoadVref1() const {return m_cvoltage;} 
	
	virtual std::string toSTILString()const;
        std::map<int, CSCCmdValueSiteMap*> getStilMap() const { return m_stilMap; };

 private:
	void copyData(const CSCCmdDCLevelsPerSignal&source) {
		m_dcName = source.m_dcName;
		m_patExecName = source.m_patExecName;
		m_signal = source.m_signal == 0 ? 0 : 
		  new CSCCmdSignal(*source.m_signal);
		m_vih = source.m_vih == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vih);
		m_vil = source.m_vil == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vil);
		m_vihh = source.m_vihh == 0 ? 0 :
		  new CSCCmdValueSiteMap(*source.m_vihh);
		m_voh = source.m_voh == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_voh);
		m_vol = source.m_vol == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_vol);
		m_driverVRange = source.m_driverVRange;
		m_comparatorVRange = source.m_comparatorVRange;
		m_VforceMode = source.m_VforceMode;
		m_driverEnable = source.m_driverEnable;
		m_comparatorEnable = source.m_comparatorEnable;
		m_driveMode = source.m_driveMode;
		m_stilOrder = source.m_stilOrder;
		//for LDI
		m_iol = source.m_iol == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_iol);
		m_ioh = source.m_ioh == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_ioh);
		m_cvoltage = source.m_cvoltage == 0 ? 0 : new CSCCmdValueSiteMap(*source.m_cvoltage);
		//
	}
    void clear();

	std::string m_dcName;
	std::string m_patExecName;
	CSCCmdSignal *m_signal;
	CSCCmdValueSiteMap *m_vih;
	CSCCmdValueSiteMap *m_vil;
	CSCCmdValueSiteMap *m_vihh;
	CSCCmdValueSiteMap *m_voh;
	CSCCmdValueSiteMap *m_vol;
	//for LDI
	CSCCmdValueSiteMap *m_iol;
	CSCCmdValueSiteMap *m_ioh;
	CSCCmdValueSiteMap *m_cvoltage;
	//
	double m_driverVRange;
	double m_comparatorVRange;
	CSC::DMD::CSCVForceMode m_VforceMode;
        CSC::DMD::CSCDriverStatus m_driverEnable;
        CSC::DMD::CSCCmpStatus  m_comparatorEnable;
	// it should be enum type. use int for now.
	// the data should be VIHH, HIZ.
        CSC::DMD::CSCDriveMode m_driveMode;
	int m_stilOrder;
	static double m_initValue;
        std::map<int, CSCCmdValueSiteMap*> m_stilMap;

};

extern std::ostream& operator<<(std::ostream& stream, const
  CSCCmdDCLevelsPerSignal& object);

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
