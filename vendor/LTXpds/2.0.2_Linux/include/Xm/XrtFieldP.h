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

#ifndef _XrtFieldP_h
#define _XrtFieldP_h

#include <Xm/XmP.h>
#include <Xm/TextP.h>
#include "XrtField.h"
#if defined( NDEBUG)
#ifdef XRTFIELD_C
static char	sccsid_h_fieldp[] = "@(#)XrtFieldP.h	2.2 00/03/21	KL Group Inc.";
#endif
#endif
/*
 * Offset macros for Field part instance in XrtField.c
 */
#define GetFieldImpl(w)		(&(XmField(w, xrtfld_offsets, \
								   XmXrtField, field, XrtFieldImpl)))
#define XmXrtFieldIndex		(XmTextIndex + 1)
extern XmOffsetPtr			xrtfld_offsets;

typedef struct xrtfld_field_impl XrtFieldImpl;
typedef struct _MaskStruct *FldMask;	/* opaque externally */
typedef struct _swap_rec {
  XtCallbackList value_changed_callback;
  XtCallbackList modify_verify_callback;
  Boolean process;
} xrtfldSwapCallbacks;
struct xrtfld_field_impl {
    /* resources */
	Boolean 			allow_null;
	Boolean 			auto_complete;
	XrtFldCase			char_case;
	XtCallbackList		complete_callback;
	XtCallbackList		convert_callback;
	Boolean 			create_popups;
	Pixel 				default_bg;
	Pixel 				default_fg;
	XrtFldFormat		display_format;
	XrtFldDispScrollBar	display_horiz_sb;
	XrtFldDispScrollBar	display_vert_sb;
	XrtFldFormat		edit_format;
	XtCallbackList		enter_callback;
	XtCallbackList		error_callback;
	Pixel				error_bg;
	Pixel				error_fg;
	XmString			error_string;
	XtCallbackList		exit_callback;
	String				invalid_chars;
	Boolean				is_default;
	Boolean				is_modified;
	Boolean				is_valid;
	XrtFldError			last_error;
	String 				mask;
	String 				mask_chars;
	XrtFldMatchMask		match_mask;
	Boolean		 		match_picklist;
	int					max_lines;
	int					max_line_length;
	XtCallbackList 		menu_callback;
	Boolean 			overstrike;
	int					picklist_index;
	XrtFldPopupType		popup_type;
	XmString			prompt_string;
	XrtFldRange			range;
	XrtFldSearchPolicy  search_policy;
	XrtFldMenuAlignment menu_alignment;
	XtCallbackList		spin_callback;
	String 				valid_chars;
	String 				valid_value;
	XtCallbackList 		validate_callback;
	int 				visible_item_count;
#ifndef SRC
	unsigned int		key;
	unsigned int		lock;
#endif

	/* Readonly dummy members */
	Boolean				dummy_boolean;
	String				dummy_string;

	/* XLib variables */
	Display	*			display;
	XID					window;
	Colormap			cmap;
	VisualID			vid;
	int					visual_class;

	/* private */
	Widget		 		widget;			/* back pointer to widget fields */
	Boolean				needs_validation;	/* modified since last entry */
	String				original_value;
	Boolean				exiting;
	Boolean				process_modifyVerify;
	Boolean				prevent_modifyVerify;
	Boolean				process_valueChanged;
	Boolean				bell;	/* XmNverifyBell value */
	Boolean				btn2_paste;		/* MB2 paste has just been done */
	Boolean				do_displayFormat;
	Boolean				do_setColors;
	Boolean				do_setInternalValue;
	Boolean				use_internalValue;
	Boolean				do_setValues;
	Boolean				ignore_horiz_sb, ignore_vert_sb;
	Boolean				in_reset;			/* In reset() */
	Boolean				in_setValuesPosthook;
	Boolean				scrollbars_action_called;
	Boolean				menu_displayed;		/* Is menu currently dispayed? */
	XrtFldAction		action;				/* Current action */
	XEvent *			event;				/* Current event */
	int					cursor_position;	/* One-shot position */
	Boolean				text_shifted;		/* Text shifted up for horiz sb */
	Boolean				in_shiftText;		/* In shiftText() */
	Dimension			margin_height;		/* Original margin height */
	FldMask				mask_compiled;
	int					picklist_length;
    Pixel 				normal_bg, normal_fg;
	Widget				menu, menu_shell;	/* menu, menu shell */
	Widget				horiz_sb, vert_sb;	/* scrollbars */
    xrtfldSwapCallbacks swap;               /* store XmText callback
											   list. */
	Boolean				in_setValue;		/* in xrtfld_setValue() */
	Boolean				in_activateCB;		/* in activateCB() */
	Boolean				in_motionCB;		/* in motionCB() */
	Boolean				in_getFocusCB;		/* in getFocusCB() */
	String			   	search_string;		/* search string for pick list */
	Boolean				search_highlight;	/* highlight the matching
											   search */
	Boolean				validate; /* Tells subclasses whether or not
									 to validate the widget.  This is
									 used in the SetValues(ArgList)
									 stuff. */
    Boolean 			being_validated;
	XmTextPosition		auto_complete_pos;
	XtWorkProcId		work_proc_id;
};

