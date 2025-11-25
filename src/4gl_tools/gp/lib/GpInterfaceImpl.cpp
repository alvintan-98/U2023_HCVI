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
// Authors: Vardan Kurkchiyan
// Module : Guided Programming module for TestTool
// Created: 07 28 2011
// Description:
//             
//
// History:
//            2011/07/28  vkurkchi Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "GpInterfaceImpl.h"
#include "GpGuiImpl.h"
#include "GpDbManagerImpl.h"
#include "GpIntellisenseImpl.h"

#include <sstream>
#include <algorithm>
#include <wx/dialog.h>
#include <wx/checkbox.h>
#include <wx/button.h>
#include <wx/sizer.h>
#include <wx/filename.h>
#include <wx/dir.h>

//#define LOG_REQUEST_INFO
//#define ENABLE_UNIT_TEST 

//+ //ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//+ string homedir = getenv("HOME");
//+ string dpath = homedir + "/dbg";
//+ FILE* out=fopen(dpath.c_str(), "a");
//+ fprintf(out, "------------------------------------------------------------\n");
//+ fprintf(out, "      path     = %s\n", (const char *)path.c_str());
//+ fprintf(out, "------------------------------------------------------------\n");
//+ fclose(out);
//+ //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

//DEBUG---------------------------------------------------------------

//#define DEBUG_ENABLE_INTERFACE	

			    
#ifdef DEBUG_ENABLE_INTERFACE
#define DEBUG_USER_STATIC_FILES      //DEBUG_UserStaticFiles.txt
#endif
//END OF DEBUG--------------------------------------------------------


#ifdef LOG_REQUEST_INFO
#include <ctime>
//#include <time.h>

#ifdef _WINDOWS
int clockG(){
	return clock();
}
#else

#include <unistd.h>
#include <sys/time.h>
int clockG(){
	timeval a;
	gettimeofday (&a,0);
	int time = a.tv_sec * 1000000 + a.tv_usec;
	return time/1000;
}		
#endif

#endif // LOG_REQUEST_INFO

using namespace std;
//-----------------------------------------------------------------------------
//#include <limits.h>
//#include <stdlib.h>
//#include <stdio.h>
#include <wordexp.h>
//#include <string.h>

namespace
{
    static void appendCwd(const char *path, char *dst) {
        if (path[0]=='/') {
            strcpy(dst, path);
        } else {
            getcwd(dst, PATH_MAX);
            strcat(dst, "/");
            strcat(dst, path);
        }
    }

    static void removeJunk(char *begin, char *end) {
        while(*end!=0) { *begin++ = *end++; }
        *begin = 0;
    }

    static char *manualPathFold(char *path) {
        char *s, *priorSlash;
        while ((s=strstr(path, "/../"))!=NULL) {
            *s = 0;
            if ((priorSlash = strrchr(path, '/'))==NULL) { /* oops */ *s = '/'; break; }
            removeJunk(priorSlash, s+3);
        }
        while ((s=strstr(path, "/./"))!=NULL) { removeJunk(s, s+2); }
        while ((s=strstr(path, "//"))!=NULL) { removeJunk(s, s+1); }
        s = path + (strlen(path)-1);
	//spr:161388 - Klocwork (ABV.UNKNOWN_SIZE)
        if (strlen(s)>0 && s!=path && *s=='/') { *s=0; }
        return path;
    }


    char *absolute_path(const char *file_name, char *resolved_name) {
        char buff[PATH_MAX+1];
        wordexp_t p;
        if (wordexp(file_name, &p, 0)==0) {
            appendCwd(p.we_wordv[0], buff);
            wordfree(&p);
        } else { 
            appendCwd(file_name, buff);
        }
        if (realpath(buff, resolved_name)==NULL) { strcpy(resolved_name, manualPathFold(buff)); }
        return resolved_name;
    }
}
//-----------------------------------------------------------------------------
GpInterfaceImpl::GpInterfaceImpl(GpBridge *bridge)
{
	m_bridge = bridge;
	assert(m_bridge != NULL);

	m_gui = NULL;
	//if(BridgeSTC() != NULL){
		//m_gui = new GpGuiImpl(BridgeSTC(),this);
		//assert(m_gui != NULL);
	//}

	m_dbMan = new GpDbManagerImpl(this);
	assert(m_dbMan != NULL);

	m_sense = new GpIntellisenseImpl(this, (GpDbManagerImpl*)m_dbMan);
	assert(m_sense != NULL);

	m_showStartPos = 0;
	m_showEndPos = 0;
	m_posStartParams = 0;
	m_posStopParams = 0;
	m_posCurrParam = 0;
	m_iCurPosFrom = 0;
	m_enableGP = false;
	m_enableCSpaceOnly = false;
#ifndef _WINDOWS
	m_fileConf = new wxFileConfig("GuidedProgramming", "LTX-Credence", "./.gprc", "", wxCONFIG_USE_LOCAL_FILE);

	wxString tmpStr = "Yes";

	if(!m_fileConf->Read("GPEnabled", &tmpStr, "Yes")){
		//Write def value to file
		m_fileConf->Write("GPEnabled", "Yes");
	}
	
	if(tmpStr != "Yes")
		m_enableGP = false;
#endif

    m_ctrlIsenseRefreshed = false;

    m_autocomplete = false;

	m_stopDelete = false;
	m_prevSelEmpty = false;;
	m_reqestList = false;
	m_argsWasShown = false;
	m_listWasShown = false;
	m_argsWasShown = false;
	m_needToUpdateList = false;
	m_needToUpdateArgs = false;
	m_needToUpdateGui = false;
	m_refreshArgList = false;
	m_buttonDown = false;
	m_enableIncludeFilesParsing = false;
}

//SPR160924
GpInterfaceImpl::GpInterfaceImpl(const GpInterfaceImpl& gpInterface)
{
	if (&gpInterface == this) return;
	m_bridge = gpInterface.m_bridge;
	assert(m_bridge != NULL);

	m_gui = NULL;

	m_dbMan = new GpDbManagerImpl(const_cast<GpInterfaceImpl*>(&gpInterface));
	assert(m_dbMan != NULL);

	m_sense = new GpIntellisenseImpl(const_cast<GpInterfaceImpl*>(&gpInterface), (GpDbManagerImpl*)m_dbMan);
	assert(m_sense != NULL);

	m_showStartPos = 0;
	m_showEndPos = 0;
	m_posStartParams = 0;
	m_posStopParams = 0;
	m_posCurrParam = 0;
	m_iCurPosFrom = 0;
	m_enableGP = false;
	m_enableCSpaceOnly = false;
#ifndef _WINDOWS
	m_fileConf = new wxFileConfig("GuidedProgramming", "LTX-Credence", "./.gprc", "", wxCONFIG_USE_LOCAL_FILE);

	wxString tmpStr = "Yes";

	if(!m_fileConf->Read("GPEnabled", &tmpStr, "Yes")){
		//Write def value to file
		m_fileConf->Write("GPEnabled", "Yes");
	}
	
	if(tmpStr != "Yes")
		m_enableGP = false;
#endif

    m_ctrlIsenseRefreshed = false;

    m_autocomplete = false;

	m_stopDelete = false;
	m_prevSelEmpty = false;;
	m_reqestList = false;
	m_argsWasShown = false;
	m_listWasShown = false;
	m_argsWasShown = false;
	m_needToUpdateList = false;
	m_needToUpdateArgs = false;
	m_needToUpdateGui = false;
	m_refreshArgList = false;
	m_buttonDown = false;
	m_enableIncludeFilesParsing = false;
}

GpInterfaceImpl& GpInterfaceImpl::operator=(const GpInterfaceImpl& gpInterface)
{
    if (&gpInterface == this) return *this;
    if(m_gui != NULL){
		delete m_gui;
		m_gui = NULL;
	}
	delete m_dbMan;
	delete m_sense;

#ifndef _WINDOWS
	delete m_fileConf;
#endif

	m_bridge = gpInterface.m_bridge;
	assert(m_bridge != NULL);

	m_gui = gpInterface.m_gui;

	m_dbMan = new GpDbManagerImpl(const_cast<GpInterfaceImpl*>(&gpInterface));
	assert(m_dbMan != NULL);

	m_sense = new GpIntellisenseImpl(const_cast<GpInterfaceImpl*>(&gpInterface), (GpDbManagerImpl*)m_dbMan);
	assert(m_sense != NULL);

	m_showStartPos = gpInterface.m_showStartPos;
	m_showEndPos = gpInterface.m_showEndPos;
	m_posStartParams = gpInterface.m_posStartParams;
	m_posStopParams = gpInterface.m_posStopParams;
	m_posCurrParam = gpInterface.m_posCurrParam;
	m_iCurPosFrom = gpInterface.m_iCurPosFrom;
	m_enableGP = gpInterface.m_enableGP;
	m_enableCSpaceOnly = gpInterface.m_enableCSpaceOnly;
#ifndef _WINDOWS
	m_fileConf = new wxFileConfig("GuidedProgramming", "LTX-Credence", "./.gprc", "", wxCONFIG_USE_LOCAL_FILE);

	wxString tmpStr = "Yes";

	if(!m_fileConf->Read("GPEnabled", &tmpStr, "Yes")){
		//Write def value to file
		m_fileConf->Write("GPEnabled", "Yes");
	}
	
	if(tmpStr != "Yes")
		m_enableGP = false;
#endif

    m_ctrlIsenseRefreshed = gpInterface.m_ctrlIsenseRefreshed;

    m_autocomplete = gpInterface.m_autocomplete;

	m_stopDelete = gpInterface.m_stopDelete;
	m_prevSelEmpty = gpInterface.m_prevSelEmpty;
	m_reqestList = gpInterface.m_reqestList;
	m_argsWasShown = gpInterface.m_argsWasShown;
	m_listWasShown = gpInterface.m_listWasShown;
	m_argsWasShown = gpInterface.m_argsWasShown;
	m_needToUpdateList = gpInterface.m_needToUpdateList;
	m_needToUpdateArgs = gpInterface.m_needToUpdateArgs;
	m_needToUpdateGui = gpInterface.m_needToUpdateGui;
	m_refreshArgList = gpInterface.m_refreshArgList;
	m_buttonDown = gpInterface.m_buttonDown;
	m_enableIncludeFilesParsing = gpInterface.m_enableIncludeFilesParsing;

    return *this;

}

GpInterfaceImpl::~GpInterfaceImpl()
{
	// DONT DELETE m_bridge in this class

	if(m_gui != NULL){
		delete m_gui;
		m_gui = NULL;
	}
	delete m_dbMan;
	delete m_sense;

#ifndef _WINDOWS
	delete m_fileConf;
#endif
}

// Interface functions

