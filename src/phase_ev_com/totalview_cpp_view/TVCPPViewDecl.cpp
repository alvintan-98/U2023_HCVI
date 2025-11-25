#include "tv_data_display.h"

class SharedString;

extern int totalview_display_impl(const SharedString *);

int TV_ttf_display_type ( const SharedString * ptr)
{
    return totalview_display_impl(ptr);
}

class sm_chrptr;

extern int totalview_display_impl(const sm_chrptr *);

int TV_ttf_display_type ( const sm_chrptr * ptr)
{
    return totalview_display_impl(ptr);
}

class shmptr;

extern int totalview_display_impl(const shmptr *);

int TV_ttf_display_type ( const shmptr * ptr)
{
    return totalview_display_impl(ptr);
}

class SMemString;

extern int totalview_display_impl(const SMemString *);

int TV_ttf_display_type ( const SMemString * ptr)
{
    return totalview_display_impl(ptr);
}

class VMemString;
template<class T,bool REF> class EV_StrBase;

typedef EV_StrBase<VMemString,false> EV_String;
typedef EV_StrBase<VMemString, true> EV_RefString;

extern int totalview_display_impl(const EV_String *);

int TV_ttf_display_type ( const EV_String * ptr)
{
    return totalview_display_impl(ptr);
}

extern int totalview_display_impl(const EV_RefString *);

int TV_ttf_display_type ( const EV_RefString * ptr)
{
    return totalview_display_impl(ptr);
}