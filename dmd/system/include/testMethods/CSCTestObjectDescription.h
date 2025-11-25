#ifndef _CSC_TEST_OBJECT_DESCRIPTION_H_

#include <iostream>
#include <limits>
#include <set>
#include <vector>

class CSCTestObjectDescription
{
public:
	CSCTestObjectDescription()
	  : m_lineNumber(std::numeric_limits<unsigned int>::max()) {}
	~CSCTestObjectDescription() {}
	CSCTestObjectDescription(const CSCTestObjectDescription& source)
	  : m_name(source.m_name),
		m_lineNumber(source.m_lineNumber),
		m_filename(source.m_filename),
		m_className(source.m_className),
		m_description(source.m_description),
		m_category(source.m_category),
		m_parameters(source.m_parameters) {}
	CSCTestObjectDescription& operator=(const CSCTestObjectDescription&
	  source) {
		if (this != &source) {
			m_name = source.m_name;
			m_lineNumber = source.m_lineNumber;
			m_filename = source.m_filename;
			m_className = source.m_className;
			m_description = source.m_description;
			m_category = source.m_category;
			m_parameters = source.m_parameters;
		}
		return *this;
	}

	void setName(const std::string& name) { m_name = name; }
	const std::string& getName() const { return m_name; }

	void setLineNumber(unsigned int number) { m_lineNumber = number; }
	unsigned int getLineNumber() const { return m_lineNumber; }

	void setFilename(const std::string& name) { m_filename = name; }
	const std::string& getFilename() const { return m_filename; }

	void setClassName(const std::string& name) { m_className = name; }
	const std::string& getClassName() const { return m_className; }

	void setDescription(const std::string& description) {
		m_description = description;
	}
	const std::string& getDescription() const { return m_description; }

	void setCategory(const std::string& category) {
		m_category = category;
	}
	const std::string& getCategory() const { return m_category; }

	void addParameter(const std::string& name,
	  const std::vector<std::string>& values) {
		m_parameters.push_back(std::make_pair(name, values));
	}

	void setParameters(
	  const std::vector<std::pair<std::string,std::vector<std::string> > >&
	  parameters) {
		m_parameters = parameters;
	}
	const std::vector<std::pair<std::string,std::vector<std::string> > >&
	  getParameters() const { return m_parameters; }


protected:
	std::string m_name;
	unsigned int m_lineNumber;
	std::string m_filename;
	std::string m_className;
	std::string m_description;
	std::string m_category;
	std::vector<std::pair<std::string,std::vector<std::string> > >m_parameters;

private:
	static std::set<std::string>m_validUnits;
};

extern std::ostream& operator<<(std::ostream& stream,
  const CSCTestObjectDescription& object);

#define  _CSC_TEST_OBJECT_DESCRIPTION_H_
#endif //_CSC_TEST_OBJECT_DESCRIPTION_H_
