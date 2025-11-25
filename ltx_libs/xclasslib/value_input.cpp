//
// Revision History
// ~~~~~~~~~~~~~~~~
//  96-10-07    tomb    Resolve compilation messages reported by insight of
//                      insure++ 3.0 (SPR 9376).
// 95-12-13     sherryl SPR 7945 - In verifyCB() changed XtMalloc's to allocate room for
//                      the NULL byte of the string (ABW and ABR errors found by purify)
// 95-11-02     jfs     Removed unused variable for SPR 7726.
// 23-Jan-95    alb     allow unit strings for reals
// 03-05-94     alski   Created.
//


#include <Xm/Xm.h>
#include <Xm/SelectioB.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <ctype.h>
#include <errno.h>

#include "include/value_input.hxx"
#include "include/pagemgrw.hxx"

static BOOL bGotValue;

static BOOL validateInteger (TEXT *szValue, INT nLen)
{
	//LWORD		lVal;
	
	// Check it gramatically.
	while (nLen-- != 0)
		{
			if (!isdigit (*szValue) && *szValue != '-' && *szValue != '+')
				{
					return (NO);
				}
			szValue++;
		}
	
	// Check the range.
	/*lVal =*/ strtol (szValue, NULL, 10);
	if (errno == ERANGE)
		{
			return (NO);
		}
	
	return (YES);
}

static BOOL validateShort (TEXT *szValue, INT nLen)
{
	//LWORD		lVal;
	
	// Check it gramatically.
	while (nLen-- != 0)
		{
			if (!isdigit (*szValue) && *szValue != '-' && *szValue != '+')
				{
					return (NO);
				}
			szValue++;
		}
	
	// Check the range.
	/*lVal =*/ strtol (szValue, NULL, 10);
	if (errno == ERANGE)
		{
			return (NO);
		}
	
	return (YES);
}

static BOOL validateWord (TEXT *szValue, INT nLen)
{
	// Check it gramatically.
	while (nLen-- != 0)
		{
			if (!isdigit (*szValue))
				{
					return (NO);
				}
			szValue++;
		}
	
	return (YES);
}

static BOOL validateLword (TEXT *szValue, INT nLen)
{
	// Check it gramatically.
	while (nLen-- != 0)
		{
			if (!isdigit (*szValue))
				{
					return (NO);
				}
			szValue++;
		}
	
	return (YES);
}

static BOOL validateUnsigned (TEXT *szValue, INT nLen)
{
	// Check it gramatically.
	while (nLen-- != 0)
		{
			if (!isdigit (*szValue))
				{
					return (NO);
				}
			szValue++;
		}
	
	return (YES);
}

static BOOL validateString (TEXT *, INT)
{
	return (YES);
}

static BOOL validateSet (TEXT *szValue, INT nLen)
{
	const char	*szChars = ".,";
	
	// Check it gramatically.
	while (nLen-- != 0)
		{
			if (strchr (szChars, *szValue) == NULL && !isdigit (*szValue))
				{
					return (NO);
				}
			szValue++;
		}
	
	return (YES);
}

static BOOL validateList (TEXT *szValue, INT nLen)
{
	
	// Check it gramatically.
	while (nLen-- != 0)
		{
			if (*szValue != ',' && !isdigit (*szValue))
				{
					return (NO);
				}
			szValue++;
		}
	
	return (YES);
}

