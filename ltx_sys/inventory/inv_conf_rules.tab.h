#define INTEGER 257
#define REVISION 258
#define IDENTIFIER 259
#define HWCOMPONENT 260
#define HW_ARRAY 261
#define HW_INSTANCE 262
#define IU 263
#define KEYWORD_BEGIN 264
#define KEYWORD_END 265
#define KEYWORD_IF 266
#define KEYWORD_ELSE 267
#define KEYWORD_ENDIF 268
#define KEYWORD_ALL 269
#define KEYWORD_NEXT 270
#define KEYWORD_TM_CHANNELS 271
#define KEYWORD_CRATE_CHANNELS 272
#define HEAD 273
#ifdef YYSTYPE
#undef  YYSTYPE_IS_DECLARED
#define YYSTYPE_IS_DECLARED 1
#endif
#ifndef YYSTYPE_IS_DECLARED
#define YYSTYPE_IS_DECLARED 1
typedef union                /* These are the types that yylval can take on */
    {
        DB_INFO dbinfo;       /* Information regarding interaction with
                               * the IU databases */
        IU_DATA *iu;          /* An IU object */
        RANGE *range;         /* A single range */
        GENERIC_LIST *list;   /* A linked list of data (usually RANGE's) */
        CONFIG_BOARD *board;  /* A board (used to query the board database) */
        INT integer;          /* Just about everything else */
        TEXT * string;       /* A string (really!) */
        CHAN_SET *chanset;
    } YYSTYPE;
#endif /* !YYSTYPE_IS_DECLARED */
extern YYSTYPE yylval;
