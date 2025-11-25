/*
 *  Key_def.h contains type definitions and constants necessary
 *  for a user to define his own keys.
 */
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef KEY_DEF_H 
#define KEY_DEF_H 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

/* Key translation record
 */ 
typedef struct key_def { 
    TEXT    *def;           /* key definition */
    TEXT    *comment;       /* comment describing key definition */
    } KEY_DEF;

/* general constants
 */
#define KD_MAX_KEY_COUNT    256 /* max number of keys in a keyset */
#define KD_MOUSE_OFFSET     256 /* mouse buttons are returned with this offset */

/* key definition status codes (return values of key_def function)
 */
#define KD_UNKNOWN_KEY      0   /* key name doesn't make sense */
#define KD_NEW_DEF          1   /* definition for this key */
#define KD_SHOW_DEF         2   /* show keydef for this key */

#ifdef _LTX_PROTOTYPES

extern    LCOUNT  key_def 
    (
    TOK_LINE    *line,
    PASCAL_SET  *buttons,
    PASCAL_SET  *keyset,
    KEY_DEF     *butt,
    KEY_DEF     *trans,
    COUNT       *key
    );
extern    VOID    add_kd 
    (
    PASCAL_SET  *set,
    KEY_DEF     *defs,
    COUNT       key, 
    TEXT        *string
    );

#endif
#else
        /* _LTX_PROTOTYPES not defined */

extern    LCOUNT  key_def ();
extern    VOID    add_kd ();

#endif

#ifdef  _LTX_CXX
    }
#endif          

#endif


