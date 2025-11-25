////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1999 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Dialog and routines for search/replace  (see search.cxx for descriptions of
// functions and data presented here).
//

#ifndef _search_hxx_
#define _search_hxx_


class PatternEditor;

const int N_MSDI_FIELD_MENU_ENTRIES = 8;  // 7; to match N_PAT_FIELD_MENU_ENTRIES

class ReplaceDialog {

protected:
    PatternEditor *m_parentWindow;
    Widget m_shell;
    Widget m_form;
    Widget m_fieldOptMenu;
    Widget m_findText;
    Widget m_replaceText;
    Widget m_caseSenseToggle;
    Widget m_regexToggle;
    Widget m_verticalToggle;
    Widget m_findBtn;
    Widget m_replaceBtn;
    Widget m_findInSelBtn;
    Widget m_rInSelBtn;
    DialogContext m_dialogs;

    virtual Widget initFieldMenu(Widget fieldMenu, int pat_arch_type) = 0;
    virtual int getSearchField() = 0;

    int getDialogData(char **findString, char **replaceString,
	    int *searchField, int *caseSense, int *regex, int *vertical);
    int findInPattern(const char *findString, int searchField, int startVector,
	    int startField, int startPos, int endVector, int endField,
	    int endPos, int leftCol, int rightCol, int caseSense, int regex,
	    int vertical, int *vector, int *field, int *pos, int *nChars);
    int findLiteralInPattern(const char *findString, int searchField,
	    int startVector, int startField, int startPos, int endVector,
	    int endField, int endPos, int leftCol, int rightCol, int caseSense,
	    int *vector, int *field, int *pos, int *nChars);
    int findRegexInPattern(const char *findString, int searchField,
	    int startVector, int startField, int startPos, int endVector,
	    int endField, int endPos, int leftCol, int rightCol, int caseSense,
	    int *vector, int *field, int *pos, int *nChars);
    int findLiteralVerticallyInPattern(const char *findString, int startVector,
	    int startPos, int endVector, int endPos, int leftCol, int rightCol,
	    int caseSense, int *vector, int *pos, int *nChars);
    int findRegexVerticallyInPattern(const char *findString, int startVector,
	    int startPos, int endVector, int endPos, int leftCol, int rightCol,
	    int caseSense, int *vector, int *pos, int *nChars);
      
public:
    ReplaceDialog();
    virtual ~ReplaceDialog() {}
    void Show(PatternEditor *parentWindow, int forReplace);
    void CheckButtonDimming();
    void Cancel();
    
// The following methods are for the benefit of X callbacks from widgets
// belonging to the ReplaceDialog object.  Please treat them as private
    void findBtn();
    void replaceBtn();
    void rAllBtn();
    void findInSelBtn();
    void rInSelBtn();
};


class MSDIReplaceDialog : public ReplaceDialog
{
    Widget m_fieldItems[N_MSDI_FIELD_MENU_ENTRIES];

    virtual Widget initFieldMenu(Widget fieldMenu, int pat_arch_type);
    virtual int getSearchField();

    public:
        MSDIReplaceDialog();
        ~MSDIReplaceDialog() {}
};
#endif
