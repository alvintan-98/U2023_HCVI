//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence.                                               //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module : Guided Programming module for TestTool
// Created: 07 28 2011
// Description:
//             
//
// History:
//            2011/07/28  vkurkchi Created.
//
//////////////////////////////////////////////////////////////////////////////////////
#ifndef GP_BRIDGE
#define GP_BRIDGE


#include <wx/event.h>

#ifndef _WINDOWS
    #include <wx/stc/stc.h>
#else
    class wxStyledTextCtrl : public Edit
    {
    public:
        wxStyledTextCtrl(){}
        ~wxStyledTextCtrl(){}
    };
#endif  // _WINDOWS

class GpInterfaceImpl;
class GpInterface;
class IdeFrame;
class GpOpenFileFactory;
typedef void ( * IdeCallbackUpdateFunc ) ( IdeFrame*, const wxString& );

class GpBridge{
public:
	GpBridge( IdeFrame* ideFrame =  NULL, IdeCallbackUpdateFunc ideCallbackUpdateFunc = NULL, wxStyledTextCtrl *parent = NULL );
	GpBridge(const GpBridge& gp);  //SPR160924
	GpBridge& operator= (const GpBridge& gp); 
	~GpBridge();

public:
#ifdef _WINDOWS
	void setTestPtr(AppFrame* ptest){pTest = ptest;}
#endif

    enum NAVIGATION_TYPE
    {
        NAVIG_HOTSPOT,
        NAVIG_OPEN_FILE,
        NAVIG_GOTO_DECLARATION,
        NAVIG_GOTO_DEFINITION,
        NAVIG_OPEN_HELP
    };

public:
	void IdeUpdateFileList(const wxString& filename);
	void UpdateGuiData();
	void AddAppLibFileList(const std::string& fileName);
	void AddAppLibIncludePathList(const std::string& path);
	void RemoveAppLibFileList(const std::string& fileName = "");
	void RemoveAppLibIncludePathList(const std::string& path = "");
	void AddOpenedFileList(const std::string& fileName, wxStyledTextCtrl* fileEditor);
	void RemoveOpenedFileList(const std::string& fileName = "");
	bool SwitchParent(wxStyledTextCtrl *newParent, const std::string& currentFileName);
	bool HandleKeyDownEvents( wxKeyEvent &event );
	bool HandleKeyUpEvents( wxKeyEvent &event );
	bool HandleFocusEvents( wxFocusEvent &event );
	bool HandleHotspotMove(int pos, int iHotspotType);
	bool HandleNavigation(NAVIGATION_TYPE navigType, int pos, std::string& fileNameGoTo, int& lineNumGoTo, int& posGoTo, std::string &objectName);
	void HideToolTip();
	void HideAllPopups();
	void ShowToolTip(int pos);
	void SetEnableCSpaceOnly(bool enabled);
	void SetEnableListToolTip(bool enabled);
	void SetEnabled(bool enabled);
	void SetEnableIncludeFilesParsing(bool isEnable);
	std::string SetKeyCombination(std::string combination);
	std::string GetKeyCombination();
    void SetOpenFileFactory(std::unique_ptr<GpOpenFileFactory> fileFactory);

	friend class GpInterfaceImpl;
private:
	wxStyledTextCtrl *GetSTC();
private:
	GpInterface		*m_interface;
	wxStyledTextCtrl	*m_stc;
	
	IdeCallbackUpdateFunc m_ideCallbackUpdateFunc;
	IdeFrame* m_ideFrame;
	std::string m_lastCombination;
};

#endif// GP_BRIDGE