static BOOL validateReal (char *szValue, INT nLen)
{
	//double	fVal;
	const char	*szChars = ".eE+-";
    BOOL    number_seen = NO;
	
	// Check it gramatically.
	while (nLen-- != 0)
		{
            if (isdigit (*szValue))
                number_seen = YES;
			else if (strchr (szChars, *szValue) == NULL && !number_seen)
				{
					return (NO);
				}
			szValue++;
		}
	
	// Check the range.
	/*fVal =*/ strtod (szValue, NULL);
	if (errno == ERANGE)
		{
			return (NO);
		}
	
	return (YES);
}

 ValueInputWidget::ValueInputWidget (Widget wParent,
												const char *szCurrentValue,
												TEXT *szNewValue,
												eValueType valType,
												const char *szTitle,
												const char *szLabel,
												eVisualType visualType,
												XmStringTable xmsListItems,
												INT nListItemCount,
												dataValidationFunction dvf)
{
	PageManagerWidgetType   pmw;
	BOOL                    bFreeStringTable = NO;
	
	// Get the title.
	if (szTitle == NULL)
		{
			szTitle = "Value Input";
		}
	
	// Get the label.
	if (szLabel == NULL)
		{
			switch (valType)
				{
					case eIntegerValue:     szLabel = "Enter an integer value:"; break;
					case eShortValue:       szLabel = "Enter a short value:"; break;
					case eWordValue:        szLabel = "Enter a word value:"; break;
					case eLwordValue:       szLabel = "Enter a long word value:"; break;
					case eUnsignedValue:    szLabel = "Enter an unsigned value:"; break;
					case eStringValue:      szLabel = "Enter a string value:"; break;
					case eSetValue:         szLabel = "Enter a set value:"; break;
					case eRealValue:        szLabel = "Enter a real value:"; break;
					case eBooleanValue:     szLabel = "Select a boolean value:"; break;
					case eListValue:        szLabel = "Enter a list value:"; break;
					case eUserDefinedValue: szLabel = "Enter a value:"; break;
				}
		}

	// Get the validation function.
	if (dvf == NULL)
		{
			switch (valType)
				{
					case eIntegerValue:     dvf = validateInteger; break;
					case eShortValue:       dvf = validateShort; break;
					case eWordValue:        dvf = validateWord; break;
					case eLwordValue:       dvf = validateLword; break;
					case eUnsignedValue:    dvf = validateUnsigned; break;
					case eStringValue:      dvf = validateString; break;
					case eSetValue:         dvf = validateSet; break;
					case eRealValue:        dvf = validateReal; break;
					case eListValue:        dvf = validateList; break;
					case eUserDefinedValue: dvf = validateString; break;

					case eBooleanValue:     dvf = validateString; break;
				}
		}
	
	// Setup the boolean value selection since there is a default list and it
	// uses an eListVisual.
	if (valType == eBooleanValue && xmsListItems == NULL)
		{
			visualType = eListVisual;
			pmw.addPage ("true");
			pmw.addPage ("false");
			xmsListItems = pmw.buildXmStringTable ();
			nListItemCount = (INT) pmw.getNumberOfPages ();
			bFreeStringTable = YES;
		}
	
	// Get the value. NOTE: they alldo the same for now.
	switch (visualType)
		{
			case eListVisual:   getListValue (wParent, szCurrentValue,
											  szNewValue, szTitle,
											  szLabel, xmsListItems,
											  nListItemCount, dvf); break;
			case eUserDefinedVisual:
			case eStringVisual: getStringValue (wParent, szCurrentValue,
												szNewValue, szTitle,
												szLabel, dvf); break;
		}
	
	// Free the string table if we must.
	if (bFreeStringTable)
		{
			pmw.freeXmStringTable (xmsListItems);
		}
}

 ValueInputWidget::~ValueInputWidget ()
{
}

VOID ValueInputWidget::buttonCB (Widget w, XtPointer cd,
										 XmSelectionBoxCallbackStruct *cbs)
{
	ValueInputWidget	*viw = (ValueInputWidget *)cd;
	Widget				wText;
	TEXT				*szValue;
	TEXT				*szUserDataValue;
	
	if (cbs->reason == XmCR_NO_MATCH)
		{
			XBell (XtDisplay (w), 100);
			XtManageChild (w);
			return;
		}
	
	bGotValue = True;
	viw->bCanceled = (cbs->reason == XmCR_CANCEL);
	
	// Get the buffer to store the string in.
	XtVaGetValues (w,
				   XmNuserData, &szUserDataValue,
				   NULL);
	
	// Get the string.
	wText = XmSelectionBoxGetChild (w, XmDIALOG_TEXT);
	XtVaGetValues (wText,
				   XmNvalue, &szValue,
				   NULL);
	
	// Copy it into the users buffer.
	strcpy (szUserDataValue, szValue);
	XtFree (szValue);
}

static VOID verifyCB (Widget w, XtPointer cd, XmTextVerifyCallbackStruct *cbs)
{
	dataValidationFunction	dvf = (dataValidationFunction) cd;
	TEXT					*szBuffer;
	TEXT					*szValidationBuffer;
			
	
	// See if we are inserting...
    if (cbs->text->length != 0)
		{
			// Form the complete string.
			XtVaGetValues (w,
						   XmNvalue, &szBuffer,
						   NULL);
			szValidationBuffer = XtMalloc (strlen (szBuffer) + 
										   cbs->text->length + 1 );
			strcpy (szValidationBuffer, szBuffer);
			strncpy ((TEXT *)(szValidationBuffer + cbs->startPos),
					 (TEXT *)cbs->text->ptr,
					 cbs->text->length);
			strcpy ((TEXT *)(szValidationBuffer + cbs->startPos +
							 cbs->text->length),
					(TEXT *)szBuffer + cbs->currInsert);
			
			// Call the verification routine to see if what is being done is OK.
			cbs->doit = dvf (szValidationBuffer, strlen (szValidationBuffer));
		}
	else // else, we are deleting...
		{
			// Form the complete string.
			XtVaGetValues (w,
						   XmNvalue, &szBuffer,
						   NULL);
			szValidationBuffer = XtMalloc (strlen (szBuffer) + 1);
			strcpy (szValidationBuffer, szBuffer);
			strcpy ((TEXT *)(szValidationBuffer + cbs->startPos),
					 (TEXT *)(szBuffer + cbs->endPos));
			
			// Call the verification routine to see if what is being done is OK.
			cbs->doit = dvf (szValidationBuffer, strlen (szValidationBuffer));
		}
			
	// Free the buffers.
	XtFree (szBuffer);
	XtFree (szValidationBuffer);
}

