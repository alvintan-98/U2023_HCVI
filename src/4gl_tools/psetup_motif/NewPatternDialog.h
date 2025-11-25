////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <Xm/Xm.h>
#include <string>

class EVO_PatSetup;
class ev_object_finder;
class Expr;

class EditorSheet;

class NewPatternDialog
{
private:
    EVO_PatSetup *patSetupObj;
    Widget mainWidget;
    ev_object_finder *patternFinder;
    Widget pinFinderDlog;
    Expr *pinFinderExpr;
    ev_object_finder *aliasMapFinder;

    Widget newPatTxtWidget;
    Widget tmpPatButWidget;
    Widget tmpPatTxtWidget;
    Widget patTypeComboWidget;
    Widget pinListButWidget;
    Widget pinListTxtWidget;
    Widget defAMapButWidget;
    Widget defAMapTxtWidget;
    Widget digTypeLabel; // for enable/disable
    Widget digTypeComboWidget;

    void ShowPatternFinder();
    void ShowPinFinder();
    void ShowAliasMapFinder();

    void SetNewPatternName(const char *str);
    void SetTemplatePatternName(const char *str);
    void SetPatternType(const char *str);
    void SetPinList(const char *str);
    void SetDefAliasMap(const char *str);
    void SetDigitalType(const char *str);

    bool IsFirstPattern();
    void Initialize();
    void UpdateWidgetsStates();
    void UpdatePatternType(); // sbadalya 151747 01-28-2014

    static void InvokePatternFinderCb(Widget, XtPointer, XtPointer);
    static void PatternFinderDlgCb(Widget w, XtPointer, XtPointer);
    static void PatternFinderMapCb(Widget w, XtPointer, XtPointer);
    static void InvokePinFinderCb(Widget, XtPointer, XtPointer);
    static void PinFinderDlgCb(Widget w, XtPointer, XtPointer);
    static void InvokeAliasMapFinderCb(Widget, XtPointer, XtPointer);
    static void AliasMapFinderDlgCb(Widget w, XtPointer, XtPointer);
    static void ValueChangedCb(Widget, XtPointer, XtPointer);

public:
    NewPatternDialog(Widget mainWindow, EditorSheet *sheet, XtCallbackProc okCallback);
    virtual ~NewPatternDialog();

    void Show(EVO_PatSetup *psetup);
    void Hide();
    void Disable(Boolean enable);

    std::string GetNewPatternName();
    std::string GetTemplatePatternName();
    std::string GetPatternType();
    std::string GetPinList();
    std::string GetDefAliasMap();
    std::string GetDigitalType();
};

