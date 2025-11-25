#ifndef _CURI_CONFIG_FILE_HEADER_INCLUDED_

#ifndef _DISABLE_PLATFORM_HEADER_
// This header is not required for this class,
// however as it specifies platform specific
// items that may be used in general projects
// we include it if not specifically disabled.
#include <cmos_curi_platform.h>
#endif

#include <iostream>
#include <vector>
#include <map>

#include <Qt/qdom.h>
#include <Qt/qtextstream.h>
#include <Qt/qfile.h>
#include <Qt/qdir.h>
#include <Qt/qfileinfo.h>


namespace curi {

	class ConfigurationFile {
	public:

		typedef std::map<std::string, QDomElement, std::less<std::string> > str2ElementEntry;

		class CcfgElement : public QDomElement {
			QDomDocument m_doc;
			QDomElement m_attachedTo;
			bool m_haveDoc;
			bool m_connected;
		public:
			CcfgElement()
				: m_haveDoc(false), m_connected(false)
			{}
			CcfgElement(QDomDocument& d, const std::string& elemName) 
				: QDomElement(d.createElement(elemName.c_str())), m_doc(d), m_haveDoc(true), m_connected(false)
			{}

			bool attach(QDomElement& e) {
				if (!m_haveDoc) return false;
				if (!m_connected) {
					m_attachedTo = e;
					m_attachedTo.appendChild(*this);
					m_connected = true;
				}
				return m_connected;
			}

			bool detach(void) {
				if (!m_haveDoc) return false;
				if (m_connected) { // Need to walk sub nodes later.
					m_attachedTo.removeChild(*this);
					m_connected = false;
				}
				return !m_connected;
			}

			void setDoc(QDomDocument& doc) {
				if (!m_haveDoc) {
					m_doc = doc;
					//				*this = m_doc.createElement("Settings");
					m_haveDoc = true;
				}
			}

			QDomDocument& doc(void) { return m_doc; }
		};

		class CSettings : public CcfgElement {
		private:
			str2ElementEntry m_settingsList;
			str2ElementEntry m_GroupList;
		public:
			CSettings()
			{}

			CSettings(QDomDocument& d) 
				: CcfgElement(d, "Settings")
			{}

			inline size_t size(void) { return childNodes().count(); }

			bool populate(const std::map<std::string, std::string, std::less<std::string> >& settings, bool isBoolSettingsList = false) {
				if (settings.size() < 1) {
					// Really want to remove all the settings here.
					return true;
				}

				str2ElementEntry::iterator l_xmlSettings;
				std::map<std::string, std::string, std::less<std::string> >::const_iterator l_iter;

				for (l_iter = settings.begin(); l_iter != settings.end(); l_iter++) {
					if ((l_xmlSettings = m_settingsList.find(l_iter->first)) != m_settingsList.end()) {
						l_xmlSettings->second.setAttribute("value", l_iter->second.c_str());
					}
					else {
						QDomElement celem = doc().createElement(isBoolSettingsList ? "boolSetting" : "stringSetting");
						appendChild(celem);
						celem.setAttribute("token", l_iter->first.c_str());
						celem.setAttribute("value", l_iter->second.c_str());
						m_settingsList[l_iter->first] = celem;
					}
				}
				return true;
			}

			bool populateGroup(const std::string& groupID, const std::string& listRef, const std::vector<std::string>& tokens, const std::vector<std::string>& values, bool isBoolSettingsList = false) {
				if (groupID.length() < 1) return false;

				size_t scanSize = tokens.size();

				if (values.size() > scanSize) scanSize = values.size();
				if (!scanSize) return false;


				str2ElementEntry::iterator iter = m_GroupList.find(groupID);

				if (m_GroupList.end() == iter) {
					QDomElement gelem = doc().createElement("Settings");
					gelem.setAttribute("Group", groupID.c_str());
					appendChild(gelem);
					m_GroupList[groupID] = gelem;
					iter = m_GroupList.find(groupID);
					if (m_GroupList.end() == iter) return false;
				}


				for (size_t idx = 0; idx < scanSize; idx++) {
					QDomElement celem = doc().createElement((listRef.length() < 1 ? "list" : listRef.c_str()));
					iter->second.appendChild(celem);
					if (idx < tokens.size()) celem.setAttribute("token", tokens[idx].c_str());
					if (idx < values.size()) celem.setAttribute("value", values[idx].c_str());
				}
				return true;
			}

