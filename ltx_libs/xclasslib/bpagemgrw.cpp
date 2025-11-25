//
// Revision History:
// ~~~~~~~~~~~~~~~~~
// 96-11-22    jtao     SPR 8521 - Modified downPressed(), upPressed(),
//                      chooserPressed(), and textEntered().
// 02-04-94    judd     Added include <Xm/LabelG.h>
// 02-01-94    alski    Added the static actions since it can't be a static
//                      member using the HP_ALIGN pragma stuff.
//

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/Frame.h>
#include <Xm/ArrowBG.h>
#include <Xm/TextF.h>
#include <Xm/PushBG.h>
#include <Xm/LabelG.h>
#include <Xm/Form.h>
#include <Xm/List.h>

#include "include/bpagemgrw.hxx"

static XtActionsRec actions [3];

Boolean BanneredPageManagerWidgetType::pageChanged (VOID)
{
    // Set the banner text field.
    setTextField ((String) (currentPage != NULL ?
							currentPage->getPageName () :
							""));
    
    // Call the PageManagerWidgetType pageChanged.
    return (PageManagerWidgetType::pageChanged ());
}

 BanneredPageManagerWidgetType::BanneredPageManagerWidgetType (
    PageChangedCallbackType pccbt) : PageManagerWidgetType (pccbt)
{
}

 BanneredPageManagerWidgetType::BanneredPageManagerWidgetType () :
    PageManagerWidgetType (NULL)
{
}

 BanneredPageManagerWidgetType::~BanneredPageManagerWidgetType ()
{
	// Destroy the top widget, thus destroying all of its children.
	if (XtIsRealized (wForm))
		{
			XtDestroyWidget (wForm);
		}
}
VOID BanneredPageManagerWidgetType::setTextField (String szText)
{
    XmTextFieldSetString (wBannerTextField, szText);
}

