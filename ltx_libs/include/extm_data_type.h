/*
 * extm_data_type.h
 *
 * 01-09-12	duan	Initial implementation.  Contain data types used by EXTm syntax parser
 *
 */ 


/*
 * Following data come from symbol_defs.h file
 *
 */

#define ST_NONE        0x00000000
#define ST_BOOLEAN     0x00000001
#define ST_INTEGER     0x00000002
#define ST_LCOUNT      0x00000002   /* Added for symmetry with other types */
#define ST_SHORT       0x00000004
#define ST_WORD        0x00000008
#define ST_LWORD       0x00000010
#define ST_UNSIGNED    0x00000010   /* retained for compatibility */
#define ST_FLOAT       0x00000020
#define ST_DOUBLE      0x00000040
#define ST_STRING      0x00000080
#define ST_SET         0x00000100
#define ST_LIST        0x00000200   /* WORD list ONLY! */
#define ST_GROUP       0x00000400

