#include "tv_data_display.h"
#include <iostream>
namespace UTL
{
    class BasicVar;
};

typedef int (*add_row_func)(const char *, const char *, const void *);

extern int TV_ttf_display_type_int(const UTL::BasicVar *, add_row_func);

int TV_ttf_display_type ( const UTL::BasicVar * ptr )
{
    return TV_ttf_display_type_int(ptr, TV_ttf_add_row);
}