			bool update(const std::string& token, const std::string& value, const std::string& groupID = "", bool isBoolSetting = false) {

				str2ElementEntry::iterator iter = m_settingsList.find(token);
				if (m_settingsList.end() != iter) {
					if (value.length()) iter->second.setAttribute("value", value.c_str());
				}
				else { // not found, add if value has data.
					QDomElement celem = doc().createElement(isBoolSetting ? "boolSetting" : "stringSetting");
					appendChild(celem);
					celem.setAttribute("token", token.c_str());
					celem.setAttribute("value", value.c_str());
					m_settingsList[token] = celem;					
				}

				return true;
			}

			bool get(const std::string& token, std::string& value, const std::string& groupID = "") {
					QDomElement e;
					bool found = findSetting(e, token, groupID);
					if (found) value = e.attribute("value", value.c_str()).toStdString();
					return found;
			}

			bool remove(const std::string& token, const std::string& groupID = "") {

				str2ElementEntry::iterator iter = m_settingsList.find(token);
				if (m_settingsList.end() != iter) {
					removeChild(iter->second);
					m_settingsList.erase(iter);
				}

				return true;
			}
			private:
				bool findSetting(QDomElement& e, const std::string& token, const std::string& groupID, bool createIfMissing = false)
				{
					return false;
				}
		};

		class CommunicationsEntry : public CcfgElement {
		private:
			CSettings m_settings;
		public:
			CommunicationsEntry()
			{}

			CommunicationsEntry(QDomDocument& d, const std::string& commsType) 
				: CcfgElement(d, commsType), m_settings(d)
			{}

			CommunicationsEntry(QDomDocument& d, const std::string& commsType, const std::string& accessName, const std::string& library, const std::string& driverID) 
				: CcfgElement(d, commsType), m_settings(d)
			{
				if (accessName.length() > 0) setAttribute("AccessName", accessName.c_str());
				if (library.length() > 0) setAttribute("Library", library.c_str());
				if (driverID.length() > 0) setAttribute("DriverID", driverID.c_str());
			}

			void setDoc(QDomDocument& doc) { m_settings.setDoc(doc); CcfgElement::setDoc(doc); }

			bool setAtt(const std::string& whichAtt, const std::string& value)
			{
				bool isSet = false;
				if (value.length() > 0) {
					setAttribute(whichAtt.c_str(), value.c_str());
					isSet = true;
				}
				else {
					if (hasAttribute(whichAtt.c_str())) removeAttribute(whichAtt.c_str());
				}
				return isSet;
			}

			bool getAtt(const std::string& whichAtt, std::string& value) {
				if (hasAttribute(whichAtt.c_str())) {
					value = attribute(whichAtt.c_str(), value.c_str()).toStdString();
					return true;
				}
				return false;
			}

			inline bool updateSetting(const std::string& token, const std::string& value, bool isBoolSetting = false) {
				bool ok = m_settings.update(token, value, "", isBoolSetting);
				if (ok) m_settings.attach(*this);
				return ok;
			}

			inline bool removeSetting(const std::string& token) {
				bool ok = m_settings.remove(token);
				if (ok && !m_settings.size()) m_settings.detach();
				return ok;
			}

		};

		typedef std::map<std::string, CommunicationsEntry, std::less <std::string> > str2commsEntry;
		class CCommunications : public CcfgElement {
		private:
			str2commsEntry m_commsList;
			CommunicationsEntry m_emptyComms;
		public:
			CCommunications()
			{}

