/*
**
**  This header file is the property of LTX Corporation.
**
**          Copyright 1988, LTX Corporation
**
**
**  TM_DATA_TYPES.H -- Header file for tm data types. Used by drivers and
**                     the test-statement compiler.
**
**  REVISION HISTORY (Most Recent First):
**
**  98-11-05   bkd     Added TM_PIN and TM_PIN_LIST
**  89-11-01   ALEX    Added TM_DOUBLE and TM_SHORT
**  89-07-19   DST     Added TM_SET, TM_LIST
**  88-07-19   JEZ     Created file.
*/
#ifndef TM_DATA_TYPES_H
#define TM_DATA_TYPES_H

#include "include/ltx_std.h"
/*
** Define data types.
*/                        

/* Use for all references */
typedef LWORD TM_DATA_TYPE;

#define TM_UNDEFINED    0x00      
#define TM_WORD         0x01
#define TM_LWORD        0x02
#define TM_FLOAT        0x03
#define TM_INTEGER      0x04
#define TM_BOOLEAN      0x05
#define TM_LITERAL      0x06
#define TM_SET          0x07
#define TM_LIST         0x08
#define TM_DOUBLE       0x09
#define TM_SHORT        0x0a
#define TM_PIN          0x0b
#define TM_PIN_LIST     0x0c
#define TM_STRING       0x0d
#define TM_DATA_MAX     0x0e /* Used by tm_data_text(), below. */

#define TM_ARRAY        0x40000000  /* Array modifier     */
#define TM_MULTISITE    0x80000000  /* Multisite modifier */

/* Macro for getting rid of modifiers */
#define simple_tm_type(typ)         ((typ) & ~(TM_MULTISITE | TM_ARRAY))

#ifdef  _LTX_CXX

#include <assert.h>
#include <string.h>
#include "symbol_defs.h"

inline TM_DATA_TYPE st_to_tm(BASE_TYP symbol_type)
    {
    TM_DATA_TYPE data_type;

    switch (one_type(simple_type(symbol_type)))
        {
        case ST_NONE:      data_type = TM_UNDEFINED; break;
        case ST_BOOLEAN:   data_type = TM_BOOLEAN;   break;
        case ST_INTEGER:   data_type = TM_INTEGER;   break;
        case ST_SHORT:     data_type = TM_SHORT;     break;
        case ST_WORD:      data_type = TM_WORD;      break;
        case ST_LWORD:     data_type = TM_LWORD;     break;
        case ST_FLOAT:     data_type = TM_FLOAT;     break;
        case ST_DOUBLE:    data_type = TM_DOUBLE;    break;
        case ST_SET:       data_type = TM_SET;       break;
        case ST_LIST:      data_type = TM_LIST;      break;
        case ST_PIN:       data_type = TM_PIN;       break;
        case ST_PIN_LIST:  data_type = TM_PIN_LIST;  break;
        case ST_STRING:    data_type = TM_STRING;    break;
        default:
            return TM_UNDEFINED;
        }

    if (is_multisite_type(symbol_type))
        data_type |= TM_MULTISITE;

    return (data_type);
    }

inline const TEXT *tm_data_text(TM_DATA_TYPE data)
    {
    static const TEXT *tm_data_names[TM_DATA_MAX] =
    { "TM_UNDEFINED", "TM_WORD", "TM_LWORD", "TM_FLOAT", "TM_INTEGER",
      "TM_BOOLEAN", "TM_LITERAL", "TM_SET", "TM_LIST", "TM_DOUBLE",
      "TM_SHORT", "TM_PIN", "TM_PIN_LIST", "TM_STRING" };
    static TEXT data_text[256];

    *data_text = '\0';
    if (data & TM_MULTISITE)
        {
        strcat(data_text, "MULTISITE ");
        data &= ~TM_MULTISITE; // Get rid of multisite modifier
        }
    if (data & TM_ARRAY)
        {
        strcat(data_text, "ARRAY ");
        data &= ~TM_ARRAY; // Get rid of array modifier
        }

    if (data >= TM_DATA_MAX || tm_data_names[data] == NULL) // Prevent overflow.
        strcat(data_text, "UNKNOWN");
    else
        strcat(data_text, tm_data_names[data]);

    return (data_text);
    }

#endif /* _LTX_CXX */
#endif /* TM_DATA_TYPES_H */