externalref XmPrimitiveClassExtRec xrtfld_primitive_extension;

#if defined (__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

/*
 * Convenience routines for use by subclasses
 */
extern Boolean XrtFldRedisplay(Widget w);
extern Boolean XrtFldValidate(Widget w, Boolean use_internalValue);
extern void XrtSpinUpdate(Widget w);

/*
 * New types for the class methods
 */
typedef String (*XrtFldGetInternalValueProc)(Widget w);
typedef void (*XrtFldSetInternalValueProc)
	(Widget w, String string, int picklist_pos);
typedef Boolean (*XrtFldConvertValueProc)
	(Widget w, String *string, XrtFldAction action);
typedef Boolean (*XrtFldConvertKeystrokeProc)
	(Widget w, String string, XmTextVerifyCallbackStruct *cbs);
typedef Boolean (*XrtFldCounterProc)
	(Widget w, XrtFldDirection direction, Boolean *is_min, Boolean *is_max);
typedef Boolean (*XrtFldFormatKeystrokeProc)
	(Widget w, String string, XmTextVerifyCallbackStruct *cbs);
typedef Boolean (*XrtFldFormatValueProc)(Widget w, String *string);
typedef Boolean (*XrtFldEditFormatProc)(Widget w, String *string);
typedef String (*XrtFldGetDefaultProc)(Widget w);
typedef Boolean (*XrtFldAllowMaskProc)(Widget w);
typedef Boolean (*XrtFldIsNullProc)(Widget w, String string);
typedef Widget (*XrtFldCreatePopupProc)(Widget w, Arg *copy_args, Cardinal num_args_copy);
typedef Boolean (*XrtFldSetDefaultProc)(Widget w);
typedef String * (*XrtFldGetPickListProc)(Widget w);
typedef Boolean (*XrtFldValidateEnumProc)
	(Widget w, String resource_name, unsigned char value);
typedef Boolean (*XrtFldValidateMaskProc)
	(Widget w, String string, String mask);
typedef Boolean (*XrtFldValidateMaskKeystrokeProc)
	(Widget w, String string, XmTextVerifyCallbackStruct *cbs, String mask, XrtFldMatchMask match);
typedef Boolean (*XrtFldValidateDataTypeProc) (Widget w, String string);
typedef Boolean (*XrtFldValidateDataTypeKeystrokeProc)
	(Widget w, String string, XmTextVerifyCallbackStruct *cbs);
typedef Boolean (*XrtFldValidateRangeProc)
	(Widget w, String string, XrtFldRange range);
typedef int (*XrtFldValidatePickListProc) (Widget w, String string);
typedef XrtFldPopupType (*XrtFldGetDefaultPopupTypeProc)(Widget w);

#if defined (__cplusplus) || defined(c_plusplus)
}
#endif

/*
 * New fields for the Field widget class record
 */
typedef struct {
	XrtFldAllowMaskProc					allow_mask;
	XrtFldConvertKeystrokeProc			convert_keystroke;
	XrtFldConvertValueProc				convert_value;
	XrtFldCounterProc					counter;
	XrtFldCreatePopupProc				create_popup;
	XrtFldEditFormatProc				edit_format;
	XrtFldFormatKeystrokeProc			format_keystroke;
	XrtFldFormatValueProc				format_value;
	XrtFldGetDefaultProc				get_default;
	XrtFldGetInternalValueProc			get_internal_value;
	XrtFldGetPickListProc				get_picklist;
	XrtFldIsNullProc					is_null;
	XrtFldSetDefaultProc				set_default;
	XrtFldSetInternalValueProc			set_internal_value;
	XrtFldGetDefaultPopupTypeProc		get_default_popup_type;
	XrtFldValidateDataTypeProc			validate_datatype;
	XrtFldValidateDataTypeKeystrokeProc	validate_datatype_keystroke;
	XrtFldValidateEnumProc				validate_enum;
	XrtFldValidateMaskProc				validate_mask;
	XrtFldValidateMaskKeystrokeProc		validate_mask_keystroke;
	XrtFldValidatePickListProc			validate_picklist;
	XrtFldValidateRangeProc				validate_range;
} XrtFldProcList;

