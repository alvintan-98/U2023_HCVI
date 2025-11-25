/*==========================================================================*/
/* MODULE: NSP functions simple user. Graph data display.                   */
/*    COPYRIGHT: (cs) 1994,1995                                             */
/*    VERSION: 1.02                                                         */
/*    DATE: 8-Dec-94                                                        */
/*    AUTHOR: B.Sabanin                                                     */
/*    ENVIRONMENT: Win(NT)+BC402                                            */
/*    FILE: display.cpp                                                     */
/*    NOTE: Simple graph.data representator                                 */
/*==========================================================================*/

#include <stdio.h>
#include <math.h>
#include <owl\gdiobjec.h>
#include <owl\point.h>
#include <owl\dc.h>

#include "display.h"

static char strbuf[81] = "";

DEFINE_RESPONSE_TABLE1(xDisplay,TWindow)
   EV_WM_PAINT,
   EV_WM_SIZE,
END_RESPONSE_TABLE;

#define YLOGFMTSTR   "%.1f(Db)"
#define YLINFMTSTR   "%.2f"
#define XFMTSTR      "%03.0f"

xDisplay::xDisplay(TWindow* parent,TRect r,BOOL IsLogY)
:TWindow(parent),y(NULL),npoints(0),isLogY(IsLogY),isGrid(TRUE)
{
   Attr.Style &= ~WS_BORDER;
   Attr.X = r.left;
   Attr.Y = r.top;
   Attr.W = r.Width();
   Attr.H = r.Height();
   strcpy(yfrmt,isLogY ? YLOGFMTSTR : YLINFMTSTR);
   strcpy(xfrmt,XFMTSTR);
}

xDisplay::~xDisplay()
{
   if(y) delete y;
   Destroy();
}

void xDisplay::EvSize(UINT type,TSize& sz)
{
   TWindow::EvSize(type,sz);
   Invalidate();
}

int xDisplay::IsValid()
{
   return (npoints >1 && NULL!=y);
}

// Find bound values of signal for the presentation
//
int xDisplay::FindMinMax()
{
   if(!IsValid()) return 0;
   ymin = ymax = y[0];
   for(int n=1; n<npoints; n++) {
      float ytmp = y[n];
      if(ytmp >ymax) ymax = ytmp;
      if(ytmp <ymin) ymin = ytmp;
   }
   xmin = 0;
   xmax = npoints;
   return 1;
}

// New signal
//
int xDisplay::SetNewY(int Length,float* newy)
{
   if(Length <2 || !newy) return 0;
   if(y) delete y;
   if(NULL==(y = new float[npoints=Length])) return 0;
   for(int i=0; i<npoints; i++) {
      float tmp = newy[i];
      y[i] = isLogY ? (tmp >0 ? 20*log10(tmp) : 0) : tmp;
   }
   return 1;
}

// Grid size
#define XGRD   (4)
#define YGRD   (4)

// Fast draw vertical and horizontal lines
#define FASTVLINE(dc,l,t,h)   dc.PatBlt(l, t, 1, h, PATCOPY)
#define FASTHLINE(dc,l,t,w)   dc.PatBlt(l, t, w, 1, PATCOPY)

// Drawing mode. Connect the curves points with line.
//    y - array of values to draw.
//    a,b - parameters are scale multipliers.
//
void xDisplay::AsLineDraw(float* y,TDC& dc,float ax,float bx,float ay,float by,TColor color)
{
   dc.SelectObject(TPen(color));
   dc.MoveTo(ax+bx*0,ay-by*y[0]);
   for(int n=1; n<npoints; n++)
      dc.LineTo(ax+bx*n,ay-by*y[n]);
   dc.RestorePen();
}

// Graph. data painter
//
void xDisplay::Paint(TDC& dc,bool erase,TRect&)
{
   if(IsIconic()) return;
   TRect r = GetClientRect();
   if(erase) dc.BitBlt(r,dc,TPoint(0,0),WHITENESS);
   if(IsValid()) {
      int i;
      dc.SelectObject(TBrush(TColor::Black));
      dc.Rectangle(r);
      dc.RestoreBrush();
      r=r.InflatedBy(-1,-1);
      int dx = r.right-r.left;
      int dy = r.bottom-r.top;
      int ddx=dx/XGRD;
      int ddy=dy/YGRD;
      if(ddx >0 && ddy >0) {
         // Grid
         if(isGrid) {
            dc.SelectObject(TBrush(TColor::Gray));
            for(i=1;i<YGRD;i++)
               FASTVLINE(dc,r.left+ddx*i,r.top,r.Height());
            for(i=1;i<XGRD;i++)
               FASTHLINE(dc,r.left,r.top+ddy*i,r.Width());
            dc.RestoreBrush();
         }
         // Curve
         float bx = dx/(xmax-xmin);
         float ax = r.left-bx*xmin;
         float by = 0.0f;
         if((ymax-ymin) >0.0f) by = dy/(ymax-ymin);
         float ay = -by*ymax;

         AsLineDraw(y,dc,ax,bx,-ay,by,TColor::LtGreen);

         // axis mark
         int oldbk = dc.SetBkColor(TColor::Black);
         int oldMode = dc.SetBkMode(OPAQUE);
         int oldTextColor = dc.SetTextColor(TColor::LtGray);
         dc.SelectStockObject(ANSI_FIXED_FONT);

         sprintf(strbuf,yfrmt,ymax);
         dc.SetTextAlign(TA_RIGHT|TA_TOP);
         dc.TextOut(r.right,r.top+2,strbuf);

         sprintf(strbuf,yfrmt,ymin);
         dc.SetTextAlign(TA_RIGHT|TA_BOTTOM);
         dc.TextOut(r.right,r.bottom-2,strbuf);

         dc.SetTextColor(oldTextColor);
         dc.SetBkMode(oldMode);
         dc.SetBkColor(oldbk);
         dc.RestoreFont();
         return;
      }
   }
   dc.TextOut(r.left+15,r.top+15,"Invalid data to draw");
}

