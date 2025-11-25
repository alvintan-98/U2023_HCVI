/*
**  This source file is the property of LTX Corporation.
**    Copyright 1995, LTX Corporation, Westwood, MA.
**
**
** Defines and structs for use internal use of the aws driver
** all other sub systems should use aws_ops.h.
**
** Revision History:
**
**  04-04-02    phud        Removed ALIGN_WORD macros from struct def's.
**  96-16-96    ctucker     Created file.
*/
#pragma once

#include "rrt.h"
#include "aws_ops.h"

extern VOID aws_init(DEV_ENT *dev);

/* per head data */
typedef struct
	{
        WORD default_addr[1];/*default gpib addr*/ 
        WORD act_aws;/*active aws*/
        WORD *ss_table;
        AWS_STATE *acs[1];/* aws current state */
	}AWS_DATA;


/* driver data space */
typedef struct
	{
            WORD *ap; /* ptr to aws action packet */
            WORD *tc_buf; /*ptr to buf for sending data up to TC*/
            WORD act_head;
            WORD assigned_heads;
            WORD hw_config;  /* the result of invnetroy */
            WORD crrnt_head; /* indicats which aws2k is initializes */
            AWS_DATA aws_data[3];
	}AWS_DATA_SPACE;


/* headers for downloading waveforms */
typedef struct
	{
		FLOAT int_clock_period;
		FLOAT offset;
		FLOAT signal_amp;
		FLOAT noise_amp;
		FLOAT noise_bandwidth;
		FLOAT filter;
		WORD  trigger_mode;
		WORD reserved1;/* 2 bytes */
		LWORD reserved2;/* 4 bytes */
	} AWS_MAIN_HEADER;
	

typedef struct
	{
		WORD  segment_type;
		LWORD segment_length;
		LWORD reserved;
	} AWS_DATA_HEADER;



typedef struct
	{
	LWORD version;
	LWORD samples;
	FLOAT int_clock_period;
	FLOAT offset;
	FLOAT amp;
	FLOAT noise_amp;
	FLOAT noise_bandwidth;
	FLOAT filter;
	WORD  trigger;
	WORD reserved1;/* 2 bytes */
	LWORD reserved2;/* 4 bytes */
	} AWS_PRESCALE_HEADER;


