#ifndef __SPE__IMAGES__H__
#define __SPE__IMAGES__H__

//te = typedef enumeration
//ke = constant enumeration
enum teBtnImageID 
{
    keBtnImg_None = -1,
    keBtnImg_Copy = 0,
    keBtnImg_Cut,
    keBtnImg_Paste,
    keBtnImg_Undo,
    keBtnImg_Redo,
    keBtnImg_New,
    keBtnImg_Open,
    keBtnImg_Save,
    keBtnImg_Delete,
    keBtnImg_Find,
    keBtnImg_Exit,
    keBtnImg_View1,
    keBtnImg_View2,
    keBtnImg_Print,
    keBtnImg_Help,
    keBtnImg_TskRun,
    keBtnImg_TskPause,
    keBtnImg_TskContinue,
    keBtnImg_TskStop,
    keBtnImg_TskRepeat,
    keBtnImg_TskChainRun,
    keBtnImg_TskChainStop,

    keBtnImg_ShowComponents,
    keBtnImg_ShowTasks,
    keBtnImg_ShowTasksWnd,
    keBtnImg_ShowLogWnd,

    keBtnImg_LoadParams,

    keBtnImg_PinIdle,
    keBtnImg_PinNailed,
    keBtnImg_SelectChannels
//    keBtnImg_,
};

enum teTaskTreeImageID 
{
    keTskImg_TskCalChk = 0,
    keTskImg_TskCalUnchk,
    keTskImg_TskCalChkDisabled,
    keTskImg_TskCalUnchkDisabled,
    keTskImg_TskDiagChk,
    keTskImg_TskDiagUnchk,
    keTskImg_TskDiagChkDisabled,
    keTskImg_TskDiagUnchkDisabled,
    keTskImg_TskVerfcChk,
    keTskImg_TskVerfcUnchk,
    keTskImg_TskVerfcChkDisabled,
    keTskImg_TskVerfcUnchkDisabled,

    keTskImg_FolderOpenedChk,
    keTskImg_FolderOpenedUnchk,
    keTskImg_FolderOpenedChkDisabled,
    keTskImg_FolderOpenedUnchkDisabled,
    keTskImg_FolderClosedChk,
    keTskImg_FolderClosedUnchk,
    keTskImg_FolderClosedChkDisabled,
    keTskImg_FolderClosedUnchkDisabled
};

enum teTaskWndImageID 
{
    keTskImg_None = -1,
    keTskImg_FolderOpened = 0,
    keTskImg_FolderClosed,

    keTskImg_TskCal,
    keTskImg_TskCalRunning,
    keTskImg_TskCalInterrupted,
    keTskImg_TskCalLooping,
    keTskImg_TskCalNotTested,
    keTskImg_TskCalPassed,
    keTskImg_TskCalFailed,
//    keTskImg_TskCalChk,
//    keTskImg_TskCalUnchk,

    keTskImg_TskDiag,
    keTskImg_TskDiagRunning,
    keTskImg_TskDiagInterrupted,
    keTskImg_TskDiagLooping,
    keTskImg_TskDiagNotTested,
    keTskImg_TskDiagPassed,
    keTskImg_TskDiagFailed,
//    keTskImg_TskDiagChk,
//    keTskImg_TskDiagUnchk,

    keTskImg_TskVerfc,
    keTskImg_TskVerfcRunning,
    keTskImg_TskVerfcInterrupted,
    keTskImg_TskVerfcLooping,
    keTskImg_TskVerfcNotTested,
    keTskImg_TskVerfcPassed,
    keTskImg_TskVerfcFailed,
//    keTskImg_TskVerfcChk,
//    keTskImg_TskVerfcUnchk,
//
//    keTskImg_FolderOpenedChk,
//    keTskImg_FolderOpenedUnchk,
//    keTskImg_FolderClosedChk,
//    keTskImg_FolderClosedUnchk,

    keTskImg_TskRsltNone,
    keTskImg_TskRsltFail,
    keTskImg_TskRsltPass,
    keTskImg_TskRsltIntrpt,
    keTskImg_TskRsltNoneTotal,
    keTskImg_TskRsltFailTotal,
    keTskImg_TskRsltPassTotal,

    keTskImg_TskUnknown
};

enum teHwTreeImageID 
{
    keHwTreeImg_None = -1,
    keHwTreeImg_TesterOffLine = 0,
    keHwTreeImg_TesterOffLineChk,
//    keHwTreeImg_TesterOnLine,
//    keHwTreeImg_TesterOnLineChk,
    keHwTreeImg_Module,
    keHwTreeImg_ModuleChk,
//    keHwTreeImg_ModuleSlct,
    keHwTreeImg_Board,
    keHwTreeImg_BoardChk,
//    keHwTreeImg_BoardSlct,
//    keHwTreeImg_
};



wxBitmap GetDcBtnImg(teBtnImageID index);
wxBitmap GetDcHwTreeImg(teHwTreeImageID index);
wxBitmap GetDcTaskTreeImg(teTaskTreeImageID index);
wxBitmap GetDcTaskWndImg(teTaskWndImageID index);


#endif  // __SPE__IMAGES__H__