void GpInterfaceImpl::InterfaceAddAppLibIncludePathList(const std::string& path)
{
    char buff[PATH_MAX+1];
    absolute_path(path.c_str(), buff);
    string abspath = buff;

    std::string strHelpPath;
    std::set<std::string>::iterator it = m_appLibIncludePathProcessedList.find(abspath);
    if(it == m_appLibIncludePathProcessedList.end())
    {
        wxArrayString files;
        int count = wxDir::GetAllFiles(abspath.c_str(), &files, ".gpdb_search_exclude", wxDIR_FILES | wxDIR_HIDDEN);
        if(count == 0)
        {
            int flags = wxDIR_DEFAULT;
            count = wxDir::GetAllFiles(abspath.c_str(), &files, ".gpdb_search_exclude_subdirs", wxDIR_FILES | wxDIR_HIDDEN);
            if(count != 0)
                flags = wxDIR_FILES | wxDIR_HIDDEN;
            count = wxDir::GetAllFiles(abspath.c_str(), &files, "*.gpdb", flags);
            if(count > 0)
            {
                std::set<std::string>& HelpPathList = m_appLibHelpPaths[abspath]; //add element
                for(int i=0; i<count; i++)
                {
                    m_dbMan->LoadUserDatabase(files[i]);
                    m_dbMan->headerGetHelpPath(strHelpPath);
                    if(!strHelpPath.empty())
                    {
                        HelpPathList.insert(strHelpPath);
                    }
                }
            }
        }

        m_appLibIncludePathProcessedList.insert(abspath); // mark as processed
    }

    m_appLibIncludePathList.insert(abspath);

    std::map<std::string, std::set<std::string> >::iterator mit;
    std::set<std::string>::iterator sit;

    // try in AppLib help dirs
    for(mit=m_appLibHelpPaths.begin(); mit!=m_appLibHelpPaths.end(); ++mit)
    {
        string appLibPath((*mit).first);
        std::set<std::string>& HelpPathList = (*mit).second; 
        
        for(sit=HelpPathList.begin(); sit!=HelpPathList.end(); ++sit)
        {
            string appLibHelpPath(*sit);
            //fullLink = appLibHelpPath + "/" + helpLink;
        }
    }
}

void GpInterfaceImpl::InterfaceAddAppLibFileList(const std::string& fileName)
{
    m_appLibFileList.insert(fileName);

    if(InterfaceHasValidSTC() && m_enableGP && m_gui)
    {
        std::set<std::string>::iterator it = m_appLibFileListPreparsed.find(fileName);
        if(it == m_appLibFileListPreparsed.end()) // not parsed yet
        {
            m_appLibFileListPreparsed.insert(fileName);

            string fileNamePrep(fileName);
            wxCharBuffer text;
            int length = 0;
            GetTextFromFile(fileNamePrep, text, length);
            if(length)
            {
                m_sense->SetCurrentFile(text, length, fileNamePrep);
            }
        }
    }

    // Call m_sense->SetCurrentFile() for current file after this function
}

void GpInterfaceImpl::InterfaceRemoveAppLibIncludePathList(const std::string& path)
{
    if(path.empty())
    {
        m_appLibIncludePathList.clear();
    }
    m_appLibIncludePathList.erase( path );
}

void GpInterfaceImpl::InterfaceRemoveAppLibFileList(const std::string& fileName)
{
    if(fileName.empty())
    {
        m_appLibFileList.clear();
    }
    m_appLibFileList.erase( fileName );
}

void GpInterfaceImpl::InterfaceAddOpenedFileList(const std::string& fileName, wxStyledTextCtrl* fileEditor)
{
    m_openedFileList.insert(make_pair(fileName, fileEditor));
}

void GpInterfaceImpl::InterfaceRemoveOpenedFileList(const std::string& fileName)
{
    if(fileName.empty())
        m_openedFileList.clear();
    m_openedFileList.erase( fileName );
}

// Switching parent for gui elements
bool GpInterfaceImpl::InterfaceSwitchParent(const std::string& cCurrentFileName)
{
    bool retVal = SwitchGui();

    if(InterfaceHasValidSTC() && m_enableGP && m_gui)
    {
        string currentFileName(cCurrentFileName);
        MakeRealPath(currentFileName);
        
        if(currentFileName != m_currentFileName)
        {
            m_bridge->IdeUpdateFileList(currentFileName);// This will update the project list, and preparse it (callback as InterfaceAddAppLibFileList())

            // Remove all declarations end refresh entire previous file in DB
            if(!m_currentFileName.empty())
            {
                m_dbMan->RemoveDynamicDb(false, m_currentFileName);
                m_processedFiles.erase(m_currentFileName);
                
                wxCharBuffer text;
                int length = 0;
                GetFileTextRaw(m_currentFileName, text, length, "", true);
                m_sense->SetCurrentFile(text, length, m_currentFileName);
            }
//+             m_dbMan->RemoveDynamicDb(true);

            // Update DB and settings for new file
            wxCharBuffer text;
            int length = BridgeSTC()->GetTextLength();
            
            if( length )
            {
                text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol
            }
            else // Buffer not loaded yet, try to load from file
            {
                string fileName(currentFileName);
                GetTextFromFile(fileName, text, length);
            }
                
            if( length )
            {
                m_currentFileName = currentFileName;
                m_iCurPosFrom = 0;

                m_ctrlIsenseRefreshed = false;
                m_sense->SetCurrentFile(text, length, m_currentFileName);
                m_iCurPosFrom = length;
            }
        }
    }	
    else
    {
        m_currentFileName = cCurrentFileName;// Keep it to use if GP enabled
    }

    return retVal;
}

bool GpInterfaceImpl::InterfaceHasValidSTC(){
	return BridgeSTC() != NULL;
}

bool GpInterfaceImpl::InterfaceHandleKeyUpEvents( int keyCode, bool ctrl, bool alt, bool shift, bool& skipOthers )
{
    if(!m_enableGP || m_gui == NULL || !InterfaceHasValidSTC()){
        return false;
    }

	skipOthers = false;
	m_stopDelete = false;

	if(InterfaceISCmpModifier(alt,ctrl,shift))
	{
		m_ctrlIsenseRefreshed = false;
	}

	if(m_needToUpdateGui){
		InterfaceUpdateGuiData();
		m_needToUpdateGui = false;
	}

	if(m_argsWasShown){
		RequestArgsList(true);
		skipOthers = true;
		m_argsWasShown = false;
	}

	if(m_needToUpdateArgs){
		UpdateShownArgsList(m_refreshArgList);
		m_needToUpdateArgs = false;
		m_refreshArgList = false;
	}

	if(m_needToUpdateList){
		if(m_reqestList)
			RequestShowList();
		InterfaceRefreshList("", true);
		m_needToUpdateList = false;
		m_reqestList = false;
	}

	m_buttonDown = false;

	return skipOthers;
}

