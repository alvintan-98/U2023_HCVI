#include "CSCMemStreamTMD.h"

void CSCMemStreamTMD::serialize()
{
	m_stream << *this;
}

void CSCMemStreamTMD::unserialize()
{
	m_stream >> *this;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamTMD& object)
{
	stream << object.m_majorVersion;
	stream << object.m_minorVersion;
	stream << object.m_title;
	stream << object.m_date;
	stream << object.m_name;
	stream << object.m_description;
	stream << object.m_category;
    stream << object.m_parameters;
    stream << object.m_exitPorts;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamTMD& object)
{
	stream >> object.m_majorVersion;
	stream >> object.m_minorVersion;
	stream >> object.m_title;
	stream >> object.m_date;
	stream >> object.m_name;
	stream >> object.m_description;
	stream >> object.m_category;

	// Note - Cannot use template extraction operators on Parameters and
	// Exit ports because the methods addParameter and addExitPort do
	// more than push back on a vector.
	unsigned int numParams;
	stream >> numParams;
	while (numParams >> 0) {
		CSCTestMethodDescription::Parameter param;
		stream >> param;
		object.addParameter(param);
		--numParams;
	}

	unsigned int numPorts;
	stream >> numPorts;
	while (numPorts >> 0) {
		CSCTestMethodDescription::ExitPort port;
		stream >> port;
		object.addExitPort(port);
		--numPorts;
	}

	return stream;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCTestMethodDescription::Parameter& object)
{
	stream << object.getName();
	stream << object.getType();
	stream << object.getDisplayName();
	stream << object.getDescription();
	stream << object.isOptional();
	stream << object.isList();
	stream << object.getTabName();
	stream << object.getDefaultValues();
	stream << object.getMinimumValue();
	stream << object.getMaximumValue();
	stream << object.isCombo();
	stream << object.getChoiceValues();

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCTestMethodDescription::Parameter& object)
{
	std::string name;
	stream >> name;
	object.setName(name);

	CSCTestMethodDescription::Parameter::Type type;
	stream >> type;
	object.setType(type);

	std::string displayName;
	stream >> displayName;
	object.setDisplayName(displayName);

	std::string description;
	stream >> description;
	object.setDescription(description);

	bool optional;
	stream >> optional;
	object.setOptional(optional);

	bool list;
	stream >> list;
	object.setList(list);

	std::string tabName;
	stream >> tabName;
	object.setTabName(tabName);

	std::vector<std::string>defaultValues;
	stream >> defaultValues;
	object.setDefaultValues(defaultValues);

	std::string minimumValue;
	stream >> minimumValue;
	object.setMinimumValue(minimumValue);

	std::string maximumValue;
	stream >> maximumValue;
	object.setMaximumValue(maximumValue);

	bool combo;
	stream >> combo;
	object.setCombo(combo);

    std::vector<std::pair<std::string,std::string> >choiceValues;
	stream >> choiceValues;
	object.setChoiceValues(choiceValues);

	return stream;
}

                                                                                
CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCTestMethodDescription::ExitPort& object)
{
	stream << object.getName();
	stream << object.getColor();
	stream << object.isDefault();

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCTestMethodDescription::ExitPort& object)
{
	std::string name;
	stream >> name;
	object.setName(name);

	unsigned int color;
	stream >> color;
	object.setColor(color);

	bool def;
	stream >> def;
	object.setDefault(def);

	return stream;
}
