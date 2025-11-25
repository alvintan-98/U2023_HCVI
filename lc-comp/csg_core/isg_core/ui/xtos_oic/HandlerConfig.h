#pragma once


// CHandlerConfig dialog

class CHandlerConfig : public CDialog
{
	DECLARE_DYNAMIC(CHandlerConfig)

private:
	CLoadConfigWnd* m_ptrProdMgrForOic;
	std::string m_whichHandler;

	UINT m_gpibAddr;
	std::map<std::string, std::string> m_gpibTimo2i;
	std::map<std::string, std::string> m_gpibTimo2s;
public:
	CHandlerConfig(CLoadConfigWnd* ptrProdMgrForOic,
				   const std::string& whichHandler,
				   CWnd* pParent = NULL);   // standard constructor
	virtual ~CHandlerConfig();

// Dialog Data
	enum { IDD = IDD_HANDLERCONFIG };

protected:
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
};