			CCommunications(QDomDocument& d) 
				: CcfgElement(d, "CommunicationsList")
			{}

			void setDoc(QDomDocument& doc) {
				str2commsEntry::iterator iter;
				for (iter = m_commsList.begin(); iter != m_commsList.end(); iter++) iter->second.setDoc(doc);
				m_emptyComms.setDoc(doc);
				CcfgElement::setDoc(doc); 
			}

			bool add(const std::string& type, const std::string& accessName = "", const std::string& library = "", const std::string& driverID = "")
			{
				if (type.length() < 1) return false;
				bool ok = true;

				std::string l_lookup(accessName);
				if (!l_lookup.length()) l_lookup = type;

				str2commsEntry::iterator iter =  m_commsList.find(l_lookup);
				if (m_commsList.end() != iter) {
					iter->second.setAtt("AccessName", accessName);
					iter->second.setAtt("Library", library);
					iter->second.setAtt("DriverID", driverID);
				}
				else {
					m_commsList[l_lookup] = CommunicationsEntry(doc(), type, accessName, library, driverID);
					iter =  m_commsList.find(l_lookup);
					if (m_commsList.end() != iter) iter->second.attach(*this);
					else ok = false;
				}
				return ok;
			}

			CommunicationsEntry& onCommunications(const std::string& type, const std::string& accessName = "") {
				if (type.length() < 1) return m_emptyComms; // Will throw later.
				std::string l_lookup(accessName);
				if (!l_lookup.length()) l_lookup = type;

				str2commsEntry::iterator iter =  m_commsList.find(l_lookup);
				if (m_commsList.end() == iter) {
					add(type, accessName);
					iter =  m_commsList.find(l_lookup);
					if (m_commsList.end() == iter) return m_emptyComms; // Will throw later.
				}

				return iter->second;
			}
		};

		class CequipmentEntry : public CcfgElement {
		private:
			CCommunications m_comms;
			CSettings m_settings;

		public:
			CequipmentEntry()
			{
			}
			CequipmentEntry(QDomDocument& d) 
				: CcfgElement(d, "Equipment"), m_comms(d), m_settings(d)
			{
			}

			CequipmentEntry(QDomDocument& d, const std::string& eq)
				: CcfgElement(d, "Equipment"), m_comms(d), m_settings(d)
			{
				setAttribute("EquipmentName", eq.c_str());
			}

			CequipmentEntry(QDomDocument& d, const std::string& eq, const std::string& lib) 
				: CcfgElement(d, "Equipment"), m_comms(d), m_settings(d)
			{
				setAttribute("Library", lib.c_str());
                setAttribute("EquipmentName", eq.c_str());
			}

			CequipmentEntry(QDomDocument& d, const std::string& eq, const std::string& lib, bool isMap)
				: CcfgElement(d, "Equipment"), m_comms(d), m_settings(d)
			{
				setAttribute("Library", lib.c_str());
				if(isMap) setAttribute("MappingEquipment", (isMap ? "TRUE" : "FALSE"));
                setAttribute("EquipmentName", eq.c_str());
			}

			CequipmentEntry(QDomDocument& d, const std::string& eq, const std::string& lib, bool isMap, const std::string& xs) 
				: CcfgElement(d, "Equipment"), m_comms(d), m_settings(d)
			{
				setAttribute("Library", lib.c_str());
				if(isMap) setAttribute("MappingEquipment", (isMap ? "TRUE" : "FALSE"));
				if (xs.length() > 0) setAttribute("XML_SETTINGS", xs.c_str());
                setAttribute("EquipmentName", eq.c_str());
			}

			void setDoc(QDomDocument& doc) {
				m_comms.setDoc(doc);
				m_settings.setDoc(doc);
				CcfgElement::setDoc(doc); 
			}

			const std::string& setEquipmentName(const std::string& eq) {
				setAttribute("EquipmentName", eq.c_str());
				return eq;
			}

