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
static char sccsid_h[] = "@(#)fallback_resources.h	1.7 98/01/15 KL Group Inc.";
#endif

static char *fallback_resources[] = {

"! tab to next field, not to next tabgroup",
"Form*.navigationType: exclusive_tab_group",
"Form*.XmLabel.alignment: ALIGNMENT_END",
"Form*.background: #95AECC",
"Form*.OK_button.background: #DBAFA7",
"Form*.Help_button.background: #DBAFA7",
"Form*.Cancel_button.background: #DBAFA7",
"Form*.birthLabel.labelString: Date of Birth:",
"Form*.firstnameLabel.labelString: First Name:",
"Form*.lastnameLabel.labelString: Last Name:",
"Form*.sexLabel.labelString: Sex:",
"Form*.prefixLabel.labelString: Prefix:",
"Form*.titleLabel.labelString: Title:",
"Form*.homephoneLabel.labelString: Home Phone:",
"Form*.officephoneLabel.labelString: Office Phone:",
"Form*.startdateLabel.labelString: Start Date:",
"Form*.salaryLabel.labelString: Salary:",
"Form*.prompt.labelString: ",
"Form*.prompt.background: Light Steel Blue",
"Form*.prompt.alignment: alignment_center",
"Form*.columns: 16",
"",
"!! color setting",
"Form*.prefix.field.background: midnight blue",
"Form*.prefix.field.foreground: white",
"",
"Form*.sex.field.background: midnight blue",
"Form*.sex.field.foreground: white",
"",
"Form*.lastname.background: midnight blue",
"Form*.lastname.foreground: white",
"",
"Form*.birth.background: midnight blue",
"Form*.birth.foreground: white",
"",
"Form*.firstname.background: midnight blue",
"Form*.firstname.foreground: white",
"",
"Form*.title.field.background: midnight blue",
"Form*.title.field.foreground: white",
"Form*.title.field.xrtFldPromptString: Enter your title",
"",
"Form*.homephone.background: midnight blue",
"Form*.homephone.foreground: white",
"",
"Form*.officephone.background: midnight blue",
"Form*.officephone.foreground: white",
"",
"Form*.startdate.background: midnight blue",
"Form*.startdate.foreground: white",
"",
"Form*.salary.background: midnight blue",
"Form*.salary.foreground: white",
"",
"!!context setting",
"",
"Form*.fontList: -adobe-helvetica-bold-r-normal--14-140-75-75-p-82-iso8859-1",
"",
"Form*.prefix.field.xrtFldPickList: Mr.,Mrs.,Miss,Ms.",
"Form*.prefix.field.fontList: 9x15",
"Form*.prefix.field.xrtFldPromptString: Enter Mr., Mrs., Miss or Ms.",
"",
"Form*.sex.field.xrtFldPickList: Male,Female",
"Form*.sex.field.fontList: 9x15",
"Form*.sex.field.xrtFldPromptString: Male or Female",
"Form*.sex.xrtSpinArrowLayout: ARROWS_END",
"",
"Form*.lastname.fontList: 9x15",
"Form*.lastname.xrtFldPromptString: Enter your last name.",
"Form*.lastname.xrtFldAllowNull: false",
"Form*.lastname.xrtFldErrorString: You must enter your name.",
"",
"Form*.firstname.fontList: 9x15",
"Form*.firstname.xrtFldPromptString: Enter your first name.",
"Form*.firstname.xrtFldAllowNull: false",
"Form*.firstname.xrtFldErrorString: You must enter your name.",
"",
"Form*.birth.fontList: 9x15",
"Form*.birth.xrtFldMask: @@/@@/@@@@",
"Form*.birth.value: mm/dd/yyyy",
"Form*.birth.xrtFldDisplayFormatString: MM/DD/YYYY",
"Form*.birth.xrtFldEnterFormatList: MM/DD/YYYY",
"Form*.birth.xrtFldPromptString: Enter mm/dd/yyyy.",
"",
"Form*.title.field.xrtFldPickList: President,Vice President,Manager,Engineer",
"Form*.title.field.xrtFldDefaultValue: Engineer",
"Form*.title.field.fontList: 9x15",
"",
"!*.homephone.xrtFldDefaultValue: (416) 999-1333",
"Form*.homephone.fontList: 9x15",
"Form*.homephone.xrtFldMask: (@@@) @@@-@@@@",
"Form*.homephone.value: (___) ___-____",
"Form*.homephone.xrtFldPromptString: Enter your home phone number.",
"",
"!*.officephone.xrtFldDefaultValue: 227-1555 Ext.999",
"Form*.officephone.fontList: 9x15",
"Form*.officephone.xrtFldMask: @@@-@@@@ Ext.@@@",
"Form*.officephone.value:  ___-____ Ext.___",
"Form*.officephone.xrtFldPromptString: Enter your office phone number.",
"",
"Form*.startdate.fontList: 9x15",
"Form*.startdate.xrtFldMask: @@/@@/@@@@",
"Form*.startdate.xrtFldDisplayFormatString: MM/DD/YYYY",
"Form*.startdate.xrtFldEnterFormatList: MM/DD/YYYY",
"Form*.startdate.xrtFldPromptString: Enter mm/dd/yyyy.",
"",
"Form*.salary.xrtFldDisplayFormat: format_currency",
"Form*.salary.xrtFldDecimalPlaces: 0",
"Form*.salary.fontList: 9x15",
"",
"Form*.Help.*.fontList: \
	-*-new century schoolbook-medium-r-normal-*-140-*=roman,\
	-*-new century schoolbook-medium-i-normal-*-140-*=italic,\
	-*-new century schoolbook-bold-r-normal-*-140-*=bold,\
	-*-symbol-medium-r-normal-*-140-*=symbol",
"Form*.aboutXRTfield.fontList: \
	-*-new century schoolbook-medium-r-normal-*-140-*=roman,\
	-*-new century schoolbook-medium-i-normal-*-140-*=italic,\
	-*-new century schoolbook-bold-r-normal-*-140-*=bold,\
	-*-symbol-medium-r-normal-*-140-*=symbol",

"! File Menu",
"Form*.File_cascade.mnemonic:								F",
"Form*.Exit_button.mnemonic:								X",
"Form*.Exit_button.accelerator:								Ctrl<Key>X",
"Form*.Exit_button.acceleratorText:							Ctrl+X",

"! Help Menu",
"Form*.Help_cascade.mnemonic:								H",

NULL,
};

