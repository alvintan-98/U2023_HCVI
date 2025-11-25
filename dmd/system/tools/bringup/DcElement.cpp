// DcElement.cpp: implementation of the CSCDcElement class.
//
//////////////////////////////////////////////////////////////////////

#include "DcElement.h"
#include <wx/gdicmn.h>
#include <wx/dc.h>
#include <wx/log.h>
#include <math.h>

#ifdef BU_WXWIN_2_8
#include <wx/image.h>
#endif

#define PI 3.1415926535

static inline double
DegToRad(double deg)
{
    return (deg * PI) / 180.0;
};
static inline double
Exp2(double x)
{
    return x * x;
};

#define max(a,b)    (((a) > (b)) ? (a) : (b))
#define min(a,b)    (((a) < (b)) ? (a) : (b))
static inline wxCoord
DoubleToInt(double d)
{
    return (wxCoord) (d + (d > 0 ? 0.5 : -0.5));
};
static inline double
DoubleModulus(double x, double y)
{
    return x - ((int) (x / y) * y);
};

//===============================================================================
//              CSCDcElement 
//===============================================================================

CSCDC *
    CSCDcElement::sm_pDc = NULL;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDcElement::CSCDcElement():
m_x(0), m_y(0)
{

}

CSCDcElement::CSCDcElement(wxCoord xStart, wxCoord yStart):
m_x(xStart), m_y(yStart)
{

}

CSCDcElement::~CSCDcElement()
{

}

void
CSCDcElement::Place(wxCoord xStart, wxCoord yStart)
{
    m_x += xStart;
    m_y += yStart;
}

//===============================================================================
//              CSCPoint 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CSCPoint::CSCPoint(wxCoord xStart, wxCoord yStart):
CSCDcElement(xStart, yStart)
{
}

CSCPoint::~CSCPoint()
{

}

/*
void CSCPoint::Draw(wxDC* pDc)
{ 
   pDc->DrawPoint(m_x, m_y);
}
*/
void
CSCPoint::Draw()
{
    sm_pDc->DrawPoint(m_x, m_y);
}


void
CSCPoint::Rotate90(wxCoord iWidth)
{
    PointRotate90(m_x, m_y, iWidth);
    m_y -= 1;
}

void
CSCPoint::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    PointRotate180(m_x, m_y, iWidth, iHeight);
    m_x -= 1;
    m_y -= 1;
}

void
CSCPoint::Rotate270(wxCoord iHeight)
{
    PointRotate270(m_x, m_y, iHeight);
    m_x -= 1;
}

void
CSCPoint::Reflection(wxCoord iWidth)
{
    PointReflect(m_x, iWidth);
    m_x -= 1;
}

void
CSCPoint::ReflectRotate90()
{
    PointReflectRotate90(m_x, m_y);
}

void
CSCPoint::ReflectRotate180(wxCoord iHeight)
{
    PointReflectRotate180(m_y, iHeight);
    m_y -= 1;
}

void
CSCPoint::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    PointReflectRotate270(m_x, m_y, iWidth, iHeight);
    m_x -= 1;
    m_y -= 1;
}

//===============================================================================
//              CSCLine 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CSCLine::CSCLine(wxCoord xStart, wxCoord yStart, wxCoord xEnd, wxCoord yEnd):
CSCDcElement(xStart, yStart), m_x2(xEnd), m_y2(yEnd)
{
}

CSCLine::~CSCLine()
{

}

/*
void CSCLine::Draw(wxDC* pDc)
{ 

   pDc->DrawLine(m_x, m_y, m_x2, m_y2);
}
*/

void
CSCLine::Place(wxCoord xStart, wxCoord yStart)
{
    m_x += xStart;
    m_y += yStart;
    m_x2 += xStart;
    m_y2 += yStart;
}

void
CSCLine::Draw()
{
    sm_pDc->DrawLine(m_x, m_y, m_x2, m_y2);
}

void
CSCLine::Rotate90(wxCoord iWidth)
{
    PointRotate90(m_x, m_y, iWidth);
    m_y -= 1;
    PointRotate90(m_x2, m_y2, iWidth);
    m_y2 -= 1;
}

void
CSCLine::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    PointRotate180(m_x, m_y, iWidth, iHeight);
    m_x -= 1;
    m_y -= 1;
    PointRotate180(m_x2, m_y2, iWidth, iHeight);
    m_x2 -= 1;
    m_y2 -= 1;
}

void
CSCLine::Rotate270(wxCoord iHeight)
{
    PointRotate270(m_x, m_y, iHeight);
    m_x -= 1;
    PointRotate270(m_x2, m_y2, iHeight);
    m_x2 -= 1;
}

void
CSCLine::Reflection(wxCoord iWidth)
{
    PointReflect(m_x, iWidth);
    m_x -= 1;
    PointReflect(m_x2, iWidth);
    m_x2 -= 1;
}

