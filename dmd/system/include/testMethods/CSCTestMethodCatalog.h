#ifndef _CSC_TEST_METHOD_CATALOG_H_

#include <iostream>
#include <vector>

class CSCTestMethodCatalogItem
{
public:
	CSCTestMethodCatalogItem() {}
	virtual ~CSCTestMethodCatalogItem() = 0;
	CSCTestMethodCatalogItem(const CSCTestMethodCatalogItem& source)
	  : m_path(source.m_path) {}
	CSCTestMethodCatalogItem& operator=(const CSCTestMethodCatalogItem&
	  source) {
		if (this != &source) {
			m_path = source.m_path;
		}
		return *this;
	}

	void setPath(const std::string& path) { m_path = path; }
	const std::string& getPath() const { return m_path; }

private:
	std::string m_path;
};

class CSCTestMethodCatalog : public CSCTestMethodCatalogItem
{
public:
	CSCTestMethodCatalog()
	  : m_majorVersion(0),
		m_minorVersion(0) {}
	virtual ~CSCTestMethodCatalog();
	CSCTestMethodCatalog(const CSCTestMethodCatalog& source);
	CSCTestMethodCatalog& operator=(const CSCTestMethodCatalog&
	  source);

	void setMajorVersion(unsigned int version) { m_majorVersion = version; }
	unsigned int getMajorVersion() const { return m_majorVersion; }

	void setMinorVersion(unsigned int version) { m_minorVersion = version; }
	unsigned int getMinorVersion() const { return m_minorVersion; }

	void setTitle(const std::string& title) { m_title = title; }
	const std::string& getTitle() const { return m_title; }

	void setDate(const std::string& date) { m_date = date; }
	const std::string& getDate() const { return m_date; }

	class Method;
	class Lib;

	void addItem(CSCTestMethodCatalogItem *item) {
		m_items.push_back(item);
	}
	const std::vector<CSCTestMethodCatalogItem*>& getItems() const {
		return m_items;
	}

	void getMethods(std::vector<std::string>&paths) const;
	void getLibs(std::vector<std::string>&paths) const;

private:
	unsigned int m_majorVersion;
	unsigned int m_minorVersion;
	std::string m_title;
	std::string m_date;
	std::vector<CSCTestMethodCatalogItem*>m_items;
};

class CSCTestMethodCatalog::Method : public CSCTestMethodCatalogItem
{
public:
	Method() {}
	virtual ~Method() {}
	Method(const Method& source)
	  : CSCTestMethodCatalogItem(source) {}
	Method& operator=(const Method& source) {
		if (this != &source) {
			CSCTestMethodCatalogItem::operator=(source);
		}
		return *this;
	}
};

class CSCTestMethodCatalog::Lib : public CSCTestMethodCatalogItem
{
public:
	Lib() {}
	virtual ~Lib() {}
	Lib(const Lib& source)
	  : CSCTestMethodCatalogItem(source) {}
	Lib& operator=(const Lib& source) {
		if (this != &source) {
			CSCTestMethodCatalogItem::operator=(source);
		}
		return *this;
	}
};

extern std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodCatalog& object);

#define  _CSC_TEST_METHOD_CATALOG_H_
#endif //_CSC_TEST_METHOD_CATALOG_H_
