///////////////////////////////////////////////////////////////////////////////////////
//  CSCPanel
//////////////////////////////////////////////////////////////////////////////////////

#include "Panel.h"
#include "BringupFrame.h"

#include <wx/dcscreen.h>
//#include <wx/cursor.h>

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCPanel, wxPanel)
  EVT_LEFT_DOWN( CSCPanel::OnMouseLeftDown )
  EVT_LEFT_UP( CSCPanel::OnMouseLeftUp )
  EVT_MOTION( CSCPanel::OnMouseMotion )
  EVT_LEAVE_WINDOW(CSCPanel::OnMouseLeave)
  EVT_SET_FOCUS(CSCPanel::OnSetFocus)
END_EVENT_TABLE()
 /* *INDENT-ON* */

#ifdef BU_WXWIN_2_8   
#ifdef __WXGTK__
  #define USE_GLOBAL_CURSOR
#else
  #define SIZE_FRAME
#endif
#endif

extern wxCursor   g_globalCursor;

CSCPanel::CSCPanel(CSCBringupFrame * pFrame, EType type):wxPanel(pFrame, -1, wxDefaultPosition, wxDefaultSize,
        wxSUNKEN_BORDER |
        wxTAB_TRAVERSAL)
{
    m_eType = type;
    m_bLeftDown = false;
    m_bCapture = false;
    m_pFrame = pFrame;
    m_bCursorRes = false;

    m_dXProportion = 0.25;
    m_dYProportion = 0.25;

    m_nOffset = 100;

    CAPT_WIDTH = 4;

#ifdef __WXMSW__
    m_nPixel = 6;
#else

    m_nPixel = 4;
#endif

#ifdef USE_GLOBAL_CURSOR
    m_globalCursor = g_globalCursor;
#endif
}

void
CSCPanel::OnSetFocus(wxFocusEvent & event)
{
    //wxPuts("On Set Focus");  
}

void
CSCPanel::OnMouseLeave(wxMouseEvent & event)
{
    if (!m_bCapture && m_bCursorRes) {

#ifdef USE_GLOBAL_CURSOR                  
      //::wxSetCursor(wxCursor(wxCURSOR_ARROW));
      ::wxSetCursor(m_globalCursor);
#endif
        SetCursor(wxCursor(wxCURSOR_ARROW));
        m_bCursorRes = false;
//      wxPuts("Set Cursor Arrow on Leave" );
    }

    event.Skip();
}

void
CSCPanel::OnMouseLeftDown(wxMouseEvent & event)
{
    if (m_bCursorRes) {
        m_bLeftDown = true;

        if (!m_bCapture) {
            m_bCapture = true;
            CaptureMouse();

            m_DragOrigin = event.GetPosition();

            DrawDraggedHandle(m_DragOrigin);
            m_PrevPos = m_DragOrigin;
        }
    }

    event.Skip();
}

