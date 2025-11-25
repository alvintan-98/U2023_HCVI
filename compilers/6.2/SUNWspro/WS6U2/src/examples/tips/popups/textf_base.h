
/*
** Generated Code
*/
#ifndef _textf_base_h
#define _textf_base_h

#include <xdclass.h>

class textf_popup_c: public xd_XmPopupMenu_c {
public:
	virtual void create (Widget parent, char *widget_name = NULL);
protected:
	Widget textf_popup;
	Widget cut_b;
	Widget copy_b;
	Widget paste_b;
};

typedef textf_popup_c *textf_popup_p;


class textf_base_c: public xd_XmTextField_c {
public:
	virtual void create (Widget parent, char *widget_name = NULL);
protected:
	Widget textf_base;
};

typedef textf_base_c *textf_base_p;
class textf_c;
typedef textf_c *textf_p;


extern Widget widget1;
extern textf_popup_p textf_popup;




#endif
