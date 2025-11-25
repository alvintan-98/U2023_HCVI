////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include "tool_frames.hxx"
#include <TIPattern.hxx>

#include "NewPatternDialog.h"

//===========================================================================
// fast help implementation callbacks
//===========================================================================
void FillComboBoxItems( Widget combobox, const std::vector<std::string>& strArray )
{
    if (combobox)
    {
        // Delete All Items
        XtVaSetValues(combobox, XmNitems, NULL, XmNitemCount, 0, XmNvisibleItemCount, strArray.size(), NULL);
        XmComboBoxUpdate(combobox);

        XmString item;
        for (int num = 0; num < strArray.size(); num++)
        {
            item = XmStringCreate((char *)strArray[num].c_str(), XmSTRING_DEFAULT_CHARSET);
            XmComboBoxAddItem(combobox, item, num + 1, True);
            XmStringFree(item);
        }
    }
}

void SelectComboBoxItem( Widget combobox, const int pos )
{
    if (combobox)
    {
        Widget List = XtNameToWidget(combobox, "*List");
        if (List)
        {
            // The position of the first item in the list is 1, so pos + 1
            XmListSelectPos(List, pos + 1, True);
        }
    }
}

// Enable/Disable widget
// if changeBackground is true change background color too (for text widgets)
void EnableWidget( Widget wid, bool enable, bool changeBackground = false )
{
    if (wid)
    {
        XtSetSensitive(wid, enable);

        if(changeBackground)
        {
            XtVaSetValues(wid, XmNbackground, gcm->get_color( enable ? GCM_WHITE : GCM_CELL_READONLY), NULL);
        }
    }
}

// Enable/Disable combobox widget
void EnableComboBox( Widget combobox, bool enable )
{
    if (combobox)
    {
        XtSetSensitive(combobox, enable);

        Widget txt = XtNameToWidget(combobox, "*Text");
        if (txt)
        {
            EnableWidget(txt, enable, true);
        }
    }
}

void TextSetString(Widget wid, const char *str)
{
    if (wid)
    {
        XmTextSetString(wid, (char *) (str ? str : ""));
        XmTextSetCursorPosition(wid, XmTextGetLastPosition(wid));
    }
}

std::string TextGetString(Widget wid)
{
    std::string retString;

    if (wid)
    {
        char *txt = XmTextGetString(wid);
        if(txt)
        {
            retString = txt;
            XtFree(txt);
        }
    }

    return retString;
}

void ComboSelectItem(Widget combobox, const char *str)
{
    if (combobox && str && *str)
    {
        XmString item = XmStringCreate((char *) str, XmSTRING_DEFAULT_CHARSET);
        XmComboBoxSelectItem(combobox, item);
        XmStringFree(item);
    }
}