typedef struct {
	XrtFldProcList				*proc_list;
    XtPointer					extension;
} XrtFieldClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtFldClassRec {
    CoreClassPart			core_class;
    XmPrimitiveClassPart	primitive_class;
    XmTextClassPart 		text_class;
    XrtFieldClassPart		field_class;
} XmXrtFieldClassRec;

externalref XmXrtFieldClassRec xmXrtFieldClassRec;

/*
 *	The Field instance record
 */
typedef struct _XmXrtFieldPart {
	XrtFieldImpl		field;
} XmXrtFieldPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtFldRec {
    CorePart		core;
    XmPrimitivePart	primitive;
    XmTextPart 		text;
    XmXrtFieldPart	field_part;
} XmXrtFieldRec;

/*
 * Allow subclasses to implement methods
 */
extern void XrtFldSetCounterProc(XmXrtFieldWidgetClass, XrtFldCounterProc);
extern void XrtFldSetAllowMaskProc(XmXrtFieldWidgetClass, XrtFldAllowMaskProc);
extern void XrtFldSetConvertKeystrokeProc(XmXrtFieldWidgetClass,
									  XrtFldConvertKeystrokeProc);
extern void XrtFldSetConvertValueProc(XmXrtFieldWidgetClass,
									  XrtFldConvertValueProc);
extern void XrtFldSetFormatKeystrokeProc(XmXrtFieldWidgetClass,
										 XrtFldFormatKeystrokeProc);
extern void XrtFldSetFormatValueProc(XmXrtFieldWidgetClass,
									 XrtFldFormatValueProc);
extern void XrtFldSetEditFormatProc(XmXrtFieldWidgetClass,
								XrtFldEditFormatProc);
extern void XrtFldSetGetDefaultProc(XmXrtFieldWidgetClass,
									XrtFldGetDefaultProc);
extern void XrtFldSetIsNullProc(XmXrtFieldWidgetClass,
								XrtFldIsNullProc);
extern void XrtFldSetSetDefaultProc(XmXrtFieldWidgetClass,
									XrtFldSetDefaultProc);
extern void XrtFldSetGetPickListProc(XmXrtFieldWidgetClass,
									  XrtFldGetPickListProc);
extern void XrtFldSetGetInternalValueProc(XmXrtFieldWidgetClass,
										  XrtFldGetInternalValueProc);
extern void XrtFldSetSetInternalValueProc(XmXrtFieldWidgetClass,
										   XrtFldSetInternalValueProc);
extern void XrtFldSetValidateDataTypeKeystrokeProc(XmXrtFieldWidgetClass,
									   XrtFldValidateDataTypeKeystrokeProc);
extern void XrtFldSetValidateDataTypeProc(XmXrtFieldWidgetClass,
										  XrtFldValidateDataTypeProc);
extern void XrtFldSetValidateEnumProc(XmXrtFieldWidgetClass,
									  XrtFldValidateEnumProc);
extern void XrtFldSetValidateMaskKeystrokeProc(XmXrtFieldWidgetClass,
									   XrtFldValidateMaskKeystrokeProc);
extern void XrtFldSetValidateMaskProc(XmXrtFieldWidgetClass,
									  XrtFldValidateMaskProc);
extern void XrtFldSetValidateRangeProc(XmXrtFieldWidgetClass,
									   XrtFldValidateRangeProc);
extern void XrtFldSetValidatePickListProc(XmXrtFieldWidgetClass,
										   XrtFldValidatePickListProc);
extern void XrtFldSetCreatePopupProc(XmXrtFieldWidgetClass, 
									 XrtFldCreatePopupProc);
extern void XrtFldSetGetDefaultPopupTypeProc(XmXrtFieldWidgetClass,
									XrtFldGetDefaultPopupTypeProc);

#endif /* _FieldP_h */
