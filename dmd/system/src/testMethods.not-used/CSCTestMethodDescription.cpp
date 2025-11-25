#include <iomanip>
#include "CSCTestMethodDescription.h"

CSCTestMethodDescription::~CSCTestMethodDescription()
{
	for (std::vector<Parameter*>::iterator pos = m_parameters.begin();
	  pos != m_parameters.end(); ++pos) {
		delete *pos;
	}
	for (std::vector<ExitPort*>::iterator pos = m_exitPorts.begin();
	  pos != m_exitPorts.end(); ++pos) {
		delete *pos;
	}
}

CSCTestMethodDescription::CSCTestMethodDescription(
  const CSCTestMethodDescription& source)
  : m_majorVersion(source.m_majorVersion),
	m_minorVersion(source.m_minorVersion),
	m_title(source.m_title),
	m_date(source.m_date),
	m_name(source.m_name),
	m_description(source.m_description),
	m_category(source.m_category) {
	for (std::vector<Parameter*>::const_iterator pos =
	  source.m_parameters.begin(); pos != source.m_parameters.end(); ++pos) {
		addParameter(*(*pos));
	}
	for (std::vector<ExitPort*>::const_iterator pos =
	  source.m_exitPorts.begin(); pos != source.m_exitPorts.end(); ++pos) {
		addExitPort(*(*pos));
	}
}

CSCTestMethodDescription& CSCTestMethodDescription::operator=(
  const CSCTestMethodDescription& source)
{
	if (this != &source) {
		m_majorVersion = source.m_majorVersion;
		m_minorVersion = source.m_minorVersion;
		m_title = source.m_title;
		m_date = source.m_date;
		m_name = source.m_name;
		m_description = source.m_description;
		m_category = source.m_category;
		for (std::vector<Parameter*>::const_iterator pos =
		  source.m_parameters.begin(); pos != source.m_parameters.end();
		  ++pos) {
			addParameter(*(*pos));
		}
		for (std::vector<ExitPort*>::const_iterator pos =
		  source.m_exitPorts.begin(); pos != source.m_exitPorts.end(); ++pos) {
			addExitPort(*(*pos));
		}
	}
	return *this;
}

void CSCTestMethodDescription::addParameter(const Parameter& param)
{
	m_parameters.push_back(new Parameter(param));
	m_mappedParameters[m_parameters.back()->getName()] = m_parameters.back();
}

void CSCTestMethodDescription::addExitPort(const ExitPort& port)
{
	m_exitPorts.push_back(new ExitPort(port));
	m_mappedExitPorts[m_exitPorts.back()->getName()] = m_exitPorts.back();
}

CSCTestMethodDescription::ExitPort
  *CSCTestMethodDescription::getDefaultExitPort() const
{
	std::vector<ExitPort*>::const_iterator pos = m_exitPorts.begin();
	for ( ; pos != m_exitPorts.end(); ++pos) {
		if ((*pos)->isDefault() == true) {
			break;
		}
	}
	return pos != m_exitPorts.end() ? *pos : 0;
}

std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodDescription& object)
{
	const std::string indent("    ");
	stream << "TMD " << object.getMajorVersion() << '.'
	  << object.getMinorVersion() << ";" << std::endl << std::endl;
	if (object.getTitle().empty() == false || object.getDate().empty() ==
	  false) {
		stream << "Header { " << std::endl;
		if (object.getTitle().empty() == false) {
			stream << indent << "Title \"" << object.getTitle() << "\";"
			  << std::endl;
		}
		if (object.getDate().empty() == false) {
			stream << indent << "Date \"" << object.getDate() << "\";"
			  << std::endl;
		}
		stream << "}" << std::endl << std::endl;
	}
	stream << "TestMethod " << object.getName() << " {" << std::endl;
	if (object.getDescription().empty() == false) {
		stream << indent << "Description \"" << object.getDescription()
		  << "\";" << std::endl;
	}
	const std::vector<CSCTestMethodDescription::Parameter*>&parameters =
	  object.getParameters();
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		if (pos == parameters.begin()) {
			stream << indent << "Parameters {" << std::endl;
		}
		stream << *(*pos);
		if (pos + 1 == parameters.end()) {
			stream << indent << "}" << std::endl;
		}
	}
	const std::vector<CSCTestMethodDescription::ExitPort*>&exitPorts =
	  object.getExitPorts();
	for (std::vector<CSCTestMethodDescription::ExitPort*>::const_iterator
	  pos = exitPorts.begin(); pos != exitPorts.end(); ++pos) {
		if (pos == exitPorts.begin()) {
			if (parameters.empty() == false) {
				stream << std::endl;
			}
			stream << indent << "ExitPorts {" << std::endl;
		}
		stream << *(*pos);
		if (pos + 1 == exitPorts.end()) {
			stream << indent << "}" << std::endl;
		}
	}
	stream << "}" << std::endl << std::endl;
	return stream;
}

