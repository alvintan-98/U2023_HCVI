#include <assert.h>
#include "CSCMemStreamTOD.h"

void CSCMemStreamTOD::serialize()
{
	m_stream << *this;
}

void CSCMemStreamTOD::unserialize()
{
	m_stream >> *this;
}


CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamTOD& tod)
{
	//
	// Our class data members
	//
	stream << tod.m_modified;
	stream << tod.m_newName;
	stream << tod.m_values;
	stream << tod.m_specVariables;

	// Base class data members
	stream << tod.m_name;
	stream << tod.m_lineNumber;
	stream << tod.m_filename;
	stream << tod.m_className;
	stream << tod.m_description;
	stream << tod.m_category;
	stream << tod.m_parameters;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamTOD& tod)
{
	//
	// Our class data members
	//
	stream >> tod.m_modified;
	stream >> tod.m_newName;
	stream >> tod.m_values;
	stream >> tod.m_specVariables;

	//
	// Base class data members
	//
	stream >> tod.m_name;
	stream >> tod.m_lineNumber;
	stream >> tod.m_filename;
	stream >> tod.m_className;
	stream >> tod.m_description;
	stream >> tod.m_category;
	stream >> tod.m_parameters;

	return stream;
}
