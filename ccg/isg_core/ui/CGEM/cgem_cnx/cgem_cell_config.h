#ifndef __CGEM_XMP_PARSER_H_INCLUDED__

#include "std_helper_types.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/parserInternals.h>

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

typedef enum _vid_sub_types {
	UNKNOWN_VID_TYPE = 0,
	EC_VID_TYPE = 1,
	SV_VID_TYPE,
	DV_VID_TYPE,
	END_VID_TYPE_LIST
} VID_SUB_TYPES;

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

class c_prm_data {
private:
	unsigned int m_deviceID;
	std::string m_sectionName;
	std::string m_hostName;
	std::string m_hostNameFqn;
	std::string m_hostIP;
	unsigned int m_netPort;
	unsigned int m_msgBufferSize;
	unsigned int m_maxSpooledCount;
	unsigned int m_msgBuffersCount;
	unsigned int m_T3;
	unsigned int m_T5;
	unsigned int m_T6;
	unsigned int m_T7;
	unsigned int m_CA;
	std::string m_devCfg;
	bool m_isLocalHost;

public:
	c_prm_data(void);

	bool setHostInfo(const std::string & hostName, const std::string & backupIP, bool &isLocalHost);
	const std::string & hostName(bool useFqn) const { if (useFqn) return m_hostNameFqn; else return m_hostName; }



	bool scan_xml(xmlNodePtr prmData);

	inline unsigned int deviceID(void)             { return m_deviceID; }
	inline unsigned int deviceID(int value)        { m_deviceID = value; return m_deviceID; }

	inline const std::string& hostIP(void)  const   { return m_hostIP; }

	inline const std::string& sectionName(void)  const   { return m_sectionName; }
	inline const std::string& sectionName(const std::string & sn) { m_sectionName = sn; return m_sectionName; }

	inline unsigned int netPort(void)              { return m_netPort; }
	inline unsigned int netPort(int value)         { m_netPort = value; return m_netPort; }

	inline unsigned int T3(void)                   { return m_T3; }
	inline unsigned int T3(int value)              { m_T3 = value; return m_T3; }

	inline unsigned int T5(void)                   { return m_T5; }
	inline unsigned int T5(int value)              { m_T5 = value; return m_T5; }

	inline unsigned int T6(void)                   { return m_T6; }
	inline unsigned int T6(int value)              { m_T6 = value; return m_T6; }

	inline unsigned int T7(void)                   { return m_T7; }
	inline unsigned int T7(int value)              { m_T7 = value; return m_T7; }

	inline unsigned int CA(void)                   { return m_CA; }
	inline unsigned int CA(int value)              { m_CA = value; return m_CA; }

	const std::string & devCfg(void) const          { return m_devCfg; }

	unsigned int msgBufferSize(void)               { return m_msgBufferSize; }
	unsigned int maxSpooledCount(void)             { return m_maxSpooledCount; }
	unsigned int msgBuffersCount(void)             { return m_msgBuffersCount; }
	bool isLocalHost(void)                         { return m_isLocalHost; }
};


class c_base_param {
private:
	int m_id;
	std::string m_name;
	bool m_isBuiltIn;

public:
	c_base_param(void) { m_id = 0; m_name = ""; m_isBuiltIn = false; }

	unsigned int ID(void) const                        { return m_id; }
	unsigned int ID(int i)                             { m_id = i; return m_id; }

	const std::string & name(void) const                { return m_name; }
	const std::string & name(const std::string & str)   { m_name = str; return m_name; }

	bool isBuiltIn(void) const                         { return m_isBuiltIn; }
	bool isBuiltIn(bool b)                             { m_isBuiltIn = b; return m_isBuiltIn; }
};



class c_base_data_param {
private:
	std::string m_refName;
	bool m_isPublicAccess;
	std::string m_dataType;
	std::string m_value;
	std::string m_count;
	std::string m_units;
public:
	c_base_data_param(void) { m_refName = ""; m_isPublicAccess = false; m_dataType = ""; m_value = ""; m_count = ""; m_units = ""; }

