#ifndef  _CSC_OIC_NEW_LOT_ENTRY_H_

#if defined(_MSC_VER)
#define WIN32_LEAN_AND_MEAN
#pragma warning (disable : 4671)
#pragma warning (disable : 4673)
#endif

#include <wx/wx.h>
#include <string>
#include <vector>
#include <xercesc/dom/DOM.hpp>
XERCES_CPP_NAMESPACE_USE

#include "evxa/EVX_Types.hxx"
#include "CSCRemoteTypes.h"

namespace CSC {
namespace OIC {
namespace NewLot {

class Entry
{
public:
	typedef enum {
		Text,
		Unsigned,
		Signed,
		Float,
		Choice,
	} Type;

	Entry()
	  : m_type(Text),
		m_optional(false),
		m_bReadOnly(false),
		m_windowId(0) {}
	Entry(const Entry& source)
	  : m_type(source.m_type),
		m_label(source.m_label),
		m_optional(source.m_optional),
		m_bReadOnly(source.m_bReadOnly),
		m_values(source.m_values),
		m_defaultValue(source.m_defaultValue),
		m_windowId(source.m_windowId) {}
	virtual ~Entry() = 0;

	Entry& operator=(const Entry& source) {
		if (this != &source) {
			m_type = source.m_type;
			m_label = source.m_label;
			m_optional = source.m_optional;
			m_values = source.m_values;
			m_defaultValue = source.m_defaultValue;
			m_windowId = source.m_windowId;
		}
		return *this;
	}

	void setType(Type type) { m_type = type; }
	Type getType() const { return m_type; }

	void setLabel(const std::string& label) { m_label = label; }
	std::string getLabel() const { return m_label; }

	void setOptional(bool optional) { m_optional = optional; }
	bool isOptional() const { return m_optional; }

	void setValues(const std::vector<std::string>& values) {
		m_values = values;
	}
	std::vector<std::string>getValues() const { return m_values; }

	void setDefaultValue(std::string value) { m_defaultValue = value; }
	std::string getDefaultValue() const { return m_defaultValue; }

	void setWindowId(wxWindowID id) { m_windowId = id; }
	wxWindowID getWindowId() const { return m_windowId; }

	virtual void fromXML(DOMNode& node, const std::string& path);

	static std::vector<Entry*>loadFile(const std::string path);

	bool isReadOnly();
	static EVX_LOTINFO_TYPE getEvxaLotInfoType(const char* name);
	EVX_LOTINFO_TYPE getEvxaLotInfoType() const;

private:
	Type m_type;
	std::string m_label;
	bool m_optional;
	bool m_bReadOnly;
	std::vector<std::string>m_values;
	std::string m_defaultValue;
	wxWindowID m_windowId;
};

class DatalogValue : public Entry
{
public:
	DatalogValue()
	  : Entry(),
		m_key(static_cast<CSC::Remote::DatalogKey>(-1)) {}
	DatalogValue(const DatalogValue& source)
	  : Entry(source),
		m_key(source.m_key) {}
	virtual ~DatalogValue() {}

	DatalogValue& operator=(const DatalogValue& source) {
		if (this != &source) {
			Entry::operator=(source);
			m_key = source.m_key;
		}
		return *this;
	}

	void setKey(CSC::Remote::DatalogKey key) { m_key = key; }
	CSC::Remote::DatalogKey getKey() const { return m_key; }

	virtual void fromXML(DOMNode& node, const std::string& path);

private:
	CSC::Remote::DatalogKey m_key;
};

class UserValue : public Entry
{
public:
	UserValue()
	  : Entry() {}
	UserValue(const UserValue& source)
	  : Entry(source),
		m_key(source.m_key) {}
	virtual ~UserValue() {}

	UserValue& operator=(const UserValue& source) {
		if (this != &source) {
			Entry::operator=(source);
			m_key = source.m_key;
		}
		return *this;
	}

	void setKey(const std::string& key) { m_key = key; }
	std::string getKey() const { return m_key; }

	virtual void fromXML(DOMNode& node, const std::string& path);

private:
	std::string m_key;
};

} // namespace NewLot
} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_NEW_LOT_ENTRY_H_
#endif //_CSC_OIC_NEW_LOT_ENTRY_H_
