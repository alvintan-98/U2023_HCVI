#include "CSCTestMethodCatalog.h"
#include "cleanPath.h"

CSCTestMethodCatalogItem::~CSCTestMethodCatalogItem()
{
}

CSCTestMethodCatalog::~CSCTestMethodCatalog()
{
	for (std::vector<CSCTestMethodCatalogItem*>::iterator pos =
	  m_items.begin(); pos != m_items.end(); ++pos) {
		delete *pos;
	}
}

CSCTestMethodCatalog::CSCTestMethodCatalog(
  const CSCTestMethodCatalog& source)
  : m_majorVersion(source.m_majorVersion),
	m_minorVersion(source.m_minorVersion),
	m_title(source.m_title),
	m_date(source.m_date)
{
	for (std::vector<CSCTestMethodCatalogItem*>::const_iterator pos =
	  source.m_items.begin(); pos != source.m_items.end(); ++pos) {
		if (dynamic_cast<CSCTestMethodCatalog*>(*pos) != 0) {
			addItem(new CSCTestMethodCatalog(
			  *dynamic_cast<const CSCTestMethodCatalog*>(*pos)));
		} else if (dynamic_cast<CSCTestMethodCatalog::Method*>(*pos) != 0) {
			addItem(new CSCTestMethodCatalog::Method(
			  *dynamic_cast<const CSCTestMethodCatalog::Method*>(*pos)));
		} else if (dynamic_cast<CSCTestMethodCatalog::Lib*>(*pos) != 0) {
			addItem(new CSCTestMethodCatalog::Lib(
			  *dynamic_cast<const CSCTestMethodCatalog::Lib*>(*pos)));
		}
	}
}

CSCTestMethodCatalog& CSCTestMethodCatalog::operator=(
  const CSCTestMethodCatalog& source)
{
	if (this != &source) {
		m_majorVersion = source.m_majorVersion;
		m_minorVersion = source.m_minorVersion;
		m_title = source.m_title;
		m_date = source.m_date;
		for (std::vector<CSCTestMethodCatalogItem*>::const_iterator pos =
		  source.m_items.begin(); pos != source.m_items.end();
		  ++pos) {
			if (dynamic_cast<CSCTestMethodCatalog*>(*pos) != 0) {
				addItem(new CSCTestMethodCatalog(
				  *dynamic_cast<const CSCTestMethodCatalog*>(*pos)));
			} else if (dynamic_cast<CSCTestMethodCatalog::Method*>(*pos)
			  != 0) {
				addItem(new CSCTestMethodCatalog::Method(
				  *dynamic_cast<const CSCTestMethodCatalog::Method*>(*pos)));
			} else if (dynamic_cast<CSCTestMethodCatalog::Lib*>(*pos) != 0) {
				addItem(new CSCTestMethodCatalog::Lib(
				  *dynamic_cast<const CSCTestMethodCatalog::Lib*>(*pos)));
			}
		}
	}
	return *this;
}

void CSCTestMethodCatalog::getMethods(std::vector<std::string>&paths) const
{
	for (std::vector<CSCTestMethodCatalogItem*>::const_iterator pos =
	  m_items.begin(); pos != m_items.end(); ++pos) {
		if (dynamic_cast<CSCTestMethodCatalog*>(*pos) != 0) {
			dynamic_cast<CSCTestMethodCatalog*>(*pos)->getMethods(paths);
		} else if (dynamic_cast<CSCTestMethodCatalog::Method*>(*pos) != 0) {
			if ((*pos)->getPath()[0] != '/') {
        		std::string fullPath(getPath());
            	fullPath += '/' + (*pos)->getPath();
				::cleanPath(fullPath);
				paths.push_back(fullPath);
			} else {
				paths.push_back((*pos)->getPath());
			}
		}
	}
}

void CSCTestMethodCatalog::getLibs(std::vector<std::string>&paths) const
{
	for (std::vector<CSCTestMethodCatalogItem*>::const_iterator pos =
	  m_items.begin(); pos != m_items.end(); ++pos) {
		if (dynamic_cast<CSCTestMethodCatalog*>(*pos) != 0) {
			dynamic_cast<CSCTestMethodCatalog*>(*pos)->getLibs(paths);
		} else if (dynamic_cast<CSCTestMethodCatalog::Lib*>(*pos) != 0) {
			if ((*pos)->getPath()[0] != '/') {
        		std::string fullPath(getPath());
            	fullPath += '/' + (*pos)->getPath();
				::cleanPath(fullPath);
				paths.push_back(fullPath);
			} else {
				paths.push_back((*pos)->getPath());
			}
		}
	}
}

std::ostream& operator<<(std::ostream& stream,
  const CSCTestMethodCatalog& object)
{
	const std::string indent("    ");
	stream << "TMC " << object.getMajorVersion() << '.'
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
	const std::vector<CSCTestMethodCatalogItem*>&items = object.getItems();
	for (std::vector<CSCTestMethodCatalogItem*>::const_iterator pos =
	  items.begin(); pos != items.end(); ++pos) {
		if (pos == items.begin()) {
			stream << std::endl;
			stream << "Catalog {" << std::endl;
		}
		if (dynamic_cast<CSCTestMethodCatalog*>(*pos) != 0) {
			stream << indent << "Catalog ";
		} else if (dynamic_cast<CSCTestMethodCatalog::Method*>(*pos) != 0) {
			stream << indent << "Method ";
		} else if (dynamic_cast<CSCTestMethodCatalog::Lib*>(*pos) != 0) {
			stream << indent << "Lib ";
		}
		stream << '"' << (*pos)->getPath() << "\";" << std::endl;
		if (pos + 1 == items.end()) {
			stream << "}" << std::endl;
		}
	}
	return stream;
}