bool GpInterfaceImpl::InterfaceHandleKeyDownEvents( int keyCode, int keyRawCode, bool ctrl, bool alt, bool shift, bool& skipOthers ){
    if(InterfaceISCmpKey(keyCode))
    {
        if(InterfaceISCmpModifier(alt,ctrl,shift)) 
            int x = 0;
    }

	if(!m_enableGP || m_gui == NULL || !InterfaceHasValidSTC()){
		return false;
	}
	
	//if(shift == true) keyCombination.shift = true;  
	
	skipOthers = false;

	int pos = BridgeSTC()->GetCurrentPos();
	if(pos < m_iCurPosFrom)
		m_iCurPosFrom = pos;

	D_DISPLAY_1("KeyCode %d", keyCode, 2)
		if(keyCode > 0 && keyCode <= 255)
		{
			//+         D_DISPLAY("CHAR", 1)
		}
		else
		{
			//+         D_DISPLAY("NOT CHAR", 1)
		}

	if(InterfaceISCmpModifier(alt,ctrl,shift))
	{
		if( !m_ctrlIsenseRefreshed )
		{
			m_bridge->IdeUpdateFileList(m_currentFileName);// This will update the project list, and preparse it (callback as InterfaceAddAppLibFileList())
			wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol
			m_sense->SetCurrentFile(text, BridgeSTC()->GetTextLength(), m_currentFileName);
			m_ctrlIsenseRefreshed = true;
		}
	}

    bool cond1 = InterfaceISCmpKey(keyCode);
    bool cond2 = InterfaceISCmpModifier(alt,ctrl,shift);
	//if(InterfaceISCmpKey(keyCode) && InterfaceISCmpModifier(alt,ctrl,shift))
	if(cond1 && cond2)
	{
		skipOthers = true;

		if(m_buttonDown){
			m_needToUpdateList = true;
		}else{
			if(!RequestArgsList(true))
				RequestShowList();


			InterfaceRefreshList("",true);
		}

		if(shift)
		{
#ifdef ENABLE_UNIT_TEST
			GpIsenseUnitTest();
			GpDbManUnitTest();
#endif
		}
	}
	else
	{
	switch( keyCode ){
		case WXK_RETURN:
		case WXK_NUMPAD_ENTER:
			{
				if(alt){
					if(GuiIsArgsShown()){
						GuiHideArgs();
						m_argsWasShown = true;
					}
					if(m_argsWasShown){
						// Scintilla do not suppor new line on Alt+Enter, so we add it for Arg List.
						BridgeSTC()->NewLine();
						skipOthers = true;
					}
				}else{
					if(GuiIsListShown()){
						skipOthers = true;
						InterfaceAddSelectedText();
					}
					else if(GuiIsArgsShown()){
						skipOthers = true;
						InterfaceAddSelectedArg();
					}
				}
				break;
			}
		case WXK_TAB:{
			if(!alt && !ctrl){
					if(GuiIsListShown()){
						skipOthers = true;
						InterfaceAddSelectedText();
					}
			}
			break;
		}
		case WXK_SPACE:
			{
				if(GuiIsShown()){
					skipOthers = false;
					GuiHideList();
				}
				break;
			}
		case WXK_UP:
		case WXK_NUMPAD_UP:
			{
				if(GuiIsArgsShown()){
					if(!alt){
						GuiMoveSelection(MOVE_SELECTION_UP);
						skipOthers = true;
					}else{
						BridgeSTC()->LineUp();
						skipOthers = true;
						if(m_buttonDown){
							m_needToUpdateArgs = true;
							m_refreshArgList = true;
						}else{
							UpdateShownArgsList(true);
						}
					}
				}else if(GuiIsListShown()){
					GuiMoveSelection(MOVE_SELECTION_UP);
					skipOthers = true;
				}
				break;
			}
		case WXK_DOWN:
		case WXK_NUMPAD_DOWN:
			{
				if(GuiIsArgsShown()){
					if(!alt){
						GuiMoveSelection(MOVE_SELECTION_DOWN);
						skipOthers = true;
					}else{
						BridgeSTC()->LineDown();
						skipOthers = true;
						if(m_buttonDown){
							m_needToUpdateArgs = true;
							m_refreshArgList = true;
						}else{
							UpdateShownArgsList(true);
						}
					}
				}else if(GuiIsListShown()){
					GuiMoveSelection(MOVE_SELECTION_DOWN);
					skipOthers = true;
				}
				break;
			}
		case WXK_LEFT:
		case WXK_NUMPAD_LEFT:
		{
			if(GuiIsListShown() || GuiIsArgsShown()){
				BridgeCaretLeft();
				skipOthers = true;
			}

			if(m_buttonDown){
				m_needToUpdateGui = true;
			}else{
				InterfaceUpdateGuiData();
			}

			break;
		}
		case WXK_RIGHT:
		case WXK_NUMPAD_RIGHT:
		{
			if(GuiIsListShown() || GuiIsArgsShown()){
				BridgeCaretRight();
				skipOthers = true;
			}

			if(m_buttonDown){
				m_needToUpdateGui = true;
			}else{
				InterfaceUpdateGuiData();
			}

			break;
		}
		case WXK_PAGEUP:
		case WXK_NUMPAD_PAGEUP:
			{
				if(GuiIsShown()){
					GuiMoveSelection(MOVE_SELECTION_PUP);
					skipOthers = true;
				}
				break;
			}
		case WXK_PAGEDOWN:
		case WXK_NUMPAD_PAGEDOWN:
			{
				if(GuiIsShown()){
					GuiMoveSelection(MOVE_SELECTION_PDOWN);
					skipOthers = true;
				}
				break;
			}
		case WXK_HOME:
		case WXK_NUMPAD_HOME:
			{
				if(GuiIsShown()){
					GuiMoveSelection(MOVE_SELECTION_HOME);
					skipOthers = true;
				}
				break;
			}
		case WXK_END:
		case WXK_NUMPAD_END:
			{
				if(GuiIsShown()){
					GuiMoveSelection(MOVE_SELECTION_END);
					skipOthers = true;
				}
				break;
			}
		case WXK_ESCAPE:
			{
				if(GuiIsShown()){
					if(GuiIsListShown()){
						GuiHideList();
					}

					if(m_gui->IsEnumListShown()){
						m_gui->HideEnumList();
					}else if(GuiIsArgsShown()){
						GuiHideArgs();
					}
				}
				break;
			}
		case WXK_DELETE:
		case WXK_NUMPAD_DELETE:
			{
				if(GuiIsListShown() && m_buttonDown){
					int currPos = BridgeSTC()->GetCurrentPos();
					int endPos  = BridgeSTC()->WordEndPosition(currPos, true);
					if( endPos - currPos < 1 && !shift ){// shift deletes line till end, there is no need to check the word limit!
						m_stopDelete = true;
					}
				}else if(GuiIsArgsShown() && m_buttonDown){
					int pos = BridgeSTC()->GetCurrentPos();
					if(pos > 1){
						wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol
						char curr = text.operator [](pos);
						char next = ' ';
						if(pos > 2)
							next = text.operator [](pos + 1);

						if(	(next != ')' && curr == ')' && !shift) ||
							(next != ',' && curr == ',') && !shift){
							m_stopDelete = true;
						}
					}
				}

				if(GuiIsShown()){
					if(!m_stopDelete && !alt){
						BridgeDelete(ctrl, shift);
					}
					skipOthers = true;

					if(m_buttonDown){
						m_needToUpdateGui = true;
					}else{
						InterfaceUpdateGuiData();
					}
				}
				break;
			}
		case WXK_BACK:
			{
				if(GuiIsListShown() && m_buttonDown){
					int currPos = BridgeSTC()->GetCurrentPos();
					if( currPos - m_showStartPos < 1 ){
						m_stopDelete = true;
					}
				}else if(GuiIsArgsShown() && m_buttonDown){
					int pos = BridgeSTC()->GetCurrentPos();
					if(pos > 1){
						wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol
						char curr = text.operator [](pos - 1);
						char last = ' ';
						if(pos > 2)
							last = text.operator [](pos - 2);

						if(	(last != '(' && curr == '(' && !shift) ||
							(last != ',' && curr == ',' && !shift)){
							m_stopDelete = true;
						}
					}
				}

				if(GuiIsShown()){
					if(!m_stopDelete && !alt){
						BridgeDeleteBack(ctrl, shift);
					}
					skipOthers = true;

					if(m_buttonDown){
						m_needToUpdateGui = true;
					}else{
						InterfaceUpdateGuiData();
					}
				}

				break;
			}
		case WXK_CONTROL:   //SPR156340 gp popup windows should hide when click  CTRL, Alt, F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12
		case WXK_ALT:
		case WXK_F1:
		case WXK_F2:
		case WXK_F3:
		case WXK_F4:
		case WXK_F5:
		case WXK_F6:
		case WXK_F7:
		case WXK_F8:
		case WXK_F9:
		case WXK_F10:
		case WXK_F11:
		case WXK_F12:
			{
                InterfaceHideAllPopups();
				break;
			}
		default:
			{
				if(!ctrl && !alt){
					if( (keyRawCode == '.' || keyRawCode == '>') && !m_enableCSpaceOnly){
						// Handling . and > character
						if(GuiIsListShown())
							GuiHideList();
                        BridgeAddCharacter(keyRawCode);
                        skipOthers = true;
                        if(m_buttonDown){
                            m_needToUpdateList = true;
                            m_reqestList = true;
                        }else{
                            RequestShowList();
                            InterfaceRefreshList("",true);
                        }
					}else if(keyRawCode == ':' && !GuiIsListShown() && !m_enableCSpaceOnly){
						// Handling : character
						BridgeAddCharacter(keyRawCode);
						skipOthers = true;
						if(m_buttonDown){
							m_needToUpdateList = true;
							m_reqestList = true;
						}else{
							RequestShowList();
							InterfaceRefreshList("",true);
						}
					}else if(keyRawCode == '(' && !m_enableCSpaceOnly){
						// Handling ( character
						if(GuiIsListShown())
							GuiHideList();
						BridgeAddCharacter(keyRawCode);
						skipOthers = true;
						RequestArgsList(true);
						if(m_buttonDown){
							m_needToUpdateList = true;
						}else{
							InterfaceRefreshList("",true);
						}
					}else if(keyRawCode == ')'){
						// Handling ) character
						BridgeAddCharacter(keyRawCode);
						skipOthers = true;
						if(GuiIsArgsShown())
							GuiHideArgs();
						if(m_buttonDown){
							m_needToUpdateList = true;
						}else{
							InterfaceRefreshList("",true);
						}
					}else if(keyRawCode == ','){
						// Handling , character
						BridgeAddCharacter(keyRawCode);
						skipOthers = true;
						if(m_buttonDown){
							if(GuiIsArgsShown() && !m_enableCSpaceOnly){
								m_refreshArgList = true;
								m_needToUpdateArgs = true;
							}
							m_needToUpdateList = true;
						}else{
							if(GuiIsArgsShown() && !m_enableCSpaceOnly)
								UpdateShownArgsList(true);
							InterfaceRefreshList("",true);
						}
					}else if(keyRawCode >= 32 && keyRawCode <= 127 && (GuiIsListShown() || GuiIsEnumShown()))
					{
						// Handling alphanumeric and some special characters
						if(isalpha(keyRawCode))
						{
							// Handling alphabetic characters
							BridgeAddCharacter(keyRawCode);
							skipOthers = true;
							if(m_buttonDown){
								m_needToUpdateList = true;
							}else{
								InterfaceRefreshList("",true);
							}
						}else if(keyRawCode >= 48 && keyRawCode <= 57){
							// Handling digit characters
							BridgeAddCharacter(keyRawCode);
							skipOthers = true;
							if(m_buttonDown){
								m_needToUpdateList = true;
							}else{
								InterfaceRefreshList("",true);
							}
						}else if(keyRawCode == '~'){
							// Handling ~ character
							BridgeAddCharacter(keyRawCode);
							skipOthers = true;
							if(m_buttonDown){
								m_needToUpdateList = true;
							}else{
								InterfaceRefreshList("",true);
							}
						}else if(shift && keyRawCode == '_'){
							// Handling _ character
							BridgeAddCharacter(keyRawCode);
							skipOthers = true;
							if(m_buttonDown){
								m_needToUpdateList = true;
							}else{
								InterfaceRefreshList("",true);
							}
						}else{
							// Hiding widgets
							GuiHideList();
						}
					}
				}
				break;
			}
	}
	}

	// Used To indicate autorepeate!
	if( keyCode != WXK_CONTROL && keyCode != WXK_ALT )
		m_buttonDown = true;

	return skipOthers;
}

bool GpInterfaceImpl::InterfaceHandleMouseEvents( bool leftDown, bool rightDown, bool middleDown, int wheelRotation, bool& skipOthers ){
	if(!m_enableGP || m_gui == NULL){
		return false;
	}

	if(GuiIsShown() & (leftDown || rightDown || middleDown)){
		m_gui->HideList();
		m_gui->HideArgs();
	}else if(GuiIsListShown()){
		m_gui->ScrollList(wheelRotation);
	}

	skipOthers = GuiIsShown();
	return skipOthers;
}

bool GpInterfaceImpl::InterfaceHandleFocusEvents( bool setFocus ){
	if(!m_enableGP || m_gui == NULL){
		return false;
	}

	if(!setFocus){
		//GuiHideList();
		//GuiHideArgs();
	}
	return false;
}

void GpInterfaceImpl::InterfaceRefreshList(std::string word, bool selectWord){
	if(!InterfaceHasValidSTC()){
		return;
	}

	if(GuiIsListShown()){
		int currPos = BridgeSTC()->GetCurrentPos();
		if( currPos - m_showStartPos < 0 ){
			GuiHideList();
		}else{
			m_showEndPos = BridgeSTC()->WordEndPosition(currPos, true);
			wxString word2 = BridgeWordUnderCursor(0, selectWord);

			if(GuiIsListShown()){
				if(GuiUpdateSelectionList())
					m_gui->RefreshList(std::string(word2 + word));
				else
					GuiHideList();
			}else if(GuiIsEnumShown()){
				m_gui->RefreshEnumList(std::string(word2 + word));
			}
		}
	}else if(GuiIsEnumShown()){
		int currPos = BridgeSTC()->GetCurrentPos();
		if( currPos - m_showStartPos < 0 ){
			GuiHideEnum();
		}else{
			m_showEndPos = BridgeSTC()->WordEndPosition(currPos, true);
			wxString word2 = BridgeWordUnderCursor(0, selectWord);
			m_gui->RefreshEnumList(std::string(word2 + word));
		}
	}
}

void GpInterfaceImpl::FilterOutSet(const std::string& filter, const std::set<GPListElem> &input, std::set<GPListElem> &output)
{
    if(filter.empty())
    {
        output = input;
        return;
    }

    string filterUp( filter );
    std::transform(filterUp.begin(), filterUp.end(), filterUp.begin(), ::toupper);

    std::set<GPListElem>::const_iterator it;

    for(it=input.begin(); it!=input.end(); ++it )
    {
        string elemUp( it->elemName );
        std::transform(elemUp.begin(), elemUp.end(), elemUp.begin(), ::toupper);

        if( 0 == elemUp.compare(0, filterUp.size(), filterUp.c_str()) )
            output.insert(*it);
    }
}

