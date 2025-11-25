/* X-Designer
** (c) 1992, 1993, 1994, 1995
** Imperial Software Technology (IST),
** 95 London Street,
** Reading,
** Berkshire,
** United Kingdom RG1 4QA.
**
** Telephone: +44 1734 587055
** Fax:       +44 1734 589005
** Email:     support@ist.co.uk
*/

/*
** sccsid = "@(#)dist/src/xd/hdrs/icon.h	1.5" -- 97/04/23
*/

#ifndef   _XD_ICON_H
#define   _XD_ICON_H

typedef struct Icon_s {
	short ic_type;
	unsigned char *ic_bits;
	int ic_width;
	int ic_height;
	unsigned char *sh_bits;
	int sh_width;
	int sh_height;
	char *file_name_resource;
	Pixmap ic_normal;
	Pixmap ic_grey;
	Pixmap ic_bitmap;
	int depth;
	Boolean simple;
} Icon_t, *Icon_p;

#endif /* _XD_ICON_H */
