/*lex_defs.h - The declaration part of the original lex.h */

/*******************************************************************************
 *  LEX_DEFS.H
 *
 *  Cadence header file:    defines lexical data types and constants
 *
 *  Copyright (c) 1982 - 1998 by LTX Corporation
 *******************************************************************************
 */
  
/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *
 *  05-16-02    phu     Removed ALIGN_WORD/ALIGN_BYTE from struct defs
 *  96-03-16    Ken     Added O_RPT_SUBTRACT type to represent rpt ucodes
 *  03-30-94    alski   Added ALIGN_WORD to structs.
 *  18-May-90    JHP  : Added ? mark operator for conformant array declarations
 *  02-Oct-89    NDG  : Added L_TMID.   
 *  17-Mar-89    DAW  : Added K_EXECUTE for vms20 syntax support.
 *  04-mar-89    NDG  : Added K_static,
 *                      BEGIN_static, K_END_static    - For blocks of private  -- end_private
 *  19-Oct-88    JTM  : Added a check opcode to generate run time check instruction
 *  24-JUN-88    JTM  : Added an illegal character token for error reporting illegal characters
 *  07-JUN-88    JTM  : Added keyword definitions for declaration blocks:
 *                      BEGIN_GLOBAL, K_END_GLOBAL      - For blocks of global -- end_global
 *                      BEGIN_LOCAL, K_END_LOCAL        - for blocks of local -- end_local
 *                      BEGIN_STATIC, K_END_STATIC      - for blocks of static -- end_static
 *                      BEGIN_CONST, K_END_CONST        - for blocks of cont -- end_const
 *                      BEGIN_MODE, K_END_MODE          - for blocks of mode -- end_mode
 *                      VARIABLE_DECLARATION            - for a declaration dependant upon scoping of the above storage classes
 *  13-may-88    NDG  : add K_ROUND , ROUND_OP 
 *  12-may-88    NDG  : add TypeCast operators 
 *  19-apr-88    NDG  : add K_SHORT 
 *******************************************************************************
 */


#ifndef LEX_DEFS_H 
#define LEX_DEFS_H 