void GpInterfaceImpl::InterfaceAddSelectedText(){
	if(!InterfaceHasValidSTC()){
		return;
	}

	int pos = BridgeSTC()->GetCurrentPos();
	wxString selTxt = m_gui->GetSelectedText();

	if (selTxt != "")
	{
		int start = BridgeSTC()->WordStartPosition(pos, true);
		int end = BridgeSTC()->WordEndPosition(pos, true);

		BridgeSTC()->SetSelection(start,end);
		BridgeSTC()->ReplaceSelection(selTxt);
	}
	GuiHideList();
}

void GpInterfaceImpl::InterfaceAddSelectedArg(){
	InterfaceAddText(m_gui->GetSelectedEnum());
}

void GpInterfaceImpl::InterfaceAddText(wxString selTxt){
	if(!InterfaceHasValidSTC()){
		return;
	}

    int pos = BridgeSTC()->GetCurrentPos();

    if (selTxt != "")
    {
        int start = BridgeSTC()->WordStartPosition(pos, true);
        int end = BridgeSTC()->WordEndPosition(pos, true);

        BridgeSTC()->SetSelection(start,end);
        BridgeSTC()->ReplaceSelection(selTxt);
    }
    GuiHideList();
}

GPPoint GpInterfaceImpl::InterfaceClientToScreen(const GPPoint point){
	if(!InterfaceHasValidSTC()){
		return GPPoint(0,0);
	}

	wxPoint pnt(point.x,point.y);
	pnt = BridgeSTC()->ClientToScreen(pnt);
	return GPPoint(pnt.x,pnt.y);
}

GPPoint GpInterfaceImpl::InterfaceScreenToClient(const GPPoint point){
	if(!InterfaceHasValidSTC()){
		return GPPoint(0,0);
	}

	wxPoint pnt(point.x,point.y);
	pnt = BridgeSTC()->ScreenToClient(pnt);
	return GPPoint(pnt.x,pnt.y);
}

int GpInterfaceImpl::InterfaceGetStcLineHeight(){
	if(!InterfaceHasValidSTC()){
		return 0;
	}

	return BridgeSTC()->TextHeight(BridgeSTC()->GetCurrentLine()) + 2;
}

void GpInterfaceImpl::InterfaceEnableCSpaceOnly(bool enable){
	m_enableCSpaceOnly = enable;
}

void GpInterfaceImpl::InterfaceEnableListToolTip(bool enable){
	if(m_gui != NULL){
		m_gui->SetEnabledListTips(enable);
	}
}

bool GpInterfaceImpl::InterfaceUpdateGuiData(){
	bool skipOthers = false;
	if(GuiIsListShown()){
		skipOthers = true;
		int pos = BridgeSTC()->GetCurrentPos();
		if(pos > m_showEndPos || pos < m_showStartPos){
			GuiHideList();
		}else{
			InterfaceRefreshList("",true);
		}
	}
	else if(GuiIsArgsShown()){
		skipOthers = true;
		if(m_buttonDown){
			if(m_needToUpdateArgs){
				m_refreshArgList = true;
			}
			m_needToUpdateArgs = true;
			m_refreshArgList = true;
		}else{
			UpdateShownArgsList(true);
		}
	}

	return skipOthers;
}

void GpInterfaceImpl::InterfaceSetKeyCombination(bool alt, bool ctrl, bool shift, int key)
{
	keyCombination.alt   = alt;	
	keyCombination.ctrl  = ctrl;
	keyCombination.shift = shift;
	keyCombination.key   = key;
}

std::string GpInterfaceImpl::InterfaceGetKeyCombination()
{
	std::string ret = "";
	if(m_bridge != NULL)
	{
		ret = m_bridge->GetKeyCombination();
	}
	return ret;
}

bool GpInterfaceImpl::InterfaceISCmpModifier(bool alt, bool ctrl, bool shift)
{
	return  keyCombination.alt   == alt &&
			keyCombination.ctrl  == ctrl &&
			keyCombination.shift == shift;
}

bool GpInterfaceImpl::InterfaceISCmpKey(int key)
{
	return keyCombination.key == key;
}

void GpInterfaceImpl::SetEnabled(bool enabled){
	if(enabled != m_enableGP){
		m_enableGP = enabled;

		if(!m_enableGP && m_gui != NULL){
			m_gui->Reparent(NULL);
			delete m_gui;
			m_gui = NULL;
		}else if(m_enableGP){
			string currentFileName(m_currentFileName);
			m_currentFileName = "";// for force update
			InterfaceSwitchParent(currentFileName);
		}
	}
}

void GpInterfaceImpl::SetEnableIncludeFilesParsing(bool isEnabled) {
	m_enableIncludeFilesParsing = isEnabled;
}

void GpInterfaceImpl::SetOpenFileFactory(std::unique_ptr<GpOpenFileFactory> fileFactory)
{
    m_dbMan->SetOpenFileFactory(std::move(fileFactory));
}

// Gui functions
bool GpInterfaceImpl::GuiUpdateSelectionList()
{
    if(!InterfaceHasValidSTC() || !m_enableGP || m_gui == NULL){
        return false;
    }

    wxString word = BridgeWordUnderCursor(0, false);
    if(word.empty())
    {
        m_gui->SetSelectionList(m_selectionList);
        return true;
    }

    std::set<GPListElem> lst;
    FilterOutSet(word.c_str(), m_selectionList, lst );

    if(lst.empty())
    {
        if(!m_prevSelEmpty){
            m_gui->SetSelectionList(m_selectionList);
        }

        m_prevSelEmpty = true;
    }
    else if(lst.size() == 1 && m_autocomplete)
    {
        m_prevSelEmpty = false;;
        if(word == lst.begin()->elemName)
        {
            m_gui->SetSelectionList(m_selectionList);
        }
        else
        {
            int currPos = BridgeSTC()->GetCurrentPos();
            int start = BridgeSTC()->WordStartPosition(currPos, true);
            int end = BridgeSTC()->WordEndPosition(currPos, true);

            BridgeSTC()->SetSelection(start,end);
            BridgeSTC()->ReplaceSelection(lst.begin()->elemName);

            return false;
        }
    }
    else{
        m_prevSelEmpty = false;;
        m_gui->SetSelectionList(lst);
    }

	return true;
}

void GpInterfaceImpl::GuiMoveSelection(const GPGuiListDirections &dir){
    if(!m_enableGP || m_gui == NULL){
		return;
	}

	switch (dir){
		case MOVE_SELECTION_DOWN:
			m_gui->MoveSelectionDown();
			break;
		case MOVE_SELECTION_UP:
			m_gui->MoveSelectionUp();
			break;
		case MOVE_SELECTION_PUP:
			m_gui->MoveSelectionPUp();
			break;
		case MOVE_SELECTION_PDOWN:
			m_gui->MoveSelectionPDown();
			break;
		case MOVE_SELECTION_HOME:
			m_gui->MoveSelectionHome();
			break;
		case MOVE_SELECTION_END:
			m_gui->MoveSelectionEnd();
			break;
		default:
			break;
	}
}

bool GpInterfaceImpl::GuiIsShown(){
	return GuiIsListShown() || GuiIsArgsShown();
}

bool GpInterfaceImpl::GuiIsListShown(){
	if(!m_enableGP || m_gui == NULL){
		return false;
	}

	return m_gui->IsListShown();
}

void GpInterfaceImpl::RequestEnumSelectionList(const std::string& requestParam, std::set<std::string>& selLst)
{
    bool bIsPtr;
    char strTypeName[64];
    m_sense->GetTypeDetails(requestParam, strTypeName, bIsPtr);

    string strType;
    m_dbMan->GetNameType(strTypeName, "", strType);
    std::set<GPListElem> selLstElem;
    m_dbMan->GetTypeSelectionList(strTypeName, "", selLstElem, true);

    for(std::set<GPListElem>::iterator it = selLstElem.begin();
                                       it != selLstElem.end();
                                       ++it){
        selLst.insert(it->elemName);
    }
}

void GpInterfaceImpl::RequestShowList()
{
	if(!InterfaceHasValidSTC()){
		return;
	}

#ifdef LOG_REQUEST_INFO
	clock_t start = 0, gtext = 0, parser = 0, dbman = 0, end = 0;
	start = clockG();
#endif // LOG_REQUEST_INFO

	wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol
	int CurPosFrom = m_iCurPosFrom;
	int CurPosTo = BridgeSTC()->GetCurrentPos();
	CurPosTo = BridgeSTC()->WordStartPosition(CurPosTo, true);
	CurPosStatus iCurrentPositionStatus;
	bool bIsPtr = false;
	std::string strScope;
	string strRequestName;
	std::string strDeclName;
	std::string strVarName;
    char chPosLevel = 0;
	int iDefFindPos = -1;
	bool bFoundInDB = false;

    bool globalScope = false;
	CurPosTo--;
    char last = CurPosTo>=0 ? text.operator [](CurPosTo) : ' ';
    if(!isalnum(last) && last!=':' && last!='.' && last!='>')
    {
        globalScope = true;
    }
    else
    {
	    if(last == ':' || last == '>')
        {
            CurPosTo--;
            last = CurPosTo>=0 ? text.operator [](CurPosTo) : ' ';
        }

        if(!(last == '.' || last == '-' || last == ':') )
            return;

        if(last == ':')
        {
            last = CurPosTo>0 ? text.operator [](CurPosTo-1) : ' ';
            if(!isalnum(last) && last!=':' && last!='.' && last!='>')
                globalScope = true;
        }
    }

#ifdef LOG_REQUEST_INFO
	    gtext = clockG();
#endif // LOG_REQUEST_INFO

    if(!m_ctrlIsenseRefreshed)
    {
        m_bridge->IdeUpdateFileList(m_currentFileName);// This will update the project list, and preparse it (callback as InterfaceAddAppLibFileList())
        m_sense->SetCurrentFile(text, BridgeSTC()->GetTextLength(), m_currentFileName);
    }

 	if(m_sense->ParserGetInfo(  text, 
				last, 
				BridgeSTC()->GetTextLength(), 
				BridgeSTC()->GetCurrentPos(),
				iCurrentPositionStatus,
				bIsPtr,
				strScope,
				strRequestName,
				strDeclName,
				strVarName,
                chPosLevel,
				iDefFindPos,
				bFoundInDB
				)
                || (globalScope && iCurrentPositionStatus == CURPOS_ACTIVE)
 	  )
	{
#ifdef LOG_REQUEST_INFO
	    parser = clockG();
#endif // LOG_REQUEST_INFO

		if( globalScope && strRequestName.empty() )
            strRequestName = "::";

		string strType;
		m_dbMan->GetNameType(strRequestName, "", strType, chPosLevel);

        m_selectionList.clear();
        m_dbMan->GetTypeSelectionList(strType, strScope, m_selectionList, false, m_currentFileName, CurPosFrom);

#ifdef LOG_REQUEST_INFO
		dbman = clockG();
#endif // LOG_REQUEST_INFO

		if( !m_selectionList.empty() )
		{
			if( GuiUpdateSelectionList() )
			    GuiShowList();
		}
	}
    m_iCurPosFrom = CurPosTo;

#ifdef LOG_REQUEST_INFO
	end = clockG();

	if(parser == 0 && dbman == 0)
	    parser = dbman = end;// Parser 'if' skipped
#ifdef _WINDOWS
	double diffmsText   = ((gtext - start)*1000)/CLOCKS_PER_SEC;
	double diffmsParser = ((parser - gtext)*1000)/CLOCKS_PER_SEC;
	double diffmsDbman  = ((dbman - parser)*1000)/CLOCKS_PER_SEC;
	double diffmsGui    = ((end - dbman)*1000)/CLOCKS_PER_SEC;
	double diffmsTotal  = ((end - start)*1000)/CLOCKS_PER_SEC;
#else
	double diffmsText   = (gtext - start);
	double diffmsParser = (parser - gtext);
	double diffmsDbman  = (dbman - parser);
	double diffmsGui    = (end - dbman);
	double diffmsTotal  = (end - start);
#endif

	ofstream logFile( "./DEBUG_RequestInfo.log", ios::out|ios::trunc );
	
	logFile << "VarName = "  << strVarName << endl;
	logFile << "DeclName = " << strDeclName << (bIsPtr ? "    (PTR)": "    (REF)") << endl;
	if(iDefFindPos >= 0)
		logFile << "Pos = " << iDefFindPos << ", Row = " << BridgeSTC()->LineFromPosition(iDefFindPos)+1 << ", Col = " << BridgeSTC()->GetColumn(iDefFindPos)+1 << endl;
	else
		logFile << "Pos = " << iDefFindPos << "    NOT FOUND" << endl;
	
	logFile << endl;
	
	logFile << "RequestName = " << strRequestName << endl;
	
	logFile << endl;
	
	logFile << "Timing: --------------------------------------" << endl;
	logFile << "Text = " << diffmsText << "ms" << endl;
	logFile << "Parser = " << diffmsParser << "ms" << endl;
	logFile << "DbManager = " << diffmsDbman << "ms" << endl;
	logFile << "GUI = " << diffmsGui << "ms" << endl;
	logFile << endl;
	logFile << "Total = " << diffmsTotal << "ms" << endl;

	logFile << endl;

	logFile << "Debug: --------------------------------------" << endl;
	logFile << "Start Pos = " << CurPosFrom << ", Row = " << BridgeSTC()->LineFromPosition(CurPosFrom)+1 << ", Col = " << BridgeSTC()->GetColumn(CurPosFrom)+1 << endl;
	logFile << "Stop Pos = " << CurPosTo << ", Row = " << BridgeSTC()->LineFromPosition(CurPosTo)+1 << ", Col = " << BridgeSTC()->GetColumn(CurPosTo)+1 << endl;
#endif // LOG_REQUEST_INFO
}

