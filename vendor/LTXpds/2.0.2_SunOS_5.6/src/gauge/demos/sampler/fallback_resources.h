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
#define _FALLBACK_RESOURCES_H

#ifdef _SAMPLER_C
static char sccsid_h[] = "@(#)fallback_resources.h	1.12 00/03/22      KL Group Inc.";
#endif

static char *fallback_resources[] = {

"!! General",
"Sampler*.background: #E6E6FA",
"Sampler*.foreground: black",
"Sampler*.XmToggleButton.selectColor: Yellow",
"Sampler*.fontList: -*-helvetica-medium-r-normal--14-140-*-*-*-*-*-*, \
					-*-helvetica-medium-o-normal--14-140-*-*-*-*-*-*=italic, \
					-*-helvetica-bold-r-normal--14-140-*-*-*-*-*-*=bold",
"",										
"! File Menu",
"Sampler*.File_cascade.mnemonic:							F",
"Sampler*.Exit_button.mnemonic:								X",
"Sampler*.Exit_button.accelerator:							Ctrl<Key>X",
"Sampler*.Exit_button.acceleratorText:						Ctrl+X",

"! Help Menu",
"Sampler*.Help_cascade.mnemonic:							H",

"!Image",
#ifdef __VMS
"Sampler*.image_ldial.xrtGaOnImage:     XRTHOME:[SRC.ICONS]DISK_3D_BLUE.XPM",
"Sampler*.image_ldial.xrtGaOffImage:    XRTHOME:[SRC.ICONS]DISK_3D_BLUE2.XPM",
#else
"Sampler*.image_ldial.xrtGaOnImage:	    $XRTHOME/src/icons/disk_3D_blue.xpm",
"Sampler*.image_ldial.xrtGaOffImage:	$XRTHOME/src/icons/disk_3D_blue2.xpm",
#endif

"!Switch",
#ifdef __VMS
"Sampler*.XmXrtGaSwitch.xrtGaImage: XRTHOME:[SRC.ICONS]ARROW3.XPM",
#else
"Sampler*.XmXrtGaSwitch.xrtGaImage:	$XRTHOME/src/icons/arrow3.xpm",
#endif
NULL,
};