	const std::string & refName(void) const               { return m_refName; }
	const std::string & refName(const std::string & str)  { m_refName = str; return m_refName; }

	bool isPublicAccess(void) const                       { return m_isPublicAccess; }
	bool isPublicAccess(bool b)                           { m_isPublicAccess = b; return m_isPublicAccess; }

	const std::string & dataType(void) const              { return m_dataType; }
	const std::string & dataType(const std::string & str) { m_dataType = str; return m_dataType; }

	const std::string & value(void) const                 { return m_value; }
	const std::string & value(const std::string & str)    { m_value = str; return m_value; }

	const std::string & count(void) const                 { return m_count; }
	const std::string & count(const std::string & str)    { m_count = str; return m_count; }

	const std::string & units(void) const                 { return m_units; }
	const std::string & units(const std::string & str)    { m_units = str; return m_units; }

};

class c_base_limits_param {
private:
	std::string m_minValue;
	std::string m_maxValue;

public:
	c_base_limits_param(void) { m_minValue = ""; m_maxValue = ""; }

	const std::string & minValue(void) const              { return m_minValue; }
	const std::string & minValue(const std::string & str) { m_minValue = str; return m_minValue; }

	const std::string & maxValue(void) const              { return m_maxValue; }
	const std::string & maxValue(const std::string & str) { m_maxValue = str; return m_maxValue; }

};
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

class c_ec_param : public c_base_param , public c_base_data_param , public c_base_limits_param {
private:
	std::string m_defValue;
	bool m_equipNotify;

public:
	c_ec_param(void) {m_defValue = ""; m_equipNotify = false;}

	bool scan_xml(xmlNodePtr& ecParamData);

	const std::string & defValue(void) const              { return m_defValue; }
	const std::string & defValue(const std::string & str) { m_defValue = str; return m_defValue; }

	bool equipNotify(void) const                          { return m_equipNotify; }
	bool equipNotify(bool b)                              { m_equipNotify = b; return m_equipNotify; }

};

typedef std::map<std::string, c_ec_param *, std::less<std::string> >	Str2EcParam;
typedef std::map<int, c_ec_param *>	Int2EcParam;

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

class c_dv_param : public c_base_param , public c_base_data_param {

public:
	bool scan_xml(xmlNodePtr& dvParamData);
};

typedef std::map<std::string, c_dv_param *, std::less<std::string> >	Str2DvParam;
typedef std::map<int, c_dv_param *>	Int2DvParam;

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

class c_ce_param : public c_base_param {
public:
	bool scan_xml(xmlNodePtr& ceParamData);
};

typedef std::map<std::string, c_ce_param *, std::less<std::string> >	Str2CeParam;
typedef std::map<int, c_ce_param *>	Int2CeParam;

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

class c_sv_param : public c_base_param , public c_base_data_param , public c_base_limits_param {
private:
	std::string m_ceLimits;
	c_ce_param *m_c_ceLimits;

public:
	c_sv_param(void) {m_ceLimits = ""; m_c_ceLimits = NULL; }

	bool scan_xml(xmlNodePtr& svParamData);

	const std::string & ceLimits(void) const              { return m_ceLimits; }
	const std::string & ceLimits(const std::string & str) { m_ceLimits = str; return m_ceLimits; }
	void                ceLimits(c_ce_param *lims)        { m_c_ceLimits = lims; }
};

typedef std::map<std::string, c_sv_param *, std::less<std::string> >	Str2SvParam;
typedef std::map<int, c_sv_param *>	Int2SvParam;

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

class c_al_param : public c_base_param {
private:
	std::string m_alcd;
	std::string m_altx;
	std::string m_ceon;
	c_ce_param *m_c_ceon;
	std::string m_ceoff;
	c_ce_param *m_c_ceoff;

public:
	c_al_param(void) { m_alcd = ""; m_altx = ""; m_ceon = ""; m_ceoff = ""; m_c_ceon = NULL; m_c_ceoff = NULL; }

	bool scan_xml(xmlNodePtr& alParamData);