void GpInterfaceImpl::GuiShowList(){
	if(!InterfaceHasValidSTC() || !m_enableGP || m_gui == NULL){
		return;
	}

	int pos = BridgeSTC()->GetCurrentPos();
	int startPos = BridgeSTC()->WordStartPosition(pos, true);
	int endPos = BridgeSTC()->WordEndPosition(pos, true);

	m_showStartPos = startPos;
	m_showEndPos = endPos;

	m_gui->ShowList();
}

void GpInterfaceImpl::GuiHideList(){
	if(m_gui == NULL){
		return;
	}

	m_gui->HideList();

	if(InterfaceHasValidSTC()){
		int pos = BridgeSTC()->GetCurrentPos();
		BridgeSTC()->SetSelection(pos,pos);
	}
}

bool GpInterfaceImpl::GuiIsArgsShown(){
	if(!m_enableGP || m_gui == NULL){
		return false;
	}

	return m_gui->IsArgsShown();
}

bool GpInterfaceImpl::GuiIsEnumShown(){
	if(!m_enableGP || m_gui == NULL){
		return false;
	}

	return m_gui->IsEnumListShown();
}

void GpInterfaceImpl::GuiShowArgs(){
	if(m_gui == NULL){
		return;
	}

	m_gui->ShowArgs();
}

void GpInterfaceImpl::GuiHideArgs(){
	m_argsWasShown = false;
	if(m_gui == NULL){
		return;
	}

	m_gui->HideArgs();
	m_gui->HideEnumList();
}

void GpInterfaceImpl::GuiHideEnum(){
	if(m_gui == NULL){
		return;
	}

	m_gui->HideEnumList();
}

void GpInterfaceImpl::InterfaceHideAllPopups(){
    if(GuiIsShown())
    {
        if(GuiIsListShown())
        {
            GuiHideList();
        }

        if(m_gui->IsEnumListShown())
        {
            m_gui->HideEnumList();
        }

        if(GuiIsArgsShown())
        {
            GuiHideArgs();
        }
    }
}

//Bridge function
GPPoint GpInterfaceImpl::BridgeCursorPoint(){
	if(!InterfaceHasValidSTC()){
		return GPPoint(0,0);
	}

	wxPoint pnt = BridgeSTC()->PointFromPosition(BridgeSTC()->GetCurrentPos());
	return GPPoint(pnt.x,pnt.y);
}
GPPoint GpInterfaceImpl::BridgeWordStartPoint(){
	if(!InterfaceHasValidSTC()){
		return GPPoint(0,0);
	}

	wxPoint pnt = BridgeSTC()->PointFromPosition(BridgeSTC()->WordStartPosition(BridgeSTC()->GetCurrentPos(), true));
	return GPPoint(pnt.x,pnt.y);
}
GPPoint GpInterfaceImpl::BridgeWordEndPoint(){
	if(!InterfaceHasValidSTC()){
		return GPPoint(0,0);
	}

	wxPoint pnt = BridgeSTC()->PointFromPosition(BridgeSTC()->WordEndPosition(BridgeSTC()->GetCurrentPos(), true));
	return GPPoint(pnt.x,pnt.y);
}
GPPoint GpInterfaceImpl::BridgeArgsStartPoint(){
	if(!InterfaceHasValidSTC()){
		return GPPoint(0,0);
	}

	wxPoint pnt = BridgeSTC()->PointFromPosition(m_posStartParams);
	return GPPoint(pnt.x,pnt.y);
}
GPPoint GpInterfaceImpl::BridgeArgsEndPoint(){
	if(!InterfaceHasValidSTC()){
		return GPPoint(0,0);
	}

	wxPoint pnt = BridgeSTC()->PointFromPosition(m_posStopParams);
	return GPPoint(pnt.x,pnt.y);
}
GPPoint GpInterfaceImpl::BridgeEnumStartPoint(){
	if(!InterfaceHasValidSTC()){
		return GPPoint(0,0);
	}

	wxPoint pnt = BridgeSTC()->PointFromPosition(m_posCurrParam);
	return GPPoint(pnt.x,pnt.y);
}
void GpInterfaceImpl::BridgeSetFocusOnParent(){
	if(!InterfaceHasValidSTC()){
		return;
	}

	BridgeSTC()->SetFocus();
}
std::string GpInterfaceImpl::BridgeWordUnderCursor(int offset, bool /*selectWord*/){
	if(!InterfaceHasValidSTC()){
		return "";
	}

	// TODO: BUG: Looks like this will not return word start from ~, i.e. "~UTL_VI"
	int pos = BridgeSTC()->GetCurrentPos();
	int start = BridgeSTC()->WordStartPosition(pos, true);
	int end = BridgeSTC()->WordEndPosition(pos, true);

	if(end + offset > start){
		end += offset;
	}else{
		end = start;
	}

	if(start > end){
		int swp = end;
		end = start;
		start = swp;
	}
	
	std::string word = "";
	if(start != end) {
		//if(pos < (start + (end - start)/2)){
			//BridgeSTC()->SetSelection(end, start);
		//}else{
			//BridgeSTC()->SetSelection(start, end);
		//}
		word = std::string(BridgeSTC()->GetTextRange(start, end));
		//if(!selectWord)
			//BridgeSTC()->SetSelection(pos, pos);
	}

	return word;
}

void GpInterfaceImpl::BridgeAddCharacter(char ch){
	if(!InterfaceHasValidSTC()){
		return;
	}

	//if( BridgeSTC()->GetSelectionEnd() != BridgeSTC()->GetSelectionStart()  ){
		//BridgeSTC()->ReplaceSelection("");
		//InterfaceRefreshList();
	//}
	BridgeSTC()->AddText(ch);
	BridgeSTC()->EnsureCaretVisible();
}

wxStyledTextCtrl * GpInterfaceImpl::BridgeSTC(){
	return m_bridge->GetSTC();
}

void GpInterfaceImpl::BridgeDelete(bool ctrl, bool shift){
	if(!InterfaceHasValidSTC()){
		return;
	}

	if(!ctrl){
		if( BridgeSTC()->GetSelectionEnd() == BridgeSTC()->GetSelectionStart()  ){
			BridgeSTC()->CharRight();
		}
		BridgeSTC()->DeleteBack();
	}else if(!shift){
		BridgeSTC()->DelWordRight();
	}else{
		BridgeSTC()->DelLineRight();
	}
}

void GpInterfaceImpl::BridgeDeleteBack(bool ctrl, bool shift){
	if(!InterfaceHasValidSTC()){
		return;
	}

	if(!ctrl){
		BridgeSTC()->DeleteBack();
	}else if(!shift){
		BridgeSTC()->DelWordLeft();
	}else{
		BridgeSTC()->DelLineLeft();
	}
}

bool GpInterfaceImpl::BridgeSingleRedo(){
	if(!InterfaceHasValidSTC()){
		return false;
	}

	if(!BridgeSTC()->CanRedo())
		return false;

	BridgeSTC()->Redo();
	return true;
}

bool GpInterfaceImpl::BridgeSingleUndo(){
	if(!InterfaceHasValidSTC()){
		return false;
	}

	if(!BridgeSTC()->CanUndo())
		return false;

	BridgeSTC()->Undo();
	return true;
}

void GpInterfaceImpl::BridgeCaretLeft(bool ctrl, bool shift){
	if(!InterfaceHasValidSTC()){
		return;
	}

	if( BridgeSTC()->GetSelectionEnd() == BridgeSTC()->GetSelectionStart()  ){
		//if(!ctrl && !shift){
			BridgeSTC()->CharLeft();
		//}else if(!shift){
		//}else{
			//!!!
		//}
	}else{
		int pos = BridgeSTC()->GetCurrentPos();
		int startPos = BridgeSTC()->WordStartPosition(pos, true);
		int endPos = BridgeSTC()->WordEndPosition(pos, true);
		if(pos == startPos || pos == endPos){
			BridgeSTC()->SetSelection(pos,pos);
		}else{
			if(pos < 1)
				pos = 1;

			BridgeSTC()->SetSelection(pos-1,pos-1);
		}
	}
}

