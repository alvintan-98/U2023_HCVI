#ifndef _CSC_TEST_METHOD_DESCRIPTION_H_

#include <map>
#include <iostream>
#include <limits>
#include <vector>

class CSCTestMethodDescription
{
public:
	CSCTestMethodDescription()
	  : m_majorVersion(0),
		m_minorVersion(0) {}
	virtual ~CSCTestMethodDescription();
	CSCTestMethodDescription(const CSCTestMethodDescription& source);
	CSCTestMethodDescription& operator=(const CSCTestMethodDescription&
	  source);

	void setMajorVersion(unsigned int version) { m_majorVersion = version; }
	unsigned int getMajorVersion() const { return m_majorVersion; }

	void setMinorVersion(unsigned int version) { m_minorVersion = version; }
	unsigned int getMinorVersion() const { return m_minorVersion; }

	void setTitle(const std::string& title) { m_title = title; }
	const std::string& getTitle() const { return m_title; }

	void setDate(const std::string& date) { m_date = date; }
	const std::string& getDate() const { return m_date; }

	void setName(const std::string& name) { m_name = name; }
	const std::string& getName() const { return m_name; }

	void setDescription(const std::string& description) {
		m_description = description;
	}
	const std::string& getDescription() const { return m_description; }

	void setCategory(const std::string& category) {
		m_category = category;
	}
	const std::string& getCategory() const { return m_category; }

	class Parameter;

	void addParameter(const Parameter& param);
	const std::vector<Parameter*>& getParameters() const {
		return m_parameters;
	}
	Parameter *findParameter(const std::string name) const {
		std::map<std::string,Parameter*>::const_iterator pos =
		  m_mappedParameters.find(name);
		return pos != m_mappedParameters.end() ? pos->second : 0;
	}

	class ExitPort;

	void addExitPort(const ExitPort& port);
	const std::vector<ExitPort*>& getExitPorts() const {
		return m_exitPorts;
	}
	ExitPort *findExitPort(const std::string name) const {
		std::map<std::string,ExitPort*>::const_iterator pos =
		  m_mappedExitPorts.find(name);
		return pos != m_mappedExitPorts.end() ? pos->second : 0;
	}
	ExitPort *getDefaultExitPort() const;

protected:
	unsigned int m_majorVersion;
	unsigned int m_minorVersion;
	std::string m_title;
	std::string m_date;
	std::string m_name;
	std::string m_description;
	std::string m_category;
	std::vector<Parameter*>m_parameters;
	std::map<std::string,Parameter*>m_mappedParameters;
	std::vector<ExitPort*>m_exitPorts;
	std::map<std::string,ExitPort*>m_mappedExitPorts;
};

class CSCTestMethodDescription::Parameter
{
public:
	Parameter()
	  : m_optional(false),
		m_list(false),
		m_combo(false) {}
	~Parameter() {}
	Parameter(const Parameter& source)
	  : m_name(source.m_name),
		m_type(source.m_type),
		m_displayName(source.m_displayName),
		m_description(source.m_description),
		m_optional(source.m_optional),
		m_list(source.m_list),
		m_tabName(source.m_tabName),
		m_defaultValues(source.m_defaultValues),
		m_minimumValue(source.m_minimumValue),
		m_maximumValue(source.m_maximumValue),
		m_combo(source.m_combo),
		m_choiceValues(source.m_choiceValues) {}
	Parameter& operator=(const Parameter& source) {
		if (this != &source) {
			m_name = source.m_name;
			m_type = source.m_type;
			m_displayName = source.m_displayName;
			m_description = source.m_description;
			m_optional = source.m_optional;
			m_list = source.m_list;
			m_tabName = source.m_tabName;
			m_defaultValues = source.m_defaultValues;
			m_minimumValue = source.m_minimumValue;
			m_maximumValue = source.m_maximumValue;
			m_combo = source.m_combo;
			m_choiceValues = source.m_choiceValues;
		}
		return *this;
	}

