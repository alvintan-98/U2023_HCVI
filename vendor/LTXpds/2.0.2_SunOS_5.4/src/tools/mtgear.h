/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This file is provided for demonstration and educational uses only.
* Permission to use, copy, modify and distribute this file for
* any purpose and without fee is hereby granted, provided that the
* above copyright notice and this permission notice appear in all
* copies, and that the name of KL Group not be used in advertising
* or publicity pertaining to this material without the specific,
* prior written permission of an authorized representative of
* KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY USERS AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef _MT_GEAR_H
#define _MT_GEAR_H

#ifdef _MT_GEAR_C
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)mtgear.h	1.19	00/03/22	KL Group Inc.";
#endif
#endif

#include "motif_tools.h"

typedef enum {
	GEAR_TOOL_LIST_INDEX = TOOL_BOOLEAN + 1,
	GEAR_LIST_ONLY
} MtGearDatatype;


#if defined(__cplusplus)
extern "C" {
#endif

extern Boolean MtCreatePixmapFromXpmData(
#ifndef _NO_PROTO
	Widget w, String *data, Pixmap *pixmap, Pixmap *clip_pixmap
#endif
);
extern void MtGearAddScrollCallbacksToTabM(
#ifndef _NO_PROTO
Widget tabm, Widget scrollbar
#endif
);
extern Widget MtGearCreateAlignmentGroup(
#ifndef _NO_PROTO
	Widget parent, String name, Widget target
#endif
);
extern Widget MtGearCreateBorderTypeGroup(
#ifndef _NO_PROTO
	Widget parent, String name, Widget target, Boolean include_shadow_type
#endif
);
extern Widget MtGearCreateFramedAligner(
#ifndef _NO_PROTO
	Widget parent, String name, String label, Widget *frame
#endif
);
extern Widget MtGearCreateFunToggle(
#ifndef _NO_PROTO
	Widget parent, String title, String label
#endif
);
extern Widget MtGearCreateFunToggleControl(
#ifndef _NO_PROTO
	Widget parent, String label, Widget target, String resource
#endif
);
extern Widget MtGearCreateLabeledText(
#ifndef _NO_PROTO
	Widget parent, String name, String label, Widget *labelWidget
#endif
);
extern Widget MtGearCreateShowAndRotateFrame(
#ifndef _NO_PROTO
	String title, Widget parent, Widget target, XrtGearType type,
		String rotation_resource
#endif
);
extern Widget MtGearCreateStringLayoutGroup(
#ifndef _NO_PROTO
	Widget parent, Widget target
#endif
);
extern Widget MtGearCreateTab(
#ifndef _NO_PROTO
	Widget tabManager, Widget page, String tabLabel, String *xpm
#endif
);
unsigned char MtDecodeAlignment(
#ifndef _NO_PROTO
	String name
#endif
);
extern XrtGearBorderType MtDecodeBorderType(
#ifndef _NO_PROTO
	String string
#endif
);
extern Boolean MtGearGetValue(
#ifndef _NO_PROTO
	Widget widget, String name, int type, XtArgVal *value
#endif
);
extern Boolean MtGearGetWidgetValue(
#ifndef _NO_PROTO
	Widget widget, int datatype, XtArgVal *value
#endif
);
extern Boolean MtGearSetValue(
#ifndef _NO_PROTO
	Widget widget, String name, int type, XtArgVal value
#endif
);
extern Boolean MtGearSetWidgetValue(
#ifndef _NO_PROTO
	Widget widget, int datatype, XtArgVal value
#endif
);
extern void MtGearTipsTrackingEventActivateCB(
#ifndef _NO_PROTO
	Widget w, XtPointer client_data, XtPointer call_data
#endif
);
extern Boolean MtReadXpmFileToPixmap(
#ifndef _NO_PROTO
	Widget w, String file, Pixmap *pixmap, Pixmap *clip_pixmap
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _MT_GEAR_H */