void
CSCPanel::OnMouseLeftUp(wxMouseEvent & event)
{
    m_bLeftDown = false;

    if (m_bCursorRes) {
        if (m_bCapture) {
            wxPoint evPos = event.GetPosition();

            DrawDraggedHandle(evPos);

            bool bNotRes = (m_eType == SIZE_VERT && evPos.x == m_DragOrigin.x)
                || (m_eType == SIZE_HORIZ && evPos.y == m_DragOrigin.y);

            if (!bNotRes) {
                Resize(m_LastPos);
#ifdef USE_GLOBAL_CURSOR                  
                //::wxSetCursor(wxCursor(wxCURSOR_ARROW));                
                ::wxSetCursor(m_globalCursor);
#endif
                SetCursor(wxCursor(wxCURSOR_ARROW));
                m_bCursorRes = false;
//        wxPuts("Set Cursor Arrow on Left Up" );
            }

            m_bCapture = false;
            ReleaseMouse();

            m_dXProportion =
                ((double) GetSize().GetWidth()) /
                m_pFrame->GetClientSize().GetWidth();
            m_dYProportion =
                ((double) GetSize().GetHeight()) /
                m_pFrame->GetClientSize().GetHeight();
#ifdef SIZE_FRAME
            if (/*m_eType == SIZE_HORIZ &&*/ !bNotRes) {
#else
              if (m_eType == SIZE_HORIZ && !bNotRes) {
#endif
                wxSizeEvent event;

                m_pFrame->OnSize(event);
            }
        }
    }

    event.Skip();
}

bool
CSCPanel::InSizeRegion(wxPoint pos)
{
    // Since EType only has two enums (SIZE_HORIZ and SIZE_VERT), one of the
    // two cases must be executed and res can be initialized to false or true.
    bool res(false);

    switch (m_eType) {
     case SIZE_VERT:
         res = pos.x >= 0 && pos.x < CAPT_WIDTH-1;
         break;
     case SIZE_HORIZ:
         res = pos.y >= 0 && pos.y < CAPT_WIDTH-1;
         break;
    }

    return res;
}

void
CSCPanel::OnMouseMotion(wxMouseEvent & event)
{
    wxPoint pos(event.GetPosition());

    if (InSizeRegion(pos)) {
        if (!m_bCursorRes) {

#ifdef USE_GLOBAL_CURSOR                  
          m_globalCursor = g_globalCursor;
          ::wxSetCursor(m_eType == SIZE_VERT ? 
            wxCursor(wxCURSOR_SIZEWE) :
       wxCursor(wxCURSOR_SIZENS));
#endif
            SetCursor(m_eType ==
                      SIZE_VERT ? wxCursor(wxCURSOR_SIZEWE) :
                      wxCursor(wxCURSOR_SIZENS));
            m_bCursorRes = true;
            //wxPuts("Set Cursor RESIZE ");
        }
    } else {
        if (!m_bCapture && m_bCursorRes)        // if(!m_bLeftDown && m_bCursorRes )
        {
#ifdef USE_GLOBAL_CURSOR                  
          //::wxSetCursor(wxCursor(wxCURSOR_ARROW));
          ::wxSetCursor(m_globalCursor);
#endif
            SetCursor(wxCursor(wxCURSOR_ARROW));
            m_bCursorRes = false;
            //wxPuts("Set Cursor Arrow" );
        }
    }

    if (m_bLeftDown && m_bCursorRes) {
        DrawDraggedHandle(m_PrevPos);
        DrawDraggedHandle(pos);
        m_PrevPos = pos;
    }

    event.Skip();
}

#define _IMG_A  0xAA
#define _IMG_C  0x55

static const unsigned char _gCheckerImg[8] =
    { _IMG_C, _IMG_A, _IMG_C, _IMG_A, _IMG_C, _IMG_A, _IMG_C, _IMG_A };

void
CSCPanel::DrawDraggedHandle(wxPoint pos)
{
    wxScreenDC dc;
    int ofsX = 0;
    int ofsY = 0;

    wxScreenDC::StartDrawingOnTop(m_pFrame);

    ClientToScreen(&ofsX, &ofsY);

    int prevLF = dc.GetLogicalFunction();

    wxBitmap checker((const char *) _gCheckerImg, 8, 8);

    wxBrush checkerBrush(checker);

    //dc.SetPen( *wxBLACK_PEN);
    dc.SetBrush(checkerBrush);

#ifdef __WXMSW__
    dc.SetLogicalFunction(wxXOR);
#else
    dc.SetLogicalFunction(wxINVERT);
#endif

    int iNewX, iNewY;
    int iWidth, iHeight;

    GetSize(&iWidth, &iHeight);

    int iW, iH;


    m_pFrame->GetClientSize(&iW, &iH);

    switch (m_eType) {
     case SIZE_VERT:
         {
             iNewX = pos.x;

             if (iWidth - pos.x < m_nOffset) {
                 iNewX = iWidth - m_nOffset;
             } else if (iWidth - pos.x > iW - m_nOffset) {
                 iNewX = iWidth + m_nOffset - iW;
             }

             m_LastPos.x = iNewX;
             dc.DrawRectangle(iNewX + ofsX - 1, 0 + ofsY, m_nPixel,
                              GetSize().GetHeight());
             break;

         }
     case SIZE_HORIZ:
         {
             iNewY = pos.y;

             if (iHeight - pos.y < m_nOffset) {
                 iNewY = iHeight - m_nOffset;
             } else if (iHeight - pos.y > iH - m_nOffset) {
                 iNewY = iHeight + m_nOffset - iH;
             }

             m_LastPos.y = iNewY;
             dc.DrawRectangle(0 + ofsX, iNewY + ofsY - 1,
                              GetSize().GetWidth(), m_nPixel);
             break;
         }
    }

    dc.SetLogicalFunction(prevLF);
    wxScreenDC::EndDrawingOnTop();


}

void
CSCPanel::Resize(wxPoint pos)
{
    int iWidth, iHeight;

    GetSize(&iWidth, &iHeight);

    int x, y;

    GetPosition(&x, &y);

    int iW, iH;

    m_pFrame->GetClientWindow()->GetSize(&iW, &iH);

    //wxSize clSize = m_pFrame->GetClientSize();

    switch (m_eType) {
     case SIZE_VERT:
         {
             iWidth -= pos.x;
             x += pos.x;
             iW += pos.x;
             break;
         }
     case SIZE_HORIZ:
         {
             iHeight -= pos.y;
             y += pos.y;
             iH += pos.y;
             break;
         }
    }

    SetSize(x, y, iWidth, iHeight);
    m_pFrame->GetClientWindow()->SetSize(iW, iH);

}

double
CSCPanel::GetProportion()
{
    switch (m_eType) {
     case SIZE_VERT:
         return m_dXProportion;

     case SIZE_HORIZ:
         return m_dYProportion;

     default:
         return 0;
    }
}
