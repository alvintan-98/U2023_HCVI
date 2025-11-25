#ifndef  _CSC_DATALOG_PARAMETRIC_RESULT_H_

#include <bitset>
#include <map>
#include "CSCDatalogDefs.h"
#include <string>

namespace CSC {
namespace Datalog {

class ParametricResult
{
public:
	ParametricResult(MeasurementType type = NoMeasurementType)
	  : m_type(type),
		m_value(MissingDouble),
		m_resultScale(NoTestScale),
		m_lowLimitScale(NoTestScale),
		m_highLimitScale(NoTestScale),
		m_forceScale(NoTestScale),
		m_lowLimit(MissingDouble),
		m_highLimit(MissingDouble),
		m_lowSpecLimit(MissingDouble),
		m_highSpecLimit(MissingDouble),
		m_force (MissingDouble) {
		m_flags[FlagReliable] = true;
		m_flags[FlagScale] = false;
		m_flags[FlagDrift] = false;
		m_flags[FlagOscillation] = false;
	}
	~ParametricResult() {}
	ParametricResult(const ParametricResult& source) {
		copyData(source);
	}

	ParametricResult& operator=(const ParametricResult& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	MeasurementType getType() const { return m_type; }

	void setValue(double value) { m_value = value; }
	double getValue() const { return m_value; }
 
	void setSignalName(const std::string& name) { m_signalName = name; }
	const std::string& getSignalName() const { return m_signalName; }

	void setResultScale(TestScale scale) { m_resultScale = scale; }
	TestScale getResultScale() const { return m_resultScale; }

	void setLowLimitScale(TestScale scale) { m_lowLimitScale = scale; }
	TestScale getLowLimitScale() const { return m_lowLimitScale; }

	void setHighLimitScale(TestScale scale) { m_highLimitScale = scale; }
	TestScale getHighLimitScale() const { return m_highLimitScale; }

	void setForceScale(TestScale scale) { m_forceScale = scale; }
	TestScale getForceScale() const { return m_forceScale; }

	void setUnits(const std::string& units) { m_units = units; }
	const std::string& getUnits() const { return m_units; }

	void setForceUnits(const std::string& units) { m_forceUnits = units; }
	const std::string& getForceUnits() const { return m_forceUnits; }

	void setLowLimit(double limit) { m_lowLimit = limit; }
	double getLowLimit() const { return m_lowLimit; }

	void setHighLimit(double limit) { m_highLimit = limit; }
	double getHighLimit() const { return m_highLimit; }

	void setLowSpecLimit(double limit) { m_lowSpecLimit = limit; }
	double getLowSpecLimit() const { return m_lowSpecLimit; }

	void setHighSpecLimit(double limit) { m_highSpecLimit = limit; }
	double getHighSpecLimit() const { return m_highSpecLimit; }

	void setForce(double force) { m_force = force; }
	double getForce() const { return m_force; }

	void setResultFormat(const std::string& format) {
		m_resultFormat = format;
	}
	const std::string& getResultFormat() const { return m_resultFormat; }

	void setLowLimitFormat(const std::string& format) {
		m_lowLimitFormat = format;
	}
	const std::string& getLowLimitFormat() const { return m_lowLimitFormat; }

	void setHighLimitFormat(const std::string& format) {
		m_highLimitFormat = format;
	}
	const std::string& getHighLimitFormat() const {
		return m_highLimitFormat;
	}

	void setForceFormat(const std::string& format) { m_forceFormat = format; }
	const std::string& getForceFormat() const { return m_forceFormat; }

	void setValueReliable(bool reliable) { m_flags[FlagReliable] = reliable; }
	bool getValueReliable() const { return m_flags[FlagReliable]; }

	void setScaleError(bool error) { m_flags[FlagScale] = error; }
	bool getScaleError() const { return m_flags[FlagScale]; }

	void setDriftError(bool error) { m_flags[FlagDrift] = error; }
	bool getDriftError() const { return m_flags[FlagDrift]; }

	void setOscillation(bool error) { m_flags[FlagOscillation] = error; }
	bool getOscillation() const { return m_flags[FlagOscillation]; }

	void marshal(void *DOMdoc, void *rootNode) const;
	void unmarshal(void *rootNode);

private:
	void copyData(const ParametricResult& source);

	MeasurementType m_type;
	double m_value;
	std::string m_signalName;
	TestScale m_resultScale;
	TestScale m_lowLimitScale;
	TestScale m_highLimitScale;
	TestScale m_forceScale;
	std::string m_units;
	std::string m_forceUnits;
	double m_lowLimit;
	double m_highLimit;
	double m_lowSpecLimit;
	double m_highSpecLimit;
	double m_force;
	std::string m_resultFormat;
	std::string m_lowLimitFormat;
	std::string m_highLimitFormat;
	std::string m_forceFormat;
	enum {
		FlagReliable = 0,
		FlagScale,
		FlagDrift,
		FlagOscillation,
		NumFlags
	};
	std::bitset<NumFlags>m_flags;

	static std::map<std::string,unsigned int>m_tagMap;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_PARAMETRIC_RESULT_H_
#endif //_CSC_DATALOG_PARAMETRIC_RESULT_H_