void
CSCLine::ReflectRotate90()
{
    PointReflectRotate90(m_x, m_y);
    PointReflectRotate90(m_x2, m_y2);
}

void
CSCLine::ReflectRotate180(wxCoord iHeight)
{
    PointReflectRotate180(m_y, iHeight);
    m_y -= 1;
    PointReflectRotate180(m_y2, iHeight);
    m_y2 -= 1;
}

void
CSCLine::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    PointReflectRotate270(m_x, m_y, iWidth, iHeight);
    m_x -= 1;
    m_y -= 1;
    PointReflectRotate270(m_x2, m_y2, iWidth, iHeight);
    m_x2 -= 1;
    m_y2 -= 1;
}

//===============================================================================
//              CSCHorizFoot 
//===============================================================================

CSCHorizFoot::CSCHorizFoot(wxCoord xStart, wxCoord yStart, wxCoord length):
CSCLine(xStart, yStart, xStart + length - 1, yStart)
{
}

//===============================================================================
//              CSCLines 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCLines::CSCLines(int iPointCount, wxPoint * pPoints, wxCoord xoffset,
                   wxCoord yoffset):
CSCDcElement(xoffset, yoffset),
m_iPointCount(iPointCount),
m_pPoints(pPoints)
{
}

CSCLines::~CSCLines()
{
    delete[]m_pPoints;
}

void
CSCLines::Rotate90(wxCoord iWidth)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointRotate90(m_pPoints[i].x, m_pPoints[i].y, iWidth - 1);
}

void
CSCLines::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointRotate180(m_pPoints[i].x, m_pPoints[i].y, iWidth - 1,
                       iHeight - 1);
}

void
CSCLines::Rotate270(wxCoord iHeight)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointRotate270(m_pPoints[i].x, m_pPoints[i].y, iHeight - 1);
}

void
CSCLines::Reflection(wxCoord iWidth)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointReflect(m_pPoints[i].x, iWidth - 1);
}

void
CSCLines::ReflectRotate90()
{
    for (int i = 0; i < m_iPointCount; i++)
        PointReflectRotate90(m_pPoints[i].x, m_pPoints[i].y);
}

void
CSCLines::ReflectRotate180(wxCoord iHeight)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointReflectRotate180(m_pPoints[i].y, iHeight - 1);
}

void
CSCLines::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointReflectRotate270(m_pPoints[i].x, m_pPoints[i].y, iWidth - 1,
                              iHeight - 1);
}


void
CSCLines::Place(wxCoord xStart, wxCoord yStart)
{
    for (int i = 0; i < m_iPointCount; i++) {
        m_pPoints[i].x += xStart;
        m_pPoints[i].y += yStart;
    }
}

void
CSCLines::Draw()
{
    sm_pDc->DrawLines(m_iPointCount, m_pPoints, m_x, m_y);
}


//===============================================================================
//              CSCEllipse 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCEllipse::CSCEllipse(wxCoord xStart, wxCoord yStart, wxCoord iWidth, wxCoord iHeight):
CSCDcElement(xStart, yStart), m_width(iWidth), m_height(iHeight)
{
}

CSCEllipse::~CSCEllipse()
{

}

/*
void CSCEllipse::Draw(wxDC* pDc)
{ 
   pDc->DrawEllipse(m_x, m_y, m_width, m_height);
}
*/

//!!!
//void wxDC::DrawEllipticArc(wxCoord x, wxCoord y, wxCoord width, wxCoord height, double start, double end)
//
// if defined __WXMSW__ 
// the arc will be drawn from start to end counter-clockwise motion.
// If start is equal to end, a complete ellipse will be drawn.
//
// if defined __WXGTK__
// the arc will be drawn from min(start,end) to max(start,end) counter-clockwise motion.
// If start is equal to end, a point will be drawn.

void
CSCEllipse::Draw()
{
#ifdef __WXGTK__
    sm_pDc->DrawEllipse(m_x, m_y, m_width - 1, m_height - 1);
#else
    sm_pDc->DrawEllipse(m_x, m_y, m_width, m_height);
#endif
}

/*
void CSCEllipse::FlipV( wxCoord iHeight, wxCoord iPinWidth)
{
   PointFlipV( m_y, iHeight);
   m_y = m_y - m_height + (( iPinWidth - 1) - (iPinWidth >> 1));
}

void CSCEllipse::FlipH( wxCoord iWidth, wxCoord iPinWidth)
{
   PointFlipH( m_x, iWidth);
   m_x = m_x - m_width + (( iPinWidth - 1) - (iPinWidth >> 1));
}
*/

void
CSCEllipse::Rotate90(wxCoord iWidth)
{
    PointRotate90(m_x, m_y, iWidth);
    m_y -= m_width;

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}