void GpInterfaceImpl::BridgeCaretRight(bool ctrl, bool shift){
	if(!InterfaceHasValidSTC()){
		return;
	}

	if( BridgeSTC()->GetSelectionEnd() == BridgeSTC()->GetSelectionStart()  ){
		BridgeSTC()->CharRight();
	}else{
		int pos = BridgeSTC()->GetCurrentPos();
		int startPos = BridgeSTC()->WordStartPosition(pos, true);
		int endPos = BridgeSTC()->WordEndPosition(pos, true);
		if(pos == startPos || pos == endPos){
			BridgeSTC()->SetSelection(pos,pos);
		}else{
			BridgeSTC()->SetSelection(pos+1,pos+1);
		}
	}
}

bool GpInterfaceImpl::GetFileTextRaw(std::string& fileName, wxCharBuffer& fileText, int& size, const std::string& includedFromFile, bool isRootFile)
{
    if(fileName.empty())
        return false;
    
    if (!m_enableIncludeFilesParsing && !isRootFile)
    		return false;
    
    string staticName;
    m_dbMan->GetFileInDbLoadPath(fileName, staticName);
//+     GetFileInUserDbLoadPath(fileName, staticName);
    MakeRealPath(staticName);

    bool bCheckUserStatic = false;
    if( GetTextFromEditor(fileName, fileText, size) )
    {
        if(fileName == staticName)
            return false;// file from Unison static DB
        else
            bCheckUserStatic = true;
    }

    if( GetTextFromFile(fileName, fileText, size, includedFromFile) )
    {
        if(fileName == staticName)
            return false;// file from Unison static DB
        else
            bCheckUserStatic = true;
    }
    
    if(bCheckUserStatic)
    {
        if( !IsInUserStaticDB(fileName) )
            return true;
    }

    return false;
}

bool GpInterfaceImpl::IsInUserStaticDB(std::string& fileName)
{
    bool bFound = true; 
    std::set<std::string>::iterator it = m_appLibStaticFileList.find(fileName);
    if(it == m_appLibStaticFileList.end())
        bFound = false; //not found

#if 0    
//+ //ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//+ string homedir = getenv("HOME");
//+ string dpath = homedir + "/dbg";
//+ FILE* out=fopen(dpath.c_str(), "a");
//+ fprintf(out, " ??????????????????????????????????????????????????\n");
//+ fprintf(out, "     is in user static DB?  fileName     = %s\n", (const char *)fileName.c_str());
//+ fprintf(out, "               %s\n", bFound ? "YES" : "NO");
//+ 
//+ fprintf(out, "\n\n");
//+ 
//+ std::set<std::string>::iterator sit;
//+ for(sit=m_appLibStaticFileList.begin(); sit!=m_appLibStaticFileList.end(); ++sit)
//+ {
//+     string appLibStaticFile(*sit);
//+     //fullLink = appLibHelpPath + "/" + helpLink;
//+     fprintf(out, "              appLibStaticFile     = %s\n", (const char *)appLibStaticFile.c_str());
//+ }
//+ 
//+ fprintf(out, "??????????????????????????????????????????????????\n");
//+ fclose(out);
//+ //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif    

    return bFound;
}

bool GpInterfaceImpl::GetTextFromEditor(std::string& fileName, wxCharBuffer& fileText, int& size)
{
    if(fileName.empty())
        return false;

    string openedFileName(fileName);
    std::map<std::string, wxStyledTextCtrl*>::iterator itFile = m_openedFileList.end();

    if(fileName[0] == '/' || fileName[1] == ':')
    {
        // Try full path
        itFile = m_openedFileList.find( fileName );
    }
    else
    {
        // Try to use name only
        std::map<std::string, wxStyledTextCtrl*>::iterator it;
        for(it=m_openedFileList.begin(); it!=m_openedFileList.end(); ++it)
        {
            string fileNameOnly(it->first);
            size_t idxs = fileNameOnly.find_last_of( "/\\" );
            if( idxs != string::npos )
            {
                fileNameOnly = fileNameOnly.substr(idxs+1);
                if(fileNameOnly == fileName)
                {
                    itFile = it;
                    openedFileName = it->first;
                    break;
                }
            }
        }
    }

    if( itFile == m_openedFileList.end() )
    {
        return false;
    }

    wxStyledTextCtrl* fileEditor = itFile->second;
    fileText = fileEditor->GetTextRangeRaw(0, fileEditor->GetTextLength());// GetTextRaw() omits last symbol
    size = fileEditor->GetTextLength();

    fileName = openedFileName;
    MakeRealPath(fileName);

    return true;
}

bool GpInterfaceImpl::GetTextFromFile(std::string& fileName, wxCharBuffer& fileText, int& size, const std::string& includedFromFile)
{
    if(fileName.empty())
        return false;

    string openedFileName(fileName);
    std::ifstream reqFile;

    if(fileName[0] == '/' || fileName[1] == ':')
    {
        // Try full path
        reqFile.open( fileName.c_str(), ios::in|ios::binary );
    }
    else
    {
        // Try in the current file dir
        string dirname;
        size_t idxs = includedFromFile.find_last_of( "/\\" );
        if( idxs != string::npos )
        {
            dirname = includedFromFile.substr(0, idxs+1);
        }
        openedFileName = dirname + fileName;
        reqFile.open( openedFileName.c_str(), ios::in|ios::binary );

        // Try in AppLib files
        std::set<std::string>::iterator it;
        for(it=m_appLibFileList.begin(); it!=m_appLibFileList.end(); ++it)
        {
            string fileNameOnly(*it);
            size_t idxs = fileNameOnly.find_last_of( "/\\" );
            if( idxs != string::npos )
            {
                fileNameOnly = fileNameOnly.substr(idxs+1);
                if(fileNameOnly == fileName)
                {
                    openedFileName = *it;
                    reqFile.open( openedFileName.c_str(), ios::in|ios::binary );
                    break;
                }
            }
        }

        // Try in IncludePath files
        if( !reqFile.is_open() )
        {
            std::set<std::string>::iterator it;
            for(it=m_appLibIncludePathList.begin(); it!=m_appLibIncludePathList.end(); ++it)
            {
                string appLibPath(*it);
                openedFileName = appLibPath + "/" + fileName;
                reqFile.open( openedFileName.c_str(), ios::in|ios::binary );
                if( reqFile.is_open() )
                    break;
            }
        }
    }


    if( !reqFile.is_open() )
    {
        return false;
    }

    std::stringstream buffer;
    buffer << reqFile.rdbuf();
    size = buffer.str().length();
    fileText = buffer.str().c_str();

    reqFile.close();

    fileName = openedFileName;
    MakeRealPath(fileName);

    return true;
}

bool GpInterfaceImpl::SwitchGui(){
	bool retVal = false;
	
	//Reparent gui elements
	if(m_gui == NULL && BridgeSTC() != NULL && m_enableGP){
		// We don't need GUI until first view created!
		m_gui = new GpGuiImpl(BridgeSTC(),this);
		assert (m_gui != NULL);
		retVal = true;
	}else if(m_gui != NULL && BridgeSTC() != NULL){
		retVal = m_gui->Reparent(BridgeSTC());
	}else if(m_gui != NULL){// if( BridgeSTC() == NULL)
		// It is safe to delete m_gui in this place. In some cases stc might be = 0, so we don't
		// need m_gui anymore, especially because some of m_gui elements are destroyed when stc destroys
		delete m_gui;
		m_gui = NULL;
	}

	return retVal;
}

bool GpInterfaceImpl::RequestArgsList(bool showDlg, int pos)
{
	if(!InterfaceHasValidSTC()){
		return false;
	}

#ifdef LOG_REQUEST_INFO
	clock_t start = 0, gtext = 0, parser = 0, dbman = 0, end = 0;
	start = clockG();
#endif // LOG_REQUEST_INFO

	wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol
	int CurPosFrom = m_iCurPosFrom;
	int CurPosTo = pos;
	if(CurPosTo == -1){
		//CurPosTo = BridgeSTC()->GetCurrentPos() - 1;
	    CurPosTo = BridgeSTC()->GetCurrentPos();
	}

#ifdef LOG_REQUEST_INFO
	    gtext = clockG();
#endif // LOG_REQUEST_INFO

    std::string strGlobalScope;
    std::string strScope; 
    std::string strFunc;
    int iFuncOverloadNum;
    int iFuncParamsStartPos;
    int iFuncParamsStopPos;
    int iParamNum;
    int iParamStartPos; 
    int iParamStopPos;

    if(!m_ctrlIsenseRefreshed)
    {
        m_bridge->IdeUpdateFileList(m_currentFileName);// This will update the project list, and preparse it (callback as InterfaceAddAppLibFileList())
        m_sense->SetCurrentFile(text, BridgeSTC()->GetTextLength(), m_currentFileName);
    }

    m_iCurPosFrom = CurPosTo;
    if(m_sense->IsParamInfoRequest( text, 
                                    CurPosTo, 
                                    BridgeSTC()->GetTextLength(), 
                                    strGlobalScope,
                                    strScope, 
                                    strFunc, 
                                    iFuncOverloadNum, 
                                    iFuncParamsStartPos, 
                                    iFuncParamsStopPos, 
                                    iParamNum, 
                                    iParamStartPos, 
                                    iParamStopPos))
	{
#ifdef LOG_REQUEST_INFO
	    parser = clockG();
#endif // LOG_REQUEST_INFO

        m_posStartParams =	 iFuncParamsStartPos;
        m_posStopParams =	 iFuncParamsStopPos;
        m_posCurrParam = iParamStartPos;

        string strType = strScope;
        m_dbMan->GetNameType(strScope, "", strType);

        list<FuncDesc> funcLst;
        m_dbMan->GetTypeFunctionList(strType, strGlobalScope, strFunc, funcLst, m_currentFileName, CurPosTo );

#ifdef LOG_REQUEST_INFO
		dbman = clockG();
#endif // LOG_REQUEST_INFO

		if( !funcLst.empty() )
		{
            if (showDlg)
            {
                m_gui->SetArgList(funcLst, strFunc);
            }

            if (iFuncOverloadNum >= 0)
            {
                if (m_gui->GetCurrentListIndex() != iFuncOverloadNum)
                    m_gui->SetCurrentListIndex(iFuncOverloadNum);
            }
            else
            {
                list<FuncDesc>::iterator it = funcLst.begin();
                advance(it, m_gui->GetCurrentListIndex());
                if (iParamNum >= (int) it->params.size())
                {
                    iFuncOverloadNum = 0;
                    for (it = funcLst.begin(); it != funcLst.end(); ++it)
                    {
                        if (iParamNum < (int) it->params.size())
                            break;
                        iFuncOverloadNum++;
                    }
                    if (iFuncOverloadNum < (int) funcLst.size())
                        m_gui->SetCurrentListIndex(iFuncOverloadNum);
                }
            }

            if (m_gui->GetCurrentArgIndex() != iParamNum)
            {
                m_gui->SetCurrentArgIndex(iParamNum);
            }

            m_showStartPos = iParamStartPos;
            m_showEndPos = iParamStopPos;

            if (showDlg)
            {
                GuiShowArgs();
            }
		}
        else
            return false;
	}
    else
        return false;


#ifdef LOG_REQUEST_INFO
	end = clockG();

	if(parser == 0 && dbman == 0)
	    parser = dbman = end;// Parser 'if' skipped
#ifdef _WINDOWS
	double diffmsText   = ((gtext - start)*1000)/CLOCKS_PER_SEC;
	double diffmsParser = ((parser - gtext)*1000)/CLOCKS_PER_SEC;
	double diffmsDbman  = ((dbman - parser)*1000)/CLOCKS_PER_SEC;
	double diffmsGui    = ((end - dbman)*1000)/CLOCKS_PER_SEC;
	double diffmsTotal  = ((end - start)*1000)/CLOCKS_PER_SEC;
#else
	double diffmsText   = (gtext - start);
	double diffmsParser = (parser - gtext);
	double diffmsDbman  = (dbman - parser);
	double diffmsGui    = (end - dbman);
	double diffmsTotal  = (end - start);
#endif

	ofstream logFile( "./DEBUG_RequestInfo.log", ios::out|ios::trunc );
	
	logFile << "strScope = "  << strScope << endl;
	logFile << "strFunc = "  << strFunc << endl;
	logFile << "iFuncOverloadNum = "  << iFuncOverloadNum << endl;
	logFile << "iFuncParamsStartPos = "  << iFuncParamsStartPos << endl;
	logFile << "iFuncParamsStopPos = "  << iFuncParamsStopPos << endl;
	logFile << "iParamNum = "  << iParamNum << endl;
	logFile << "iParamStartPos = "  << iParamStartPos << endl;
	logFile << "iParamStopPos = "  << iParamStopPos << endl;
	
	logFile << endl;
	
	logFile << "Timing: --------------------------------------" << endl;
	logFile << "Text = " << diffmsText << "ms" << endl;
	logFile << "Parser = " << diffmsParser << "ms" << endl;
	logFile << "DbManager = " << diffmsDbman << "ms" << endl;
	logFile << "GUI = " << diffmsGui << "ms" << endl;
	logFile << endl;
	logFile << "Total = " << diffmsTotal << "ms" << endl;

	logFile << endl;

	logFile << "Debug: --------------------------------------" << endl;
	logFile << "Start Pos = " << CurPosFrom << ", Row = " << BridgeSTC()->LineFromPosition(CurPosFrom)+1 << ", Col = " << BridgeSTC()->GetColumn(CurPosFrom)+1 << endl;
	logFile << "Stop Pos = " << CurPosTo << ", Row = " << BridgeSTC()->LineFromPosition(CurPosTo)+1 << ", Col = " << BridgeSTC()->GetColumn(CurPosTo)+1 << endl;
#endif // LOG_REQUEST_INFO

	return true;
}

