/*******************************************************
 **                                                   **
 ** OBSOLETE. MODEV/OCS/TC_MENU. -- ALIGNMENT project **
 **                                                   **
 *******************************************************/

/* 
**      This source file is the property of LTX Corporation.
**              Copyright 1987-1994, LTX Corporation, Westwood, MA.
**
** tc_menu.h    -   header for OCS display menus
**
** Revision History:
**
**  04-22-02    phud    Disabled ALIGN_WORD/ALIGN_BYTE macros from structs
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
** 	08-20-92   	SKIP	Added ifndef TC_MENU_H around the file
**							contents to prevent multiple inclusion.
**							The ansi_check target in the TC makefile
**							had kittens from multiple includes of this
**							file.
*/

#ifndef TC_MENU_H
#define TC_MENU_H

typedef struct
        {           
        WORD token /*ALIGN_WORD*/;     /* code to be returned if selected  */
        TEXT str[42] /*ALIGN_BYTE*/;   /* selection; NULL term 'C' string  */
        } TC_MENU_1;
                                         
typedef struct
        {           
        WORD token /*ALIGN_WORD*/;     /* code to be returned if selected  */
        TEXT str1[42] /*ALIGN_BYTE*/;  /* selection; NULL term 'C' string  */
        TEXT str2[42] /*ALIGN_BYTE*/;  /* selection; NULL term 'C' string  */
        } TC_MENU_2;
                                         
typedef struct
        {        
        WORD      ents /*ALIGN_WORD*/;     /* how many choices are there?  */ 
        WORD      index /*ALIGN_WORD*/;    /* where to start displaying    */
        TEXT      hdr[42] /*ALIGN_BYTE*/;  /* the display header           */
        TC_MENU_1 entry[1] /*ALIGN_WORD*/; /* the first entry              */
        } TC_MENU_1_HDR;           

typedef struct
        {        
        WORD      ents /*ALIGN_WORD*/;     /* how many choices are there?        */
        WORD      index /*ALIGN_WORD*/;    /* where to start displaying          */
        TC_MENU_2 entry[1] /*ALIGN_WORD*/; /* the first entry                    */
        } TC_MENU_2_HDR;           

#define NO_CHOICE   0xFFFF

#endif /* TC_MENU_H */
