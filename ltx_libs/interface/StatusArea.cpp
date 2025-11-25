/*
 * StatusArea.cxx
 *
 * 00-05-11   stp     added getStatusAreaName()
 * 96-04-02   inna    SPR-8599: fixed compiler's warning message.
 * 95-11-03    shm    Fixed compiler warning. spr#7727
 *   ?          ?     Created.
 */


#include <stdio.h>

#include <Xm/TextF.h>

#include "StatusArea.hxx"

#include "include/colormap.hxx"

CTOR StatusArea::StatusArea (TEXT * name, Widget widget)
{
   this->name = (TEXT *)XtNewString(name);
   this->widget = widget;
};

DTOR StatusArea::~StatusArea ()
{
   XtFree (this->name);
};

VOID StatusArea::dump ()
{
 printf("<Name: %s, Widget: 0x%x>\n", this->name, this->widget);
}

INT StatusArea::compare (const char * compareValue)
{
   return strcmp (this->name, compareValue);
};

VOID StatusArea::setValue (const char* value, const char* color)
{
   XtVaSetValues (this->widget, XmNvalue, const_cast<char*>(value), NULL);
   if (color)
      XtVaSetValues (this->widget, XmNbackground, NameToPixel(this->widget, color), NULL);
};

INT StatusArea::compare (const LL_ENTRY *) 
{ 
   crash (STS_ERROR, "Shouldn't be in (StatusArea *) compare (const LL_ENTRY *)\n"); 
   return (0);
};

INT StatusArea::compare (INT)
{ 
   crash (STS_ERROR, "Shouldn't be in (StatusArea *) compare (INT)\n"); 
   return (0);
};

INT StatusArea::compare (VOID * /*value*/, WORD /*num*/)
{ 
   crash (STS_ERROR, "Shouldn't be in (StatusArea *) compare (VOID *, WORD)\n"); 
   return (0);
};

TEXT * StatusArea::getStatusAreaName (VOID)
{ 
   return (this->name);
};
