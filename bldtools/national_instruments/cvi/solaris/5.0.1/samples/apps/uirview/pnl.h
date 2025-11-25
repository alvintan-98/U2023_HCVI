/*
 * Header for Ctrl.c, FnWindow shared
 */

int CVICALLBACK FnWindow (int panel, int event, void *callbackData,
        int eventData1, int eventData2);

int CVIFUNC FnTurnOffMenuBarShortCutKeys (int panel);
int CVIFUNC FnSetupPanelCtrlCallbacks (PNL *pPNLItem);
void CVICALLBACK PostDeferredDiscardPanel (void *callbackData);