			const std::string& getEquipmentName(std::string& eq) {
				eq.clear();
				QString at = attribute("EquipmentName", "");
				eq = at.toStdString();
				return eq;
			}

			const std::string& setLibrary(const std::string& lib) {
				setAttribute("Library", lib.c_str());
				return lib;
			}

			const std::string& getLibrary(std::string& lib) {
				lib.clear();
				QString at = attribute("Library", "");
				lib = at.toStdString();
				return lib;
			}

			bool isMapping(bool b) {
				setAttribute("MappingEquipment", (b ? "TRUE" : "FALSE"));
				return b;
			}

			bool getEquipmentName(void) {
				bool b = false;
				if (hasAttribute("MappingEquipment")) {
					QString at = attribute("MappingEquipment", "FALSE");
					if      (at.compare("TRUE", Qt::CaseInsensitive) == 0) b = true;
					else if (at.compare("YES", Qt::CaseInsensitive) == 0) b = true;
					else if (at.compare("1", Qt::CaseInsensitive) == 0) b = true;
				}
				return b;
			}

			const std::string& setXmlSettings(const std::string& xs) {
				setAttribute("XML_SETTINGS", xs.c_str());
				return xs;
			}

			const std::string& getXmlSettings(std::string& xs) {
				xs.clear();
				QString at = attribute("XML_SETTINGS", "");
				xs = at.toStdString();
				return xs;
			}

			bool addSettings(std::map<std::string, std::string, std::less<std::string> > settings) {
				m_settings.attach(*this);
				return m_settings.populate(settings);
			}

			bool addSettings(const std::string& groupId, const std::string& listRef, const std::vector<std::string>& tokens) {
				std::vector<std::string> l_emptyVector;
				bool ok = m_settings.populateGroup(groupId, listRef, tokens, l_emptyVector);
				if (ok) m_settings.attach(*this);
				return true;
			}

			bool addSettings(const std::string& groupId, const std::string& listRef, const std::vector<std::string>& tokens, const std::vector<std::string>& values) {
				bool ok = m_settings.populateGroup(groupId, listRef, tokens, values);
				if (ok) m_settings.attach(*this);
				return true;
			}

			bool addVlist(const std::string& groupId, const std::string& listRef, const std::vector<std::string>& values) {
				std::vector<std::string> l_emptyVector;
				bool ok = m_settings.populateGroup(groupId, listRef, l_emptyVector, values);
				if (ok) m_settings.attach(*this);
				return true;
			}

			bool addCommunications(const std::string& type, const std::string& accessName = "", const std::string& library = "", const std::string& driverID = "")
			{
				
				bool ok = m_comms.add(type, accessName, library, driverID);
				if (ok) m_comms.attach(*this);
				return ok;
			}

			CommunicationsEntry& onCommunications(const std::string& type, const std::string& accessName = "") {
				return m_comms.onCommunications(type, accessName);
			}

			virtual ~CequipmentEntry() {}

		};

		typedef std::map<std::string, CequipmentEntry, std::less<std::string> > str2equipmentEntry;

	private:
		std::string m_filename;
		QDomDocument m_doc;
		QDomElement m_config;
		str2equipmentEntry m_equipmentList;

		void setDoc(void) {
				str2equipmentEntry::iterator iter;
				for (iter = m_equipmentList.begin(); iter != m_equipmentList.end(); iter++) iter->second.setDoc(m_doc);
			}

	public:

        ConfigurationFile() : m_filename("curi_conf.xml"), m_doc("CURI_CONF") {
			if (!getDoc("curi_conf.xml")) getDoc("curi_configuration.dtd");
 		}

        ConfigurationFile(const std::string& inFile) : m_filename("curi_conf.xml"), m_doc("CURI_CONF") {
            if (!getDoc(inFile.c_str())) getDoc("curi_configuration.dtd");
        }