	typedef enum {
		t_NoType = 0,
		t_Char,
		t_NumberFirst = t_Char,
		t_uChar,
		t_Int,
		t_uInt,
		t_Long,
		t_uLong,
		t_LongLong,
		t_uLongLong,
		t_Double,
		t_NumberLast = t_Double,
		t_String,
		t_StringFirst = t_String,
		t_DCLevels,
		t_ResourceFirst = t_DCLevels,
		t_Pattern,
		t_PatternBurst,
		t_PatternExec,
		t_Selector,
		t_Signal,
		t_Spec,
		t_Timing,
		t_ResourceLast = t_Timing,
		t_StringLast = t_ResourceLast
	} Type;

	void setName(const std::string& name) { m_name = name; }
	const std::string& getName() const { return m_name; }

	void setType(Type t) { m_type = t; }
	Type getType() const { return m_type; }

	void setDisplayName(const std::string& name) { m_displayName = name; }
	const std::string& getDisplayName() const { return m_displayName; }

	void setDescription(const std::string& description) {
		m_description = description;
	}
	const std::string& getDescription() const { return m_description; }

	void setOptional(bool optional) { m_optional = optional; }
	bool isOptional() const { return m_optional; }

	void setList(bool list) { m_list = list; }
	bool isList() const { return m_list; }

	void setTabName(const std::string& name) { m_tabName = name; }
	const std::string& getTabName() const { return m_tabName; }

	void setDefaultValues(const std::vector<std::string>& values) {
		m_defaultValues = values;
	}
	const std::vector<std::string>& getDefaultValues() const {
		return m_defaultValues;
	}

	void setMinimumValue(const std::string& value) { m_minimumValue = value; }
	const std::string& getMinimumValue() const { return m_minimumValue; }

	void setMaximumValue(const std::string& value) { m_maximumValue = value; }
	const std::string& getMaximumValue() const { return m_maximumValue; }

	void setCombo(bool combo) { m_combo = combo; }
	bool isCombo() const { return m_combo; }

	void setChoiceValues(
	  const std::vector<std::pair<std::string,std::string> >& values) {
		m_choiceValues = values;
	}
	const std::vector<std::pair<std::string,std::string> >& getChoiceValues()
	  const {
		return m_choiceValues;
	}

private:
	std::string m_name;
	Type m_type;
	std::string m_displayName;
	std::string m_description;
	bool m_optional;
	bool m_list;
	std::string m_tabName;
	std::vector<std::string>m_defaultValues;
	std::string m_minimumValue;
	std::string m_maximumValue;
	bool m_combo;
	std::vector<std::pair<std::string,std::string> >m_choiceValues;
};

class CSCTestMethodDescription::ExitPort
{
public:
	ExitPort()
	  : m_color(std::numeric_limits<unsigned int>::max()),
		m_default(false) {}
	~ExitPort() {}
	ExitPort(const ExitPort& source)
	  : m_name(source.m_name),
		m_color(source.m_color),
		m_default(source.m_default) {}
	ExitPort& operator=(const ExitPort& source) {
		if (this != &source) {
			m_name = source.m_name;
			m_color = source.m_color;
			m_default = source.m_default;
		}
		return *this;
	}

	void setName(const std::string& name) { m_name = name; }
	const std::string& getName() const { return m_name; }

	void setColor(unsigned int color) { m_color = color; }
	unsigned int getColor() const { return m_color; }

	void setDefault(bool def) { m_default = def; }
	bool isDefault() const { return m_default; }

private:
	std::string m_name;
	unsigned int m_color;
	bool m_default;
};

extern std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodDescription& object);
extern std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodDescription::Parameter& object);
extern std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodDescription::Parameter::Type& object);
extern std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodDescription::ExitPort& object);

#define  _CSC_TEST_METHOD_DESCRIPTION_H_
#endif //_CSC_TEST_METHOD_DESCRIPTION_H_
