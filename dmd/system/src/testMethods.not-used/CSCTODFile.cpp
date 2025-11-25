#include "CSCTODFile.h"
#include <vector>
#include <string>
#include <iostream>

CSCTODFile::~CSCTODFile()
{
	for (std::vector<CSCTestObjectDescription*>::iterator pos =
	  m_descriptions.begin();
	  pos != m_descriptions.end(); ++pos) {
		delete *pos;
	}
}

CSCTODFile::CSCTODFile(
  const CSCTODFile& source)
  : m_filename(source.m_filename),
	m_majorVersion(source.m_majorVersion),
	m_minorVersion(source.m_minorVersion),
	m_title(source.m_title),
	m_date(source.m_date)
{
	for (std::vector<CSCTestObjectDescription*>::const_iterator pos =
	  source.m_descriptions.begin(); pos != source.m_descriptions.end();
	  ++pos) {
		addDescription(*(*pos));
	}
}

CSCTODFile& CSCTODFile::operator=(
  const CSCTODFile& source)
{
	if (this != &source) {
		m_filename = source.m_filename;
		m_majorVersion = source.m_majorVersion;
		m_minorVersion = source.m_minorVersion;
		m_title = source.m_title;
		m_date = source.m_date;
		for (std::vector<CSCTestObjectDescription*>::const_iterator pos =
		  source.m_descriptions.begin(); pos != source.m_descriptions.end();
		  ++pos) {
			addDescription(*(*pos));
		}
	}
	return *this;
}

void CSCTODFile::addDescription(const CSCTestObjectDescription& description)
{
	m_descriptions.push_back(new CSCTestObjectDescription(description));
	m_mappedDescriptions[m_descriptions.back()->getName()] =
	  m_descriptions.back();
}

std::ostream& operator<<(std::ostream& stream, const CSCTODFile& object)
{
	const std::string indent("    ");
	stream << "TOD " << object.getMajorVersion() << '.'
	  << object.getMinorVersion() << ";" << std::endl;
	if (object.getTitle().empty() == false || object.getDate().empty() ==
	  false) {
		stream << std::endl;
		stream << "Header { " << std::endl;
		if (object.getTitle().empty() == false) {
			stream << indent << "Title \"" << object.getTitle() << "\";"
			  << std::endl;
		}
		if (object.getDate().empty() == false) {
			stream << indent << "Date \"" << object.getDate() << "\";"
			  << std::endl;
		}
		stream << "}" << std::endl;
	}
	const std::vector<CSCTestObjectDescription*>&descriptions =
	  object.getDescriptions();
	for (std::vector<CSCTestObjectDescription*>::const_iterator
	  pos = descriptions.begin(); pos != descriptions.end(); ++pos) {
		stream << std::endl;
		stream << *(*pos);
	}
	return stream;
}
