// DcElement.h: interface for the CSCDcElement class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DCELEMENT_H__1CFF0E30_33FC_43E3_8CE3_F4F7AC7E10DA__INCLUDED_)
#define AFX_DCELEMENT_H__1CFF0E30_33FC_43E3_8CE3_F4F7AC7E10DA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <wx/dc.h>

// To privent default memberwise initialization:
// 1. copy constructor and copy assignment operator are private
// 2. not providing a definition
// 
#define PREVENT_DEFAULT_MEMBERWISE_INITIALIZATION(class_name) \
private: \
   class_name(const class_name& ); \
   class_name& operator=(const class_name& );


//-------------------------------------------------------------------------------
//              CSCDC
//-------------------------------------------------------------------------------
class WXDLLEXPORT CSCDC:public wxDC
{
  public:
    CSCDC()
    {
    };

    ~CSCDC();

    void DrawRotatedText(const wxString & text, wxCoord x, wxCoord y,
                         double angle);
};

//-------------------------------------------------------------------------------
//              CSCDcElement 
//-------------------------------------------------------------------------------

class CSCDcElement
{
///////
  public:
    static void SetDC(CSCDC * pDc)
    {
        sm_pDc = pDc;
    };
    static CSCDC *GetDC()
    {
        return sm_pDc;
    };

  protected:
    static CSCDC *sm_pDc;

///////

  public:
    CSCDcElement();
    CSCDcElement(wxCoord xStart, wxCoord yStart);
    virtual ~ CSCDcElement();

// virtual void Draw(wxDC* pDc) = 0;
    virtual void Draw() = 0;

    wxCoord GetX()
    {
        return m_x;
    };
    void SetX(wxCoord NewX)
    {
        m_x = NewX;
    };
    void AddToX(int NewX)
    {
        m_x += NewX;
    };

    wxCoord GetY()
    {
        return m_y;
    };
    void SetY(wxCoord NewY)
    {
        m_y = NewY;
    };
    void AddToY(int NewY)
    {
        m_y += NewY;
    };

    virtual void Rotate90(wxCoord iWidth) = 0;
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight) = 0;
    virtual void Rotate270(wxCoord iHeight) = 0;


    virtual void Reflection(wxCoord iWidth) = 0;
    virtual void ReflectRotate90() = 0;
    virtual void ReflectRotate180(wxCoord iHeight) = 0;
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight) = 0;

    virtual void FlipH(wxCoord iWidth)
    {
        Reflection(iWidth);
    };
    virtual void FlipV(wxCoord iHeight)
    {
        ReflectRotate180(iHeight);
    };


    virtual void Place(wxCoord xStart, wxCoord yStart);

/*
   virtual void FlipH( wxCoord iHeight, wxCoord iPinWidth ) {};
   virtual void FlipV( wxCoord iWidth, wxCoord iPinWidth ) {};
   virtual void Rotate90( wxCoord iWidth,  wxCoord iPinWidth) {};
   virtual void Rotate180( wxCoord iWidth, wxCoord iHeight, wxCoord iPinWidth) {}; 
   virtual void Rotate270( wxCoord iHeight, wxCoord iPinWidth ) {};
*/
  protected:

    virtual void PointRotate90(wxCoord & x, wxCoord & y, wxCoord iWidth)
    {
        wxCoord tmp = x;

        x = y;
        y = iWidth - tmp;
    };
    virtual void PointRotate180(wxCoord & x, wxCoord & y, wxCoord iWidth,
                                wxCoord iHeight)
    {
        x = iWidth - x;
        y = iHeight - y;
    };
    virtual void PointRotate270(wxCoord & x, wxCoord & y, wxCoord iHeight)
    {
        wxCoord tmp = x;

        x = iHeight - y;
        y = tmp;
    }

    virtual void PointReflect(wxCoord & x, wxCoord iWidth)
    {
        x = iWidth - x;
    };

    virtual void PointReflectRotate90(wxCoord & x, wxCoord & y)
    {
        wxCoord tmp = x;

        x = y;
        y = tmp;
    };

    virtual void PointReflectRotate180(wxCoord & y, wxCoord iHeight)
    {
        y = iHeight - y;
    };

    virtual void PointReflectRotate270(wxCoord & x, wxCoord & y,
                                       wxCoord iWidth, wxCoord iHeight)
    {
        wxCoord tmp = iWidth - x;

        x = iHeight - y;
        y = tmp;
    }

    virtual void PointFlipH(wxCoord & x, wxCoord iWidth)
    {
        PointReflect(x, iWidth);
    };
    virtual void PointFlipV(wxCoord & y, wxCoord iHeight)
    {
        PointReflectRotate180(y, iHeight);
    };


  protected:
    wxCoord m_x;
    wxCoord m_y;
};