void
CSCEllipse::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    PointRotate180(m_x, m_y, iWidth, iHeight);
    m_x -= m_width;
    m_y -= m_height;
}

void
CSCEllipse::Rotate270(wxCoord iHeight)
{
    PointRotate270(m_x, m_y, iHeight);
    m_x -= m_height;

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCEllipse::Reflection(wxCoord iWidth)
{
    PointReflect(m_x, iWidth);
    m_x -= m_width;
}

void
CSCEllipse::ReflectRotate90()
{
    PointReflectRotate90(m_x, m_y);

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCEllipse::ReflectRotate180(wxCoord iHeight)
{
    PointReflectRotate180(m_y, iHeight);
    m_y -= m_height;
}

void
CSCEllipse::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    PointReflectRotate270(m_x, m_y, iWidth, iHeight);

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;

    m_x -= m_width;
    m_y -= m_height;
}

//===============================================================================
//              CSCEllipticArc 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCEllipticArc::CSCEllipticArc(wxCoord xStart, wxCoord yStart, wxCoord iWidth,
                               wxCoord iHeight, double dStartAngle,
                               double dEndAngle):
CSCDcElement(xStart, yStart),
m_width(iWidth),
m_height(iHeight),
m_startAngle(dStartAngle),
m_endAngle(dEndAngle)
{
    wxCoord xS, yS, xE, yE;

    ArcWH(m_arcWidth, m_arcHeight, xS, yS, xE, yE);
}

CSCEllipticArc::~CSCEllipticArc()
{

}


void
CSCEllipticArc::ArcWH(wxCoord & arcW, wxCoord & arcH, wxCoord & xS,
                      wxCoord & yS, wxCoord & xE, wxCoord & yE)
{
    if (m_startAngle == m_endAngle)
#ifdef __WXMSW__
    {
        arcW = m_width;
        arcH = m_height;
        return;
    }
#else
    {
        arcW = 1;
        arcH = 1;
        return;
    }
#endif

    ArcCoord(xS, yS, m_startAngle);
    ArcCoord(xE, yE, m_endAngle);

    wxCoord a = m_width / 2;
    wxCoord b = m_height / 2;

    if (m_startAngle != m_endAngle && xS == xE && yS == yE) {
        arcW = m_width;
        arcH = m_height;
    } else {
        double aS = m_startAngle;
        double aE = m_endAngle;

        if (aS > aE)
            aE += 360.0;

        if (aE >= 360)
            aE = aE - (int) (aE / 360) * 360;

        if (yS >= 0 && xS > 0)  // I 
        {
            a += m_width & 1;
            b += m_height & 1;

            if (yE > 0 && xE >= 0)      // 1
            {
                if (aS <= aE) {
                    arcW = abs(xS - xE) + 1;
                    arcH = abs(yS - yE) + 1;
                } else {
                    arcW = m_width;
                    arcH = m_height;
                }
            } else if (yE >= 0 && xE < 0)       // 2
            {
                arcW = abs(xS - xE) + 1;
                arcH = b - abs(min(yS, yE)) + 1;
            } else if (yE < 0 && xE <= 0)       // 3
            {
                arcW = a + abs(xS) + 1;
                arcH = b + abs(yE) + 1;
            } else if (yE <= 0 && xE > 0)       //4
            {
                arcW = a + abs(max(xS, xE)) + 1;
                arcH = m_height;
            }
        } else if (yS > 0 && xS <= 0)   // II
        {
            a += m_width & 1;

            if (yE > 0 && xE >= 0)      //4
            {
                arcW = m_width;
                arcH = b + abs(max(yS, yE));
            } else if (yE >= 0 && xE < 0)       // 1
            {
                if (aS <= aE) {
                    arcW = abs(xS - xE) + 1;
                    arcH = abs(yS - yE) + 1;
                } else {
                    arcW = m_width;
                    arcH = m_height;
                }
            } else if (yE < 0 && xE <= 0)       // 2
            {
                arcW = a - abs(min(xS, xE)) + 1;
                arcH = abs(yS - yE) + 1;
            } else if (yE <= 0 && xE > 0)       // 3
            {
                arcW = a + abs(xE) + 1;
                arcH = b + abs(yS);
            }
        } else if (yS <= 0 && xS < 0)   // III
        {
            if (yE > 0 && xE >= 0)      // 3
            {
                arcW = a + abs(xS);
                arcH = b + abs(yE);
            } else if (yE >= 0 && xE < 0)       // 4
            {
                arcW = a + abs(max(xS, xE));
                arcH = m_height;
            } else if (yE < 0 && xE <= 0)       // 1
            {
                if (aS <= aE) {
                    arcW = abs(xS - xE) + 1;
                    arcH = abs(yS - yE) + 1;
                } else {
                    arcW = m_width;
                    arcH = m_height;
                }
            } else if (yE <= 0 && xE > 0)       // 2
            {
                arcW = abs(xS - xE) + 1;
                arcH = b - abs(min(yS, yE));
            }
        } else if (yS < 0 && xS >= 0)   //IV
        {
            b += m_height & 1;

            if (yE > 0 && xE >= 0)      // 2
            {
                arcW = a - abs(min(xS, xE));
                arcH = abs(yS - yE) + 1;
            } else if (yE >= 0 && xE < 0)       // 3
            {
                arcW = a + abs(xE);
                arcH = b + abs(yS) + 1;
            } else if (yE < 0 && xE <= 0)       // 4
            {
                arcW = m_width;
                arcH = b + abs(max(yS, yE)) + 1;
            } else if (yE <= 0 && xE > 0)       // 1
            {
                if (aS <= aE) {
                    arcW = abs(xS - xE) + 1;
                    arcH = abs(yS - yE) + 1;
                } else {
                    arcW = m_width;
                    arcH = m_height;
                }
            }
        }
    }

// wxLogDebug("W=%d\t H=%d\t S=%f\t E=%f\t", m_width, m_height, m_startAngle, m_endAngle);
// wxLogDebug("xS=%d\t yS=%d\t xE=%d\t yE=%d\t arcW=%d\t arcH=%d\t\n", xS,yS,xE,yE, arcW,arcH);

    a = m_width / 2 + (m_width & 1);
    b = m_height / 2 + (m_height & 1);

    xS = a + xS, yS = b - yS;
    xE = a + xE, yE = b - yE;

// wxLogDebug("xS=%d\t yS=%d\t xE=%d\t yE=%d\t arcW=%d\t arcH=%d\t\n", xS,yS,xE,yE, arcW,arcH);
}