void GpInterfaceImpl::UpdateShownArgsList(bool force)
{
	if(!GuiIsArgsShown() || !InterfaceHasValidSTC()){
		return;
	}

    wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol
    int pos = BridgeSTC()->GetCurrentPos();

    if(pos < 1)
        return;

    char last = text.operator [](pos - 1);
    char next = text.operator [](pos);

    if(last == '(' || last == ',' || last == ')' || 
       next == '(' || next == ',' || next == ')' || force)
    {
        if(!RequestArgsList(false, pos))
            GuiHideArgs();
    }
}

bool GpInterfaceImpl::InterfaceHandleHotspotMove(int pos, int iHotspotType )
{
    if(!m_enableGP || m_gui == NULL || !InterfaceHasValidSTC())
        return false;

    //int start = BridgeSTC()->WordStartPosition(pos, true);
    //int end = BridgeSTC()->WordEndPosition(pos, true);

    //if(start != end)
    //{
        wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol		

        return m_sense->IsHotspotValid(text, pos, BridgeSTC()->GetTextLength(), iHotspotType); // 0 = PREPROCESSOR 
	//}

    //return false;
}

bool GpInterfaceImpl::InterfaceHandleNavigation(GpBridge::NAVIGATION_TYPE navigType, int pos, std::string& fileNameGoTo, int& lineNumGoTo, int& posGoTo, std::string &objectName)
{
    //ostringstream strm1;
    //strm1 << "Pos: " << pos <<  ", NAVIG: " << navigType << endl;
    //wxMessageBox(strm1.str());

    if(!m_enableGP || m_gui == NULL || !InterfaceHasValidSTC())
        return false;


    //if(navigType != GpBridge::NAVIG_HOTSPOT)
    //	pos = BridgeSTC()->GetCurrentPos();
    int start = BridgeSTC()->WordStartPosition(pos, true);
    int end = BridgeSTC()->WordEndPosition(pos, true);


    if(start != end)
    {
        string strName; 
		string strNameScope;
        string strCurrentScope;  
        char chPosLevel = 0;
        int iPos = 0;
        wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol

        m_bridge->IdeUpdateFileList(m_currentFileName);// This will update the project list, and preparse it (callback as InterfaceAddAppLibFileList())
        m_sense->SetCurrentFile(text, BridgeSTC()->GetTextLength(), m_currentFileName);

        HotspotClickOperation oper = m_sense->HotspotClick( text, 
                                                            pos, 
                                                            BridgeSTC()->GetTextLength(), 
                                                            strName, 
															strNameScope, 
                                                            strCurrentScope, 
														    chPosLevel,
                                                            iPos,
															objectName );

        //ostringstream strm2;
        //strm2 << "Name: " << strName <<  ", Scope: " << strNameScope << ", OPER: " << oper << ", Pos: " << iPos <<  endl;
        //wxMessageBox(strm2.str());
        
        if((oper == HSOP_OPEN_FILE_LOCAL || oper == HSOP_OPEN_FILE_SYS)
            && (navigType == GpBridge::NAVIG_HOTSPOT || navigType == GpBridge::NAVIG_OPEN_FILE))
        {
            fileNameGoTo = strName;
            lineNumGoTo = -1;
            posGoTo = -1;

            if(strName.empty())
                return false;

            // Try in the current file dir
            string dirname;
            size_t idxs = m_currentFileName.find_last_of( "/\\" );
            if( idxs != string::npos )
            {
                dirname = m_currentFileName.substr(0, idxs+1);
            }
            fileNameGoTo = dirname + strName;
            if(wxFileName::FileExists(fileNameGoTo))
                return true;

            // Try in AppLib files
            std::set<std::string>::iterator it;
            for(it=m_appLibFileList.begin(); it!=m_appLibFileList.end(); ++it)
            {
                string fileNameOnly(*it);
                size_t idxs = fileNameOnly.find_last_of( "/\\" );
                if( idxs != string::npos )
                {
                    fileNameOnly = fileNameOnly.substr(idxs+1);
                    if(fileNameOnly == strName)
                    {
                        fileNameGoTo = *it;
                        break;
                    }
                }
            } 
            if(wxFileName::FileExists(fileNameGoTo))
                return true;

            // Try in AppLib include path
            //std::set<std::string>::iterator it;
            for(it=m_appLibIncludePathList.begin(); it!=m_appLibIncludePathList.end(); ++it)
            {
                string appLibPath(*it);
                string fileName = appLibPath + "/" + strName;
                if(wxFileName::FileExists(fileName))
                {
                    fileNameGoTo = fileName;
                    return true;
                }
            }

            // Try in the current dir
            fileNameGoTo = strName;
            if(wxFileName::FileExists(fileNameGoTo))
                return true;

            // Try in GCC include list
            fileNameGoTo.erase();
            m_dbMan->GetFileInDbLoadPath(strName, fileNameGoTo);
            if(!fileNameGoTo.empty())
                return true;
        }
        else if(oper == HSOP_GOTO_DECLARATION 
            && (navigType == GpBridge::NAVIG_HOTSPOT || navigType == GpBridge::NAVIG_GOTO_DECLARATION))
        {
            fileNameGoTo = m_currentFileName;
            lineNumGoTo = BridgeSTC()->LineFromPosition(iPos) + 1;
            posGoTo = iPos;

            if(lineNumGoTo >= 0)
                return true;
        }
        else if(oper == HSOP_UNDEFINED && 
               (    navigType == GpBridge::NAVIG_HOTSPOT || 
                    navigType == GpBridge::NAVIG_GOTO_DECLARATION || 
                    navigType == GpBridge::NAVIG_GOTO_DEFINITION) ||
                    navigType == GpBridge::NAVIG_OPEN_HELP
               )
        {
            lineNumGoTo = -1;
            posGoTo = -1;

            std::string fileNameDecl;
            int lineNumDecl = -1;
            int posDecl = -1;
            std::string fileNameDef;
            int lineNumDef = -1;
            int posDef = -1;
            std::string helpLink;
            std::string toolTip;
            bool inStaticDb = false;

            string strNameScopeFull;
            if(!strNameScope.empty())
                m_dbMan->GetNameType(strNameScope, "", strNameScopeFull);
            else
                m_dbMan->GetNameType(strCurrentScope, "", strNameScopeFull);            
			
            m_dbMan->GetNameInfo(   strName, 
                                    strNameScopeFull, 
                                    m_currentFileName,
                                    end+1,// object is valid after end+1
                                    chPosLevel,
                                    fileNameDecl,
                                    lineNumDecl,
                                    posDecl,
                                    fileNameDef, 
                                    lineNumDef,
                                    posDef,
                                    helpLink,
                                    toolTip,
                                    inStaticDb,
									keyCombination.shift);

            //ostringstream strm3;
            //strm3 << "DECL: " << fileNameDecl <<  " +" << posDecl << endl;
            //strm3 << "DEF: " << fileNameDef << " +" << posDef << endl;
            //wxMessageBox(strm3.str());

            if(navigType == GpBridge::NAVIG_GOTO_DECLARATION || navigType == GpBridge::NAVIG_HOTSPOT)
            {
                fileNameGoTo = fileNameDecl;
                lineNumGoTo = lineNumDecl;
                posGoTo = posDecl;
            }

            if(navigType == GpBridge::NAVIG_GOTO_DEFINITION)
            {
                fileNameGoTo = fileNameDef;
                lineNumGoTo = lineNumDef;
                posGoTo = posDef;
            }

            if(navigType == GpBridge::NAVIG_HOTSPOT && !fileNameDef.empty() && (fileNameDecl == m_currentFileName || fileNameDecl.empty()))
            {
                int lineNumCurrent = BridgeSTC()->LineFromPosition(pos) + 1;
                int lineNumDeclFromPos = BridgeSTC()->LineFromPosition(posDecl) + 1;
                if((lineNumDecl == -1 && posDecl == -1) || lineNumCurrent == lineNumDecl || lineNumCurrent == lineNumDeclFromPos) // Click position is declaration
                {
                    fileNameGoTo = fileNameDef;
                    lineNumGoTo = lineNumDef;
                    posGoTo = posDef;
                }
            }

			if( inStaticDb)
            {
                if(!helpLink.empty())
                {
                    RunHelpViewer(helpLink);
					keyCombination.shift = false;
                    if(navigType == GpBridge::NAVIG_OPEN_HELP)
                        return true;
                }

                return false;
            }
                
            if(navigType != GpBridge::NAVIG_OPEN_HELP)
            {
                if(wxFileName::FileExists(fileNameGoTo))
                    return true;
             }
        }
    }

    return false;
}

