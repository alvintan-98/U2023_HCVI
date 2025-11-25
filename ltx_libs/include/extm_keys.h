/* 
 *  extm_keys.h -- Token keys for extm compiler
 *
 *  Revision History:
 *  2001-02-95  RJN     Created
 */
#ifndef EXTM_KEYS_H 
#define EXTM_KEYS_H

#define K_IFTEXT        0
#define K_IFVAR         1
#define K_ELSE          2
#define K_OPEN_PAREN    3
#define K_CLOSE_PAREN   4
#define K_OPEN_BRACE    5
#define K_CLOSE_BRACE   6
#define K_SEMI          7
#define K_TEXT          8
#define K_ERROR_EQ      9
#define K_OPCODE_EQ     10
#define K_FLAG_EQ       11
#define K_FLAG_OREQ     12
#define K_DEFINE        13


#define K_NOTOKEN       15
#define K_EOF           16
#define K_FILE_ERR      17

#define K_VAR0          18
#define K_VAR1          19
#define K_VAR2          20
#define K_VAR3          21
#define K_VAR4          22
#define K_VAR5          23
#define K_VAR6          24
#define K_VAR7          25
#define K_VAR8          26
#define K_VAR9          27

#define K_FLAG          28
#define K_OPCODE        29
#define K_ERROR         30
#define K_OK            31
#define K_IF            32
#define K_MICROINSTRUCTION 33
#define K_FOUND_ID      34
#define K_NEED          35
#define K_EQ            36
#define K_OR_EQ         37
#define K_QUOTE         38
#define K_TABLE         39
#define K_TMID          40
#define K_GETCHANS1     41
#define K_GETCHANS2     42
#define K_NEED_ID       45
#define K_FOUND         46
#define K_NOP           47
#define K_GETFLOAT      48
#define K_GETWORD       49
#define K_READFLOAT     50
#define K_READWORD      51
#define K_GETARRAY      52
#define K_GETSCALAR     53
#define K_READSCALAR    54
#define K_READARRAY     55
#define K_TYPE          56
#define K_GETSET        57
#define K_FOUND_ID2     58
#define K_COMMA         59
#define K_INLINE_START  60
#define K_INLINE_END    61
#define K_NEED_ID2      62
#define K_ADD_FLAG_VAR  63
#define K_ADD_FLAG_CONST 64
#define K_ADD_WORD_CONST 65
#define K_AND_EQ         66
#define K_GETTYPE        67
#define K_SIZE           68
#endif

