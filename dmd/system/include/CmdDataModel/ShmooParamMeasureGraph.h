#ifndef _SHMOO_PARAM_MEASURE_GRAPH_H_

#include "ShmooParamData.h"

class CSCShmooParamMeasureGraph : public CSCShmooParamData
{
public:
	CSCShmooParamMeasureGraph() {
		CSCShmooParamData::setParamType(cscCmdData::MeasureGraph);
	}
	CSCShmooParamMeasureGraph(const CSCShmooParamMeasureGraph &inData) {
		CSCShmooParamData::copyData(inData);
	}
	virtual ~CSCShmooParamMeasureGraph() {};
	CSCShmooParamMeasureGraph & operator=(const CSCShmooParamMeasureGraph
	  &inData) {
		if (&inData != this) {
			CSCShmooParamData::copyData(inData);
		}
		return *this;
	}
	virtual cscCmdData::eXMLObjectType getObjType() const {
	  return cscCmdData::MeasureGraph;
	}

protected:

private:

};

#define  _SHMOO_PARAM_MEASURE_GRAPH_H_
#endif //_SHMOO_PARAM_MEASURE_GRAPH_H_