void
CSCEllipticArc::ArcCoord(wxCoord & arcX, wxCoord & arcY, double angle)
{
    double rad = DegToRad(angle);

    arcX = (wxCoord) (((double) m_width / 2.) * cos(rad));
    if (arcX >= 0 || m_width & 1)
        arcX--;

    arcY = (wxCoord) (((double) m_height / 2.) * sin(rad));
    if (arcY <= 0 || m_height & 1)
        arcY++;
}

void
CSCEllipticArc::Draw()
{
#ifdef __WXGTK__
    sm_pDc->DrawEllipticArc(m_x, m_y, m_width - 1, m_height - 1, m_startAngle,
                            m_endAngle);
#else
    sm_pDc->DrawEllipticArc(m_x, m_y, m_width, m_height, m_startAngle,
                            m_endAngle);
#endif
}

void
CSCEllipticArc::Rotate90(wxCoord iWidth)
{
    PointRotate90(m_x, m_y, iWidth);
    m_y -= m_width;

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
    m_startAngle += 90;
    m_endAngle += 90;
}

void
CSCEllipticArc::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    PointRotate180(m_x, m_y, iWidth, iHeight);

    m_x -= m_width;
    m_y -= m_height;
    m_startAngle += 180;
    m_endAngle += 180;
}

void
CSCEllipticArc::Rotate270(wxCoord iHeight)
{
    PointRotate270(m_x, m_y, iHeight);
    m_x -= m_height;

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
    m_startAngle += 270;
    m_endAngle += 270;
}

void
CSCEllipticArc::Reflection(wxCoord iWidth)
{
    PointReflect(m_x, iWidth);
    m_x -= m_width;

    double dTmp = m_startAngle;

    m_startAngle = 180 - m_endAngle;
    m_endAngle = 180 - dTmp;
}

void
CSCEllipticArc::ReflectRotate90()
{
    PointReflectRotate90(m_x, m_y);

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;

    double dTmp = m_startAngle;

    m_startAngle = 270 - m_endAngle;
    m_endAngle = 270 - dTmp;
}

void
CSCEllipticArc::ReflectRotate180(wxCoord iHeight)
{
    PointReflectRotate180(m_y, iHeight);
    m_y -= m_height;

    double dTmp = m_startAngle;

    m_startAngle = -m_endAngle;
    m_endAngle = -dTmp;
}

void
CSCEllipticArc::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    PointReflectRotate270(m_x, m_y, iWidth, iHeight);

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;

    m_x -= m_width;
    m_y -= m_height;

    double dTmp = m_startAngle;

    m_startAngle = 90 - m_endAngle;
    m_endAngle = 90 - dTmp;
}

/*
//===============================================================================
//              CSCCircle 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCCircle::CSCCircle(wxCoord xStart, wxCoord yStart, wxCoord iRadius) :
   radius( iRadius ),
   CSCDcElement(xStart, yStart)
{

}

CSCCircle::~CSCCircle()
{

}

void CSCCircle::Draw(wxDC* pDc)
{ 
   pDc->DrawCircle(x, y, radius);
}
*/

