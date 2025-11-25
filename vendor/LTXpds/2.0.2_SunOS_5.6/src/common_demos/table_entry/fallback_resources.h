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
#ifdef NDEBUG
static char sccsid_h[] = "@(#)fallback_resources.h	2.4 00/03/22 KL Group Inc.";
#endif

static char *fallback_resources[] = {

"Table_entry.title: XRT/field - XRT/table demo",

"Table_entry*.background: grey",
"Table_entry*.FontList:      -*-helvetica-bold-r-normal-*-140-*",
"Table_entry*.table.xrtTblBackgroundSeries: (allcells all #7e88ab)(label all #6C7491)",
"Table_entry*.table.xrtTblForegroundSeries: (all all white)",
"Table_entry*.table.xrtTblPixelWidthSeries: (all all VARIABLE)",
"Table_entry*.table.xrtTblCharHeightSeries: (allcells all 2)(label all 1)",
"Table_entry*.table.xrtTblAlignmentSeries:  (label all ALIGNMENT_TOPCENTER)\
                                 (allcells 4 ALIGNMENT_TOPEND)",
"Table_entry*.table.xrtTblBorderTypeSeries: (all all BORDER_IN)(label all BORDER_OUT)",
"Table_entry*.table.xrtTblFrameBorderType:      BORDER_NONE",
"Table_entry*.table.xrtTblFrameShadowThickness: 2",
"Table_entry*.table.xrtTblWidgetShadowSeries: (all all True)",
"Table_entry*.table.xrtTblFontListSeries:          \
        (all all -*-Helvetica-medium-r-*-*-*-140-*-*-*-*-*-*)\
        (label all -*-Helvetica-bold-r-*-*-*-140-*-*-*-*-*-*)",
"Table_entry*.table.xrtTblSetTextCursorPos:     True",

"Table_entry*.dept.background:             #7e88ab",
"Table_entry*.dept.field.background:       #7e88ab",
"Table_entry*.dept.field.foreground:       white",
"Table_entry*.dept.field.columns:          7",
"Table_entry*.dept.field.fontList:         -*-Helvetica-medium-r-*-*-*-140-*-*-*-*-*-*",

"Table_entry*.picklistDlg.title:                Department List",
"Table_entry*.picklistDlg.background:                 grey85",
"Table_entry*.picklistDlg.foreground:                 black",
"Table_entry*.picklistDlg.xrtTblAllowCellResize:      resize_none",
"Table_entry*.picklistDlg.xrtTblBackgroundSeries:     (all all LightGoldenrodYellow)\
                                        (label all #e0e0bc)",
"Table_entry*.picklist.xrtTblBorderTypeSeries:     (all all border_none)(label all border_out)",

/*Note: If these values change then, be sure to modify the deptPicklist array*/
"Table_entry*.picklist.xrtTblCellValues: \
    (Accounting,2311)(Development,1123)(Marketing,8121)\
    (Receiving,2209)(Research,9876)(Sales,2241)(Shipping,2221)",
"Table_entry*.picklist.xrtTblColumnLabels:         Name,Department",
"Table_entry*.picklist.xrtTblFontListSeries:           \
        (all all -*-Helvetica-medium-r-*-*-*-140-*-*-*-*-*-*)\
        (label all -*-Helvetica-bold-r-*-*-*-140-*-*-*-*-*-*)",
"Table_entry*.picklist.xrtTblForegroundSeries:     (all all black)",
"Table_entry*.picklist.xrtTblNumColumns:           2",
"Table_entry*.picklist.xrtTblNumRows:              7",
"Table_entry*.picklist.xrtTblMode:				   MODE_LIST",
"Table_entry*.picklist.xrtTblVisibleRows:          4",
"Table_entry*.picklist.xrtTblPixelWidthSeries:     (all all VARIABLE)",
"Table_entry*.picklist.xrtTblSelectedBackground:   red",
"Table_entry*.picklist.xrtTblSelectedForeground:   yellow",
"Table_entry*.picklist.xrtTblSelectionPolicy:	   SELECT_SINGLE",
"Table_entry*.picklist.xrtTblTrackCursor:          False",
"Table_entry*.picklist.xrtTblTraversableSeries:    (all all False)",

"Table_entry*.cancelLabelString: 					Cancel",
"Table_entry*.okLabelString: 						OK",

"Table_entry*.aboutXRTtable.xrtTblFontListSeries: (all all \
	-*-new century schoolbook-medium-r-normal-*-120-*=roman,\
	-*-new century schoolbook-medium-i-normal-*-120-*=italic,\
	-*-new century schoolbook-bold-r-normal-*-120-*=bold,\
	-*-symbol-medium-r-normal-*-120-*=symbol)",
"Table_entry*.aboutXRTfield.background: 			#6c7491",
"Table_entry*.aboutXRTfield.foreground: 			white",
"Table_entry*.aboutXRTfield.fontList: \
    -*-new century schoolbook-medium-r-normal-*-140-*=roman,\
    -*-new century schoolbook-medium-i-normal-*-140-*=italic,\
    -*-new century schoolbook-bold-r-normal-*-140-*=bold,\
    -*-symbol-medium-r-normal-*-140-*=symbol",

"! File Menu",
"Table_entry*.File_cascade.mnemonic:				F",
"Table_entry*.Print_button.mnemonic:				P",
"Table_entry*.Print_button.accelerator:				Ctrl<Key>P",
"Table_entry*.Print_button.acceleratorText:			Ctrl+P",
"Table_entry*.Exit_button.mnemonic:					X",
"Table_entry*.Exit_button.accelerator:				Ctrl<Key>X",
"Table_entry*.Exit_button.acceleratorText:			Ctrl+X",

"! Help Menu",
"Table_entry*.Help_cascade.mnemonic:				H",

NULL,
};