//-------------------------------------------------------------------------------
//              CSCPoint
//-------------------------------------------------------------------------------

class CSCPoint:public CSCDcElement
{
  public:
    CSCPoint(wxCoord xStart, wxCoord yStart);
    virtual ~ CSCPoint();

    virtual void Draw();

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

// virtual void Draw(wxDC* pDc);
};


//-------------------------------------------------------------------------------
//              CSCLine
//-------------------------------------------------------------------------------

class CSCLine:public CSCDcElement
{
  public:
    CSCLine(wxCoord xStart, wxCoord yStart, wxCoord xEnd, wxCoord yEnd);
    virtual ~ CSCLine();

    wxCoord GetX2()
    {
        return m_x2;
    };
    void SetX2(wxCoord NewX)
    {
        m_x2 = NewX;
    };

    wxCoord GetY2()
    {
        return m_y2;
    };
    void SetY2(wxCoord NewY)
    {
        m_y2 = NewY;
    };

    virtual void Place(wxCoord xStart, wxCoord yStart);
    virtual void Draw();

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

    const wxCoord *getFirstPointXPtr()
    {
        return &m_x;
    };
    const wxCoord *getFirstPointYPtr()
    {
        return &m_y;
    };

    const wxCoord *getLastPointXPtr()
    {
        return &m_x2;
    };
    const wxCoord *getLastPointYPtr()
    {
        return &m_y2;
    };

// virtual void Draw(wxDC* pDc);
// virtual void FlipH( wxCoord iWidth, wxCoord iPinWidth);

  private:
    wxCoord m_x2;
    wxCoord m_y2;
};

//-------------------------------------------------------------------------------
//              CSCHorizFoot
//-------------------------------------------------------------------------------

// For wxCAP_PROJECTING pen style

class CSCHorizFoot:public CSCLine
{
  public:
    CSCHorizFoot(wxCoord xStart, wxCoord yStart, wxCoord length);
};

//-------------------------------------------------------------------------------
//              CSCLines
//-------------------------------------------------------------------------------

class CSCLines:public CSCDcElement
{
  public:
    CSCLines(int iPointCount, wxPoint * pPoints, wxCoord xoffset =
             0, wxCoord yoffset = 0);
    virtual ~ CSCLines();

    wxCoord GetLastX()
    {
        return m_pPoints[m_iPointCount - 1].x;
    };
    wxCoord GetLastY()
    {
        return m_pPoints[m_iPointCount - 1].y;
    };

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

    virtual void Place(wxCoord xStart, wxCoord yStart);

    virtual void Draw();

  private:
    int m_iPointCount;
    wxPoint *m_pPoints;

    PREVENT_DEFAULT_MEMBERWISE_INITIALIZATION(CSCLines)
};

//-------------------------------------------------------------------------------
//              CSCEllipse
//-------------------------------------------------------------------------------

class CSCEllipse:public CSCDcElement
{
  public:
    CSCEllipse(wxCoord xStart, wxCoord yStart, wxCoord iWidth,
               wxCoord iHeight);
    virtual ~ CSCEllipse();

    virtual void Draw();

// virtual void Draw(wxDC* pDc);
// void FlipH( wxCoord iWidth, wxCoord iPinWidth);
// void FlipV( wxCoord iHeight, wxCoord iPinWidth);

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

  private:
      wxCoord m_width;
    wxCoord m_height;
};

//-------------------------------------------------------------------------------
//              CSCEllipticArc
//-------------------------------------------------------------------------------

class CSCEllipticArc:public CSCDcElement
{
  public:
    CSCEllipticArc(wxCoord xStart, wxCoord yStart, wxCoord iWidth,
                   wxCoord iHeight, double dStartAngle, double dEndAngle);
      virtual ~ CSCEllipticArc();

    virtual void Draw();

// virtual void Draw(wxDC* pDc);
// void FlipH( wxCoord iWidth, wxCoord iPinWidth);
// void FlipV( wxCoord iHeight, wxCoord iPinWidth);

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

    void ArcWH(wxCoord & arcW, wxCoord & arcH, wxCoord & xS, wxCoord & yS,
               wxCoord & xE, wxCoord & yE);
    void ArcCoord(wxCoord & arcX, wxCoord & arcY, double angle);

    wxCoord ArcWidth()
    {
        return m_arcWidth;
    };
    wxCoord ArcHeight()
    {
        return m_arcHeight;
    };

  private:
    wxCoord m_width;
    wxCoord m_height;
    wxCoord m_arcWidth;
    wxCoord m_arcHeight;
    double m_startAngle;
    double m_endAngle;
};

//-------------------------------------------------------------------------------
//              CSCRectangle
//-------------------------------------------------------------------------------

