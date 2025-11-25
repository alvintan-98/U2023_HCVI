/* ltx2_error.h     - Codes for ltx2 error messages.
 *
 *  Revision History:   
 *  
 *  99-10-21    wbm     Changed BLTIN_CONFLICT to a warning
 *  95-11-14    bkd     Added INVALID_CLAUSE error code.
 *  03-Mar-93   alb     added error code BAD_FORMAT_PAT
 *  16-Oct-92   sherryl Added error codes KEY_FOUND_TWICE, NO_VALUE_ARG
 *  25-Mar-92   Sherryl Added error codes SETUP_NEEDS_VAR_ARG
 *  18-Jul-91   Sherryl Added error codes for multi-site dlog
 *                          TOO_MANY_SITES, KEY_NOT_ALLOWED, ERROR_IN_SITE_KEY
 *  13-JUN-88   JTM     Thought better of adding the block declaration error message, leaving it as
 *                          statement position error to be consistent with other mis-used statements
 *  07-JUN-88   JTM     Added error messages dealing with block declarations
 *  07-JUN-88   JTM     Add error for array base types of different sizes.  This
 *                          happens when arrays of sets, lists or strings are mixed
 *                          in an expression when the base types are of different sizes
 *  31-MAY-88   JTM     Add errors for math exceptions in folding constants
 *  05-MAY-88   NDG     add error BAD_SHORT_CONST .. BAD_LWORD_CONST
 */

/*  
 *   NO_ERROR (0)                   -> a correct statement 
 * < MAX_WARN (200)                 -> Warnings defined in led_errors.h and here 
 * > MAX_WARN (200) && < STMT_ERROR -> Error
 * > STMT_ERROR                     -> Position error (parse ok)
 * 
 */

#define NO_ERROR                0       /* correct statement */ 
 
#define MAX_WARN                200
#define STMT_ERROR              1000

/* warning */

#define UNCLOSED_STMT           1 
#define BLTIN_CONFLICT          2 

/* errors */
#define BAD_DEC_POS             201
#define BAD_DATA_TYPE           202
#define UNDEF_VAR               203
#define NO_LOOP                 204
#define TYPE_CONFLICT           205
#define BAD_EXPRESSION          206
#define DIV_BY_0                207
#define BAD_FLOAT_OP            208
#define BAD_DEVICE              209
#define UNKNOWN_STMT            210
#define MISSING_TOK             211
#define UNKNOWN_ARG             212
#define BAD_LVAL_TYPE           213
#define WRONG_TYPE              214
#define BAD_OPTION              215
#define UNPARSED                216   /* unparsed statement */  
#define MULTIPLY_DEF            217
#define UNKNOWN_TYPE            218
#define UNDEF_PROC              219
#define UNDEF_FUNC              220
#define NOT_A_FUNCTION          221
#define NOT_ARRAY               222
#define BAD_TYPE                223
#define LVAL_ONLY               224
#define MULTIPLE_FW             225
#define MULTIPLE_BASE           226
#define PRECISION_INVALID       227
#define BASE_INVALID            228
#define CONST_ASSIGN            229
#define BAD_PARMDEC_POS         230
#define UNKNOWN_FORMAT          231
#define TYPE_FORMAT_MM          232
#define BAD_NESTING             233
#define BAD_POSITION            234     /* parse error too */
#define BAD_EXEC_POS            235
#define NOT_PROC                236
#define NASTY_BASE              237
#define REAL_BASE               238
#define BAD_NUMBER              239
#define BAD_CHAN_VAL            240
#define NOT_A_PROCEDURE         241
#define STRING_TOO_LONG         242
#define BAD_SET_CONST           243
#define MULTIPLE_PARMS          244
#define NEG_POWER               245
#define BAD_BIF_VAL             246
#define BAD_LIST_TYPE           247
#define NO_LIST_TYPE            248
#define BAD_LIST_CONST          249
#define SIZE_ILLEGAL            250
#define PARM_NOT_DECL           251
#define ARRAY_MUST_BE_LVAL_ERR  252
#define BAD_CONST               253
#define EVEN_ONLY               254
#define POSITIVE_SIZE_REQUIRED  255
#define LINE_WIDTH_INVALID      256
#define FW_INVALID              257
#define BAD_TRAP_LEVEL          258
#define BAD_DUMMY_NAME          259
#define BAD_VP_ACC              260
#define MULTIPLE_TYPES          261
#define UNKNOWN_USE_DEV         262
#define UNKNOWN_USE             263
#define MULTIPLY_DEF_USE        264
#define UNDEFINED_TM            265
#define MISSING_OPTION          266
#define CANT_INIT_ARRAYS        267
#define NO_GROUP_TYPE           268
#define BAD_GROUP_TYPE          269
// gap
#define BAD_FOR_TYPE            275
#define NO_CONST_FOR            276
#define BAD_KEY_NAME            277
#define NO_KEY_NAME             278
#define UNKNOWN_STR_FORMAT      279
#define BAD_SETUP_ARG           280
#define BAD_BOOL_ALPHA_FMT      281
#define BAD_ESC_FORMAT          282
#define UNKNOWN_UNIT            283
#define BAD_PARAM_TYPE          284
#define MISSING_PARAM           285
#define BAD_FUNC_TYPE           286
#define TOO_MANY_PARAMS         287
#define BAD_FFT_LEN             288
#define CANT_USE_MODULE         289
#define INVALID_MODULE          290
#define CIRCULAR_USAGE          291
#define MULTIPLY_DEF_EXT        292
#define DUPLICATE_MODULE        293
#define BAD_MODULE_PATH         294
#define BAD_ARRAY_INDEX         297
#define NEG_OR_ZERO_STEP        298           
#define UNSIGNED_GT_MAX_INT     299     /* Unsigned Num > 2**32 - 1 */      
#define BAD_SHORT_CONST         300
#define BAD_INTEGER_CONST       301
#define BAD_WORD_CONST          302                          
#define BAD_LWORD_CONST         303
#define BAD_FLOAT_RESULT        304     /* Floating point inexact fault */
#define FLOATING_UNDERFLOW      305     /* Floating point underflow */
#define FLOATING_OVERFLOW       306     /* Floating point overflow */
#define FLOATING_OPERAND        307     /* Floating point operand error */             
// gap

