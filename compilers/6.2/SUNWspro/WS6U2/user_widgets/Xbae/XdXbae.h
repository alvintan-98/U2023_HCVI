/*@ cc -g -c @I @F @L -o @R.o
*/

/*
** X-Designer,
** Imperial Software Technology (IST),
** Berkshire House,
** 252 Kings Road,
** Reading, 
** Berkshire,
** United Kingdom RG1 4HP.
**
** Telephone: +44 189 587055
** Fax:       +44 189 589005
** Email:     af@ist.co.uk
*/

/*
** sccsid = "@(#)XdXbae.h	1.1" -- 00/06/07
*/

/*
** Xbae Upwards Compatability Issues
*/

#ifndef   _XD_XBAE_H
#define   _XD_XBAE_H

/*
** Xbae Version 4.6 -> 4.7
*/

#ifndef   XmNcalcCursorPosition
#define   XmNcalcCursorPosition        "calcCursorPosition"
#endif /* XmNcalcCursorPosition */

#ifndef   XmNcellWidgets
#define   XmNcellWidgets               "cellWidgets"
#endif /* XmNcellWidgets */

#ifndef   XmNtrailingAttachedBottom
#define   XmNtrailingAttachedBottom    "trailingAttachedBottom"
#endif /* XmNtrailingAttachedBottom */

#ifndef   XmNtrailingAttachedRight
#define   XmNtrailingAttachedRight     "trailingAttachedRight"
#endif /* XmNtrailingAttachedRight */

#ifndef   XmGRID_CELL_LINE
#define   XmGRID_CELL_LINE             0x02
#endif /* XmGRID_CELL_LINE */

#ifndef   XmGRID_CELL_SHADOW
#define   XmGRID_CELL_SHADOW           0x03
#endif /* XmGRID_CELL_SHADOW */

#ifndef   XmGRID_COLUMN_LINE
#define   XmGRID_COLUMN_LINE           0x08
#endif /* XmGRID_COLUMN_LINE */

#ifndef   XmGRID_ROW_LINE
#define   XmGRID_ROW_LINE              0x04
#endif /* XmGRID_ROW_LINE */

#endif /* _XD_XBAE_H */