void GpInterfaceImpl::InterfaceShowToolTip(int pos){

    if(!m_enableGP || m_gui == NULL || !InterfaceHasValidSTC()){
        return;
    }

    string tip;

    string strName; 
    string strNameScope;
    string strCurrentScope; 
    char chPosLevel = 0;
    int iPos = 0;
    string objectName; 
    wxCharBuffer text = BridgeSTC()->GetTextRangeRaw(0, BridgeSTC()->GetTextLength());// GetTextRaw() omits last symbol

    m_bridge->IdeUpdateFileList(m_currentFileName);// This will update the project list, and preparse it (callback as InterfaceAddAppLibFileList())
    m_sense->SetCurrentFile(text, BridgeSTC()->GetTextLength(), m_currentFileName);

    HotspotClickOperation oper = m_sense->HotspotClick( text, 
            pos, 
            BridgeSTC()->GetTextLength(), 
            strName, 
            strNameScope, 
            strCurrentScope, 
            chPosLevel,
            iPos,
            objectName );

    if(oper == HSOP_OPEN_FILE_LOCAL || oper == HSOP_OPEN_FILE_SYS)
    {
        if(!strName.empty())
        {
            string fileName = strName;

            // Try in the current file dir
            if(tip.empty())
            {
                string dirname;
                size_t idxs = m_currentFileName.find_last_of( "/\\" );
                if( idxs != string::npos )
                {
                    dirname = m_currentFileName.substr(0, idxs+1);
                }
                fileName = dirname + strName;
                if(wxFileName::FileExists(fileName))
                {
                    tip = fileName;
                }
            }

            // Try in AppLib files
            fileName = strName;
            if(tip.empty())
            {
                std::set<std::string>::iterator it;
                for(it=m_appLibFileList.begin(); it!=m_appLibFileList.end(); ++it)
                {
                    string fileNameOnly(*it);
                    size_t idxs = fileNameOnly.find_last_of( "/\\" );
                    if( idxs != string::npos )
                    {
                        fileNameOnly = fileNameOnly.substr(idxs+1);
                        if(fileNameOnly == strName)
                        {
                            fileName = *it;
                            break;
                        }
                    }
                } 
                if(wxFileName::FileExists(fileName))
                {
                    tip = fileName;
                }
            }

            // Try in AppLib include path
            fileName = strName;
            if(tip.empty())
            {
                std::set<std::string>::iterator it;
                for(it=m_appLibIncludePathList.begin(); it!=m_appLibIncludePathList.end(); ++it)
                {
                    string appLibPath(*it);
                    fileName = appLibPath + "/" + strName;
                    if(wxFileName::FileExists(fileName))
                    {
                        tip = fileName;
                        break;
                    }
                }
            }

            // Try in the current dir
            fileName = strName;
            if(tip.empty())
            {
                if(wxFileName::FileExists(fileName))
                {
                    tip = fileName;
                }
            }
           
            // Try in GCC include list
            fileName = strName;
            m_dbMan->GetFileInDbLoadPath(fileName, tip);
            MakeRealPath(tip);
        }
    }
    else if(oper == HSOP_GOTO_DECLARATION)
    {
        // TODO Later get tooltip from parser
        if(iPos >= 0)
        {
            string strText(text);
            size_t endPos = strText.find_first_of(";,()=/\n", iPos);
            if(endPos != string::npos)
            {
                tip = strText.substr(iPos, endPos-iPos);    
            }
        }
    }
    else if(oper == HSOP_UNDEFINED)
    {
        std::string fileNameDecl;
        int lineNumDecl = -1;
        int posDecl = -1;
        std::string fileNameDef;
        int lineNumDef = -1;
        int posDef = -1;
        std::string helpLink;
        std::string toolTip;
        bool inStaticDb = false;
		bool shift = false;
        int end = BridgeSTC()->WordEndPosition(pos, true);

        string strNameScopeFull;
        if(!strNameScope.empty())
            m_dbMan->GetNameType(strNameScope, "", strNameScopeFull);
        else
            m_dbMan->GetNameType(strCurrentScope, "", strNameScopeFull);            


        m_dbMan->GetNameInfo(   strName, 
                                strNameScopeFull, 
                                m_currentFileName,
                                end+1,// object is valid after end+1
                                chPosLevel,
                                fileNameDecl,
                                lineNumDecl,
                                posDecl,
                                fileNameDef, 
                                lineNumDef,
                                posDef,
                                helpLink,
                                toolTip,
                                inStaticDb,
								shift);

        tip = toolTip;
    }

    wxPoint pnt = BridgeSTC()->PointFromPosition(pos) + wxSize(0, - InterfaceGetStcLineHeight()); // Shift one line up
    pnt = BridgeSTC()->ClientToScreen(pnt);

    m_gui->HideToolTip();
    m_gui->ShowToolTip(BridgeSTC(), tip, GPPoint(pnt.x, pnt.y));
}

void GpInterfaceImpl::InterfaceHideToolTip(){
	if(!m_enableGP || m_gui == NULL || !InterfaceHasValidSTC()){
		return;
	}

	m_gui->HideToolTip();
}

bool GpInterfaceImpl::RunHelpViewer(const std::string& helpLink)
{
#if 0    
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
string homedir = getenv("HOME");
string dpath = homedir + "/dbg";
FILE* out=fopen(dpath.c_str(), "a");
fprintf(out, "RunHelpViewer <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
fprintf(out, "      helpLink     = %s\n", (const char *)helpLink.c_str());
fprintf(out, "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif

    if(!m_enableGP || m_gui == NULL || !InterfaceHasValidSTC()){
        return false;
    }

    string fullLink;
    bool found = true;

    // Try in Unison help dir
    char *targetName = getenv("TARGET_NAME");
    if (targetName)
    {
        fullLink = "/opt/ltx/releases/";
        fullLink += targetName;
        fullLink += "/common/unison_doc/UnisonAPI/html/";
        fullLink += helpLink;
    }

    if( !isLinkValid(fullLink) ) // If not valid, try in AppLib help dirs
    {
        found = false;
        std::map<std::string, std::set<std::string> >::iterator mit;
        std::set<std::string>::iterator sit;
        
         // try in AppLib help dirs
        for(mit=m_appLibHelpPaths.begin(); mit!=m_appLibHelpPaths.end(); ++mit)
        {
            string appLibPath((*mit).first);
            std::set<std::string>::iterator it = m_appLibIncludePathList.find(appLibPath);
            if(it == m_appLibIncludePathList.end())
                continue;
                
            std::set<std::string>& HelpPathList = (*mit).second; 
            
            for(sit=HelpPathList.begin(); sit!=HelpPathList.end(); ++sit)
            {
                string appLibHelpPath(*sit);
                fullLink = appLibHelpPath + "/" + helpLink;
                if( isLinkValid(fullLink) )
                {
                    found = true;
                    break;
                }
            }
            if(found)
                break;
        }
        
        if( !found )// try in AppLib include dirs
        {
            std::set<std::string>::iterator it;
            for(it=m_appLibIncludePathList.begin(); it!=m_appLibIncludePathList.end(); ++it)
            {
                string appLibPath(*it);
                fullLink = appLibPath + "/" + helpLink;
                if( isLinkValid(fullLink) )
                {
                    found = true;
                    break;
                }
            }
        }
    }

    if( !found )
        return false;

    return RunHelpViewerFirefox(fullLink);
    //return RunHelpViewerWxWidget(fullLink);
}

bool GpInterfaceImpl::isLinkValid(const std::string& helpLink)
{
    string fileNameOnly(helpLink);

    size_t idx = helpLink.find( "#" );
    if( idx != string::npos )
    {
        fileNameOnly = helpLink.substr(0, idx);
    }

    return wxFileName::FileExists(fileNameOnly);
}

bool GpInterfaceImpl::RunHelpViewerFirefox(const std::string& helpLink)
{
    if(helpLink.empty())
        return false;

    string cmd("firefox -new-tab ");
    cmd += "file://";
    cmd += helpLink;
    cmd += " &";
    system(cmd.c_str());

    return true;
}


void GpInterfaceImpl::InterfaceAddStaticUserLibFile(const std::string& strFilePathName)
{
    
    if(strFilePathName.empty())
        return;
    
//DEBUG---------------------------------------------------------------
#ifdef DEBUG_USER_STATIC_FILES
std::set<std::string>::iterator it = m_appLibStaticFileList.find(strFilePathName);
if(it == m_appLibStaticFileList.end())
{
    std::string co;
    ofstream out("DEBUG_UserStaticFiles.txt", ios::app); 
    if(!out) { 
        cout << "Cannot open file.\n"; 
    }
    else
    {
        out << strFilePathName << endl; 

        out.close();
    }
}
#endif
//---------------------------------------------------------------

    m_appLibStaticFileList.insert(strFilePathName);
}

void GpInterfaceImpl::MakeRealPath(std::string& path)
{
#ifndef _WINDOWS
           char* res = realpath(path.c_str(), NULL);
           if(res)
           {
               path = res;
               free(res);
           }
#endif
}

bool GpInterfaceImpl::GetFileModified(const std::string &fileName)
{
    bool modified = false;

    // Look in opened file list first!
    std::map<std::string, wxStyledTextCtrl*>::iterator it;
    for(it = m_openedFileList.begin(); it != m_openedFileList.end(); ++it)
    {
        string fileNameOnly(it->first);
        size_t idxs = fileNameOnly.find_last_of( "/\\" );
        if( idxs != string::npos )
        {
            fileNameOnly = fileNameOnly.substr(idxs+1);
            if(fileNameOnly == fileName)
            {
                // This is not working! Probably wxSTC state is modified in IdeFrame...
                //wxStyledTextCtrl* fileEditor = it->second;
                //if(fileEditor)
                //{
                    //modified = fileEditor->GetModify();
                //}
                modified = true;
                break;
            }
        }
    }

    if(!modified)
    {
        // File is not modified or it is not opened!
        std::map<std::string, time_t>::iterator fileIt= m_processedFiles.find(fileName);
        time_t modifyDate;
        struct stat attrib;
        if(stat(fileName.c_str(), &attrib) == 0)
        {
            modifyDate = attrib.st_mtime;
            if(fileIt == m_processedFiles.end())
            {
                // Add new file to the list and modify it
                m_processedFiles[fileName] = modifyDate;
                modified = true;
            }
            else
            {
                // File name found in processed list, check modification dates!
                modified = (difftime(modifyDate, m_processedFiles[fileName]) != 0);
                if(modified)
                {
                    m_processedFiles[fileName] = modifyDate;
                }
            }
        }
        else
        {
            // Can not get file stat, i.e. file path can not be resolved
            modified = false;
        }
    }

    return modified;
}


