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


#define _DATABASE_H

#if defined(_DATABASE_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)database.h	5.3	00/03/22	KL Group Inc.";
#endif

#define DB_PHOTO		"Photo"
#define DB_NAME_LAST	"Last Name"
#define DB_NAME_FIRST	"First Name(s)"
#define DB_NAME_LAST_PREV "Previous Last Name"
#define DB_NAME_PREFIX	"Prefix"
#define DB_SEX			"Sex"
#define DB_PHONE_HOME	"Home Phone"
#define DB_DATE_BIRTH	"Date of Birth"
#define DB_ASTRO_SIGN	"Astrological Sign"
#define DB_HOBBIES		"Interests/\nActivities"

#define DB_JOB_TITLE	"Title"
#define DB_SALARY		"Salary"
#define DB_PHONE_JOB	"Extension"
#define DB_EMAIL		"Email"
#define DB_DATE_START	"Start Date"

typedef struct {
	char	*field_name;
	int		data_type;	/* data_type of this field */
	Boolean	summary;	/* is this field a part of the summary */
	Boolean	multiline;  /* is the data multiline in nature */
	/* Form layout information */
	int detail_row;
	int detail_column;
	int span_rows;		/* number of rows to span    */
	int span_columns;   /* number of columns to span */
	Boolean data_field; /* Yes/ No */
} db_t;


#ifndef _DATABASE_C

extern db_t db[];
extern int db_num_fields;

#endif /* not DATABASE_C */





