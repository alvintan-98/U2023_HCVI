/*==========================================================================*/
/* MODULE: NSP functions simple user.                                       */
/*    COPYRIGHT: (cs) 1994,1995                                             */
/*    VERSION: 1.00                                                         */
/*    DATE: 7-Dec-94                                                        */
/*    AUTHOR: B.Sabanin                                                     */
/*    ENVIRONMENT: Win(NT)+BC402+OWL20                                      */
/*    FILE: xnsp.cpp                                                        */
/*    NOTE: An example of using NSP-library functions                       */
/*       NSP-functions are used :                                           */
/*          Tone signal generator - nspsToneInit, nspsbTone                 */
/*          Windowing functions - nspsWinHamming, nspsWinBartlett           */
/*          FIR filter functions - nspsFirInit, nspsbFir, nspFirFree        */
/*          Fast Fourier Transform functions - nspsRealFftl                 */
/*==========================================================================*/

#include <owl\applicat.h>
#include <owl\decframe.h>

#include "firmaker.h"

/// NSP Application

class xNspApp :public TApplication {
public:
   xNspApp() :TApplication() {}
   virtual void InitMainWindow();
};

void xNspApp::InitMainWindow()
{
   TDecoratedFrame* frame = new TDecoratedFrame(NULL,
      " NSP-functions example",new xFirMaker(NULL));
   frame->Attr.W = 400;
   frame->Attr.H = 320;
   frame->SetIcon(this,TResId("XNSP"));
   SetMainWindow(frame);
   EnableCtl3d();
}

//////////////////////////////  OwlMain
//////////////////////////////  OwlMain

int OwlMain(int,char**)
{
   return xNspApp().Run();
}