//===============================================================================
//              CSCRectangle 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CSCRectangle::CSCRectangle(wxCoord xStart, wxCoord yStart, wxCoord iWidth, wxCoord iHeight):
CSCDcElement(xStart, yStart), m_width(iWidth), m_height(iHeight)
{
}

CSCRectangle::~CSCRectangle()
{

}

/*
void CSCRectangle::Draw(wxDC* pDc)
{ 
   pDc->DrawRectangle(m_x, m_y, m_width, m_height);
}
*/

void
CSCRectangle::Draw()
{
    sm_pDc->DrawRectangle(m_x, m_y, m_width, m_height);
}

void
CSCRectangle::Rotate90(wxCoord iWidth)
{
    PointRotate90(m_x, m_y, iWidth);
    m_y -= m_width;

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCRectangle::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    PointRotate180(m_x, m_y, iWidth, iHeight);
    m_x -= m_width;
    m_y -= m_height;
}

void
CSCRectangle::Rotate270(wxCoord iHeight)
{
    PointRotate270(m_x, m_y, iHeight);
    m_x -= m_height;

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCRectangle::Reflection(wxCoord iWidth)
{
    PointReflect(m_x, iWidth);
    m_x -= m_width;
}

void
CSCRectangle::ReflectRotate90()
{
    PointReflectRotate90(m_x, m_y);

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCRectangle::ReflectRotate180(wxCoord iHeight)
{
    PointReflectRotate180(m_y, iHeight);
    m_y -= m_height;
}

void
CSCRectangle::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    PointReflectRotate270(m_x, m_y, iWidth, iHeight);

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;

    m_x -= m_width;
    m_y -= m_height;
}

/*
void CSCRectangle::FlipH( wxCoord iWidth, wxCoord iPinWidth )
{
   PointFlipH( m_x, iWidth);
   m_x = m_x - m_width + (( iPinWidth - 1) - (iPinWidth >> 1));
}

void CSCRectangle::FlipV( wxCoord iHeight, wxCoord iPinWidth  )
{
   PointFlipV( m_y, iHeight);
   m_y = m_y - m_height + (( iPinWidth - 1) - (iPinWidth >> 1));
}

void CSCRectangle::Rotate90( wxCoord iWidth, wxCoord iPinWidth )
{
   PointRotate90( m_x, m_y, iWidth);
   m_y = m_y - m_width + (( iPinWidth - 1) - (iPinWidth >> 1));

   wxCoord tmp = m_width;
   m_width = m_height;
   m_height = tmp;
}

void CSCRectangle::Rotate180( wxCoord iWidth, wxCoord iHeight, wxCoord iPinWidth ) 
{
   PointRotate180( m_x, m_y, iWidth, iHeight);
   m_x = m_x - m_width + (( iPinWidth - 1) - (iPinWidth >> 1));
   m_y = m_y - m_height + (( iPinWidth - 1) - (iPinWidth >> 1));
}

void CSCRectangle::Rotate270( wxCoord iHeight, wxCoord iPinWidth  )
{
   PointRotate270( m_x, m_y, iHeight );
   m_x = m_x - m_height + (( iPinWidth - 1) - (iPinWidth >> 1));

   wxCoord tmp = m_width;
   m_width = m_height;
   m_height = tmp;
}
*/
//===============================================================================
//              CSCPolygon 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCPolygon::CSCPolygon(int iPointCount, wxPoint * pPoints, wxCoord iWidth,
                       wxCoord iHeight):
CSCDcElement(),
m_iPointCount(iPointCount),
m_pPoints(pPoints),
m_width(iWidth),
m_height(iHeight)
{
}

/*
CSCPolygon::CSCPolygon(wxCoord xStart, wxCoord yStart, int iPointCount, wxPoint* pPoints, wxCoord iWidth, wxCoord iHeight) :
   m_iPointCount(iPointCount),
   m_pPoints(pPoints),
   m_width(iWidth),
   m_height(iHeight),
   CSCDcElement(xStart, yStart)
{
}
*/
CSCPolygon::~CSCPolygon()
{
    delete[]m_pPoints;
}

/*
void CSCPolygon::Draw(wxDC* pDc)
{ 
   pDc->DrawPolygon(m_iPointCount, m_pPoints, m_x, m_y);
}
*/
void
CSCPolygon::Draw()
{
    sm_pDc->DrawPolygon(m_iPointCount, m_pPoints, m_x, m_y);
}


void
CSCPolygon::Rotate90(wxCoord iWidth)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointRotate90(m_pPoints[i].x, m_pPoints[i].y, iWidth - 1);

