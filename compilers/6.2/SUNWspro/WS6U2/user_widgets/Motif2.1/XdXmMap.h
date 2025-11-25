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
** sccsid = "@(#)XdXmMap.h	1.1" -- 00/12/14
*/

#ifndef   _XD_XM_MAP_H
#define   _XD_XM_MAP_H

/*
** The following are defined so that we can hide 
** internal resources which have no public definition
*/

#ifndef   XmNdotCache
#define   XmNdotCache       ".cache"
#endif /* XmNdotCache */

#ifndef   XmNprivate
#define   XmNprivate        "pri.vate"
#endif /* XmNprivate */

/*
** XmRPositionValue is defined in the private SpinBP.h
** However, we need the definition so we can map the
** value to the standard XmRInt type for correct data
** handling inside the GUI builder.
*/

#ifndef   XmRPositionValue
#define   XmRPositionValue  "PositionValue"
#endif /* XmRPositionValue */

#endif /* _XD_XM_MAP_H */