class CSCRectangle:public CSCDcElement
{
  public:
    CSCRectangle(wxCoord xStart, wxCoord yStart, wxCoord iWidth,
                 wxCoord iHeight);
    virtual ~ CSCRectangle();

    virtual void Draw();

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

    wxCoord GetWidth()
    {
        return m_width;
    };
    wxCoord GetHeight()
    {
        return m_height;
    };
/* 
   virtual void FlipH( wxCoord iWidth, wxCoord iPinWidth );
   virtual void FlipV( wxCoord iWidth, wxCoord iPinWidth );
   virtual void Rotate90( wxCoord iWidth,  wxCoord iPinWidth);
   virtual void Rotate180( wxCoord iWidth, wxCoord iHeight, wxCoord iPinWidth); 
   virtual void Rotate270( wxCoord iHeight, wxCoord iPinWidth );
*/
// virtual void Draw(wxDC* pDc);

  private:
    wxCoord m_width;
    wxCoord m_height;
};

//-------------------------------------------------------------------------------
//              CSCPolygon
//-------------------------------------------------------------------------------

class CSCPolygon:public CSCDcElement
{
  public:
    CSCPolygon(int iPointCount, wxPoint * pPoints, wxCoord iWidth,
               wxCoord iHeight);
// CSCPolygon(wxCoord xStart, wxCoord yStart, int iPointCount, wxPoint* pPoints, wxCoord iWidth, wxCoord iHeight);
    virtual ~ CSCPolygon();

    virtual void Draw();

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

    virtual void Place(wxCoord xStart, wxCoord yStart);

// virtual void FlipH( wxCoord iHeight, wxCoord iPinWidth );
// virtual void FlipV( wxCoord iWidth, wxCoord iPinWidth );
// virtual void Rotate90( wxCoord iWidth, wxCoord iPinWidth );
// virtual void Rotate180( wxCoord iWidth, wxCoord iHeight, wxCoord iPinWidth ); 
// virtual void Draw(wxDC* pDc);

  private:
    int m_iPointCount;
    wxPoint *m_pPoints;

    wxCoord m_width;
    wxCoord m_height;

      PREVENT_DEFAULT_MEMBERWISE_INITIALIZATION(CSCPolygon)
};

//-------------------------------------------------------------------------------
//              CSCText
//-------------------------------------------------------------------------------

class CSCText:public CSCDcElement
{
  public:
    enum ELayout
    {
        TOP_LEFT,
        TOP_RIGHT,
        BOTTOM_LEFT,
        BOTTOM_RIGHT,
        CENTER
    };

      CSCText(const wxString & text);
      CSCText(const wxString & text, wxCoord xStart, wxCoord yStart,
              ELayout eLayout = TOP_LEFT);
      CSCText(const char *text);
      CSCText(const char *text, wxCoord xStart, wxCoord yStart,
              ELayout eLayout = TOP_LEFT);
      virtual ~ CSCText();

    virtual void Draw();

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

    void getTextExtent(wxCoord * w, wxCoord * h, wxCoord * descent =
                       NULL, wxCoord * externalLeading = NULL, wxFont * font =
                       NULL);
    
    void SetText(const char *text)
    {
        m_text = text;
    };
    const wxString & GetText()
    {
        return m_text;
    };

// virtual void Draw(wxDC* pDc);
  protected:
    wxString m_text;

  private:
    double m_angle;
};


//-------------------------------------------------------------------------------
//              CSCFootChar
//-------------------------------------------------------------------------------

class CSCFootChar:public CSCText
{
  public:
    enum EFootType
    {
        FOOT_RIGHT,
        FOOT_UPPER,
        FOOT_LEFT,
        FOOT_BOTTOM
    };

    enum EFootPoint
    {
        FIRST,
        LAST
    };

      CSCFootChar(const wxString & text, EFootType eFootType);
      virtual ~ CSCFootChar();

    void Layout(wxCoord xFoot, wxCoord yFoot);
    virtual void Draw();

    virtual void Rotate90(wxCoord iWidth);
    virtual void Rotate180(wxCoord iWidth, wxCoord iHeight);
    virtual void Rotate270(wxCoord iHeight);

    virtual void Reflection(wxCoord iWidth);
    virtual void ReflectRotate90();
    virtual void ReflectRotate180(wxCoord iHeight);
    virtual void ReflectRotate270(wxCoord iWidth, wxCoord iHeight);

    void setFootType(EFootType eFootType)
    {
        m_eFootType = eFootType;
    };
    EFootType getFootType()
    {
        return m_eFootType;
    };


  private:
    void ChangeFootType(int iRotate, bool bReflect = false);

  private:
    EFootType m_eFootType;
};


#endif // !defined(AFX_DCELEMENT_H__1CFF0E30_33FC_43E3_8CE3_F4F7AC7E10DA__INCLUDED_)