	const std::string & alcd(void) const                { return m_altx; }
	const std::string & alcd(const std::string & str)   { m_altx = str; return m_altx; }

	const std::string & altx(void) const                { return m_alcd; }
	const std::string & altx(const std::string & str)   { m_alcd = str; return m_alcd; }

	const std::string & ceon(void) const                { return m_ceon; }
	const std::string & ceon(const std::string & str)   { m_ceon = str; return m_ceon; }
	void                ceon(c_ce_param *c_on)          { m_c_ceon = c_on; }

	const std::string & ceoff(void) const               { return m_ceoff; }
	const std::string & ceoff(const std::string & str)  { m_ceoff = str; return m_ceoff; }
	void                ceoff(c_ce_param *c_off)        { m_c_ceoff = c_off; }

};

typedef std::map<std::string, c_al_param *, std::less<std::string> >	Str2AlParam;
typedef std::map<int, c_al_param *>	Int2AlParam;

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
template <typename T> 
inline bool name2id(T &curMap, typename T::key_type &key, unsigned int &ret)
{
	typename T::iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return false; // did not find element.
	}
	else ret = iter->second->ID();
	return true;
}

template <typename T> 
inline int name2id(T &curMap, typename T::key_type &key)
{
	typename T::iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return -1; // did not find element.
	}
	else return iter->second->ID();
}

template <typename T> 
inline bool id2name(T &curMap, typename T::key_type &key, std::string &ret)
{
	typename T::iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return false; // did not find element.
	}
	else ret = iter->second->name();
	return true;
}

#if 1
template <typename T> 
inline const std::string& id2name2(T &curMap, typename T::key_type &key, const std::string& notFound)
{
	typename T::iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return notFound; // did not find element.
	}
	else return iter->second->name();
}

template <typename T> 
inline const std::string& id2value(T &curMap, typename T::key_type &key, const std::string& notFound)
{
	typename T::iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return notFound; // did not find element.
	}
	else return iter->second->value();
}

template <typename T> 
inline const std::string& id2value(T &curMap, const typename T::key_type &key, const std::string& notFound)
{
	typename T::const_iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return notFound; // did not find element.
	}
	else return iter->second->value();
}


template <typename T> 
inline const std::string& id2dataType(T &curMap, typename T::key_type &key, const std::string& notFound)
{
	typename T::iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return notFound; // did not find element.
	}
	else return iter->second->dataType();
}

#endif
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

class c_cell_config : public c_prm_data {
	bool m_isLocalHost;
private:

	Str2EcParam m_ec_nameAccess;
	Int2EcParam m_ec_idAccess;

	Str2EcParam m_ec_requestVars_nameAccess;
	Int2EcParam m_ec_requestVars_idAccess;
	
	Str2SvParam m_sv_nameAccess;
	Int2SvParam m_sv_idAccess;

	Str2DvParam m_dv_nameAccess;
	Int2DvParam m_dv_idAccess;

	Str2DvParam m_dv_dutTest_nameAccess;
	Int2DvParam m_dv_dutTest_idAccess;

	Str2CeParam m_ce_nameAccess;
	Int2CeParam m_ce_idAccess;

	Str2AlParam m_al_nameAccess;
	Int2AlParam m_al_idAccess;

	uInt2uInt m_vid2type;

	int m_Error;

	unsigned int	m_procState;
	bool            m_ps_update;
	unsigned int	m_ctrlState;
	bool            m_cs_update;
	std::string     m_curPP;
	bool            m_cpp_update;
	std::string     m_unknownVidRef;
	std::string     m_noEquipFound;


public:

	c_cell_config(void);
	~c_cell_config(void);
	bool scan(const std::string & docHeader, const std::string &  cFile);
	bool setHost(const std::string & hostName, const std::string & backupIP) { return setHostInfo(hostName, backupIP, m_isLocalHost); }

	bool addRequestVar(const std::string & reqVar);

