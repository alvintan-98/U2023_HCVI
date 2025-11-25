#ifndef BREAKPT_H
#define BREAKPT_H
EXTERN_C_BEGIN
   /*
       IMPORTANT:
       
       This calls still function but we recommend you use the new
       
       vsPicXXX calls instead which provides more features but the
       vsPicXXX calls do not support hiding debug bitmaps.
   
   
   */



   #define VSBPFLAG_BREAKPOINT        0x00000001    /* Break point on this line*/
   #define VSBPFLAG_EXEC              0x00000002    /* Line about to be executed. */
   #define VSBPFLAG_STACKEXEC         0x00000004    /* Call Stack execution line */
   #define VSBPFLAG_BREAKPOINTDISABLED   0x00000008 /* Break point disabled*/
   
   #define MAXDEBUGBITMAPS  256


   int VSAPI vsBPMAdd(int wid,int RealLineNum,int flags,void *puserdata VSDEFAULT(0));
   int VSAPI vsBPMAddB(const char *pszBufName,int LineNum,int flags,void *puserdata VSDEFAULT(0));
   void VSAPI vsBPMRemove(int BreakPointIndex);
   int VSAPI vsBPMGet(int BreakPointIndex,int *pRealLineNum VSDEFAULT(0),int *pflags VSDEFAULT(0),void **ppuserdata VSDEFAULT(0),int *pBufID VSDEFAULT(0),void *preserved1 VSDEFAULT(0),void *preserved2 VSDEFAULT(0));
   int VSAPI vsBPMSetFlags(int BreakPointIndex,int flags);
   int VSAPI vsBPMSetUserData(int BreakPointIndex,void *puserdata);
   // Specify -1 to start find first break point.  Returns -1 when no more breakpoints
   int VSAPI vsBPMNext(int BreakPointIndex);

   int VSAPI vsBPMQDefaultPicture(int wid,int LineNum,int RealLineNum,int OldLineNum,int reserved VSDEFAULT(0));
   void VSAPI vsBPMSetPicture(int flags,int index);
   int VSAPI vsBPMQPicture(int flags);

   int VSAPI vsBPMQShowBreakPointsFor(int wid);
   void VSAPI vsBPMShowBreakPoints(int onoff);
   void VSAPI vsBPMShowBreakPointsFor(int wid,int onoff);


   void VSAPI vsBPMSetAll(int flags,int mask);
   inline void VSAPI vsBPMClearAllBreakPoints() {vsBPMSetAll(0,VSBPFLAG_BREAKPOINT|VSBPFLAG_BREAKPOINTDISABLED);};
   inline void VSAPI vsBPMClearAll() {vsBPMSetAll(0,-1);};



