#ifndef INCLUDED_PANEL
#define INCLUDED_PANEL

#include <wx/panel.h>

class CSCBringupFrame;

class CSCPanel:public wxPanel
{
  public:
    enum EType
    {
        SIZE_HORIZ,
        SIZE_VERT
    };

      CSCPanel(CSCBringupFrame * pFrame, EType type);

    void OnSetFocus(wxFocusEvent & event);
    void OnMouseLeftDown(wxMouseEvent & event);
    void OnMouseLeftUp(wxMouseEvent & event);
    void OnMouseMotion(wxMouseEvent & event);
    void OnMouseLeave(wxMouseEvent & event);

    double GetProportion();

  private:
      bool InSizeRegion(wxPoint pos);

    void Resize(wxPoint pos);
    void DrawDraggedHandle(wxPoint pos);

  protected:
      CSCBringupFrame * m_pFrame;

#if defined(__WXGTK__) && defined(BU_WXWIN_2_8)
    wxCursor m_globalCursor;
#endif

    EType m_eType;
    bool m_bLeftDown;
    bool m_bCapture;
    bool m_bCursorRes;
    double m_dXProportion;
    double m_dYProportion;
    wxPoint m_DragOrigin;
    wxPoint m_PrevPos;
    wxPoint m_LastPos;

    int m_nOffset;
    int m_nPixel;

    int CAPT_WIDTH;

      DECLARE_EVENT_TABLE()
};

#endif