BOOL ValueInputWidget::getStringValue (Widget wParent, const char *szCurrentValue,
								       TEXT *szNewValue, const char *szTitle,
									   const char *szLabel, 
									   dataValidationFunction dvf)
{
	Widget			wPrompt, wText;
	XmString		xmsTitle;
	XmString		xmsValue;
	XmString		xmsLabel;
	XEvent			ev;
	XtAppContext	app = XtWidgetToApplicationContext (wParent);
	
	// Create the prompt dialog.
	wPrompt = XmCreatePromptDialog (wParent, const_cast<char *>("get_value_dialog"), NULL, 0);
	xmsTitle = XmStringCreateSimple (const_cast<char *>(szTitle));
	xmsValue = XmStringCreateSimple (const_cast<char *>(szCurrentValue));
	xmsLabel = XmStringCreateSimple (const_cast<char *>(szLabel));
	XtVaSetValues (wPrompt,
				   XmNdialogStyle, XmDIALOG_APPLICATION_MODAL,
				   XmNdialogTitle, xmsTitle,
				   XmNtextString, xmsValue,
				   XmNselectionLabelString, xmsLabel,
				   XmNuserData, szNewValue,
				   NULL);
	XmStringFree (xmsLabel);
	XmStringFree (xmsValue);
	XmStringFree (xmsTitle);
	
	// Add the callbacks.
	XtAddCallback (wPrompt, XmNokCallback, (XtCallbackProc) buttonCB,
				   (XtPointer) this);
	XtAddCallback (wPrompt, XmNcancelCallback, (XtCallbackProc) buttonCB,
				   (XtPointer) this);
	
	// Add the callbacks to the text field.
	wText = XmSelectionBoxGetChild (wPrompt, XmDIALOG_TEXT);
	XtAddCallback (wText, XmNmodifyVerifyCallback, (XtCallbackProc) verifyCB,
				   (XtPointer) dvf);

	// Unmanage parts of the interface.
	XtUnmanageChild (XmSelectionBoxGetChild (wPrompt, 
											 XmDIALOG_HELP_BUTTON));
	
	// Manage the widget.
	XtManageChild (wPrompt);
	
	bGotValue = False;
	
	while (!bGotValue)
		{
			XtAppNextEvent (app, &ev);
			XtDispatchEvent (&ev);
		}
	
	// Destroy the widget.
	XtDestroyWidget (wPrompt);
	
	return (TRUE);
}

BOOL ValueInputWidget::getListValue (Widget wParent, const char *szCurrentValue,
								       TEXT *szNewValue, const char *szTitle,
									   const char *szLabel,
									   XmStringTable xmsListItems,
									   INT nListItemCount,
									   dataValidationFunction /* dvf */)
{
	Widget			wSelection;
	XmString		xmsTitle;
	XmString		xmsValue;
	XmString		xmsListLabel;
	XEvent			ev;
	XtAppContext	app = XtWidgetToApplicationContext (wParent);
	
	// Create the prompt dialog.
	wSelection = XmCreateSelectionDialog (wParent, const_cast<char *>("get_value_dialog"), NULL, 0);
	xmsTitle = XmStringCreateSimple (const_cast<char *>(szTitle));
	xmsValue = XmStringCreateSimple (const_cast<char *>(szCurrentValue));
	xmsListLabel = XmStringCreateSimple (const_cast<char *>(szLabel));
	XtVaSetValues (wSelection,
				   XmNdialogStyle, XmDIALOG_APPLICATION_MODAL,
				   XmNdialogTitle, xmsTitle,
				   XmNtextString, xmsValue,
				   XmNuserData, szNewValue,
				   XmNlistItems, xmsListItems,
				   XmNlistItemCount, nListItemCount,
				   XmNlistLabelString, xmsListLabel,
				   XmNmustMatch, True,
				   NULL);
	XmStringFree (xmsListLabel);
	XmStringFree (xmsValue);
	XmStringFree (xmsTitle);
	
	// Unmanage parts of the interface.
	XtUnmanageChild (XmSelectionBoxGetChild (wSelection, 
											 XmDIALOG_APPLY_BUTTON));
	XtUnmanageChild (XmSelectionBoxGetChild (wSelection, 
											 XmDIALOG_HELP_BUTTON));
	XtUnmanageChild (XmSelectionBoxGetChild (wSelection, 
											 XmDIALOG_TEXT));
	XtUnmanageChild (XmSelectionBoxGetChild (wSelection, 
											 XmDIALOG_SELECTION_LABEL));
	
	// Add the callbacks.
	XtAddCallback (wSelection, XmNokCallback, (XtCallbackProc) buttonCB,
				   (XtPointer) this);
	XtAddCallback (wSelection, XmNcancelCallback, (XtCallbackProc) buttonCB,
				   (XtPointer) this);
	XtAddCallback (wSelection, XmNnoMatchCallback, (XtCallbackProc) buttonCB,
				   (XtPointer) this);
	
	// Manage the widget.
	XtManageChild (wSelection);
	
	bGotValue = False;
	
	while (!bGotValue)
		{
			XtAppNextEvent (app, &ev);
			XtDispatchEvent (&ev);
		}
	
	// Destroy the widget.
	XtDestroyWidget (wSelection);
	
	return (TRUE);
}