/********************************************************************************************/

 // The function below are here only present for backward compatiblity. We recommend you
 // do not use these functions.

   int VSAPI vsBPMSet(int wid,int flags,int mask,int autoadd VSDEFAULT(1));
   int VSAPI vsBPMSet2(int wid,int LineNum,int flags,int mask,int autoadd VSDEFAULT(1));
   int VSAPI vsBPMSetBL(const char *pszBufName,int LineNum,int flags,int mask,int autoadd);
   int VSAPI vsBPMQFlags(int wid);
   int VSAPI vsBPMQFlags2(int wid,int LineNum VSDEFAULT( -1));

   void VSAPI vsBPMSetAllFor(int wid,int flags,int mask);
   void VSAPI vsBPMSetAllForB(const char *pszBufName,int flags,int mask);
   void VSAPI vsBPMStartDebugMode();  // Start debug mode for all MDI edit buffers
   void VSAPI vsBPMStartDebugModeFor(int wid);   // Start debug mode for a specific editor control
   void VSAPI vsBPMEndDebugMode();  // Frees all editor debug data and removes bitmap display
   void VSAPI vsBPMEndDebugModeFor(int wid);  // Updates old line numbers
   void VSAPI vsBPMEndDebugModeForB(const char *pszBufName); // Updates old line numbers
   int VSAPI vsBPMEnumerate(int wid,int i,int *pFlags,int *pLineNum,void *pReserved VSDEFAULT(0));
   int VSAPI vsBPMEnumerateB(const char *pszBufName,int i,int *pFlags,int *pLineNum,void *pReserved VSDEFAULT(0));

   inline int VSAPI vsBPMSetBreakPoint(int wid,int LineNum VSDEFAULT(-1)) {return(vsBPMSet2(wid,LineNum,VSBPFLAG_BREAKPOINT,VSBPFLAG_BREAKPOINT));}
   inline int VSAPI vsBPMSetBreakPointBL(const char *pszBufName,int LineNum) {return(vsBPMSetBL(pszBufName,LineNum,VSBPFLAG_BREAKPOINT,VSBPFLAG_BREAKPOINT|VSBPFLAG_BREAKPOINTDISABLED,1));}
   inline void VSAPI vsBPMRemoveBreakPoint(int wid,int LineNum VSDEFAULT(-1)) {vsBPMSet2(wid,LineNum,0,VSBPFLAG_BREAKPOINT|VSBPFLAG_BREAKPOINTDISABLED,0);}
   inline void VSAPI vsBPMRemoveBreakPointBL(const char *pszBufName,int LineNum) {vsBPMSetBL(pszBufName,LineNum,0,VSBPFLAG_BREAKPOINT|VSBPFLAG_BREAKPOINTDISABLED,0);};
   inline int VSAPI vsBPMDisableBreakPoint(int wid,int LineNum VSDEFAULT(-1)) {return(vsBPMSet2(wid,LineNum,VSBPFLAG_BREAKPOINTDISABLED,VSBPFLAG_BREAKPOINT|VSBPFLAG_BREAKPOINTDISABLED,1));};
   inline int VSAPI vsBPMDisableBreakPointBL(const char *pszBufName,int LineNum) {return(vsBPMSetBL(pszBufName,LineNum,VSBPFLAG_BREAKPOINTDISABLED,VSBPFLAG_BREAKPOINT|VSBPFLAG_BREAKPOINTDISABLED,1));};
   inline int VSAPI vsBPMRemoveDisableBreakPoint(int wid,int LineNum VSDEFAULT(-1)) {return(vsBPMSet2(wid,LineNum,0,VSBPFLAG_BREAKPOINTDISABLED,0));};
   inline int VSAPI vsBPMRemoveDisableBreakPointBL(const char *pszBufName,int LineNum) {return(vsBPMSetBL(pszBufName,LineNum,0,VSBPFLAG_BREAKPOINTDISABLED,0));};

   inline int VSAPI vsBPMToggleBreakPoint(int wid,int LineNum VSDEFAULT(-1)) {
      int status;
      if (vsBPMQFlags2(wid,LineNum) & VSBPFLAG_BREAKPOINT) {
         status=vsBPMSet2(wid,LineNum,0,VSBPFLAG_BREAKPOINT,0);
         //status=vsBPMRemoveBreakPoint(wid);
      } else {
         status=vsBPMSetBreakPoint(wid,LineNum);
      }
      return(status);
   }

   inline int VSAPI vsBPMSetExecLineBL(const char *pszBufName,int LineNum) {return(vsBPMSetBL(pszBufName,LineNum,VSBPFLAG_EXEC,VSBPFLAG_EXEC,1));};
   inline int VSAPI vsBPMSetExecLine(int wid,int LineNum VSDEFAULT( -1)) {return(vsBPMSet2(wid,LineNum,VSBPFLAG_EXEC,VSBPFLAG_EXEC,1));};
   inline void VSAPI vsBPMRemoveExecLineBL(const char *pszBufName,int LineNum) {vsBPMSetBL(pszBufName,LineNum,0,VSBPFLAG_EXEC,0);};
   inline void VSAPI vsBPMRemoveExecLine(int wid,int LineNum VSDEFAULT(-1)) {vsBPMSet2(wid,LineNum,0,VSBPFLAG_EXEC,0);};

   inline int VSAPI vsBPMSetStackExecLineBL(const char *pszBufName,int LineNum) {return(vsBPMSetBL(pszBufName,LineNum,VSBPFLAG_STACKEXEC,VSBPFLAG_STACKEXEC,1));};
   inline int VSAPI vsBPMSetStackExecLine(int wid,int LineNum VSDEFAULT(-1)) {return(vsBPMSet2(wid,LineNum,VSBPFLAG_STACKEXEC,VSBPFLAG_STACKEXEC,1));};
   inline void VSAPI vsBPMRemoveStackExecLineBL(const char *pszBufName,int LineNum) {vsBPMSetBL(pszBufName,LineNum,0,VSBPFLAG_STACKEXEC,0);};
   inline void VSAPI vsBPMRemoveStackExecLine(int wid,int LineNum VSDEFAULT(-1)) {vsBPMSet2(wid,LineNum,0,VSBPFLAG_STACKEXEC,0);};
/********************************************************************************************/

EXTERN_C_END
#endif