std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodDescription::Parameter& object)
{
	const std::string indent("    ");
	stream << indent << indent << object.getName() << " {" << std::endl;
	stream << indent << indent << indent << "Type " << object.getType()
	  << ';' << std::endl;
	if (object.getDisplayName().empty() == false) {
		stream << indent << indent << indent << "DisplayName \""
		  << object.getDisplayName() << "\";" << std::endl;
	}
	if (object.getDescription().empty() == false) {
		stream << indent << indent << indent << "Description \""
		  << object.getDescription() << "\";" << std::endl;
	}
	if (object.isOptional() == true) {
		stream << indent << indent << indent << "Optional;" << std::endl;
	}
	if (object.isList() == true) {
		stream << indent << indent << indent << "List;" << std::endl;
	}
	if (object.getTabName().empty() == false) {
		stream << indent << indent << indent << "TabName \""
		  << object.getTabName() << "\";" << std::endl;
	}
	const std::vector<std::string>&defaultValues = object.getDefaultValues();
	for (std::vector<std::string>::const_iterator pos = defaultValues.begin();
	  pos != defaultValues.end(); ++pos) {
		if (pos == defaultValues.begin()) {
			stream << indent << indent << indent << "Default = ";
		} else {
			stream << ", ";
		}
		stream << "'" << *pos << "'";
		if (pos + 1 == defaultValues.end()) {
			stream << ";" << std::endl;
		}
	}
	if (object.getMinimumValue().empty() == false) {
		stream << indent << indent << indent << "Minimum = '"
		  << object.getMinimumValue() << "';" << std::endl;
	}
	if (object.getMaximumValue().empty() == false) {
		stream << indent << indent << indent << "Maximum = '"
		  << object.getMaximumValue() << "';" << std::endl;
	}
	const std::vector<std::pair<std::string,std::string> >&choiceValues =
	  object.getChoiceValues();
	for (std::vector<std::pair<std::string,std::string> >::const_iterator
	  pos = choiceValues.begin(); pos != choiceValues.end(); ++pos) {
		if (pos == choiceValues.begin()) {
			stream << indent << indent << indent
			  << (object.isCombo() == true ? "Combo" : "Choice") << " {"
			  << std::endl;
		}
		stream << indent << indent << indent << indent;
		if (pos->first == pos->second) {
			stream << '"' << pos->first << "\";" << std::endl;
		} else {
			stream << '"' << pos->first << "\"='" << pos->second << "';"
			  << std::endl;
		}
		if (pos + 1 == choiceValues.end()) {
			stream << indent << indent << indent << "}" << std::endl;
		}
	}
	stream << indent << indent << "}" << std::endl;
	return stream;
}

std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodDescription::Parameter::Type& object)
{
	switch (object) {
	  case CSCTestMethodDescription::Parameter::t_NoType:
		stream << "(no type)"; break;
	  case CSCTestMethodDescription::Parameter::t_Char:
		stream << "char"; break;
	  case CSCTestMethodDescription::Parameter::t_uChar:
		stream << "unsigned char"; break;
	  case CSCTestMethodDescription::Parameter::t_Int:
		stream << "int"; break;
	  case CSCTestMethodDescription::Parameter::t_uInt:
		stream << "unsigned int"; break;
	  case CSCTestMethodDescription::Parameter::t_Long:
		stream << "long"; break;
	  case CSCTestMethodDescription::Parameter::t_uLong:
		stream << "unsigned long"; break;
	  case CSCTestMethodDescription::Parameter::t_LongLong:
		stream << "long long"; break;
	  case CSCTestMethodDescription::Parameter::t_uLongLong:
		stream << "unsigned long long"; break;
	  case CSCTestMethodDescription::Parameter::t_Double:
		stream << "double"; break;
	  case CSCTestMethodDescription::Parameter::t_String:
		stream << "string"; break;
	  case CSCTestMethodDescription::Parameter::t_DCLevels:
		stream << "DCLevels"; break;
	  case CSCTestMethodDescription::Parameter::t_Pattern:
		stream << "Pattern"; break;
	  case CSCTestMethodDescription::Parameter::t_PatternBurst:
		stream << "PatternBurst"; break;
	  case CSCTestMethodDescription::Parameter::t_PatternExec:
		stream << "PatternExec"; break;
	  case CSCTestMethodDescription::Parameter::t_Selector:
		stream << "Selector"; break;
	  case CSCTestMethodDescription::Parameter::t_Signal:
		stream << "Signal"; break;
	  case CSCTestMethodDescription::Parameter::t_Spec:
		stream << "Spec"; break;
	  case CSCTestMethodDescription::Parameter::t_Timing:
		stream << "Timing"; break;
	}
	return stream;
}

std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodDescription::ExitPort& object)
{
	const std::string indent("    ");
	stream << indent << indent << object.getName();
	if (object.getColor() != std::numeric_limits<unsigned int>::max()
	  || object.isDefault() == true) {
		stream << " {" << std::endl;
		if (object.getColor() != std::numeric_limits<unsigned int>::max()) {
			stream << indent << indent << indent << "Color " << "0x" 
			  << std::hex << std::setw(6) << std::setfill('0')
			  << object.getColor() << std::dec << ";" << std::endl;
		}
		if (object.isDefault() == true) {
			stream << indent << indent << indent << "Default;" << std::endl;
		}
		stream << indent << indent << "}" << std::endl;
	} else {
		stream << ";" << std::endl;
	}
	return stream;
}
