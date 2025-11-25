////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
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
// Main-window menu-bar and pop-up menus and menu actions (see menu.cxx for
// descriptions of functions and data presented here).
//

#ifndef _menu_hxx_
#define _menu_hxx_

#include "patTool.hxx"

class PatToolApp;



class PTMenus {

    public:
        PTMenus(){}

        virtual ~PTMenus(){}

        virtual PatternEditor * GetPatternEditor() = 0;
// Please consider the following methods private, they are used by X callbacks
        void dimMenuItems(Widget menuPane);
};

class TopMenus : public PTMenus {

    // top level menus

    Widget m_fileMenuPane;
    Widget m_editMenuPane;
    Widget m_searchMenuPane;
    Widget m_setupMenuPane;
    Widget m_optionsMenuPane;
    Widget m_showStatusItem; //86643
    Widget m_moveVertItem;
    Widget m_overstrikeItem;
    Widget m_vecOverstrikeItem;
    Widget m_constrainItem;
    Widget m_inlineHdrItem;

public:
    TopMenus ();  // 86643  - hey! heres an idea... a constructor and destructor. VG
    virtual ~TopMenus();

    PatternEditor * GetPatternEditor();

    // Creates the menu bar of the main pattern tool window
    void CreateMenuBarMenus(const Widget menuBar);
    void ClearConstrainToHeader();
    void CheckMenuDimming();

    // Externally set motion-direction and constrain to header toggles
    void SetVerticalMotionToggle(int state);
};


class BGMenus : public PTMenus {
    PatternEditor *_patternEditor; // who the instance belongs to

    // bg menus, will be dependent upon which editor is used

    Widget m_maintainAsciiItem;

public:
    BGMenus (PatternEditor *patternEditor);  // 86643  - hey! heres an idea... a constructor and destructor. VG
    virtual ~BGMenus(){}

    // Create the window background menus for the pattern tool display widget
    Widget CreateHeaderBGMenu(Widget parent);
    Widget CreateMSDIVectorBGMenu(Widget parent);
     PatternEditor * GetPatternEditor() { return _patternEditor;}
};

#endif
