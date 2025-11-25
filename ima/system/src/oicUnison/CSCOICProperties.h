#ifndef  _CSC_OIC_PROPERTIES_H_

#include <string>
#include <wx/gdicmn.h>
#include "CSCOICSiteStatus.h"
#include "CSCOICXMLUtils.h"
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

namespace CSC {
namespace OIC {

class Properties
{
public:
	static Properties *getInstance() {
		if (m_instance == 0) {
			m_instance = new Properties;
		}
		return m_instance;
	}

	static void unload() {
		delete m_instance;
		m_instance = 0;
	}

	void setFrameRect(const wxRect& rect) { m_frameRect = rect; }
	wxRect getFrameRect() const { return m_frameRect; }

	void setStatusView(SiteStatus::View view) { m_statusView = view; }
	SiteStatus::View getStatusView() const { return m_statusView; }

	void setYieldRect(const wxRect& rect) { m_yieldRect = rect; }
	wxRect getYieldRect() const { return m_yieldRect; }
	void setShowYield(bool show) { m_showYield = show; }
	bool showYield() const { return m_showYield; }

	void setHardBinRect(const wxRect& rect) { m_hardBinRect = rect; }
	wxRect getHardBinRect() const { return m_hardBinRect; }
	void setShowHardBin(bool show) { m_showHardBin = show; }
	bool showHardBin() const { return m_showHardBin; }

	void setSoftBinRect(const wxRect& rect) { m_softBinRect = rect; }
	wxRect getSoftBinRect() const { return m_softBinRect; }
	void setShowSoftBin(bool show) { m_showSoftBin = show; }
	bool showSoftBin() const { return m_showSoftBin; }

private:
	Properties();
	~Properties();
	Properties(const Properties& source);
	Properties& operator=(const Properties& source);

	void addRect(DOMDocument& doc, DOMNode& rootNode, const wxRect& rect);
	void getRect(const DOMNode& rootNode, wxRect& rect);
	void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
	  const std::string& data);
	void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
	  int data);
	void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
	  bool data);
	void addElement(DOMDocument& doc, DOMNode& node, const std::string& tag,
	  SiteStatus::View data);
	void getValue(DOMNode& node, std::string& data);
	void getValue(DOMNode& node, int& data);
	void getValue(DOMNode& node, bool& data);
	void getValue(DOMNode& node, SiteStatus::View& data);

	static Properties *m_instance;

	wxRect m_frameRect;
	SiteStatus::View m_statusView;
	wxRect m_yieldRect;
	bool m_showYield;
	wxRect m_hardBinRect;
	bool m_showHardBin;
	wxRect m_softBinRect;
	bool m_showSoftBin;
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_PROPERTIES_H_
#endif //_CSC_OIC_PROPERTIES_H_