#define NEGATIVE_SLICE          309     /* Negative array slice, such as "4:2" */
#define BAD_ARRAY_BASE_SIZE     310     /* Size of elements in array of sets, */
                                        /* lists or strings aren't identical  */

#define MULTIPLY_DEF_C          311
#define BAD_FMT_CHAR            312
#define UNDEF_FMT_CHAR          313
#define UNDEF_DP_CHAN           314
#define BAD_VCTR_FMT            315
#define BAD_HDR_FMT             316
#define BAD_DP_CHAN             317
// gap
#define TOO_FEW_IN_AS_CLAUSE    321
#define WCM_FULL                322
#define REPEATED_CODE           323
#define MULT_OPTION             324
#define ALL_OPTIONS             325
#define GENERIC                 326
// gap
#define UNKNOWN_CLASS           328
#define BAD_ARRAY_SIZE          329
#define MULTIPLY_RESOLVED       330 
#define BAD_USE_DECL            331
#define DIMS_AFTER_SLICE        332
#define CONF_PARAMS_ONLY        333
#define CONF_ARG_ONLY           334
#define ONE_CONF_DIM_ONLY       335
#define BAD_PARAM_SC            336
// gap
#define TOO_MANY_SITES          341
#define KEY_NOT_ALLOWED         342
#define ERROR_IN_SITE_KEY       343
#define UNKNOWN_TMID            344
#define SETUP_NEEDS_VAR_ARG     345
#define KEY_FOUND_TWICE         346
#define NO_VALUE_ARG            347 
#define BAD_FORMAT_PAT          348
#define INVALID_CLAUSE          349

#define INVALID_MACRO           350
#define MACRO_DUP_USER_LABEL    351
#define INCOMPATIBLE_TYPES_IN_LIST 352
#define CANT_INIT_PINS          353
#define BAD_PIN_SC              354
#define MULTIPLE_MULTISITES     355
#define MUST_BE_MULTISITE       356
#define MULT_SCAL_MSCAL         357
#define MULT_SCAL_MSCAL_M1D     358
#define MULT_MSCAL_M1D          359

#define INVALID_SITE            360
#define BAD_TMETHOD_DECL        361
#define NOT_IN_TMETHOD_MOD      362
#define BAD_ENVISION_INIT_EXPR  363
#define NEG_SIZE_RETURN_VAL     364
#define MULTIPLE_TMETHOD_MOD_DECL 365
#define CANT_DEFAULT_OUTS       366
#define MULTIPLE_CLASSES        367
#define OBJECTS_CANT_BE_MULTISITE 368
#define DUP_TMETHOD_MOD         369

#define BAD_DISPLAY_DIRECTIVE   370
#define MULT_M1D                371
#define CANT_BE_MULTISITE       372
#define NOT_IN_TMETHOD_ARGS     373
#define BAD_TMETHOD_DECL_POS    374
#define TMETHOD_CALL_PARMS      375
#define UNDEF_MUST_BE           376
#define STRUCT_CLASS_UNDECL_PART 377
#define STRUCT_ASSIGN           378
#define CONST_FLD_CANT_BE_LVAL  379

