/*
 * Header file defining user data types 
 */
 
#ifdef ALLOC_GLOBALS
    #define EXTERN  
#else
    #define EXTERN extern
#endif

typedef int HANDLE;
typedef int BOOLEAN;

#define TRUE 1
#define FALSE 0

/*
 * UIR link list structure
 */
typedef struct s_UIR {
    struct s_UIR *pPrev;
    struct s_UIR *pNext;
    char *pszName;
    LISTDATA PNLList;
} UIR;

/*
 * Panel link list structure
 */
typedef struct s_PNL {
    struct s_PNL *pPrev;
    struct s_PNL *pNext;
    char *pszName;
    char *pszCBName;
    HANDLE hPanel;
    int iID;
    UIR *pUIR;
    LISTDATA CTRLList;
} PNL;

/*
 * Control link list structure
 */
typedef struct s_CTRL {
    struct s_CTRL *pPrev;
    struct s_CTRL *pNext;
    char *pszCBName;
    HANDLE hCtrl;
    int iID;
    PNL *pPNL;
} CTRL;

/*
 * Window link list structure
 */
typedef struct s_WIN {
    struct s_WIN *pPrev;
    struct s_WIN *pNext;    
    PNL *pPNL;
} WIN;

/*
 * Global variables
 */
EXTERN LISTDATA WINList;
EXTERN LISTDATA UIRList;

EXTERN BOOLEAN bMainPnlFocus;


    
