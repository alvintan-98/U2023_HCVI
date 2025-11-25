/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef  _XrtColorEditP_h
#define _XrtColorEditP_h

#if defined(NDEBUG) && defined(_XrtColorEdit_c_)
static char sccsid_p[] = "@(#)XrtColorEditP.h	4.2	00/03/21	KL Group Inc.";
#endif

/*
 *  The XrtColorEditor instance record
 */

typedef struct _XrtColorEditorStruct {
    /* Object header */
    XrtGearObjectClass  class;
    Widget              parent;
    String              name;

    /* Public Resources */
	Widget				shell;
	Boolean 			is_showing;
	Widget 				text_toggle;
	Widget				rgb_toggle;
	Widget				hsb_toggle;
	Widget				edit_form;
	Widget				color_combo;
	Widget				color_label;
	Widget				color_text;
	Widget				color_preview;
	Widget				ok_button;
	Widget				cancel_button;
	XmString			top_rgb_string;
	XmString			middle_rgb_string;
	XmString			bottom_rgb_string;
	XmString			top_hsb_string;
	XmString			middle_hsb_string;
	XmString			bottom_hsb_string;
	unsigned char		edit_types;
	unsigned int		red;
	unsigned int		green;
	unsigned int		blue;
	int					hue;
	unsigned int		saturation;
	unsigned int		brightness;
	XrtColorEditorCloseProc	close_proc;

	/* Private Resources */
	Widget				label_aligner;
	Widget				top_label;
	Widget				middle_label;
	Widget				bottom_label;
	Widget				top_text;
	Widget				middle_text;
	Widget				bottom_text;
	Widget				top_slider;
	Widget				middle_slider;
	Widget				bottom_slider;
	XrtColorEditorEditTypes current;
	Pixel				preview;
	Boolean				preview_disabled;
	int 				visual_class;

} XrtColorEditorStruct;

/*
 * Class definition
 */
extern XrtGearObjectClass XrtColorEditorObjectClass;

/*
 * private function prototypes
 */

#endif  /* _XrtColorEditP_h  - don't add anything after this #endif*/