        ConfigurationFile(const std::string& inFile, const std::string& outFile) : m_filename(outFile), m_doc("CURI_CONF") {
            if (!getDoc(inFile.c_str())) getDoc("curi_configuration.dtd");
        }

		virtual ~ConfigurationFile() {}


        bool getDoc(const QString& fileName) {
            QFile f(fileName);
            bool ok = true;
            if (f.open(QIODevice::ReadOnly)) {
                if (!m_doc.setContent(&f)) {
                    m_config = m_doc.createElement("CURI_CONF");
                    m_doc.appendChild(m_config);
                }
                else {
                    QDomDocumentType dType = m_doc.doctype();

                    m_config = m_doc.documentElement();

                }
                f.close(); // Finished with file now we have the doc.
            }
            else ok = false;

            return ok;
        }

		// Edit all functions inline in the class as the plan is to make this the worker class for the CURI configuration file in the future.
		bool addEquipment(const std::string& equipName, const std::string& libName, bool isMap=false, const std::string& xmlSet = "") {
			bool newEquip = false;
			str2equipmentEntry::iterator l_iter = m_equipmentList.find(equipName);
			if (m_equipmentList.end() == l_iter) {
				m_equipmentList[equipName] = CequipmentEntry(m_doc, equipName, libName, isMap, xmlSet);
				l_iter = m_equipmentList.find(equipName);
				if (m_equipmentList.end() != l_iter) m_config.appendChild(l_iter->second);
				newEquip = true;
			}
			else {
				l_iter->second.setLibrary(libName);
				l_iter->second.isMapping(isMap);
				l_iter->second.setXmlSettings(xmlSet);
			}


			return newEquip;
		}

		CequipmentEntry& onEquipment(const std::string& equipName) {
			str2equipmentEntry::iterator l_iter = m_equipmentList.find(equipName);
			if (m_equipmentList.end() == l_iter) {
				m_equipmentList[equipName] = CequipmentEntry(m_doc, equipName);
				l_iter = m_equipmentList.find(equipName);
				if (m_equipmentList.end() != l_iter) m_config.appendChild(l_iter->second);
			}
			return l_iter->second;
		}

		bool addSettings(const std::string& equipName, std::map<std::string, std::string, std::less<std::string> >& settings) {

			str2equipmentEntry::iterator l_iter = m_equipmentList.find(equipName);
			if (m_equipmentList.end() == l_iter) {
				m_equipmentList[equipName] = CequipmentEntry(m_doc, equipName);
				l_iter = m_equipmentList.find(equipName);
				if (m_equipmentList.end() != l_iter) m_config.appendChild(l_iter->second);
			}

			if (m_equipmentList.end() == l_iter) return false; // Recreation failed.

			return l_iter->second.addSettings(settings);
		}

		bool addSettings(const std::string& equipName, const std::string& groupId, const std::string& listRef, std::vector<std::string> tokens) {

			str2equipmentEntry::iterator l_iter = m_equipmentList.find(equipName);
			if (m_equipmentList.end() == l_iter) {
				m_equipmentList[equipName] = CequipmentEntry(m_doc, equipName);
				l_iter = m_equipmentList.find(equipName);
				if (m_equipmentList.end() != l_iter) m_config.appendChild(l_iter->second);
			}

			if (m_equipmentList.end() == l_iter) return false; // Recreation failed.

			return l_iter->second.addSettings(groupId, listRef, tokens);
		}



		bool writeToFile(const std::string& theFile = "") {
			if (theFile.length() > 0) m_filename = theFile;

			QFile f(m_filename.c_str());
			if (!f.open(QIODevice::WriteOnly)) {
				return false;
			}

			QTextStream ts (&f);
			ts << m_doc.toString();
			f.close();

			return true;
		}
	};
};

#define _CURI_CONFIG_FILE_HEADER_INCLUDED_
#endif // _CURI_CONFIG_FILE_HEADER_INCLUDED_
