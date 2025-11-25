/*
 * attr.h -- Attribute value definitions and operations
 * $Header: /u/28/pt/src/pe/RCS/attr.h,v 1.1 91/01/21 15:38:06 george Exp $
 */
/* 
 **********************************************************
 *                                                        *
 * Copyright (c) 1990, Electronic Tools, Inc.             *
 *                                                        *
 * This medium contains data which are                    *
 * proprietary to Electronic Tools, Inc. (ETI).           *
 *                                                        *
 * These contents are provided under the standard         *
 * ETI software license, which limits ETI liability and   *
 * prohibits the unauthorized resale or distribution      *
 * of the contents outside of the buyer's organization.   *
 *                                                        *
 **********************************************************
 */

/* Don't include more than once */
#ifndef ATTR_H
#define ATTR_H

#ifndef NUM_ATTR_WORDS 
#define NUM_ATTR_WORDS 1
typedef unsigned int ATTR_VAL [NUM_ATTR_WORDS];
#endif

/*
 * Macros for operating on ATTR_VALs
 */
#if 0
/* This is the 4-byte ATTR_VAL version */
#define ATTR_ELEMENT_SIZE 8
#define ATTR_OP1(dest,op,src) \
	(dest) [0] op (src) [0]; \
	(dest) [1] op (src) [1]; \
	(dest) [2] op (src) [2]; \
	(dest) [3] op (src) [3];

#define ATTR_OP1_CONST(dest,op,value) \
	(dest) [0] op (value); \
	(dest) [1] op (value); \
	(dest) [2] op (value); \
	(dest) [3] op (value);

#define ATTR_OP2(dest,src1,op,src2) \
	(dest) [0] = (src1) [0] op (src2) [0]; \
	(dest) [1] = (src1) [1] op (src2) [1]; \
	(dest) [2] = (src1) [2] op (src2) [2]; \
	(dest) [3] = (src1) [3] op (src2) [3];

#define ATTR_TEST_SIMPLE_CONST(src1,test,src2,and_or) \
	( \
	  ((src1) [0] test (src2)) and_or \
	  ((src1) [1] test (src2)) and_or \
	  ((src1) [2] test (src2)) and_or \
	  ((src1) [3] test (src2)) \
	  )

#define ATTR_TEST_SIMPLE(src1,test,src2,and_or) \
	( \
	  ((src1) [0] test (src2) [0]) and_or \
	  ((src1) [1] test (src2) [1]) and_or \
	  ((src1) [2] test (src2) [2]) and_or \
	  ((src1) [3] test (src2) [3]) \
	  )

#define ATTR_TEST_CONST(src1,op,src2,test,value,and_or) \
	( \
	  (((src1) [0] op (src2) [0]) test (value)) and_or \
	  (((src1) [1] op (src2) [1]) test (value)) and_or \
	  (((src1) [2] op (src2) [2]) test (value)) and_or \
	  (((src1) [3] op (src2) [3]) test (value)) \
	  )

#define ATTR_TEST_VAR(src1,op,src2,test,value,and_or) \
	( \
	  (((src1) [0] op (src2) [0]) test (value) [0]) and_or \
	  (((src1) [1] op (src2) [1]) test (value) [1]) and_or \
	  (((src1) [2] op (src2) [2]) test (value) [2]) and_or \
	  (((src1) [3] op (src2) [3]) test (value) [3]) \
	  )
#endif

/* This is the 1-word ATTR_VAL version */
#define ATTR_ELEMENT_SIZE 32
#define ATTR_OP1(dest,op,src) \
	(dest) [0] op (src) [0];

#define ATTR_OP1_CONST(dest,op,value) \
	(dest) [0] op (value);

#define ATTR_OP2(dest,src1,op,src2) \
	(dest) [0] = (src1) [0] op (src2) [0];

#define ATTR_TEST_SIMPLE_CONST(src1,test,src2,and_or) \
	( \
	  ((src1) [0] test (src2)) \
	  )

#define ATTR_TEST_SIMPLE(src1,test,src2,and_or) \
	( \
	  ((src1) [0] test (src2) [0]) \
	  )

#define ATTR_TEST_CONST(src1,op,src2,test,value,and_or) \
	( \
	  (((src1) [0] op (src2) [0]) test (value)) \
	  )

#define ATTR_TEST_VAR(src1,op,src2,test,value,and_or) \
	( \
	  (((src1) [0] op (src2) [0]) test (value) [0]) \
	  )

#endif /* ATTR_H */