	const Int2EcParam & getRequestVarIDs(void) const { return m_ec_requestVars_idAccess; }
	const Str2EcParam & getRequestVarNames(void) const { return m_ec_requestVars_nameAccess; }
	bool  setRequestVarID(unsigned int vid, const std::string & value);
	const std::string & getRequestVarIDName(unsigned int vid);

	bool               ecVid(std::string fStr, unsigned int & vid) { return name2id(m_ec_nameAccess, fStr, vid); }
	bool               ecStr(int vid, std::string &fStr)           { return id2name(m_ec_idAccess, vid, fStr); }
	int                ecVid(std::string fStr)                     { return name2id(m_ec_nameAccess, fStr); }
	const std::string& ecStr(int vid)                              { return id2name2(m_ec_idAccess, vid, m_unknownVidRef); }

	bool               svVid(std::string fStr, unsigned int & vid) { return name2id(m_sv_nameAccess, fStr, vid); }
	bool               svStr(int vid, std::string &fStr)           { return id2name(m_sv_idAccess, vid, fStr); }
	int                svVid(std::string fStr)                     { return name2id(m_sv_nameAccess, fStr); }
	const std::string& svStr(int vid)                              { return id2name2(m_sv_idAccess, vid, m_unknownVidRef); }
	const std::string& svValue(int vid)                            { return id2value(m_sv_idAccess, vid, m_unknownVidRef); }
	const std::string& svValue(const std::string& fStr)            { return id2value(m_sv_nameAccess, fStr, m_unknownVidRef); }

	bool               dvVid(std::string fStr, unsigned int & vid) { return name2id(m_dv_nameAccess, fStr, vid); }
	bool               dvStr(int vid, std::string &fStr)           { return id2name(m_dv_idAccess, vid, fStr); }
	int                dvVid(std::string fStr)                     { return name2id(m_dv_nameAccess, fStr); }
	const std::string& dvStr(int vid)                              { return id2name2(m_dv_idAccess, vid, m_unknownVidRef); }
	const std::string& dvDataType(int vid)                         { return id2dataType(m_dv_idAccess, vid, m_unknownVidRef); }

	bool               ceVid(std::string fStr, unsigned int & vid) { return name2id(m_ce_nameAccess, fStr, vid); }
	bool               ceStr(int vid, std::string &fStr)           { return id2name(m_ce_idAccess, vid, fStr); }
	int                ceVid(std::string fStr)                     { return name2id(m_ce_nameAccess, fStr); }
	const std::string& ceStr(int vid)                              { return id2name2(m_ce_idAccess, vid, m_unknownVidRef); }

	bool get_equipConst(const std::string &sStr, std::string &fStr);
	const std::string & get_equipConst(const std::string & sStr);

	unsigned int procState(unsigned int p) { if (m_procState != p) {m_procState = p; m_ps_update = true; } ; return m_procState; }
	unsigned int procState(void)           { return m_procState; }
	bool processProcStateUpdate(void)	{ bool b = m_ps_update; m_ps_update = false; return b; }


	unsigned int ctrlState(unsigned int p) { if (m_ctrlState != p) {m_ctrlState = p; m_cs_update = true; } ; return m_ctrlState; }
	unsigned int ctrlState(void)           { return m_ctrlState; }
	bool processCtrlStateUpdate(void)	{ bool b = m_cs_update; m_cs_update = false; return b; }

//	std::string& curPP(std::string & cp)      { if (m_curPP.CompareNoCase(cp) != 0) {m_curPP = cp; m_cpp_update = true;}; return m_curPP; }
	const std::string& curPP(const std::string & cp)      { if (_stricmp(m_curPP.c_str(), cp.c_str()) != 0) {m_curPP = cp; m_cpp_update = true;}; return m_curPP; }
	const std::string& curPP(void) const           { return m_curPP; }
	bool processCurPPUpdate(void)	{ bool b = m_cpp_update; m_cpp_update = false; return b; }

	unsigned int getVarType(unsigned int Vid);

};



#define __CGEM_XMP_PARSER_H_INCLUDED__
#endif // __CGEM_XMP_PARSER_H_INCLUDED__
