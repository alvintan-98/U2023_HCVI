#ifndef _CSC_TOD_FILE_H_

#include <map>
#include "CSCTestObjectDescription.h"

class CSCTODFile
{
public:
	CSCTODFile()
	  : m_majorVersion(0),
		m_minorVersion(0) {}
	~CSCTODFile();
	CSCTODFile(const CSCTODFile& source);
	CSCTODFile& operator=(const CSCTODFile&
	  source);

	void setFilename(const std::string& path) { m_filename = path; }
	const std::string& getFilename() const { return m_filename; }

	void setMajorVersion(unsigned int version) { m_majorVersion = version; }
	unsigned int getMajorVersion() const { return m_majorVersion; }

	void setMinorVersion(unsigned int version) { m_minorVersion = version; }
	unsigned int getMinorVersion() const { return m_minorVersion; }

	void setTitle(const std::string& title) { m_title = title; }
	const std::string& getTitle() const { return m_title; }

	void setDate(const std::string& date) { m_date = date; }
	const std::string& getDate() const { return m_date; }

	void addDescription(const CSCTestObjectDescription& description);
	const std::vector<CSCTestObjectDescription*>& getDescriptions() const {
		return m_descriptions;
	}
	CSCTestObjectDescription *findDescription(const std::string name) const {
		std::map<std::string,CSCTestObjectDescription*>::const_iterator pos =
		  m_mappedDescriptions.find(name);
		return pos != m_mappedDescriptions.end() ? pos->second : 0;
	}

private:
	std::string m_filename;
	unsigned int m_majorVersion;
	unsigned int m_minorVersion;
	std::string m_title;
	std::string m_date;
	std::vector<CSCTestObjectDescription*>m_descriptions;
	std::map<std::string,CSCTestObjectDescription*>m_mappedDescriptions;
};

extern std::ostream& operator<<(std::ostream& stream,
  const CSCTODFile& object);

#define  _CSC_TOD_FILE_H_
#endif //_CSC_TOD_FILE_H_
