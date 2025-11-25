/*
 * Header file for all the shared data manipulation funcitons
 */
 
HANDLE FnGetMainPanelHandle(BOOLEAN bForceOpen);
HANDLE FnGetChildPanelHandle(BOOLEAN bForceOpen);
void   FnCloseChildPanel(void);
HANDLE FnGetMainMenuHandle(void);
HANDLE FnGetCurrentWindowHandle(void);

UIR  *FnGetCurrentUIRItem(void);
UIR  *FnGetUIRItemFromName(char *pszName);

PNL  *FnGetCurrentPNLItem(void);

WIN  *FnGetCurrentWINItem(void);
WIN  *FnGetWINItemFromHandle(HANDLE hPanel);

void  FnDisplayNewPanel(PNL *pPNLItem); 
void  FnUpdateMenus(void);

void  FnListBoxSetToCurrent(void);
void  FnUIRListBoxUpdate(void);
void  FnPNLListBoxInit(UIR *pUIRItem);
void  FnPNLListBoxUpdate(void);

void  FnCloseAllIUIRPanels(UIR *pUIRItem);

void  FnFreeUIRItem(UIR *pUIRItem);
void  FnFreePNLItem(PNL *pPNLItem);
void  FnFreeCTRLItem(CTRL *pCTRLItem);