// PointRotate270( m_x, m_y, iHeight );
// m_x = iHeight - m_height - 1;

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCPolygon::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointRotate180(m_pPoints[i].x, m_pPoints[i].y, iWidth - 1,
                       iHeight - 1);
}

void
CSCPolygon::Rotate270(wxCoord iHeight)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointRotate270(m_pPoints[i].x, m_pPoints[i].y, iHeight - 1);

// PointRotate270( m_x, m_y, iHeight );
// m_x = iHeight - m_height - 1;

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCPolygon::Reflection(wxCoord iWidth)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointReflect(m_pPoints[i].x, iWidth - 1);
}

void
CSCPolygon::ReflectRotate90()
{
    for (int i = 0; i < m_iPointCount; i++)
        PointReflectRotate90(m_pPoints[i].x, m_pPoints[i].y);

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCPolygon::ReflectRotate180(wxCoord iHeight)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointReflectRotate180(m_pPoints[i].y, iHeight - 1);
}

void
CSCPolygon::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    for (int i = 0; i < m_iPointCount; i++)
        PointReflectRotate270(m_pPoints[i].x, m_pPoints[i].y, iWidth - 1,
                              iHeight - 1);

    wxCoord tmp = m_width;

    m_width = m_height;
    m_height = tmp;
}

void
CSCPolygon::Place(wxCoord xStart, wxCoord yStart)
{
    for (int i = 0; i < m_iPointCount; i++) {
        m_pPoints[i].x += xStart;
        m_pPoints[i].y += yStart;
    }
}

//===============================================================================
//              CSCText 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCText::CSCText(const wxString & text):
CSCDcElement(),
m_text(text),
m_angle(0)
{
}

CSCText::CSCText(const wxString & text, wxCoord xStart, wxCoord yStart,
                 ELayout eLayout):
CSCDcElement(xStart, yStart),
m_text(text),
m_angle(0)
{
    wxCoord textWidth, textHeight;

    CSCDcElement::GetDC()->GetTextExtent(m_text, &textWidth, &textHeight);

    switch (eLayout) {
     case TOP_LEFT:
         break;
     case TOP_RIGHT:
         m_x -= textWidth;
         break;
     case BOTTOM_LEFT:
         m_y -= textHeight;
         break;
     case BOTTOM_RIGHT:
         m_x -= textWidth;
         m_y -= textHeight;
         break;
     case CENTER:
         m_x -= wxCoord(textWidth / 2 + 0.5);
         m_y -= wxCoord(textHeight / 2 + 0.5);
         break;
    };
}

CSCText::CSCText(const char *text):
CSCDcElement(),
m_text(text),
m_angle(0)
{
}

CSCText::CSCText(const char *text, wxCoord xStart, wxCoord yStart,
                 ELayout eLayout):
CSCDcElement(xStart, yStart),
m_text(text),
m_angle(0)
{
    wxCoord textWidth, textHeight;

    CSCDcElement::GetDC()->GetTextExtent(m_text, &textWidth, &textHeight);

    switch (eLayout) {
     case TOP_LEFT:
         break;
     case TOP_RIGHT:
         m_x -= textWidth;
         break;
     case BOTTOM_LEFT:
         m_y -= textHeight;
         break;
     case BOTTOM_RIGHT:
         m_x -= textWidth;
         m_y -= textHeight;
         break;
     case CENTER:
         m_x -= wxCoord(textWidth / 2 + 0.5);
         m_y -= wxCoord(textHeight / 2 + 0.5);
         break;
    };
}

CSCText::~CSCText()
{

}

void
CSCText::getTextExtent(wxCoord * w, wxCoord * h, wxCoord * descent,
                       wxCoord * externalLeading, wxFont * font)
{
    sm_pDc->GetTextExtent(m_text, w, h, descent, externalLeading, font);
}


/*
void CSCText::Draw(wxDC* pDc)
{ 
   pDc->DrawText(m_text, m_x, m_y);
}
*/
void
CSCText::Draw()
{
    if (m_angle == 0)
        sm_pDc->DrawText(m_text, m_x, m_y);
    else
        sm_pDc->DrawRotatedText(m_text, m_x, m_y, m_angle);
}

void
CSCText::Rotate90(wxCoord iWidth)
{
#ifdef __WXGTK__
    wxCoord w, h;

    getTextExtent(&w, &h);
    PointRotate90(m_x, m_y, iWidth);
    m_y -= w;
#else
    PointRotate90(m_x, m_y, iWidth);
#endif
    m_angle = 90;
}

void
CSCText::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    wxCoord w, h;

    getTextExtent(&w, &h);
    PointRotate180(m_x, m_y, iWidth, iHeight);
    m_x -= w;
    m_y -= h;
    m_angle = 0;
}

