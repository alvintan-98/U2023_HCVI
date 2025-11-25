#include "SharedString.hxx"
#include "SMemString.hxx"
#include "Shmptr.hxx"
#include "sm_chrptr.hxx"
#include "string_typedefs.hxx"
#include "EV_StrBase.hxx"

#include "tv_data_display.h"

int totalview_display_impl ( const SharedString * ptr )
{
    const char * val = ptr ? ptr->GetString() : nullptr;
    if (!val)
        return TV_ttf_format_raw;
    
    (void) TV_ttf_add_row("string",TV_ttf_type_ascii_string,val);
    return TV_ttf_format_ok_elide;
}

int totalview_display_impl ( const sm_chrptr * ptr )
{
    const char * val = ptr ? ptr->GetString() : nullptr;
    if (!val)
        return TV_ttf_format_raw;

    (void) TV_ttf_add_row("string",TV_ttf_type_ascii_string,val);
    return TV_ttf_format_ok_elide;
}

int totalview_display_impl ( const shmptr * ptr )
{
    if (!ptr)
        return TV_ttf_format_raw;
    void * val = ptr->dref();
    if (!val)
        return TV_ttf_format_raw;
    (void) TV_ttf_add_row("addr","void",ptr->dref());
    return TV_ttf_format_ok;
}

int totalview_display_impl ( const SMemString * ptr )
{
    const char * val = ptr ? ptr->getString() : nullptr;
    if (!val)
        return TV_ttf_format_raw;

    (void) TV_ttf_add_row("string",TV_ttf_type_ascii_string,val);
    return TV_ttf_format_ok_elide;
}

int totalview_display_impl ( const EV_String * ptr )
{
    const char * val = ptr ? ptr->getString() : nullptr;
    if (!val)
        return TV_ttf_format_raw;

    (void) TV_ttf_add_row("string",TV_ttf_type_ascii_string,val);
    return TV_ttf_format_ok_elide;
}

int totalview_display_impl ( const EV_RefString * ptr )
{
    const char * val = ptr ? ptr->getString() : nullptr;
    if (!val)
        return TV_ttf_format_raw;

    (void) TV_ttf_add_row("string",TV_ttf_type_ascii_string,val);
    return TV_ttf_format_ok_elide;
}