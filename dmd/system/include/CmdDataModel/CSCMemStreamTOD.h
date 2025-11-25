#ifndef _CSC_MEM_STREAM_TOD_H_

#include <string>
#include <vector>
#include "CSCMemStream.h"
#include "CSCTestObjectDescription.h"
#include <string>
#include <map>

class CSCMemStreamTOD : public CSCMemStream, public CSCTestObjectDescription
{
public:
	CSCMemStreamTOD()
	  : m_modified(false) {}
	~CSCMemStreamTOD() {}
	CSCMemStreamTOD(const CSCMemStreamTOD& source)
	  : CSCTestObjectDescription(source),
		m_modified(source.m_modified),
		m_newName(source.m_newName),
		m_values(source.m_values),
		m_specVariables(source.m_specVariables) {}
	CSCMemStreamTOD(const CSCTestObjectDescription& source)
	  : CSCTestObjectDescription(source),
		m_modified(false) {}
	CSCMemStreamTOD& operator=(const CSCMemStreamTOD& source) {
		if (this != &source) {
			CSCTestObjectDescription::operator=(source);
			m_modified = source.m_modified;
			m_newName = source.m_newName;
			m_values = source.m_values;
			m_specVariables = source.m_specVariables;
		}
		return *this;
	}
	CSCMemStreamTOD& operator=(const CSCTestObjectDescription& source) {
		if (this != &source) {
			CSCTestObjectDescription::operator=(source);
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamTOD;
	}

	void setModified(bool value) { m_modified = value; }
	bool isModified() const { return m_modified; }

	void setNewName(const std::string& name) { m_newName = name; }
	const std::string& getNewName() const { return  m_newName; }


	void setValues(const std::vector<std::pair<std::string,std::vector<
	  std::string> > >& values) {
		m_values = values;
	}
	void setSpecVariables(const std::vector<std::pair<std::string,std::vector<
	  std::string> > >& specVariables) {
		m_specVariables = specVariables;
	}

	const std::vector<std::pair<std::string,std::vector<std::string> > >&
	  getValues() const { return m_values; }
	const std::vector<std::pair<std::string,std::vector<std::string> > >&
	  getSpecVariables() const { return m_specVariables; }

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamTOD& object);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamTOD& object);

	bool m_modified;
	std::string m_newName;
	std::vector<std::pair<std::string,std::vector<std::string> > >m_values;
	std::vector<std::pair<std::string,std::vector<std::string> > >
	  m_specVariables;
};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamTOD& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamTOD& object);

#define  _CSC_MEM_STREAM_TOD_H_
#endif //_CSC_MEM_STREAM_TOD_H_