void
CSCText::Rotate270(wxCoord iHeight)
{
    wxCoord w, h;

    getTextExtent(&w, &h);
    PointRotate270(m_x, m_y, iHeight);
    m_x -= h;
#ifdef __WXMSW__
    m_y += w;
#endif
    m_angle = 90;
}

void
CSCText::Reflection(wxCoord iWidth)
{
    wxCoord w, h;

    getTextExtent(&w, &h);
    PointFlipV(m_x, iWidth);
    m_x -= w;
    m_angle = 0;
}

void
CSCText::ReflectRotate90()
{
#ifdef __WXGTK__
    PointReflectRotate90(m_x, m_y);
#else
    wxCoord w, h;

    getTextExtent(&w, &h);
    PointReflectRotate90(m_x, m_y);
    m_y += w;
#endif
    m_angle = 90;
}

void
CSCText::ReflectRotate180(wxCoord iHeight)
{
    wxCoord w, h;

    getTextExtent(&w, &h);
    PointFlipH(m_y, iHeight);
    m_y -= h;
    m_angle = 0;
}

void
CSCText::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    wxCoord w, h;

    getTextExtent(&w, &h);
    PointReflectRotate270(m_x, m_y, iWidth, iHeight);
    m_x -= h;
#ifdef __WXGTK__
    m_y -= w;
#endif
    m_angle = 90;
}

//===============================================================================
//              CSCFootChar 
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCFootChar::CSCFootChar(const wxString & text, EFootType eFootType):
CSCText(text),
m_eFootType(eFootType)
{
}

CSCFootChar::~CSCFootChar()
{

}

#define POINT_OFFSET 1

void
CSCFootChar::Layout(wxCoord xFoot, wxCoord yFoot)
{
    wxCoord width, height, descent;

// const int iFootDistX = 1;
// const int tFootDistY = 1;

    getTextExtent(&width, &height, &descent);


#define LEFT_OFFSET 2
#define NO_LEFT_OFFSET 1
#ifdef __WXGTK__
//!!! In GTK descent=0
    descent = 2;
#define BOTTOM_OFFSET 2

#else

#define BOTTOM_OFFSET 1

#endif
//
    switch (m_eFootType) {
     case FOOT_LEFT:
         m_x = xFoot - width + POINT_OFFSET - LEFT_OFFSET;
         m_y = yFoot - height + descent;
         break;
     case FOOT_RIGHT:
         m_x = xFoot + NO_LEFT_OFFSET;
         m_y = yFoot - height + descent;
         break;
     case FOOT_UPPER:
         m_x = xFoot + POINT_OFFSET + NO_LEFT_OFFSET;
         m_y = yFoot - height + POINT_OFFSET + descent;
         break;
     case FOOT_BOTTOM:
         m_x = xFoot + POINT_OFFSET + NO_LEFT_OFFSET;
         m_y = yFoot - BOTTOM_OFFSET;
         break;
     default:
         break;
    }

}

/*
void CSCFootChar::Place(wxCoord xStart, wxCoord yStart)
{
   const int iFootDistX = 1;
   const int tFootDistY = 1;
   
   wxCoord w, h, descent;
   
   getTextExtent(&w, &h, &descent);
   m_x = *m_pSourceX;
   m_y = *m_pSourceY;

//!!! In GTK descent=0
#ifdef __WXGTK__
   descent= 4;
#endif

   switch(m_eFootType) 
   {
   case FOOT_LEFT:
      m_y -= tFootDistY + h - descent; 
      break;
   case FOOT_RIGHT:
      m_y -= tFootDistY + h - descent; 
      m_x -= w;   
      break;
   case FOOT_UPPER:
      m_x += iFootDistX;   
      m_y -= descent;   
#ifdef __WXGTK__
      m_y += 1;
#endif
      break;
   case FOOT_BOTTOM:
      m_x += iFootDistX;   
      m_y -= h - descent - 1; 
      break;
   default:
      break;
   }
}
*/
void
CSCFootChar::Draw()
{
    sm_pDc->DrawText(m_text, m_x, m_y);
}

void
CSCFootChar::Rotate90(wxCoord iWidth)
{
    ChangeFootType(90);
}

void
CSCFootChar::Rotate180(wxCoord iWidth, wxCoord iHeight)
{
    ChangeFootType(180);
}

void
CSCFootChar::Rotate270(wxCoord iHeight)
{
    ChangeFootType(270);
}

void
CSCFootChar::Reflection(wxCoord iWidth)
{
    ChangeFootType(0, true);
}

void
CSCFootChar::ReflectRotate90()
{
    ChangeFootType(90, true);
}

void
CSCFootChar::ReflectRotate180(wxCoord iHeight)
{
    ChangeFootType(180, true);
}

void
CSCFootChar::ReflectRotate270(wxCoord iWidth, wxCoord iHeight)
{
    ChangeFootType(270, true);
}

