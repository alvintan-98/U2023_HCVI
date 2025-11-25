
/*
 *  include/stack_macros.h
 *
 *      This file contains macros for pushing and popping data off the stack.
 *      Routines which use these macros need the following:
 *
 *          include/intp.h
 *          include/stack_macros.h
 *
 *          IMPORT (tc_intp)    DATA_PTR    tos ;
 */

/*  Pop scalar values - pops a value off the stack and returns the value.
 */
#define POP_WORD        (*tos.wptr++)
#define POP_SHORT       (*tos.sptr++)
#define POP_LWORD       (*tos.lptr++)
#define POP_INT         (*tos.iptr++)
#define POP_FLOAT       (*tos.fptr++)
#define POP_DOUBLE      (*tos.dptr++)
#define POP_BOOL        (*tos.wptr++)

/* Push scalar values - pushes the specified value on the stack.
 */
#define PUSH_WORD(x)    (*(--tos.wptr) = (x))
#define PUSH_SHORT(x)   (*(--tos.sptr) = (x))
#define PUSH_LWORD(x)   (*(--tos.lptr) = (x))
#define PUSH_INT(x)     (*(--tos.iptr) = (x))
#define PUSH_FLOAT(x)   (*(--tos.fptr) = (x))
#define PUSH_DOUBLE(x)  (*(--tos.dptr) = (x))
#define PUSH_BOOL(x)    (*(--tos.wptr) = (x))

/*  Pop I/O filevar - pops an LCOUNT pointer to the filevar off the stack and
 *  returns the filevar.
 */
#define POP_FILEVAR     (*(LCOUNT *)(*tos.lptr++))

/*  Stack allocate - allocates specified number of bytes on the stack, word
 *  alligned, and returns a byte pointer.
 */
#define STACK_ALLOC(x)  (tos.bptr -= ((x) + 1) & (~1))

/*  Stack free - deallocates the specified number of bytes off the stack, word
 *  alligned, and returns a byte pointer.
 */
#define STACK_FREE(x)   (tos.bptr += (x) & (~1))