#include "include/ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
extern "C" {
#endif

typedef WORD UNIT_VAL;  /* unit identifier values */
typedef WORD LEX_VAL;   /* lexical token value    */

/* structure of entries in the predefined token tables */
typedef struct
    {
    const char    *name;
    LEX_VAL type;
    }
DEF_TAB;


/* lexical token types (legal values for a LEX_VAL) */
#define K_ABORT                     1  
#define K_AND                       2  
#define K_ARE                       3  
#define K_ARRAY                     4  
#define K_AT                        5  
#define K_BEGIN                     6  
#define K_BODY                      7  
#define K_BOOLEAN                   8  
#define K_BREAK                     9  
#define K_BY                        10 
#define K_CADENCE                   11 
#define K_CLEAR                     12 
#define K_CLOCK                     13 
#define K_CLOSE                     14 
#define K_CONNECT                   15 
#define K_CONST                     16 
// gap
#define K_DEFINE                    19 
#define K_DEF_FCT                   20 
#define K_DEF_FMT                   21   
#define K_DEF_PIN                   22 
#define K_DEF_HDR                   23 
#define K_DEFINE_PM_TIMELINE        24 
#define K_DISABLE                   25 
#define K_DISCARD                   26 
#define K_DISCONNECT                27 
#define K_DIV                       28 
#define K_DO                        29 
#define K_DOUBLE                    30 
#define K_DOWNGRADE                 31 
#define K_DOWNTO                    32 
// gap
#define K_DUMP                      36 
#define K_ELSE                      37 
#define K_ELSEIF                    38 
#define K_ENABLE                    39 
#define K_END                       40 
#define K_END_BODY                  41 
#define K_END_CONST                 42 
// gap
#define K_END_ENUM                  45 
#define K_END_FOR                   46 
#define K_END_GLOBAL                47 
#define K_END_IF                    48 
#define K_END_LOCAL                 49 
#define K_END_MODE                  50 
// gap
#define K_END_static               52  
#define K_END_STATIC                53 
#define K_END_TEST                  54 
#define K_END_TIMELINE              55 
#define K_END_WHILE                 56 
#define K_ERROR                     57 
#define K_EXOR                      58 
#define K_FALSE                     59 
#define K_FLOAT                     60 
#define K_FOR                       61 
#define K_FUNCTION                  62 
#define K_GATE                      63 
#define K_GENERATE                  64 
#define K_GET                       65 
#define K_GLOBAL                    66 
#define K_GOTO                      67 
#define K_GPIB                      68 
#define K_GROUP                     69 
#define K_HALT                      70 
#define K_IF                        71 
#define K_INPUT                     72 
#define K_IN                        73 
#define K_INITIALIZE                74 
#define K_INTEGER                   75 
#define K_INTERRUPT                 76 
#define K_IN_OUT                    77 
#define K_IS                        78 
#define K_LIST                      79 
#define K_LISTEN                    80 
#define K_LOAD                      81 
#define K_LOCAL                     82 
#define K_LOCK                      83 
#define K_MAIN                      84 
#define K_MAP                       85 
#define K_MASK                      86 
#define K_MEASURE                   87 
#define K_MOD                       88 
#define K_MODE                      89 
#define K_MODULE                    90 
#define K_MOVE                      91 
// gap
#define K_NEXT                      93 
#define K_NIL                       94 
#define K_NOT                       95 
#define K_NULL                      96 
#define K_OF                        97 
#define K_OPEN                      98 
#define K_OR                        99 
#define K_OUT                       100
#define K_PATTERN                   101 
#define K_POLL                      102
#define K_PREPARE                   103
#define K_PRESCALE                  104
#define K_PRINT                     105 
#define K_static                   106 
#define K_PROCEDURE                 107
#define K_MACRO_BEGIN               108 /* These are out-of-order, but they fit */
#define K_MACRO_END                 109 /* in an existing hole in the list.     */
#define K_PULSE                     110
#define K_PUT                       111
#define K_READ                      112
#define K_RESET                     113
#define K_RETURN                    115
#define K_SEND                      116
#define K_SET                       117
#define K_SHORT                     118
#define K_START                     119
#define K_STATIC                    120
#define K_STEP                      121
#define K_STOP                      122
#define K_STORE                     123
#define K_STRING                    124
#define K_TALK                      125
#define K_TEST                      126
#define K_THEN                      127
#define K_TO                        128
#define K_TRUE                      129
#define K_UNMASK                    130
#define K_UNSHARED                  131
#define K_UNSIGNED                  132
#define K_UPGRADE                   133
#define K_USE                       134
#define K_VP_ACC                    135
#define K_WAIT                      136
#define K_WHILE                     137
#define K_WORD                      138
#define K_WRITE                     139
// gap
#define K_EXECUTE                   141

#define K_CREATE                    142
#define K_ADD                       143
#define K_COMPILE                   144
#define K_SELECT                    145
#define K_UFLOW                     146
#define K_PASS                      147
#define K_QUEUE_SAFE                148
#define K_QUEUE                     149
#define K_UNLOAD                    150
#define K_XOR                       151            

#define LAST_K                      151         /* equal to last keyword */ 

#define O_COLON                 152         /* :  */
#define O_COMMA                 153         /* ,  */
#define O_DOT                   154         /* .  */
#define O_DOTDOT                155         /* .. */
#define O_EQUAL                 156         /* == */
#define O_GETS                  157         /* =  */
#define O_GREAT                 158         /* >  */
#define O_GREATEQ               159         /* >= */
#define O_LBRACK                160         /* [  */
#define O_LESS                  161         /* <  */
#define O_LESSEQ                162         /* <= */
#define O_LPAREN                163         /* (  */
#define O_MINUS                 164         /* -  */
#define O_NOTEQ                 165         /* <> */
// gap
#define O_SQUOTE                167         /* '  */
#define O_PLUS                  168         /* +  */
#define O_ROUND                 169         /* round  */
#define O_PTRTO                 170         /* @  */
#define O_RBRACK                171         /* ]  */
#define O_RPAREN                172         /* )  */
#define O_SEMI                  173         /* ;  */
#define O_SLASH                 174         /* /  */                                             
#define O_ILLEGAL_CHAR          175         /* any character not recognized by the token-scanner */
#define O_TIMES                 176         /* *  */
#define O_AND                   177         /* &  */
#define O_ADA_COMM              178         /* -- */
#define O_BAR                   179         /* |  */
#define O_EXCL_POINT            180         /* !  */
#define O_TILDE                 181         /* ~  */
#define O_UP_HOINK              182         /* ^  */
#define O_LESS_LESS             183         /* << */
#define O_GREAT_GREAT           184         /* >> */
#define O_LDASH_ARROW           185         /* <- */ 
#define O_RDASH_ARROW           186         /* -> */
#define O_PERCENT               187         /* %  */
#define O_RCURLY_BRACE          188         /* }  */ 
#define O_LCURLY_BRACE          189         /* {  */
#define O_LESS_COLON            190         /* <: */ 
#define O_COLON_LESS            191         /* :> */
// gap
#define O_CHECK                 193         /* Inserted to check array bounds */
#define O_QUESTION              194         /* ? */
#define O_RPT_SUBTRACT          195         /* subtraction of rpt offset */


#define LAST_O                  200

/* Different names for the operators (so they can be changed
 *  easily) 
 */ 
#define IO_FLAGS_OP             O_EXCL_POINT 
#define IO_FORMAT_OP            O_COLON
#define BIT_OR_OP               O_BAR 
#define BIT_AND_OP              O_AND
#define BIT_NOT_OP              O_TILDE
#define BIT_LSHIFT_OP           O_LESS_LESS
#define BIT_RSHIFT_OP           O_GREAT_GREAT
#define BIT_LROTATE_OP          O_LDASH_ARROW
#define BIT_RROTATE_OP          O_RDASH_ARROW
#define BIT_XOR_OP              O_PERCENT
#define BOOL_OR_OP              K_OR 
#define BOOL_AND_OP             K_AND 
#define BOOL_NOT_OP             K_NOT 
#define BOOL_XOR_OP             K_XOR
#define NEGATE_OP               X_NEGATE
#define ADD_OP                  O_PLUS 
#define SUBTRACT_OP             O_MINUS 
#define RPT_SUBTRACT_OP         O_RPT_SUBTRACT
#define MULTIPLY_OP             O_TIMES 
#define DIVIDE_OP               O_SLASH 
#define MOD_OP                  K_MOD 
#define POWER_OP                O_UP_HOINK
#define EQUALITY_OP             O_GETS 
#define OLD_EQUALITY_OP         O_EQUAL
#define GREAT_OP                O_GREAT 
#define GREATEQ_OP              O_GREATEQ 
#define LESS_OP                 O_LESS 
#define LESSEQ_OP               O_LESSEQ
#define NOTEQ_OP                O_NOTEQ
#define INCLUSION_OP            K_IN
#define LLIST_OP                O_LESS_COLON
#define RLIST_OP                O_COLON_LESS
#define ASSIGNMENT_OP           O_GETS
#define SHORT_OP                K_SHORT
#define INTEGER_OP              K_INTEGER
#define WORD_OP                 K_WORD
#define LWORD_OP                K_UNSIGNED
#define FLOAT_OP                K_FLOAT
#define DOUBLE_OP               K_DOUBLE
#define ROUND_OP                O_ROUND
#define CHECK_OP                O_CHECK                                                                
#define CONF_ARR_OP             O_QUESTION 

/*  synthesized lexemes */

#define X_SETCON                201 
#define X_LISTCON               202


#define X_END_PROC              205
#define X_PROC                  206
#define X_DIGPAT                207
#define X_END_DIGPAT            208
#define X_NEGATE                209
                               
#define L_EOF                   210
#define L_EOL                   211
                               
#define X_MAX_TOK               212

/*  NOTE: all lexical values which use curval must be 
 *  below here to enable pushdown on back_tok
 *  L_IDENT MUST! be first
 */
#define L_IDENT                 212
#define L_BCON                  213
#define L_FCON                  214
#define L_DCON                  215
#define L_WCON                  216
#define L_ICON                  217
#define L_UCON                  218
#define L_SCON                  219
#define L_TMID                  220      
#define L_ECON                  221         /* enum entry constant */

/*  Code generator generates labels in the symbol table */

#define L_LABEL                 223

/* Special values for statements */ 
#define AP_WRITE                230 
#define AP_READ                 232 
#define PROC_CALL               234         /* Built in Procedure */
#define FUNC_CALL               236         /* Built in Function */
#define USER_PROC_CALL          238 
#define USER_FUNC_CALL          240
#define GENERATE_TRAP           242         /* Force a specific trap */
#define USE_HDWR                244         /* hardware use statement */
#define USE_MODULE              246         /* module use statement */
        
#define BEGIN_STATIC            247         /* begin of a local -- end_local pair */
#define BEGIN_GLOBAL            248         /* begin of a global -- end_global pair */
#define BEGIN_CONST             249         /* begin of a const -- end_const pair */
#define BEGIN_MODE              250         /* begin of a mode -- end_mode pair */
// gap
#define BEGIN_LOCAL             252         /* begin of a local -- end_local pair */
#define VARIABLE_DECLARATION    253         /* Any declaration statement that is only legal within the above context */

#define BEGIN_static           254         /* begin of a private -- end_private pair */

#define NON_EXEC_STMT           255         /* non-executable instruction */
#define CAD_MOD_DECL            256         /* cadence mod type decl stmt */
#define USER_QUEUE_CALL         257         /* Like USER_PROC_CALL but for background */
#define MTP_CALL                259
    
/* Test method, class, enum, struct token types */

#define TMETHOD_MOD_DECL        260         /* test method module declaration */
#define BEGIN_TMETHOD_ARGS      261         /* begin test method args declaration */
#define END_ARGS                262         /* end args block */

#define BEGIN_CLASS             263         /* begin class declaration */
#define END_CLASS               264         /* end class declaration */
#define DISPLAY_DIRECTIVE       265         /* display directive */
#define BEGIN_STRUCT            266         /* begin of struct/end_struct pair */
#define END_STRUCT              267         /* end of struct/end_struct pair */
#define CONST_STRUCT_FIELD      268         /* const structure field */
#define BEGIN_ENUM              269         /* begin of enum/end_enum declaration */
#define ENUM_ENTRY              270         /* begin of enum/end_enum declaration */

#define SERVICE_FUNC_CALL       271         /* enVision service func call */
#define SERVICE_PROC_CALL       272         /* enVision service proc call */

#define TMETHOD_PHASE_DEF       273         /* Define concurrent test phase support */

/* Special id token types */

#define I_PIN                   400
#define I_MULTISITE             401
#define I_STRUCT                402
#define I_END_STRUCT            403
#define I_TEST_METHOD           404
#define I_FOR_EACH              405
#define I_ARGS                  406
#define I_END_ARGS              407
#define I_CLASS                 408
#define I_END_CLASS             409
#define I_DISPLAY               410
#define I_ALLOCATE              411
#define I_DEALLOCATE            412
#define I_PIN_GROUP             413
#define I_OBJECT                414
#define I_RUNTIME               415
#define I_ENUM                  416
#define I_PHASES                417

#ifdef  _LTX_CXX
	   }
#endif

#endif  /* LEX_DEFS_H */
