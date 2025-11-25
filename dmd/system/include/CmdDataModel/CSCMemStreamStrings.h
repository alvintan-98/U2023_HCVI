#ifndef _CSC_MEM_STREAM_STRINGS_H_

#include <vector>
#include "CSCMemStream.h"

class CSCMemStreamStrings : public CSCMemStream
{
public:
	CSCMemStreamStrings() {}
	CSCMemStreamStrings(const CSCMemStreamStrings& source)
	  : m_data(source.m_data) {}
	~CSCMemStreamStrings() {}
	CSCMemStreamStrings& operator=(const CSCMemStreamStrings& source) {
		if (this != &source) {
			m_data = source.m_data;
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamStrings;
	}

	void addData(const std::string& data) { m_data.push_back(data); }
	const std::vector<std::string>& getData() const { return m_data; }

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	std::vector<std::string>m_data;
};

#define  _CSC_MEM_STREAM_STRINGS_H_
#endif //_CSC_MEM_STREAM_STRINGS_H_
