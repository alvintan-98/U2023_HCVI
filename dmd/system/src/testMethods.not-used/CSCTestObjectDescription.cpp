#include "CSCTestObjectDescription.h"

std::set<std::string>CSCTestObjectDescription::m_validUnits;


std::ostream& operator<<(std::ostream& stream,
  const CSCTestObjectDescription& object)
{
	const std::string indent("    ");
	stream << "TestObject " << object.getClassName() << " \""
	  << object.getName() << "\" {" << std::endl;
	if (object.getDescription().empty() == false) {
		stream << indent << "Description \"" << object.getDescription()
		  << "\";" << std::endl;
	}
	if (object.getCategory().empty() == false) {
		stream << indent << "Category \"" << object.getCategory()
		  << "\";" << std::endl;
	}
	const std::vector<std::pair<std::string,std::vector<std::string> > >&
	  parameters = object.getParameters();
	for (std::vector<std::pair<std::string,std::vector<std::string> > >::
	  const_iterator paramPos = parameters.begin(); paramPos !=
	  parameters.end(); ++paramPos) {
		if (paramPos == parameters.begin()) {
			stream << indent << "Parameters {" << std::endl;
		}
		stream << indent << indent << paramPos->first << " = ";
		for (std::vector<std::string>::const_iterator valuePos =
		  paramPos->second.begin(); valuePos != paramPos->second.end();
		  ++valuePos) {
			if (valuePos != paramPos->second.begin()) {
				stream << ", ";
			}
			stream << "'" << *valuePos << "'";
		}
		stream << ";" << std::endl;
		if (paramPos + 1 == parameters.end()) {
			stream << indent << "}" << std::endl;
		}
	}
	stream << "}" << std::endl;
	return stream;
}
