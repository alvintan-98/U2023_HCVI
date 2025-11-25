#ifndef  _CSC_TEST_METHOD_ARGS_H_

#include <map>
#include <limits>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <ctype.h>
#include "CSCTestMethodException.h"

class CSCTestMethodArgs;

typedef void
  (CSCTestMethodArgs::*cscTestMethodArgsSetFunction)(const std::string&);
typedef void
  (CSCTestMethodArgs::*cscTestMethodArgsGetFunction)(std::vector<std::string>&)
  const;

class CSCTestMethodArgs
{
public:
	CSCTestMethodArgs();
	virtual ~CSCTestMethodArgs() = 0;

	void setClassName(const std::string &className) {
		m_className = className;
	}
	const std::string& getClassName() const { return m_className; }

	void setObjectName(const std::string &objectName) {
		m_objectName = objectName;
	}
	const std::string& getObjectName() const { return m_objectName; }

	void getMemberNames(std::vector<std::string>&names) const;
	void setMemberValue(const std::string& memberName,
	  const std::string& value);
	void addMemberValue(const std::string& memberName,
	  const std::string& value);
	void getMemberValue(const std::string& memberName,
	  std::vector<std::string>& value) const;
	bool isListMember(const std::string& memberName) const;
	const std::set<std::string>& getRequiredMembers() const {
		return m_requiredMembers;
	}

protected:
	template <typename AType> void setValue(const std::string& memberName,
	  AType& member, const std::string& value,
	  AType minimum = std::numeric_limits<AType>::max(),
	  AType maximum = std::numeric_limits<AType>::max()) {
		std::istringstream is(value);
		AType newValue;
		is >> newValue;
		std::ios::pos_type valueSize = value.size();
		if (is.tellg() < valueSize) {
			char mult;
			is >> mult;
			std::string units;
			if (is.tellg() < valueSize) {
				is >> units;
				if (is.tellg() != valueSize) {
					newValue = static_cast<AType>(getSpecValue(memberName,
					  value));
				}
			}
			switch (mult) {
			  case 'a': newValue *= static_cast<AType>(1e-18); break;
			  case 'f': newValue *= static_cast<AType>(1e-15); break;
			  case 'p': newValue *= static_cast<AType>(1e-12); break;
			  case 'n': newValue *= static_cast<AType>(1e-9); break;
			  case 'u': newValue *= static_cast<AType>(1e-6); break;
			  case 'm': newValue *= static_cast<AType>(1e-3); break;
			  case 'k': newValue *= static_cast<AType>(1e+3); break;
			  case 'M': newValue *= static_cast<AType>(1e+6); break;
			  case 'G': newValue *= static_cast<AType>(1e+9); break;
			  case 'T': newValue *= static_cast<AType>(1e+12); break;
			  case 'P': newValue *= static_cast<AType>(1e+15); break;
			  case 'E': newValue *= static_cast<AType>(1e+18); break;
			  default: units = mult + units; break;
			}
			if (units.empty() == false) {
				for (std::string::iterator pos = units.begin();
				  pos != units.end(); ++pos) {
					*pos = ::tolower(*pos);
				}
				if (m_validUnits.find(units) == m_validUnits.end()) {
					newValue = static_cast<AType>(getSpecValue(memberName,
					  value));
				}
			}
		}
		if (minimum != std::numeric_limits<AType>::max() &&
		  maximum != std::numeric_limits<AType>::max() &&
		  (newValue < minimum || newValue > maximum)) {
			std::ostringstream minOs;
			minOs << minimum;
			std::ostringstream maxOs;
			maxOs << maximum;
			CSCErrorTestMethodOutOfRange e;
			e.setFormattedMessage(e.getFormat(), m_className.c_str(),
			  m_objectName.c_str(), memberName.c_str(), value.c_str(),
			  minOs.str().c_str(), maxOs.str().c_str());
			THROW_FORMAT(e);
		} else if (minimum != std::numeric_limits<AType>::max() &&
		  newValue < minimum) {
			std::ostringstream minOs;
			minOs << minimum;
			CSCErrorTestMethodOutOfMinimumRange e;
			e.setFormattedMessage(e.getFormat(), m_className.c_str(),
			  m_objectName.c_str(), memberName.c_str(), value.c_str(),
			  minOs.str().c_str());
			THROW_FORMAT(e);
		} else if (maximum != std::numeric_limits<AType>::max() &&
		  newValue > maximum) {
			std::ostringstream maxOs;
			maxOs << maximum;
			CSCErrorTestMethodOutOfMaximumRange e;
			e.setFormattedMessage(e.getFormat(), m_className.c_str(),
			  m_objectName.c_str(), memberName.c_str(), value.c_str(),
			  maxOs.str().c_str());
			THROW_FORMAT(e);
		}
		member = newValue;
		setIsSet(memberName);
	}
	void setValue(const std::string& memberName, std::string &member,
	  const std::string& value)
	{
		member = value;
		setIsSet(memberName);
	}

	template <typename AType> std::string getValue(const AType& member) const {
		std::ostringstream os;
		os << member;
		return os.str();
	}
	std::string getValue(const std::string& member) const {
		return member;
	}

	std::string m_className;
	std::string m_objectName;
	std::set<std::string>m_validUnits;
	std::map<std::string,cscTestMethodArgsSetFunction>m_setFunctions;
	std::map<std::string,cscTestMethodArgsSetFunction>m_addFunctions;
	std::map<std::string,cscTestMethodArgsGetFunction>m_getFunctions;
	std::set<std::string>m_listMembers;
	std::set<std::string>m_requiredMembers;

private:
	CSCTestMethodArgs(const CSCTestMethodArgs& source);
	CSCTestMethodArgs& operator=(const CSCTestMethodArgs& source);

	double getSpecValue(const std::string& memberName,
	  const std::string& expr) const;
	void setIsSet(const std::string& memberName);
};

#define  _CSC_TEST_METHOD_ARGS_H_
#endif //_CSC_TEST_METHOD_ARGS_H_