std::string ComboGetSelectedItem(Widget combobox)
{
    std::string retString;

    if (combobox)
    {
        Widget List = XtNameToWidget(combobox, "*List");
        if (List)
        {
            XmStringTable items = NULL;
            int itemCount = 0;
            XtVaGetValues(List, XmNselectedItemCount, &itemCount, XmNselectedItems, &items,NULL);
            char *selectedText = NULL;
            if (itemCount > 0 && XmStringGetLtoR(items[0], XmSTRING_DEFAULT_CHARSET, &selectedText))
            {
                retString = selectedText;
                XtFree(selectedText);
            }
        }
    }

    return retString;
}
//===========================================================================
// NewPatternDialog implementation
//===========================================================================
NewPatternDialog::NewPatternDialog(Widget mainWindow, EditorSheet *sheet, XtCallbackProc okCallback) :
    patSetupObj(NULL), patternFinder(NULL), pinFinderDlog(NULL), pinFinderExpr(NULL), aliasMapFinder(NULL)
{
    Cardinal ac = 0;
    Arg      args[256];

    int width = 130, height = 30;
    int xOffset = 5, yOffset = 10;

    // Set min/max width/height
    XtSetArg(args[ac], XmNminWidth, 420); ac++;
    XtSetArg(args[ac], XmNbaseWidth, 0); ac++;
    XtSetArg(args[ac], XmNminHeight, 340); ac++;
    XtSetArg(args[ac], XmNmaxHeight, 340); ac++;
    XtSetArg(args[ac], XmNbaseHeight, 0); ac++;

    XmString title = XmStringCreateLocalized( (char *) "New Pattern" );
    XtSetArg ( args[ac], XmNdialogTitle, title ); ac++;
    XtSetArg ( args[ac], XmNdialogStyle, XmDIALOG_APPLICATION_MODAL ); ac++;
    mainWidget = XmCreatePromptDialog( main_window, (String) "newPatternDialog", args, ac );
    XmStringFree(title);

    XtUnmanageChild( XmSelectionBoxGetChild( mainWidget, XmDIALOG_HELP_BUTTON ) );
    XtUnmanageChild( XmSelectionBoxGetChild( mainWidget, XmDIALOG_TEXT ) );
    XtUnmanageChild( XmSelectionBoxGetChild( mainWidget, XmDIALOG_SELECTION_LABEL ) );

    ac = 0;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_FORM ); ac++;
    Widget form = XmCreateForm(mainWidget, (char *) "selectorForm", args, ac);

    // "New Pattern Name:" label
    ac = 0;
    XmString xmsTmp = XmStringCreateLocalized( (char *) "New Pattern Name:" );
    XtSetArg ( args[ac], XmNlabelString, xmsTmp ); ac++;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNwidth, width ); ac++;
    XtSetArg ( args[ac], XmNheight, height ); ac++;
    XtSetArg ( args[ac], XmNalignment, XmALIGNMENT_END ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    Widget label = XmCreateLabel ( form, (String) "label", args, ac );
    XmStringFree(xmsTmp);
    XtManageChild(label);

    // "New Pattern" txt field
    ac = 0;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNleftWidget, label ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg ( args[ac], XmNleftOffset, xOffset ); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    newPatTxtWidget = XmCreateTextField( form, (String) "newPatternTxtWidget", args, ac);
    XtManageChild(newPatTxtWidget);

    // "Template Pattern:" button
    ac = 0;
    xmsTmp = XmStringCreateLocalized( (char *) "Template Pattern:" );
    XtSetArg ( args[ac], XmNlabelString, xmsTmp ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment, XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, newPatTxtWidget ); ac++;
    XtSetArg ( args[ac], XmNwidth, width ); ac++;
    XtSetArg ( args[ac], XmNheight, height ); ac++;
    XtSetArg ( args[ac], XmNalignment, XmALIGNMENT_END ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    tmpPatButWidget = XmCreatePushButton ( form, (String) "templatePatternButton", args, ac );
    XmStringFree(xmsTmp);
    XtManageChild(tmpPatButWidget);

    // "Template Pattern" txt field
    ac = 0;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, newPatTxtWidget ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNleftWidget, tmpPatButWidget ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg ( args[ac], XmNleftOffset, xOffset ); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    tmpPatTxtWidget = XmCreateTextField ( form, (String) "templatePatternTxtWidget", args, ac );
    XtManageChild(tmpPatTxtWidget);

    // "Pattern Type:" label
    ac = 0;
    xmsTmp = XmStringCreateLocalized( (char *) "Pattern Type:" );
    XtSetArg ( args[ac], XmNlabelString, xmsTmp ); ac++;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, tmpPatTxtWidget ); ac++;
    XtSetArg ( args[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNwidth, width ); ac++;
    XtSetArg ( args[ac], XmNheight, height + 5 ); ac++;
    XtSetArg ( args[ac], XmNalignment, XmALIGNMENT_END ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    label = XmCreateLabel ( form, (String) "label", args, ac );
    XmStringFree(xmsTmp);
    XtManageChild(label);

    // "Pattern Type" combo box
    ac = 0;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, tmpPatTxtWidget ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNleftWidget, label ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg ( args[ac], XmNleftOffset, xOffset ); ac++;
    XtSetArg ( args[ac], XmNrightOffset, width / 2 ); ac++;
    XtSetArg ( args[ac], XmNheight, height + 5 ); ac++;
    XtSetArg (args[ac], XmNcomboBoxType, XmDROP_DOWN_LIST ); ac++; // XmDROP_DOWN_COMBO_BOX
    XtSetArg (args[ac], XmNarrowSpacing, 5);  ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    patTypeComboWidget = XmCreateComboBox ( form, (String) "patTypeComboBox", args, ac );
    XtManageChild(patTypeComboWidget);

    // "Pin List:" button
    ac = 0;
    xmsTmp = XmStringCreateLocalized( (char *) "Pin List:" );
    XtSetArg ( args[ac], XmNlabelString, xmsTmp ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment, XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, patTypeComboWidget ); ac++;
    XtSetArg ( args[ac], XmNwidth, width ); ac++;
    XtSetArg ( args[ac], XmNheight, height ); ac++;
    XtSetArg ( args[ac], XmNalignment, XmALIGNMENT_END ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    pinListButWidget = XmCreatePushButton ( form, (String) "pinListButton", args, ac );
    XmStringFree(xmsTmp);
    XtManageChild(pinListButWidget);

    // "Pin List" txt field
    ac = 0;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, patTypeComboWidget ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNleftWidget, pinListButWidget ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg ( args[ac], XmNleftOffset, xOffset ); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    pinListTxtWidget = XmCreateTextField ( form, (String) "pinListTxtWidget", args, ac );
    XtManageChild(pinListTxtWidget);

    // "Default Alias Map:" button
    ac = 0;
    xmsTmp = XmStringCreateLocalized( (char *) "Default Alias Map:" );
    XtSetArg ( args[ac], XmNlabelString, xmsTmp ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment, XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, pinListTxtWidget ); ac++;
    XtSetArg ( args[ac], XmNwidth, width ); ac++;
    XtSetArg ( args[ac], XmNheight, height ); ac++;
    XtSetArg ( args[ac], XmNalignment, XmALIGNMENT_END ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    defAMapButWidget = XmCreatePushButton ( form, (String) "defAliadMapButton", args, ac );
    XmStringFree(xmsTmp);
    XtManageChild(defAMapButWidget);

    // "Default Alias Map" txt field
    ac = 0;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, pinListTxtWidget ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNleftWidget, defAMapButWidget ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg ( args[ac], XmNleftOffset, xOffset ); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    defAMapTxtWidget = XmCreateTextField ( form, (String) "defAliadMapTxtWidget", args, ac );
    XtManageChild(defAMapTxtWidget);

    // "Digital Type:" label
    ac = 0;
    xmsTmp = XmStringCreateLocalized( (char *) "Digital Type:" );
    XtSetArg ( args[ac], XmNlabelString, xmsTmp ); ac++;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, defAMapTxtWidget ); ac++;
    XtSetArg ( args[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_NONE ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNwidth, width ); ac++;
    XtSetArg ( args[ac], XmNheight, height + 5 ); ac++;
    XtSetArg ( args[ac], XmNalignment, XmALIGNMENT_END ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    digTypeLabel = XmCreateLabel ( form, (String) "digTypeLabel", args, ac );
    XmStringFree(xmsTmp);
    XtManageChild(digTypeLabel);

    // "Digital Type" combo box
    ac = 0;
    XtSetArg ( args[ac], XmNtopAttachment,    XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNtopWidget, defAMapTxtWidget ); ac++;
    XtSetArg ( args[ac], XmNrightAttachment,  XmATTACH_FORM ); ac++;
    XtSetArg ( args[ac], XmNleftAttachment,   XmATTACH_WIDGET ); ac++;
    XtSetArg ( args[ac], XmNleftWidget, digTypeLabel ); ac++;
    XtSetArg ( args[ac], XmNtopOffset, yOffset ); ac++;
    XtSetArg ( args[ac], XmNleftOffset, xOffset ); ac++;
    XtSetArg ( args[ac], XmNrightOffset, width / 2 ); ac++;
    XtSetArg ( args[ac], XmNheight, height + 5 ); ac++;
    XtSetArg (args[ac], XmNcomboBoxType, XmDROP_DOWN_LIST ); ac++; // XmDROP_DOWN_COMBO_BOX
    XtSetArg (args[ac], XmNarrowSpacing, 5);  ac++;
    XtSetArg(args[ac], XmNnavigationType, XmTAB_GROUP); ac++;
    digTypeComboWidget = XmCreateComboBox ( form, (String) "digTypeComboBox", args, ac );
    XtManageChild(digTypeComboWidget);

    XtManageChild(form);

    XtAddCallback ( mainWidget, XmNokCallback, okCallback, (XtPointer) sheet );

    XtAddCallback ( tmpPatButWidget, XmNactivateCallback, (XtCallbackProc) InvokePatternFinderCb, (XtPointer) this );
    XtAddCallback ( pinListButWidget, XmNactivateCallback, (XtCallbackProc) InvokePinFinderCb, (XtPointer) this );
    XtAddCallback ( defAMapButWidget, XmNactivateCallback, (XtCallbackProc) InvokeAliasMapFinderCb, (XtPointer) this );

    XtAddCallback ( newPatTxtWidget, XmNvalueChangedCallback, (XtCallbackProc) ValueChangedCb, (XtPointer) this );
    XtAddCallback ( tmpPatTxtWidget, XmNvalueChangedCallback, (XtCallbackProc) ValueChangedCb, (XtPointer) this );
    XtAddCallback ( pinListTxtWidget, XmNvalueChangedCallback, (XtCallbackProc) ValueChangedCb, (XtPointer) this );
    XtAddCallback ( defAMapTxtWidget, XmNvalueChangedCallback, (XtCallbackProc) ValueChangedCb, (XtPointer) this );

    SharedMemory::lock shmLock;
    FillComboBoxItems(patTypeComboWidget, EVO_TIPattern::GetSupportedCreatePatternTypes()); // Supported Pattern Types
    SelectComboBoxItem(patTypeComboWidget, 0);
    FillComboBoxItems(digTypeComboWidget, EVO_TIPattern::GetSupportedDigitalTypes()); // Supported Digital Types
    SelectComboBoxItem(digTypeComboWidget, 0);
}

NewPatternDialog::~NewPatternDialog()
{
    if (patternFinder)
    {
        delete patternFinder;
    }

    if (pinFinderDlog)
    {
        XtDestroyWidget(pinFinderDlog);
    }

    if (pinFinderExpr)
    {
        SharedMemory::lock shmLock;
        delete pinFinderExpr;
    }

    if(aliasMapFinder)
    {
        delete aliasMapFinder;
    }
}

void NewPatternDialog::Show(EVO_PatSetup *psetup)
{
    if (mainWidget && psetup)
    {
        patSetupObj = psetup;

        Initialize();
        XtManageChild(mainWidget);
    }
}

void NewPatternDialog::Hide()
{
    if(patternFinder)
    {
        patternFinder->Hide();
    }

    if(pinFinderDlog)
    {
        XtUnmanageChild(pinFinderDlog);
    }

    if(aliasMapFinder)
    {
        aliasMapFinder->Hide();
    }

    if (mainWidget)
    {
        XtUnmanageChild(mainWidget);
    }
}

void NewPatternDialog::Disable(Boolean enable)
{
    if (mainWidget)
    {
        Widget wid = XmSelectionBoxGetChild ( mainWidget, XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }
}

void NewPatternDialog::ValueChangedCb(Widget w, XtPointer clientData, XtPointer call)
{
    if(clientData == NULL) { return; }
    NewPatternDialog *dialog = (NewPatternDialog *) clientData;
    if(dialog->mainWidget == NULL) { return; }
    Widget okButton = XmSelectionBoxGetChild( dialog->mainWidget, XmDIALOG_OK_BUTTON );
    if(okButton == NULL) { return; }

    if(w == dialog->tmpPatTxtWidget)
    {
        dialog->UpdateWidgetsStates();
        dialog->UpdatePatternType(); // sbadalya 151747 01-28-2014
    }

    bool enable = !dialog->GetNewPatternName().empty();

    if(dialog->IsFirstPattern())
    {
        enable &= !dialog->GetPinList().empty() && !dialog->GetDefAliasMap().empty();

    }
    else if(dialog->GetTemplatePatternName().empty())
    {
        enable &= !dialog->GetPinList().empty();
    }

    XtSetSensitive(okButton, enable);
}

void NewPatternDialog::SetNewPatternName(const char *str)
{
    TextSetString(newPatTxtWidget, str);
}

std::string NewPatternDialog::GetNewPatternName()
{
    return TextGetString(newPatTxtWidget);
}

void NewPatternDialog::SetTemplatePatternName(const char *str)
{
    TextSetString(tmpPatTxtWidget, str);
}

std::string NewPatternDialog::GetTemplatePatternName()
{
    return TextGetString(tmpPatTxtWidget);
}

void NewPatternDialog::SetPatternType(const char *str)
{
    ComboSelectItem(patTypeComboWidget, str);
}

std::string NewPatternDialog::GetPatternType()
{
    return ComboGetSelectedItem(patTypeComboWidget);
}

void NewPatternDialog::SetPinList(const char *str)
{
    TextSetString(pinListTxtWidget, str);
}

std::string NewPatternDialog::GetPinList()
{
    return TextGetString(pinListTxtWidget);
}

void NewPatternDialog::SetDefAliasMap(const char *str)
{
    TextSetString(defAMapTxtWidget, str);
}

std::string NewPatternDialog::GetDefAliasMap()
{
    return TextGetString(defAMapTxtWidget);
}

void NewPatternDialog::SetDigitalType(const char *str)
{
    ComboSelectItem(digTypeComboWidget, str);
}

std::string NewPatternDialog::GetDigitalType()
{
    return ComboGetSelectedItem(digTypeComboWidget);
}

bool NewPatternDialog::IsFirstPattern()
{
    SharedMemory::lock shmLock;
    return patSetupObj ? patSetupObj->GetNamespacePatternList().empty() : true;
}

void NewPatternDialog::Initialize()
{
    // new pattern default name
    char * nameSeed = getUniqueName(EV_TI_PATTERN);
    if(nameSeed)
    {
        SetNewPatternName(nameSeed);
        delete [] nameSeed;
    }

    SetTemplatePatternName(""); // clear temp pattern name

    std::string patType, pins, aliasMap, digType;

    SharedMemory::lock shmLock;
    if(IsFirstPattern())
    {
        patType = "Logic"; // by default

        // auto-fill with the first AliasMap name
        // used in the test program
        const char *firstAliasMap = EVO_PatSetup::GetFirstAliasMap();
        if(firstAliasMap && *firstAliasMap)
        {
            aliasMap = firstAliasMap;
        }
    }
    else
    {
        patSetupObj->GetNewPatternDefaults(patType, pins, aliasMap, digType);
        aliasMap.clear(); // don't fill in the alias map if not the first pattern in the namespace
    }

    SetPatternType(patType.c_str());
    SetPinList(pins.c_str());
    SetDefAliasMap(aliasMap.c_str());
    SetDigitalType(digType.c_str());

    UpdateWidgetsStates();
}

void NewPatternDialog::InvokePinFinderCb(Widget w, XtPointer clientData, XtPointer call)
{
    if(clientData == NULL) { return; }

    NewPatternDialog *dialog = (NewPatternDialog *) clientData;
    dialog->ShowPinFinder();
}

void NewPatternDialog::ShowPinFinder()
{
    if (mainWidget == NULL)
    {
        return;
    }

    SharedMemory::lock shmLock;

    if (pinFinderExpr == NULL)
    {
        pinFinderExpr = new(BASE_SHMINFO) Expr();
    }
    
    pinFinderExpr->Change(GetPinList().c_str());
    pinFinderDlog = enVision_pin_finder(mainWidget, pinFinderDlog, pinFinderExpr,
                                        (XtCallbackProc) NewPatternDialog::PinFinderDlgCb);

    XtVaSetValues(pinFinderDlog, XmNuserData, this, NULL);
}

void NewPatternDialog::PinFinderDlgCb(Widget w, XtPointer, XtPointer call)
{
    XmSelectionBoxCallbackStruct * scb = (XmSelectionBoxCallbackStruct*)call;
    if(w == NULL || scb == NULL) { return; }

    if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
        NewPatternDialog *dialog = NULL;
        XtVaGetValues(w, XmNuserData, &dialog, NULL);
        if (dialog == NULL) { return; }

        Widget text = XmSelectionBoxGetChild(w, XmDIALOG_TEXT);
        if (text == NULL) { return; }

        char *pins = XmTextGetString(text);
        if (pins)
        {
            if (*pins)
            {
                dialog->SetPinList(pins);
            }

            XtFree(pins);
        }
    }
}

void NewPatternDialog::InvokeAliasMapFinderCb(Widget w, XtPointer clientData, XtPointer call)
{
    if(clientData == NULL) { return; }

    NewPatternDialog *dialog = (NewPatternDialog *) clientData;
    dialog->ShowAliasMapFinder();
}

void NewPatternDialog::ShowAliasMapFinder()
{
    if (mainWidget)
    {
        if(aliasMapFinder == NULL)
        {
            aliasMapFinder = new ev_object_finder( mainWidget );
            aliasMapFinder->SetApplicationData(this);
        }

        aliasMapFinder->ClearList(); // to force a remapping
        aliasMapFinder->Show(EV_ALIAS_MAP, AliasMapFinderDlgCb, "AliasMaps", GetDefAliasMap().c_str());
    }
}

void NewPatternDialog::AliasMapFinderDlgCb(Widget, XtPointer client, XtPointer)
{
    NewPatternDialog *dialog = NULL;
    ev_object_finder *finder = (ev_object_finder *) client;
    if(finder)
    {
        dialog = (NewPatternDialog *) finder->GetApplicationData();
    }

    if(dialog)
    {
        Widget textWidget = finder->GetSelectionBoxChild( XmDIALOG_TEXT );
        if(textWidget)
        {
            char *text = XmTextGetString(textWidget);
            if(text)
            {
                if (*text)
                {
                    dialog->SetDefAliasMap(text);
                }

                XtFree(text);
            }
        }
    }
}

void NewPatternDialog::InvokePatternFinderCb(Widget w, XtPointer clientData, XtPointer call)
{
    if(clientData == NULL) { return; }

    NewPatternDialog *dialog = (NewPatternDialog *) clientData;
    dialog->ShowPatternFinder();
}

void NewPatternDialog::ShowPatternFinder()
{
    if (mainWidget)
    {
        if(patternFinder == NULL)
        {
            patternFinder = new ev_object_finder(mainWidget);
            patternFinder->SetCallback(XmNmapCallback, PatternFinderMapCb);
            patternFinder->SetApplicationData(this);
            patternFinder->SetSelectionPolicy(XmSINGLE_SELECT);
        }

        patternFinder->Show(EV_TI_PATTERN, PatternFinderDlgCb, "Patterns", GetTemplatePatternName().c_str() );
    }
}

void NewPatternDialog::PatternFinderDlgCb(Widget, XtPointer client, XtPointer)
{
    NewPatternDialog *dialog = NULL;
    ev_object_finder *finder = (ev_object_finder *) client;
    if(finder)
    {
        dialog = (NewPatternDialog *) finder->GetApplicationData();
    }

    if(dialog)
    {
        Widget textWidget = finder->GetSelectionBoxChild( XmDIALOG_TEXT );
        if(textWidget)
        {
            char *text = XmTextGetString(textWidget);
            if(text)
            {
                if (*text)
                {
                    dialog->SetTemplatePatternName(text);
                }

                XtFree(text);
            }
        }
    }
}

void NewPatternDialog::PatternFinderMapCb( Widget, XtPointer clientData, XtPointer )
{
    ev_object_finder * objFinder = (ev_object_finder *) clientData;
    if(objFinder == NULL) { return; }

    NewPatternDialog *dialog = (NewPatternDialog *) objFinder->GetApplicationData();
    if(dialog == NULL) { return; }

    EVO_PatSetup *psetup = dialog->patSetupObj;
    if(psetup == NULL) { return; }

    Widget objectNames = objFinder->GetSelectionBoxChild ( XmDIALOG_LIST );
    XmListDeleteAllItems ( objectNames );

    SharedMemory::lock shmLock;
    std::vector<std::string> patsArray = psetup->GetNamespacePatternList();

    for (std::vector<std::string>::iterator it = patsArray.begin(); it != patsArray.end(); ++it)
    {
        XmListAddItem(objectNames, XmStringCreateLocalized((char*)(*it).c_str()), 0);
    }

    // initialize text field widget
    Widget text = objFinder->GetSelectionBoxChild( XmDIALOG_TEXT );
    XmTextSetString( text, (char *)"" );
}

// Enable/Disable widgets
void NewPatternDialog::UpdateWidgetsStates()
{
    bool isFirstPat = IsFirstPattern();
    bool isTempEmpty = GetTemplatePatternName().empty();

    // "Template Pattern"
    EnableWidget(tmpPatTxtWidget, !isFirstPat, true);
    EnableWidget(tmpPatButWidget, !isFirstPat);

    // "Pin List"
    EnableWidget(pinListButWidget, isFirstPat || isTempEmpty);
    EnableWidget(pinListTxtWidget, isFirstPat || isTempEmpty, true);

    // "Default AliasMap"
    EnableWidget(defAMapButWidget, isFirstPat);
    EnableWidget(defAMapTxtWidget, isFirstPat, true);

    // "Digital Type"
    EnableWidget(digTypeLabel, isFirstPat || isTempEmpty);
    EnableComboBox(digTypeComboWidget, isFirstPat || isTempEmpty);
}

// sbadalya 151747 01-28-2014
void NewPatternDialog::UpdatePatternType()
{
    std::string patType;

    if (GetTemplatePatternName().empty())
    {
        if (patSetupObj)
        {
            std::string pins, aliasMap, digType;
            SharedMemory::lock shmLock;
            patSetupObj->GetNewPatternDefaults(patType, pins, aliasMap, digType);
        }
    }
    else
    {
        SharedMemory::lock shmLock;
        EVO_TIPattern *pattern = (EVO_TIPattern *) TR_FindSymbol(GetTemplatePatternName().c_str(), EV_TI_PATTERN);
        if (pattern)
        {
            const char *type = pattern->GetPatternTypeName();
            if (type)
            {
                patType = type;
            }
        }
    }

    SetPatternType(patType.c_str());
}

