/******************************************************************************
 *

 *
 *          Copyright (c) 1990-2005 Macrovision Europe Ltd. and/or Macrovision Corporation. All Rights Reserved.
 *      This software has been provided pursuant to a License Agreement
 *      containing restrictions on its use.  This software contains
 *      valuable trade secrets and proprietary information of
 *      Macrovision Corporation and is protected by law.  It may
 *      not be copied or distributed in any form or medium, disclosed
 *      to third parties, reverse engineered or used in any manner not
 *      provided for in said License Agreement except with the prior
 *      written authorization from Macrovision Corporation.
 ******************************************************************************
 *
 *      Description:    Used to generate lm_new.o/.obj and by license-
 *                      generators.
 *
 *      Once the kit is "built" (using make or nmake) this file is no longer 
 *	needed, but should be stored somewhere safe.
 *
 *	Set the following values:
 *      VENDOR_KEY1-5 		Provided by Macrovision Corporation.
 *      VENDOR_NAME 		If not evaluating, set to vendor name.
 *      LM_SEED1-3 			Make up 3 32-bit numbers, (or use 
 *				'lmrand1 -seed' to make up), keep secret, safe, 
 *				and never change.  
 *	TRL_KEY1-2 		Provided by Macrovision if TRL used.
 *      LM_STRENGTH: 		If using TRL, set to desired length 
 *
 *	Upgrading: 		from version older than 8.1: Copy your 
 *				ENCRYPTION_SEEDs from the old lm_code.h file.
 *				Make sure LM_STRENGTH matches, if you were
 *				using LM_STRENGTH
 */

#ifndef LM_CODE_H
#define LM_CODE_H
#include "lm_trl.h"

/*
 * The first two encryption seeds are taken from the existing v6.1 lm_code.h.
 * This is required for backward compatibility.
 * Two additional encryption seeds, seeds 3 and 4, are added to fulfill the v10.x requirements.
 */
#define ENCRYPTION_SEED1 0x12031961
#define ENCRYPTION_SEED2 0x10261960
#define ENCRYPTION_SEED3 0xa2ef5b81
#define ENCRYPTION_SEED4 0x2a57b0c9

/*
 * 	Vendor keys:   		Enter keys received from Macrovision.
 *				Changing keys has NO impact on license files 
 *				(unlike LM_SEEDs).
 */
#define VENDOR_KEY1 0x5b40bf20 
#define VENDOR_KEY2 0x3d6316fb 
#define VENDOR_KEY3 0x85c9f435
#define VENDOR_KEY4 0x7a146b60 
#define VENDOR_KEY5 0x272568db
/*
 * 	Vendor name.  		Leave "demo" if evaluating.  Otherwise,
 *			 	set to your vendor daemon name.
 */
#define VENDOR_NAME "LTXD"	
/* 
 * 	Private SEEDs: 		Make up 3, 8-hex-char numbers, replace and 
 *				guard securely.  You can also use the command
 *				'lmrand1 -seed' to make these numbers up.
 */
/* Note: LM_SEED keys were not used in v6.1 releases. These are new in v10.x releases for FlexNet requirements. */
#define LM_SEED1 0x22f2af00
#define LM_SEED2 0xfb0f9f84
#define LM_SEED3 0xb56cb731
/*
 *	Pick an LM_STRENGTH:   	
 */
#define LM_STRENGTH LM_STRENGTH_LICENSE_KEY
/* 	
 *			       	LM_STRENGTH Options are
 *			       	LM_STRENGTH_DEFAULT:
 *			      	 Public key protection unused. Use SIGN= 
 *			      	 attribute. sign length = 12
 *			       	TRL: 
 *			       	LM_STRENGTH_113BIT, LOW:   sign length= 58 chars
 *			       	LM_STRENGTH_163BIT, MEDIUM:sign length= 84 chars
 *			       	LM_STRENGTH_239BIT, HIGH:  sign length=120 chars
 *				Pre-v7.1:
 *			       	LM_STRENGTH_LICENSE_KEY:   Use old license-key.
 *			       	If you're upgrading from 
 *			       	pre-v7.1, and want no changes, set this to 
 *			       	LM_STRENGTH_LICENSE_KEY.   
*/
/*
 *	TRL Keys:		Provided by Macrovision Corporation, if TRL is used.
 * 				Be sure to set LM_STRENGTH to 
 * 				LM_STRENGTH_DEFAULT, above, if TRL_KEYs are zero.
 */
#define TRL_KEY1    0x0
#define TRL_KEY2    0x0


#include "lm_code2.h"
#endif /* LM_CODE_H */
