/////////////////////////////////////////////////////////////////////////////
// Name:        cgemGUIApp.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   (C)2005 
// Licence:     wxWindows
// Generated with wxWinWizard by KoanSoftware.com
/////////////////////////////////////////////////////////////////////////////

#ifndef cgemGUIApp_H
#define cgemGUIApp_H

// Define a new application type, each program should derive a class from wxApp
class cgemGUIApp : public wxApp
{
public:
    cgemGUIApp();
    virtual ~cgemGUIApp();

    // override base class virtuals
    // ----------------------------

    // this one is called on application startup and is a good place for the app
    // initialization (doing it here and not in the ctor allows to have an error
    // return: if OnInit() returns false, the application terminates)
    virtual bool OnInit();
};

//DECLARE_APP(cgemGUIApp)

#endif // cgemGUIApp_H


