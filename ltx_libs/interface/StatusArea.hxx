#include <Xm/Xm.h>

#include "include/ltx_std.hxx"
#include "include/ll.hxx"

class StatusArea : public LL_ENTRY
{
private:
    TEXT * name;
public:
    Widget widget;
    CTOR StatusArea (TEXT * name, Widget widget);
    virtual DTOR ~StatusArea ();
    VOID dump ();
    virtual INT compare (const char * compareValue);

    virtual INT compare (const LL_ENTRY *);
    virtual INT compare (INT);
    virtual INT compare (VOID *value, WORD num);

    VOID setValue (const char* value, const char* color = "");
    TEXT *getStatusAreaName(VOID);
};

DEFINE_LL (StatusArea);