void
CSCFootChar::ChangeFootType(int iRotate, bool bReflect)
{
    if (bReflect) {
        if (!(m_eFootType & 1))
            m_eFootType = (EFootType) (m_eFootType + 2);
    }

    m_eFootType = (EFootType) ((m_eFootType + iRotate / 90) % 4);
}

//===============================================================================
//              CSCDC
//===============================================================================

#ifdef __WXMSW__
void
CSCDC::DrawRotatedText(const wxString & text, wxCoord x, wxCoord y,
                       double angle)
{
    wxDC::DrawRotatedText(text, x, y, angle);
}
#else

#include "wx/gtk/win_gtk.h"
#include <gdk/gdk.h>
#include <gdk/gdkx.h>
#include <gdk/gdkprivate.h>
#include <gtk/gtk.h>
#include <wx/dcmemory.h>

#include <gdk/gdkcolor.h>

static inline double
dmax(double a, double b)
{
    return a > b ? a : b;
}
static inline double
dmin(double a, double b)
{
    return a < b ? a : b;
}

void
CSCDC::DrawRotatedText(const wxString & text, wxCoord x, wxCoord y,
                       double angle)
{
    wxClientDC *pDC = (wxClientDC *) (this);

    wxCHECK_RET(pDC->Ok(), wxT("invalid window dc"));

    if (angle == 0.0) {
        pDC->DrawText(text, x, y);
        return;
    }


    if (!pDC->m_window)
        return;

    double log_x, log_y;
    double us_x, us_y;

    pDC->GetLogicalScale(&log_x, &log_y);
    pDC->GetUserScale(&us_x, &us_y);

    double scaleX, scaleY;

    scaleX = log_x * us_x;
    scaleY = log_y * us_y;

    wxCoord w, h;

    pDC->GetTextExtent(text, &w, &h);

    // draw the string normally
    wxBitmap src(w, h);
    wxMemoryDC dc;

    //wxCHECK_RET(dc.Ok(), wxT("invalid window dc"));

    dc.SelectObject(src);
    dc.SetFont(pDC->GetFont());
    dc.SetTextForeground(pDC->GetTextForeground());
    dc.SetTextBackground(pDC->GetTextBackground());
    dc.SetBackground(pDC->GetBackground());
    dc.SetBrush(*wxWHITE_BRUSH);
    dc.Clear();
    dc.DrawText(text, 0, 0);
    dc.SelectObject(wxNullBitmap);

    // Calculate the size of the rotated bounding box.

    double rad = DegToRad(angle);
    double dx = cos(rad), dy = sin(rad);

    // the rectngle vertices are counted clockwise with the first one being at
    // (0, 0) (or, rather, at (x, y))
    double x2 = w * dx, y2 = -w * dy;   // y axis points to the bottom, hence minus
    double x4 = h * dy, y4 = h * dx;
    double x3 = x4 + x2, y3 = y4 + y2;

    // calc max and min
    wxCoord maxX = (wxCoord) (dmax(x2, dmax(x3, x4)) + 0.5),
        maxY = (wxCoord) (dmax(y2, dmax(y3, y4)) + 0.5),
        minX = (wxCoord) (dmin(x2, dmin(x3, x4)) - 0.5),
        minY = (wxCoord) (dmin(y2, dmin(y3, y4)) - 0.5);


    // prepare to blit-with-rotate the bitmap to the DC
    wxImage image = src.ConvertToImage();

    if (angle == 90.0)
        pDC->DrawBitmap(wxBitmap(image.Rotate90(false)), x, y, true);
    else {
        wxBitmap emptyBmp(w, h);
        wxMemoryDC dc;

        dc.SelectObject(emptyBmp);
        dc.SetBackground(pDC->GetBackground());
        dc.Clear();
        dc.SelectObject(wxNullBitmap);

        wxImage emptyImg = emptyBmp.ConvertToImage();
        wxPoint
            rotationCentre(wxPoint
                           (emptyImg.GetWidth() / 2,
                            emptyImg.GetHeight() / 2));
        wxImage imageRot =
            emptyImg.Rotate(DegToRad(angle), rotationCentre, true);
        wxBitmap emptyBmp1(imageRot);
        wxMask *msk = new wxMask(emptyBmp1, *wxBLACK);

        wxPoint offsetAfterRotation;
        wxImage image1 =
            image.Rotate(DegToRad(angle), rotationCentre, true,
                         &offsetAfterRotation);

        wxBitmap btm1(image1);

        btm1.SetMask(msk);
        pDC->DrawBitmap(btm1, x + offsetAfterRotation.x,
                        y + offsetAfterRotation.y, true);
    }

    // update the bounding box
    pDC->CalcBoundingBox(x + minX, y + minY);
    pDC->CalcBoundingBox(x + maxX, y + maxY);

}
#endif
