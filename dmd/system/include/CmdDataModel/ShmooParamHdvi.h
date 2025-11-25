
#ifndef _CMDDATAMODEL_SHMOO_PARAM_HDVI_H
#define _CMDDATAMODEL_SHMOO_PARAM_HDVI_H

#include <string>
#include "ShmooParamData.h"

class CSCShmooParamHdvi : public CSCShmooParamData
{
public:

	CSCShmooParamHdvi() ;


	CSCShmooParamHdvi &operator=(const CSCShmooParamHdvi &inData);
	virtual ~CSCShmooParamHdvi() {};

	virtual void  marshal(DOMElement *parent);
	virtual void  unmarshal(DOMElement *parent);

	virtual cscCmdData::eXMLObjectType getObjType() const { return getParamType(); } 

	void setRange(const double range) { m_range = range; }
	double getRange() const { return m_range; }

    void setHdviMode(cscCmdData::eXMLObjectType  mode) {m_hdviMode = mode;}
    cscCmdData::eXMLObjectType getHdviMode() {return m_hdviMode;}

private:
	
	void copyData(const CSCShmooParamHdvi &inData);
	double m_range;
    cscCmdData::eXMLObjectType   m_hdviMode;
};

#endif //_CMDDATAMODEL_SHMOO_PARAM_HDVI_H

