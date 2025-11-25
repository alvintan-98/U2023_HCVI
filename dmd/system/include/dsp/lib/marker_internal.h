#ifndef _MARKER_INTERNAL_H_
#define _MARKER_INTERNAL_H_

#include "prim_types.h"
#include <sys/types.h>
#include <stdio.h>

extern ERRORTYPE Mk_createMarkerList (mk_list ** list);
extern ERRORTYPE Mk_addMarker (mk_list * list, double xCoord, double yCoord, char * type, char * label);
extern ERRORTYPE Mk_viewType (mk_list * list, char ** type);
extern ERRORTYPE Mk_viewTypes (mk_list * list, char *** types, int * count);
extern ERRORTYPE Mk_viewCoord (mk_list * list, double * xCoord, double * yCoord);
extern ERRORTYPE Mk_viewLabel (mk_list * list, char ** label);
extern ERRORTYPE Mk_modifyCoord (mk_list * list, double xCoord, double yCoord);
extern ERRORTYPE Mk_modifyLabel (mk_list * list, char * label);
extern ERRORTYPE Mk_addIntData (mk_list * list, char * label, int data);
extern ERRORTYPE Mk_addDblData (mk_list * list, char * label, double data);
extern ERRORTYPE Mk_addTextData (mk_list * list, char * label, char * data);
extern ERRORTYPE Mk_viewIntData (mk_list * list, char * label, int * data);
extern ERRORTYPE Mk_viewDblData (mk_list * list, char * label, double * data);
extern ERRORTYPE Mk_viewTextData (mk_list * list, char * label, char ** data);
extern ERRORTYPE Mk_modifyIntData (mk_list * list, char * label, int data);
extern ERRORTYPE Mk_modifyDblData (mk_list * list, char * label, double data);
extern ERRORTYPE Mk_modifyTextData (mk_list * list, char * label, char * data);
extern ERRORTYPE Mk_deleteData (mk_list * list, char * dataLabel);
extern ERRORTYPE Mk_deleteMarker (mk_list * list);
extern ERRORTYPE Mk_deleteList (mk_list * list);
extern ERRORTYPE Mk_copyList (mk_list * oldList, mk_list ** newList);
extern ERRORTYPE Mk_findFirst (mk_list * list, char * type);
extern ERRORTYPE Mk_findNext (mk_list * list, char * type);
extern ERRORTYPE Mk_findPrev (mk_list * list, char * type);
extern ERRORTYPE Mk_findLocation (mk_list * list, char * type, double startCoord);
extern ERRORTYPE Mk_viewCurr (mk_list * list, MARKER_POS * curr);
extern ERRORTYPE Mk_setCurr (mk_list * list, MARKER_POS curr);
extern ERRORTYPE Mk_viewDataCount (mk_list * list, int * count);
extern ERRORTYPE Mk_viewData (mk_list * list, int * count, mk_data_def * data);

#endif