#define CONST_FLD_CANT_BE_REFPARM 380
#define TMETHOD_ARG_BAD_DECL    381
#define TMETHOD_ARG_BAD_SC      382
#define TMETHOD_ARG_ONE_PER_LINE 383
#define STRUCT_FIELD_DUP        384
#define ID_EXPECTED             385
#define INDEX_EXPECTED          386
#define FIELD_AFTER_SLICE       387
#define CANT_DEFINE_STRUCT_HERE 388
#define CLASS_VAR_BAD_DECL      389

#define BAD_TMETHOD_MOD_FILE_NAME 390
#define ILLEGAL_STRUCT_NAME       391
#define ETIC_VALUE_EXPECTED       392
#define STRUCT_FIELD_BAD_TYPE     393
#define MULTISITE_WRONG_POSITION  394
#define STRUCT_INIT_TOO_LARGE     395
#define CANT_DEFAULT_LISTS_OR_SETS 396
#define DOT_ONLY_FOR_STRUCTS      397
#define FIELD_NOT_IN_STRUCT       398
#define NOT_ARRAY_LIST_STRING     399

#define INVALID_TMETHOD_ARG_OBJECT     400
#define MODIFIER_WRONG_LOCATION        401
#define MODIFIER_WRONG_TYPE            402
#define TEST_STRUCT_MUST_BE_IN_OUT     403
#define TEST_STRUCT_REQ_INT_TEST       404
#define TEST_STRUCT_REQ_FLOAT_TEST     405
#define TEST_STRUCT_NO_INDEX           406
#define TEST_STRUCT_NO_ARRAY_BRACKET   407
#define TEST_STRUCT_NO_MULTISITE       408
#define CANT_INIT_TEST_STRUCTS         409

#define BAD_ARRAY_TYPE                 410
#define ARRAY_OF_ONLY_FOR_ARGS         411
#define ARRAY_OF_BAD_ARRAY_TYPE        412
#define PINS_CANT_BE_MULTISITE         413
#define NEED_INDEX_BEFORE_DOT          414
#define TMETHOD_BAD_TYPE               415
#define NOT_TMETHOD_ARG                416
#define NOT_TMETHOD_ARG_NAME           417
#define NOT_ARRAY_OF_ARG               418
#define NOT_ARRAY_OF_ARG_INDEX         419
#define TMETHOD_BAD_ARRAY_TYPE         420
#define TMETHOD_ARG_NO_OUT_CONF_ARRAY  421
#define MULT_SCAL_MSCAL_M1D_1D         422
#define STRUCT_STRING_INDEX_NIMP       423
#define STRUCT_LIST_INDEX_NIMP         424
#define OBJECT_CANT_BE_LVAL            425 
#define OBJECT_CANT_BE_REFPARM         426
#define UNSUPPORTED_TYPE               427
#define SCAL_1D                        428
#define CANT_INIT_OBJECTS              429
#define BAD_OBJECT_NAME                430 
#define BAD_OBJECT_SC                  431
#define OBJECT_TYPE_CONFLICT           432
#define OBJECT__AMBIGUITY   433
#define OBJECT__NO_MATCH    434
#define OBJECT_SERVICE_AMBIGUITY       435
#define OBJECT_SERVICE_BAD_NAME        436
#define OBJECT_SERVICE_NO_MATCH        437
#define BAD_RETURN_TYPE                438
#define BAD_ENUM_ENTRY                 439
#define WRONG_ENUM                     440
#define ILLEGAL_ENUM_NAME              441
#define BUILTIN_ENUM                   442
#define ALREADY_DEFINED_ENUM           443
#define BUILTIN_STRUCT                 444
#define ALREADY_DEFINED_STRUCT         445
#define TYPE_NAME_BAD_POS              446

#define NOT_BG_FUNCTION                447  /* Function cannot be run in the background */
#define PROC_NOT_Q_SAFE                448
#define CALL_NOT_Q_SAFE                449
#define MULTI_IN_Q_SAFE                450
#define MULTI_RET_IN_Q_SAFE            451
#define GEN_ERR_IN_Q_SAFE              452
#define GEN_NOT_SUP_Q_SAFE             453
#define CONF_REQ_IN_Q_SAFE             454
#define GLOBAL_SYM_IN_Q_SAFE           455
#define SCALAR_1D                      456
#define Q_SAFE_PROC_IN_ARG_ASSIGN      457
#define Q_SAFE_PROC_IN_ARG_PASSED_REF  458
#define CLASS_SYM_IN_Q_SAFE            459
#define TMD_SYM_IN_Q_SAFE              460
#define Q_SAFE_ARRAY_OF_ARG            461
#define CCTEST_BAD_PHASE_TYPE          462
#define CCTEST_BAD_PHASE_VAL           463
#define CCTEST_BAD_PHASE_DUP           464
#define DIGRF3G_BAD_OUTPUT_DIM         465

#define BAD_STMT_POSITION       1001     /* only a position error */
#define UNDECLARED_PARM         1002
#define NOT_PARM                1003 
#define PROC_IN_PROC            1004
