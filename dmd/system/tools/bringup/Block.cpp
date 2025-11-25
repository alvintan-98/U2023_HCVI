// Block.cpp: implementation of the CSCBlock class.
//
//////////////////////////////////////////////////////////////////////

#include "Block.h"
#include <wx/gdicmn.h>
#include "DcElement.h"
#include <math.h>

#ifdef _MSC_VER
#pragma warning ( disable : 4355)
#pragma warning ( disable : 4706)
#endif

#define SWITCH_STEP 17

#define GRID_STEP CONNECTION_STEP

#ifndef BU_WXWIN_2_8
#define Contains Inside
#endif

//===============================================================================
//              CSCBlock 
//===============================================================================
double CSCBlock::sm_dBlockScale = 1.0;

wxCoord CSCBlock::sm_FootLength = FOOT;
const wxPen* CSCBlock::sm_pBlkPen = NULL;
const wxBrush* CSCBlock::sm_pBlkBrush = NULL;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCBlock::CSCBlock() : 
	m_xBlk(0),
	m_yBlk(0),
	m_Width(0),
	m_Height(0)
{
}

CSCBlock::CSCBlock(wxCoord xStart, wxCoord yStart) : 
	m_xBlk(xStart),
	m_yBlk(yStart),
	m_Width(0),
	m_Height(0)
{
}

CSCBlock::~CSCBlock()
{
}

void CSCBlock::ClearBlock()
{
	for(int i=0; i < ElementCount(); i++)
		delete m_parrDcElement[i];

	delete [] m_parrDcElement;
}

void CSCBlock::Place(wxCoord xStart, wxCoord yStart, EBaseLayout eBaseLayout)
{
	if(eBaseLayout >= CONNECT_0)
	{
		assert(eBaseLayout <= CONNECT_16);

		xStart -= ConnectX(eBaseLayout - CONNECT_0); 
		yStart -= ConnectY(eBaseLayout - CONNECT_0); 
	}

	m_xBlk = xStart;
	m_yBlk = yStart;

	for(int i=0; i < ElementCount(); i++)
		m_parrDcElement[i]->Place(m_xBlk, m_yBlk);
}

#ifdef DIAGRAM_EDITOR
void CSCBlock::Replace(wxCoord x, wxCoord y)
{
	wxCoord deltaX = x - m_xBlk;
	wxCoord deltaY = y - m_yBlk;

	m_xBlk = x;
	m_yBlk = y;

	for(int i=0; i < ElementCount(); i++)
		m_parrDcElement[i]->Place(deltaX, deltaY);
}
#endif // DIAGRAM_EDITOR


void CSCBlock::PlaceBase(wxCoord xBase, wxCoord yBase)
{
	for(int i=0; i < FigureCount(); i++)
		m_parrDcElement[i]->Place(xBase, yBase);
}

/*
void CSCBlock::Draw(wxDC* pDc)
{
	for(int i=0; i < ElementCount(); i++)
		m_parrDcElement[i]->Draw(pDc);
}
*/
void CSCBlock::Draw()
{
	for(int i=0; i < ElementCount(); i++)
		m_parrDcElement[i]->Draw();
}


void CSCBlock::Rotate90()
{
	for(int i=0; i < FigureCount(); i++)
		m_parrDcElement[i]->Rotate90( Width());

	ExchangeWH(); 
}

void CSCBlock::Rotate180()
{
	for(int i=0; i < FigureCount(); i++)
		m_parrDcElement[i]->Rotate180( Width(), Height());
}

void CSCBlock::Rotate270()
{
	for(int i=0; i < FigureCount(); i++)
		m_parrDcElement[i]->Rotate270( Height() );

	ExchangeWH(); 
}
void CSCBlock::Reflection( )
{
	for(int i=0; i < FigureCount(); i++)
		m_parrDcElement[i]->Reflection( Width());
}

void CSCBlock::ReflectRotate90( )
{
	for(int i=0; i < FigureCount(); i++)
		m_parrDcElement[i]->ReflectRotate90( );

	ExchangeWH(); 
}

void CSCBlock::ReflectRotate180( )
{
	for(int i=0; i < FigureCount(); i++)
		m_parrDcElement[i]->ReflectRotate180( Height());
}

void CSCBlock::ReflectRotate270( )
{
	for(int i=0; i < FigureCount(); i++)
		m_parrDcElement[i]->ReflectRotate270( Width(), Height());

	ExchangeWH(); 
}



void CSCBlock::Pose(EBlockStyle eStyle)
{
	switch(eStyle) 
	{
	case ORIGIN:
		break;
	case ROTATE_90:
		Rotate90();
		break;
	case ROTATE_180:
		Rotate180();
		break;
	case ROTATE_270:
		Rotate270();
		break;

	case REFLECTION:
		Reflection();
		break;
	case RFLCT_R90:
		ReflectRotate90();
		break;
	case RFLCT_R180:
		ReflectRotate180();
		break;
	case RFLCT_R270:
		ReflectRotate270();
		break;
	default: 
		;
	}
}

bool CSCBlock::IsPointInBlock(wxPoint pnt)
{
	wxRect rect(BlockX(), BlockY(), Width(), Height());
	return rect.Contains(pnt);
}


//===============================================================================
//              CSCHitBlock 
//===============================================================================
CSCHitBlock::CSCHitBlock()
{
}

CSCBlock* CSCHitBlock::HitTest(const wxPoint& point)
{
	
	return	((point.x >= BlockX()) && (point.x <= (BlockX() + Width())) &&
			(point.y >= BlockY()) && (point.y <= (BlockY() + Height()))) ?
			this :	NULL;
}


//===============================================================================
//              CSCBlkLabel 
//===============================================================================

CSCBlkLabel::CSCBlkLabel(CSCBlock *pBlk) :
	m_pBlk(pBlk),
	m_xBase(0),
	m_yBase(0),
	m_pText(NULL)
{

}

CSCBlkLabel::~CSCBlkLabel()
{
}

void CSCBlkLabel::SetTextStr(const char* label) 
{ 
	m_pText->SetText(label);
};

const wxString CSCBlkLabel::GetTextStr() 
{
	return m_pText->GetText();
};

void CSCBlkLabel::LayoutText(ELabelLayout eLabelLayout, const wxString* pValue, unsigned char ucValLayout)
{
	m_BaseWidth = m_pBlk->Width();
	m_BaseHeight = m_pBlk->Height();

	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent( m_pText->GetText(), &textWidth, &textHeight );

	wxCoord	textWidthV = 0, textHeightV = 0;

	if(pValue)
	{
		CSCDcElement::GetDC()->GetTextExtent( *pValue, &textWidthV, &textHeightV );

		if(ucValLayout == 0 || ucValLayout == 1) // VAL_BOTTOM or VAL_TOP
			textHeight += textHeightV;
	}

	m_txtWidth = textWidth;
	m_txtHeight = textHeight;
	
	wxCoord xBlk = m_pBlk->BlockX();
	wxCoord yBlk = m_pBlk->BlockY();

	switch(eLabelLayout) 
	{
		case LBL_TOP_LEFT:
			PlaceBlkBase(	xBlk, textHeight + CSCBlock::Unit(MARGIN_BOTTOM));
			m_pText->Place(xBlk, yBlk);

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			if(m_BaseWidth < textWidth)
				m_pBlk->SetWidth(textWidth);
		
			m_txtHeight += CSCBlock::Unit(MARGIN_BOTTOM);
			m_pBlk->AddHeight(m_txtHeight);
		break;

		case LBL_TOP_CENTER:
			PlaceBlkBase(	m_BaseWidth < textWidth ? (textWidth  - m_BaseWidth) / 2 : xBlk, textHeight + CSCBlock::Unit(MARGIN_BOTTOM));
			m_pText->Place(textWidth < m_BaseWidth ? (m_BaseWidth - textWidth ) / 2 : xBlk, yBlk);

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			if(m_BaseWidth < textWidth)
				m_pBlk->SetWidth(textWidth);
		
			m_txtHeight += CSCBlock::Unit(MARGIN_BOTTOM);
			m_pBlk->AddHeight(m_txtHeight);
		break;

		case LBL_TOP_RIGHT:
			PlaceBlkBase(	m_BaseWidth < textWidth ? (textWidth  - m_BaseWidth) : xBlk, textHeight + CSCBlock::Unit(MARGIN_BOTTOM));
			m_pText->Place(textWidth < m_BaseWidth ? (m_BaseWidth - textWidth ) : xBlk, yBlk );
			
			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			if(m_BaseWidth < textWidth)
				m_pBlk->SetWidth(textWidth);
		
			m_txtHeight += CSCBlock::Unit(MARGIN_BOTTOM);
			m_pBlk->AddHeight(m_txtHeight);
		break;

		case LBL_BOTTOM_LEFT:
			PlaceBlkBase(	xBlk, yBlk);
			m_pText->Place(xBlk, m_BaseHeight + CSCBlock::Unit(MARGIN_TOP));

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			if(m_BaseWidth < textWidth)
				m_pBlk->SetWidth(textWidth);
		
			m_txtHeight += CSCBlock::Unit(MARGIN_TOP);
			m_pBlk->AddHeight(m_txtHeight);
		break;

		case LBL_BOTTOM_CENTER:
			PlaceBlkBase(	m_BaseWidth < textWidth ? (textWidth  - m_BaseWidth) / 2  : xBlk, yBlk );
			m_pText->Place(textWidth < m_BaseWidth ? (m_BaseWidth - textWidth ) / 2 : xBlk, m_BaseHeight + CSCBlock::Unit(MARGIN_TOP));
		
			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);
			
			if(m_BaseWidth < textWidth)
				m_pBlk->SetWidth(textWidth);
		
			m_txtHeight += CSCBlock::Unit(MARGIN_TOP);
			m_pBlk->AddHeight(m_txtHeight);
		break;

		case LBL_BOTTOM_RIGHT:
			PlaceBlkBase(	m_BaseWidth < textWidth ? (textWidth  - m_BaseWidth) : xBlk, yBlk );
			m_pText->Place(textWidth < m_BaseWidth ? (m_BaseWidth - textWidth ) : xBlk, m_BaseHeight + CSCBlock::Unit(MARGIN_TOP));

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);
		
			if(m_BaseWidth < textWidth)
				m_pBlk->SetWidth(textWidth);
		
			m_txtHeight += CSCBlock::Unit(MARGIN_TOP);
			m_pBlk->AddHeight(m_txtHeight);
		break;
		
///////////////////////////////////////////////////////////////////

		case LBL_LEFT_TOP:
			PlaceBlkBase(	textWidth + CSCBlock::Unit(MARGIN_RIGHT), yBlk);
			m_pText->Place(xBlk, yBlk);

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			m_txtWidth += CSCBlock::Unit(MARGIN_RIGHT);
			m_pBlk->AddWidth(m_txtWidth);
		
			if(m_BaseHeight < textHeight)
				m_pBlk->SetHeight(textHeight);
		break;

		case LBL_LEFT_CENTER:
			PlaceBlkBase(	textWidth + CSCBlock::Unit(MARGIN_RIGHT), m_BaseHeight < textHeight ? (textHeight - m_BaseHeight) / 2 : yBlk);
			m_pText->Place(xBlk, m_BaseHeight > textHeight ? (m_BaseHeight - textHeight) / 2 : yBlk);

			 if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			m_txtWidth += CSCBlock::Unit(MARGIN_RIGHT);
			m_pBlk->AddWidth(m_txtWidth);
		
			if(m_BaseHeight < textHeight)
				m_pBlk->SetHeight(textHeight);
		break;

		case LBL_LEFT_BOTTOM:
			PlaceBlkBase(	textWidth + CSCBlock::Unit(MARGIN_RIGHT), m_BaseHeight < textHeight ? (textHeight - m_BaseHeight) : yBlk);
			m_pText->Place(xBlk, m_BaseHeight > textHeight ? (m_BaseHeight - textHeight) : yBlk);

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			m_txtWidth += CSCBlock::Unit(MARGIN_RIGHT);
			m_pBlk->AddWidth(m_txtWidth);
		
			if(m_BaseHeight < textHeight)
				m_pBlk->SetHeight(textHeight);
		break;

		case LBL_RIGHT_TOP:
			PlaceBlkBase(	xBlk, yBlk);
			m_pText->Place(m_BaseWidth + CSCBlock::Unit(MARGIN_LEFT), yBlk);

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			m_txtWidth += CSCBlock::Unit(MARGIN_LEFT);
			m_pBlk->AddWidth(m_txtWidth);

			if(m_BaseHeight < textHeight)
				m_pBlk->SetHeight(textHeight);
		break;

		case LBL_RIGHT_CENTER:
			PlaceBlkBase(	xBlk, m_BaseHeight < textHeight ? (textHeight - m_BaseHeight) / 2 : yBlk);
			m_pText->Place(m_BaseWidth + CSCBlock::Unit(MARGIN_LEFT), m_BaseHeight > textHeight ? (m_BaseHeight - textHeight) / 2 : yBlk);

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);

			m_txtWidth += CSCBlock::Unit(MARGIN_LEFT);
			m_pBlk->AddWidth(m_txtWidth);

			if(m_BaseHeight < textHeight)
				m_pBlk->SetHeight(textHeight);
		break;

		case LBL_RIGHT_BOTTOM:
			PlaceBlkBase(	xBlk, m_BaseHeight < textHeight ? (textHeight - m_BaseHeight) : yBlk);
			m_pText->Place(m_BaseWidth + CSCBlock::Unit(MARGIN_LEFT), m_BaseHeight > textHeight ? (m_BaseHeight - textHeight)  : yBlk);

			if(ucValLayout == 1) // VAL_TOP
				 m_pText->AddToY(textHeightV);
			
			m_txtWidth += CSCBlock::Unit(MARGIN_LEFT);
			m_pBlk->AddWidth(m_txtWidth);

			if(m_BaseHeight < textHeight)
				m_pBlk->SetHeight(textHeight);
		break;
	}
}

void CSCBlkLabel::PlaceBlkBase(wxCoord xBase, wxCoord yBase)
{
	m_xBase = xBase;
	m_yBase = yBase;
	m_pBlk->PlaceBase(xBase, yBase);
}

void CSCBlkLabel::Place(wxCoord xStart, wxCoord yStart, EBaseLayout eBaseLayout)
{
	wxCoord xBase = m_xBase - m_pBlk->BlockX();
	wxCoord yBase = m_yBase - m_pBlk->BlockY();

	if(eBaseLayout == BASE_XY )
	{
		xStart -= xBase; 
		yStart -= yBase; 
	}

	m_pBlk->CSCBlock::Place(xStart, yStart, eBaseLayout);

	m_xBase = m_pBlk->BlockX() + xBase;
	m_yBase = m_pBlk->BlockY() + yBase;
}


//===============================================================================
//              CSCBlkValue 
//===============================================================================

CSCBlkValue::CSCBlkValue(CSCBlock *pBlk) :
	CSCBlkLabel(pBlk)
{
}

CSCBlkValue::~CSCBlkValue()
{
}


void CSCBlkValue::LayoutValue(wxDC *pDc)
{
	wxCoord xText = m_pText->GetX();
	
	if(xText < BaseX())
	{
		wxCoord	textWidth, textHeight;

		pDc->GetTextExtent( GetTextStr(), &textWidth, &textHeight );

		m_txtWidth = textWidth + CSCBlock::Unit(MARGIN_RIGHT);
	
		m_pBlk->SetBlockX(m_xBase - m_txtWidth);
		m_pBlk->SetWidth(m_txtWidth + m_BaseWidth);

		m_pText->SetX(m_pBlk->BlockX());
	}
}
//===============================================================================
//              CSCBlkLabelValue 
//===============================================================================

CSCBlkLabelValue::CSCBlkLabelValue(CSCBlock *pBlk) :
	CSCBlkLabel(pBlk),
	m_ucLabValLayouts(0)
{
}

CSCBlkLabelValue::~CSCBlkLabelValue()
{
}

void CSCBlkLabelValue::LayoutLabelValue(ELabelLayout eLabelLayout, EValueLayout eValueLayout)
{
	m_ucLabValLayouts |= eLabelLayout;
	m_ucLabValLayouts = ((m_ucLabValLayouts<<0x2)|eValueLayout);
	LayoutText( eLabelLayout, &m_Value->GetText(), (unsigned char)eValueLayout );
	
	{/////////////////// Layout Y coordinate //////////////////////
		wxCoord	textWidth, textHeight;
		CSCDcElement::GetDC()->GetTextExtent( m_pText->GetText(), &textWidth, &textHeight );			
		
		wxCoord	valueWidth, valueHeight;
		CSCDcElement::GetDC()->GetTextExtent( m_Value->GetText(), &valueWidth, &valueHeight );
		
		wxCoord y = m_pText->GetY();
		
		if( eValueLayout == VAL_BOTTOM )
			y += textHeight; // VAL_BOTTOM
		
		if( eValueLayout == VAL_TOP )
			y -= valueHeight; // VAL_TOP

		m_Value->SetY(y);
	}
	
	LayoutValue(CSCDcElement::GetDC());
}


wxString CSCBlkLabelValue::GetBlockDataStr() 
{
	return m_Value->GetText();
};

void CSCBlkLabelValue::SetBlockDataStr(wxString value, wxDC *pDc) 
{
	m_Value->SetText(value);
	LayoutValue(pDc);
};

void CSCBlkLabelValue::LayoutValue(wxDC *pDc)
{
	wxCoord	textWidth, textHeight;
	pDc->GetTextExtent( m_pText->GetText(), &textWidth, &textHeight );
			
	wxCoord	valueWidth, valueHeight;
	pDc->GetTextExtent( m_Value->GetText(), &valueWidth, &valueHeight );

	wxCoord	spaceWidth, spaceHeight;
	pDc->GetTextExtent("_", &spaceWidth, &spaceHeight );

	wxCoord x = m_pText->GetX();

	switch(CSCBlkLabelValue::EValueLayout(m_ucLabValLayouts & 0x3))
	{
		case VAL_BOTTOM:
		case VAL_TOP:
			{

				switch( CSCBlkLabel::ELabelLayout(m_ucLabValLayouts>>0x2) )
				{
					case LBL_TOP_CENTER:
					case LBL_BOTTOM_CENTER:						
						if( textWidth > valueWidth )
							x += (textWidth - valueWidth)/2;
						else
							x -= (valueWidth - textWidth)/2;
						break;

					case LBL_LEFT_TOP:
					case LBL_LEFT_CENTER:
					case LBL_LEFT_BOTTOM:
					case LBL_TOP_RIGHT:
					case LBL_BOTTOM_RIGHT:
						x = x + textWidth - valueWidth;
						break;

					default:
						break;
				};

			} // VAL_BOTTOM or VAL_TOP
			break;

		case VAL_LEFT:
			x = x - valueWidth - spaceWidth;
			break;
		case VAL_RIGHT:
			x = x + textWidth + spaceWidth;
			break;

	};

	m_Value->SetX(x);

	wxCoord xBlock = ( ( BaseX() < m_pText->GetX() ) ? BaseX() : m_pText->GetX() );
	xBlock = ( ( xBlock < x ) ? xBlock : x );
	m_pBlk->SetBlockX( xBlock );

	wxCoord width = 0;
	wxCoord baseW = BaseWidth();

	switch(CSCBlkLabelValue::EValueLayout(m_ucLabValLayouts & 0x3))
	{
		case VAL_BOTTOM:
		case VAL_TOP:
			{
				switch( CSCBlkLabel::ELabelLayout(m_ucLabValLayouts>>0x2) )
				{
					case LBL_TOP_LEFT:
					case LBL_TOP_CENTER:
					case LBL_TOP_RIGHT:
					case LBL_BOTTOM_LEFT:
					case LBL_BOTTOM_CENTER:
					case LBL_BOTTOM_RIGHT:
						{
							width = ( ( baseW > textWidth ) ? baseW : textWidth );
							width = ( ( width > valueWidth ) ? width : valueWidth );
						}
						break;

					case LBL_LEFT_TOP:
					case LBL_LEFT_CENTER:
					case LBL_LEFT_BOTTOM:
							width = ( ( textWidth > valueWidth ) ? textWidth : valueWidth ) + baseW;
							width += CSCBlock::Unit(MARGIN_LEFT);
						break;
					case LBL_RIGHT_TOP:
					case LBL_RIGHT_CENTER:
					case LBL_RIGHT_BOTTOM:
							width = ( ( textWidth > valueWidth ) ? textWidth : valueWidth ) + baseW;
							width += CSCBlock::Unit(MARGIN_RIGHT);
						break;
				};
			} // VAL_BOTTOM or VAL_TOP
			break;

		case VAL_LEFT:
		case VAL_RIGHT:
			{
				switch( CSCBlkLabel::ELabelLayout(m_ucLabValLayouts>>0x2) )
				{
					case LBL_TOP_LEFT:
					case LBL_TOP_CENTER:
					case LBL_TOP_RIGHT:
					case LBL_BOTTOM_LEFT:
					case LBL_BOTTOM_CENTER:
					case LBL_BOTTOM_RIGHT:
							width = ( ( baseW > ( textWidth + valueWidth + spaceWidth ) ) ? baseW : ( textWidth + valueWidth + spaceWidth ) );
						break;

					case LBL_LEFT_TOP:
					case LBL_LEFT_CENTER:
					case LBL_LEFT_BOTTOM:
							width = baseW + textWidth + CSCBlock::Unit(MARGIN_LEFT) + spaceWidth + valueWidth;
						break;
					case LBL_RIGHT_TOP:
					case LBL_RIGHT_CENTER:
					case LBL_RIGHT_BOTTOM:
							width = baseW + textWidth + CSCBlock::Unit(MARGIN_RIGHT) + spaceWidth + valueWidth;
						break;
				};
			} // VAL_LEFT or VAL_RIGHT
			break;
	};

	m_pBlk->SetWidth(width);
}


/*
CSCBlcTest::~CSCBlcTest()
{
	ClearBlock();
}
#define RADIUS 10
void CSCBlcTest::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	m_parrDcElement[0] = new CSCCircle(RADIUS, RADIUS, RADIUS); 

	m_Width = m_Height = RADIUS << 1;

	Pose(eStyle);
}

void CSCBlcTest::Draw()
{
	m_parrDcElement[0]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);
}
*/
/*
CSCBlcTest::CSCBlcTest(EBlockStyle eStyle)
{
	Create(eStyle);
}

CSCBlcTest::CSCBlcTest(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCBlcTest::~CSCBlcTest()
{
	ClearBlock();
}
void CSCBlcTest::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];
	wxCoord iPlgSide = Unit( PLG_SIDE );

	wxCoord iLineY = iPlgSide / 2;

	wxCoord iLineLength = Unit(3);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = pPoints[0].x + iPlgSide;
	pPoints[1].y = pPoints[0].y ;
	
	pPoints[2].x = pPoints[1].x;
	pPoints[2].y = pPoints[1].y + iPlgSide;

	pPoints[3].x = pPoints[0].x;
	pPoints[3].y = pPoints[2].y;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[0].x ,
											pPoints[0].y );	

	m_parrDcElement[1] = new CSCLine(	0, 
										iLineY, 
										iLineLength,
										iLineY);	


	m_parrDcElement[2] = new CSCLine(	pPoints[1].x , 
										iLineY , 
										pPoints[1].x + iLineLength,
										iLineY);


	m_Width = pPoints[1].x + iLineLength;
	m_Height = pPoints[2].y + 1;

	Pose(eStyle);
}

void CSCBlcTest::Draw()
{
	m_parrDcElement[0]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);
}
 	
 */

//===============================================================================
//              CSCWire 
//===============================================================================

CSCWire::CSCWire(wxCoord x1, wxCoord y1, wxCoord x2, wxCoord y2)
{
	m_pDcElement = new CSCLine(	x1, y1, x2, y2);	
}

CSCWire::CSCWire(int n, wxPoint points[], wxCoord xoffset, wxCoord yoffset)
{
	m_pDcElement = new CSCLines( n, points, xoffset, yoffset);
}

CSCWire::~CSCWire()
{
	delete m_pDcElement;
}
void CSCWire::Draw()
{
	m_pDcElement->Draw();
}


//###############################################################################

//===============================================================================
//              CSCPort 
//===============================================================================

CSCPort::CSCPort(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle) :
	CSCBlkLabel(this)
{
	Create(label, eLabelLayout, eStyle);
}


CSCPort::CSCPort(const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCBlkLabel(this)
{
	Create(label, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

void CSCPort::Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iRadius = Unit( CIRCLE_RADIUS );
	wxCoord iDiameter = 2 * iRadius + 1;

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	m_parrDcElement[0] = new CSCEllipse( 0, 
										 0, 
										 iDiameter,
										 iDiameter);	

	m_parrDcElement[1] = new CSCHorizFoot(	iDiameter, 
											iRadius, 
											iLineLength);	


	m_Height = iDiameter;
	m_Width = iDiameter + iLineLength;
	
	Pose(eStyle);
	m_parrDcElement[2]=new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[2]);
	
	LayoutText(eLabelLayout);
}

CSCPort::~CSCPort()
{
	ClearBlock();
}


//#define CONNECT_X(x) ((CSCLine*)m_parrDcElement[(x)])->GetX2()
//#define CONNECT_Y(y) ((CSCLine*)m_parrDcElement[(y)])->GetY2()

wxCoord CSCPort::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return ((CSCLine*)m_parrDcElement[1])->GetX2();
}

wxCoord CSCPort::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return ((CSCLine*)m_parrDcElement[1])->GetY2();
}

//===============================================================================
//              CSCPortClr 
//===============================================================================
wxBrush CSCPortClr::sm_Brush;


CSCPortClr::CSCPortClr(const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCPort(label, eLabelLayout, x, y, eBaseLayout, eStyle)
{
	InitBrush();
}
	
void CSCPortClr::InitBrush()
{
	if(!sm_Brush.Ok())
	{
		sm_Brush = *sm_pBlkBrush;
		sm_Brush.SetColour(wxColour(0x02,0xAB,0xEA)),
		sm_Brush.SetStyle(wxSOLID);
	}
}

void CSCPortClr::Draw()
{
	assert(sm_Brush.Ok());

	CSCDC* pDc = CSCDcElement::GetDC();
	wxBrush crBrush(pDc->GetBrush());
	pDc->SetBrush(sm_Brush);

	m_parrDcElement[0]->Draw();

	pDc->SetBrush(crBrush);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
}


//===============================================================================
//              CSCPmuModule 
//===============================================================================


CSCPmuModule::CSCPmuModule(ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
CSCBlkLabel(this)
{
	Create(eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

CSCPmuModule::~CSCPmuModule()
{
	ClearBlock();
}

void CSCPmuModule::Create(ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord irectWidth = Unit(RECT_WIDTH);
	wxCoord irectHeight = Unit(RECT_HEIGHT);
	wxCoord iConnectStep = Unit(CONNECTION_STEP);
	wxCoord iConnOff = Unit(CONNECT_OFF);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											irectWidth,
											irectHeight + 1 );

	m_parrDcElement[1] = new CSCLine(	0, 
										iBaseY + iConnOff, 
										iBaseX,
										iBaseY + iConnOff);

	m_parrDcElement[2] = new CSCLine(	0, 
										iBaseY + iConnOff + iConnectStep, 
										iBaseX,
										iBaseY + iConnOff + iConnectStep);

	m_parrDcElement[3] = new CSCLine(	0, 
										iBaseY + iConnOff + iConnectStep*2, 
										iBaseX,
										iBaseY + iConnOff + iConnectStep*2);

	m_parrDcElement[4] = new CSCLine(	0, 
										iBaseY + iConnOff + iConnectStep*3, 
										iBaseX,
										iBaseY + iConnOff + iConnectStep*3);

	m_parrDcElement[5] = new CSCLine(	iBaseX + irectWidth, 
										iBaseY + iConnOff + iConnectStep - iConnectStep/2, 
										iBaseX + irectWidth + iLineLength - 1,
										iBaseY + iConnOff + iConnectStep - iConnectStep/2);	
	
	m_parrDcElement[6] = new CSCLine(	iBaseX + irectWidth, 
										iBaseY + iConnOff + iConnectStep*3 - iConnectStep/2, 
										iBaseX + irectWidth + iLineLength - 1,
										iBaseY + iConnOff + iConnectStep*3 - iConnectStep/2);

	m_Width = irectWidth + iLineLength*2 + 1;
	m_Height = irectHeight + 1;

	m_parrDcElement[7] = new CSCText("PMU");
	SetLabelText((CSCText*)m_parrDcElement[7]);

	Pose(eStyle);
	
	if(!GetTextStr().IsEmpty())
		LayoutText(eLabelLayout);
}

wxCoord CSCPmuModule::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 4:
		return ((CSCLine*)m_parrDcElement[5])->GetX2();
	case 5:
		return ((CSCLine*)m_parrDcElement[6])->GetX2();
		break;
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCPmuModule::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 4:
		return ((CSCLine*)m_parrDcElement[5])->GetY2();
	case 5:
		return ((CSCLine*)m_parrDcElement[6])->GetY2();
		break;
	default:
		assert(0);
		return -1;
	}
}


//===============================================================================
//              CSCOnChipTerm 
//===============================================================================


CSCOnChipTerm::CSCOnChipTerm(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCOnChipTerm::~CSCOnChipTerm()
{
	ClearBlock();
}

void CSCOnChipTerm::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iBaseHalf = Unit(BASE_HALF);

	wxCoord iRectWidth = iBaseHalf*2 + 1;
	wxCoord iRectHeight = iRectWidth;

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = iLineLength;
		


	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											iRectWidth,
											iRectHeight);
	
	m_parrDcElement[1] = new CSCLine(	1, 
										iBaseY + iBaseHalf, 
										iBaseX - 1,
										iBaseY + iBaseHalf);	
	
	m_parrDcElement[2] = new CSCLine(	iBaseX + iBaseHalf, 
										0, 
										iBaseX + iBaseHalf, 
										iBaseY);
	
	m_parrDcElement[3] = new CSCLine(	iBaseX + iBaseHalf, 
										iBaseY + iRectHeight + iLineLength - 1, 
										iBaseX + iBaseHalf, 
										iBaseY + iRectHeight);


	m_Width = iRectWidth + iLineLength ;
	m_Height = iRectHeight + iLineLength*2;

	Pose(eStyle);

}

wxCoord CSCOnChipTerm::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
		break;
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCOnChipTerm::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
		break;
	case 2:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
		break;
	default:
		assert(0);
		return -1;
	}
}

void CSCOnChipTerm::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	pen.SetWidth(3);
	CSCDcElement::GetDC()->SetPen(pen);
	m_parrDcElement[1]->Draw();
	pen.SetWidth(1);
	CSCDcElement::GetDC()->SetPen(pen);

}

//===============================================================================
//              CSCOneShotModule 
//===============================================================================


	CSCOneShotModule::CSCOneShotModule(ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCBlkLabel(this)
{
	Create(eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

CSCOneShotModule::~CSCOneShotModule()
{
	ClearBlock();
}

void CSCOneShotModule::Create(ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgHeigthHalf = Unit( PLG_BASE_HALF );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											iPlgHeigthHalf*2 + 1,
											iPlgHeigthHalf*2 + 1);

	m_parrDcElement[1] = new CSCLine(	0, 
										iBaseY + iPlgHeigthHalf, 
										iBaseX - 1,
										iBaseY + iPlgHeigthHalf);	
	
	m_parrDcElement[2] = new CSCLine(	iBaseX + iPlgHeigthHalf*2, 
										iBaseY + iPlgHeigthHalf, 
										iBaseX + iPlgHeigthHalf*2 + iLineLength,
										iBaseY + iPlgHeigthHalf);

	m_Width = iPlgHeigthHalf*2 + iLineLength*2 + 1;
	m_Height = iPlgHeigthHalf*2 + 1;

	m_parrDcElement[3] = new CSCText("1 Shot");
	SetLabelText((CSCText*)m_parrDcElement[3]);

	Pose(eStyle);
	
	if(!GetTextStr().IsEmpty())
		LayoutText(eLabelLayout);
}

wxCoord CSCOneShotModule::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
		break;
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCOneShotModule::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
		break;
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCDelay 
//===============================================================================


CSCDelay::CSCDelay(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle, EDelayType eType) :
	m_eBusType(eType)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCDelay::~CSCDelay()
{
	ClearBlock();
}

void CSCDelay::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	

	//->
	m_parrDcElement[1] = new CSCLine(	iBaseX - Unit(4) , 
										pPoints[2].y , 
										iBaseX,
										pPoints[2].y - Unit(4));

	m_parrDcElement[2] = new CSCLine(	pPoints[0].x + Unit(7) , 
										pPoints[0].y + Unit(3) , 
										pPoints[0].x + Unit(10),
										0);

	m_parrDcElement[3] = new CSCLine(	pPoints[0].x + Unit(7) , 
										0 , 
										pPoints[0].x + Unit(10),
										0);

	m_parrDcElement[4] = new CSCLine(	pPoints[0].x + Unit(10) , 
										0 , 
										pPoints[0].x + Unit(10),
										Unit(3));

	//In0
	m_parrDcElement[5] = new CSCLine(	0, 
										iPlgBaseHalf, 
										iBaseX - 1,
										iPlgBaseHalf);
	//Out1
	m_parrDcElement[6] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);

	switch(m_eBusType)
	{
		case NO_BUS:
		case BOTTOM_BUS:
			m_parrDcElement[7] = new CSCLine(	iBaseX + iPlgBaseHalf, 
												pPoints[2].y - 1,
												iBaseX + iPlgBaseHalf,
												iBaseY + iPlgBaseHalf + iPlgBaseHalf/2 + 1);
			break;
		case TOP_BUS:
			m_parrDcElement[7] = new CSCLine(	iBaseX + Unit(3) + 1, 
											iBaseY + 1, 
											iBaseX + Unit(3) + 1, 
											iBaseY + Unit(1) + 1);
			break;
	}

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;
		
	Pose(eStyle);
}


wxCoord CSCDelay::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[5])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[6])->GetX2();
		break;
	case 2:
		if(!m_eBusType)
		{
			assert(0);
			return -1;
		}
		return ((CSCLine*)m_parrDcElement[7])->GetX2();//8
		break;
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCDelay::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[5])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[6])->GetY2();
		break;
	case 2:
		if(!m_eBusType)
		{
			assert(0);
			return -1;
		}
		return ((CSCLine*)m_parrDcElement[7])->GetY();//8
	default:
		assert(0);
		return -1;
	}
}

void CSCDelay::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
	m_parrDcElement[6]->Draw();

	if(m_eBusType)
	{
		wxPen pen(CSCDcElement::GetDC()->GetPen()); 
		pen.SetWidth(3);
		CSCDcElement::GetDC()->SetPen(pen);
		m_parrDcElement[7]->Draw();
		pen.SetWidth(1);
		CSCDcElement::GetDC()->SetPen(pen);
	}
}

//===============================================================================
//              CSCDac 
//===============================================================================
wxPen CSCDac::sm_Pen;

CSCDac::CSCDac(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle) :
	CSCCircuitId( iDacId ),
	CSCBlkLabelValue(this)
{
	Create(label, value, eLabelLayout, eStyle);
}

CSCDac::CSCDac(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCircuitId( iDacId ),
	CSCBlkLabelValue(this)
{
	Create(label, value, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

CSCDac::CSCDac (int iDacId, const char* label, ELabelLayout eLabelLayout, const char* value, EValueLayout eValueLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCircuitId( iDacId ),
	CSCBlkLabelValue(this)
{
	Create(label, value, eLabelLayout, eStyle, eValueLayout);
	Place(x, y, eBaseLayout);
}

void CSCDac::InitPen()
{
	if(!sm_Pen.Ok())
	{
		sm_Pen = *sm_pBlkPen;
		sm_Pen.SetCap(wxCAP_ROUND);
	}
}

void CSCDac::Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle, EValueLayout eValueLayout)
{
	InitPen();
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgHeigthHalf = Unit( PLG_HEIGTH_HALF );

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iPlgHeigthHalf * 2;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iPlgHeigthHalf * 2 + iPlgHeigthHalf;
	pPoints[2].y = iPlgHeigthHalf;

	pPoints[3].x = iPlgHeigthHalf * 2 ;
	pPoints[3].y = iPlgHeigthHalf * 2;

	pPoints[4].x = iBaseX;
	pPoints[4].y = iPlgHeigthHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	

	m_parrDcElement[1] = new CSCLine(	pPoints[2].x , 
										iPlgHeigthHalf, 
										pPoints[2].x + iLineLength,
										iPlgHeigthHalf);

	m_Width = pPoints[2].x + iLineLength + 1;
	m_Height = pPoints[4].y + 1;

	m_parrDcElement[2] = new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[2]);
	m_parrDcElement[3] = new CSCText(value);
	SetValueText((CSCText*)m_parrDcElement[3]);

	Pose(eStyle);
	
	LayoutLabelValue(eLabelLayout, eValueLayout);
}

CSCDac::~CSCDac()
{
	ClearBlock();
}

wxCoord CSCDac::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCDac::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCDac::Draw()
{
	assert(sm_Pen.Ok());

	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());
	
	pDc->SetPen(sm_Pen);

	m_parrDcElement[0]->Draw();

	pDc->SetPen(crPen);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}


void CSCDac::SetIntValue(unsigned int uiValue, const char* pchValue, wxDC *pDc)
{
   m_uiValue = uiValue;
   SetBlockDataStr(pchValue, pDc);
}

//===============================================================================
//              CSCDacClr 
//===============================================================================
wxBrush CSCDacClr::sm_Brush;


CSCDacClr::CSCDacClr(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCDac(iDacId, label, value, eLabelLayout, x, y, eBaseLayout, eStyle)
{
	InitBrush();
}


void CSCDacClr::InitBrush()
{
	if( !sm_Brush.Ok())
	{
		sm_Brush =*sm_pBlkBrush;
		sm_Brush.SetColour(wxColour(251, 243, 5));
		sm_Brush.SetStyle(wxSOLID);
	}
}

void CSCDacClr::Draw()
{
	assert(CSCDac::sm_Pen.Ok());
	assert(sm_Brush.Ok());

	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());
	wxBrush crBrush(pDc->GetBrush());
	
	pDc->SetPen(CSCDac::sm_Pen);
	pDc->SetBrush(sm_Brush);

	m_parrDcElement[0]->Draw();

	pDc->SetPen(crPen);
	pDc->SetBrush(crBrush);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}

//===============================================================================
//              CSCDac0 
//===============================================================================

CSCDac0::CSCDac0(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle, bool bGain, bool bBig) :
	CSCCircuitId( iDacId ),
	CSCBlkValue(this),
	m_bGain(bGain)
{
	Create(label, value, eLabelLayout, eStyle, bBig);
	Place(x, y, eBaseLayout);
}


void CSCDac0::Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle, bool bBig)
{
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgHeigthHalf = bBig ? Unit( PLG_HEIGTH_HALF*2 ) : Unit( PLG_HEIGTH_HALF );

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iPlgHeigthHalf * (bBig ? 2 : 3);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iPlgHeigthHalf * (bBig ? 2 : 3) + iPlgHeigthHalf/2;
	pPoints[2].y = iPlgHeigthHalf/2;

	pPoints[3].x = iPlgHeigthHalf * (bBig ? 2 : 3) ;
	pPoints[3].y = iPlgHeigthHalf;

	pPoints[4].x = iBaseX;
	pPoints[4].y = iPlgHeigthHalf;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	//out
	m_parrDcElement[1] = new CSCLine(	pPoints[2].x , 
										iPlgHeigthHalf/2, 
										pPoints[2].x + iLineLength,
										iPlgHeigthHalf/2);

	m_Width = pPoints[2].x + iLineLength + 1;
	m_Height = pPoints[4].y + 1;


	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(label, &textWidth, &textHeight );

	
	wxCoord	xText, yText;
	xText= this->BaseX() + (m_Width - textWidth) / 2 - iLineLength;
	yText= this->BaseY() + (m_Height - textHeight*2) / 2;


	m_parrDcElement[2] =  new CSCText(	label,
										xText,
										yText+1);

	CSCDcElement::GetDC()->GetTextExtent("DAC", &textWidth, &textHeight );
	xText= this->BaseX() + (m_Width - textWidth) / 2 - iLineLength;
	yText += textHeight;

	if(m_bGain) m_Height += iLineLength;

	m_parrDcElement[3] =  new CSCText(	"DAC",
										xText,
										yText-1);

	//gain
	m_parrDcElement[4] = new CSCLine(	pPoints[3].x, pPoints[3].y,
		pPoints[3].x, pPoints[3].y + iLineLength + 1);
	
	m_parrDcElement[5] = new CSCText(value);
	SetLabelText((CSCText*)m_parrDcElement[5]);

	Pose(eStyle);
	
	LayoutText(eLabelLayout);
}

CSCDac0::~CSCDac0()
{
	ClearBlock();
}

wxCoord CSCDac0::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX2();
		break;
	case 1:
		if(!m_bGain) 
		{
			assert(0);
			return -1;
		}
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
		break;
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCDac0::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY2();
		break;
	case 1:
		if(!m_bGain) 
		{
			assert(0);
			return -1;
		}
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
		break;
	default:
		assert(0);
		return -1;
	}
}

void CSCDac0::SetValue(double dValue, const char* pchValue)
{
   m_dValue = dValue;
   SetBlockDataStr(pchValue);
}

void CSCDac0::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
	if(m_bGain) m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
}

wxString CSCDac0::GetLabelText() 
{ 
	return wxString( ((CSCText*)m_parrDcElement[2])->GetText() + " DAC");
}

//===============================================================================
//              CSCComparator 
//===============================================================================
CSCComparator::CSCComparator(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCComparator::~CSCComparator()
{
	ClearBlock();
}

void CSCComparator::Create(EBlockStyle eStyle)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );
	wxCoord iConnectOff = Unit(CONNECT_OFF);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2;// + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	



	wxCoord iWing = Unit(WING);
	wxCoord xSignOff = Unit( SIGN_OFF_X );
	wxCoord ySignOff = Unit( SIGN_OFF_Y );

	wxCoord hPlusX0 = iBaseX + xSignOff;
	wxCoord hPlusY0 = iBaseY + ySignOff;


	// (+)
	m_parrDcElement[1] = new CSCLine(	hPlusX0, 
										hPlusY0, 
										hPlusX0 + iWing * 2,
										hPlusY0);

	m_parrDcElement[2] = new CSCLine(	hPlusX0 + iWing, 
										hPlusY0 - iWing, 
										hPlusX0 + iWing,
										hPlusY0 + iWing );

	//(-)
	m_parrDcElement[3] = new CSCLine(	pPoints[2].x + xSignOff, 
										pPoints[2].y - ySignOff, 
										pPoints[2].x + xSignOff + iWing * 2,
										pPoints[2].y - ySignOff);


	//In0
	m_parrDcElement[4] = new CSCLine(	0, 
										iConnectOff, 
										iBaseX - 1,
										iConnectOff);	

	//In1
	m_parrDcElement[5] = new CSCLine(	0, 
										pPoints[2].y - iConnectOff, 
										iBaseX - 1,
										pPoints[2].y - iConnectOff);
	
	//out2
	m_parrDcElement[6] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;

////
	Pose(eStyle);
}

wxCoord CSCComparator::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCComparator::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCComparator0 
//===============================================================================

CSCComparator0::CSCComparator0(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle, const char* label, bool bBig)
{
	Create(eStyle, label, bBig);
	Place(x, y, eBaseLayout);
}

CSCComparator0::~CSCComparator0()
{
	ClearBlock();
}

void CSCComparator0::Create(EBlockStyle eStyle, const char* label, bool bBig)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF ) * (bBig ? 2 : 1);

	wxCoord iConnectStep = Unit(CONNECTION_STEP) * (bBig ? 2 : 1);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf*3/2;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf*2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	



	wxCoord iWing = Unit(WING);
	wxCoord xSignOff = Unit( SIGN_OFF_X )* (bBig ? 2 : 1);
	wxCoord ySignOff = Unit( SIGN_OFF_Y ) * (bBig ? 2 : 1);

	wxCoord hPlusX0 = iBaseX + xSignOff;
	wxCoord hPlusY0 = iBaseY + ySignOff;


	// (+)
	m_parrDcElement[1] = new CSCLine(	hPlusX0, 
										hPlusY0, 
										hPlusX0 + iWing * 2,
										hPlusY0);

	m_parrDcElement[2] = new CSCLine(	hPlusX0 + iWing, 
										hPlusY0 - iWing, 
										hPlusX0 + iWing,
										hPlusY0 + iWing );

	//(-)
	m_parrDcElement[3] = new CSCLine(	pPoints[2].x + xSignOff, 
										pPoints[2].y - ySignOff, 
										pPoints[2].x + xSignOff + iWing * 2,
										pPoints[2].y - ySignOff);


	//In0
	m_parrDcElement[4] = new CSCLine(	0, 
										pPoints[1].y - iConnectStep / 2,
										iBaseX - 1,
										pPoints[1].y - iConnectStep / 2);

	//In1
	m_parrDcElement[5] = new CSCLine(	0, 
										pPoints[1].y + iConnectStep / 2,
										iBaseX - 1,
										pPoints[1].y + iConnectStep / 2);
	
	//out2
	m_parrDcElement[6] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;

	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(label, &textWidth, &textHeight );

	wxCoord	xText, yText;
	xText= pPoints[0].x + (pPoints[1].x - pPoints[0].x - textWidth)/2 - 2;
	yText= pPoints[1].y - textHeight / 2;

	m_parrDcElement[7] =  new CSCText(	label,
										xText,
										yText);

////
	Pose(eStyle);
}

wxCoord CSCComparator0::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCComparator0::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCComparator1 
//===============================================================================

CSCComparator1::CSCComparator1(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCComparator1::~CSCComparator1()
{
	ClearBlock();
}

void CSCComparator1::Create(EBlockStyle eStyle)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );

	wxCoord iConnectStep = Unit(CONNECTION_STEP);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf*3/2;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf*2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);

	//In0
	m_parrDcElement[1] = new CSCLine(	0, 
										pPoints[1].y - iConnectStep / 2,
										iBaseX - 1,
										pPoints[1].y - iConnectStep / 2);

	//In1
	m_parrDcElement[2] = new CSCLine(	0, 
										pPoints[1].y + iConnectStep / 2,
										iBaseX - 1,
										pPoints[1].y + iConnectStep / 2);
	
	//out2
	m_parrDcElement[3] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;

	Pose(eStyle);
}

wxCoord CSCComparator1::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCComparator1::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	default:
		assert(0);
		return -1;
	}
}
//===============================================================================
//              CSCDiffOutput 
//===============================================================================


CSCDiffOutput::CSCDiffOutput(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);

}

CSCDiffOutput::~CSCDiffOutput()
{
	ClearBlock();
}

void CSCDiffOutput::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );
	wxCoord iConnectOff = Unit(CONNECT_OFF);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	wxCoord iRadius = Unit( CIRCLE_RADIUS );
	wxCoord iDiameter = 2 * iRadius + 1;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	

	m_parrDcElement[1] = new CSCLine(	0, 
										iPlgBaseHalf, 
										iBaseX - 1,
										iPlgBaseHalf);	

//up
	m_parrDcElement[2] = new CSCLine(	pPoints[1].x - Unit(9), 
										pPoints[1].y - Unit(5),
										pPoints[1].x - Unit(9),
										pPoints[0].y + 1);
	
//down
	m_parrDcElement[3] = new CSCLine(	pPoints[1].x - Unit(9), 
										pPoints[1].y + Unit(5),
										pPoints[1].x - Unit(9),
										pPoints[2].y - 1);

///
	m_parrDcElement[4] = new CSCLine(	pPoints[1].x - Unit(6) + iDiameter + 1,
										pPoints[2].y - iConnectOff,
										pPoints[1].x + iLineLength + 1,
										pPoints[2].y - iConnectOff);

	m_parrDcElement[5] = new CSCLine(	pPoints[1].x - Unit(8) + 2,
										iConnectOff,
										pPoints[1].x + iLineLength + 1,
										iConnectOff);

	m_parrDcElement[6] = new CSCEllipse(	pPoints[1].x - Unit(6) + 1,
											pPoints[2].y - iConnectOff - iRadius,
											iDiameter,
											iDiameter);
	

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;

	Pose(eStyle);
}

wxCoord CSCDiffOutput::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
	case 2:
		return ((CSCLine*)m_parrDcElement[5])->GetX2();
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	case 4:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	default:
		assert(0);
		return -1;
	}
}
wxCoord CSCDiffOutput::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
	case 2:
		return ((CSCLine*)m_parrDcElement[5])->GetY2();
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	case 4:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCDiffOutput::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
	m_parrDcElement[6]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	pen.SetWidth(BUS_PEN_WIDTH);
	//pen.SetCap(wxCAP_BUTT);
	CSCDcElement::GetDC()->SetPen(pen);
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
	pen.SetWidth(1);
	CSCDcElement::GetDC()->SetPen(pen);
}

//===============================================================================
//              CSCMultiplexer 
//===============================================================================
wxPen CSCMultiplexer::sm_Pen;


CSCMultiplexer::CSCMultiplexer(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCMultiplexer::~CSCMultiplexer()
{
	ClearBlock();
}

void CSCMultiplexer::InitPen()
{
	if(!sm_Pen.Ok())
	{
		sm_Pen = *sm_pBlkPen;
		sm_Pen.SetCap(wxCAP_ROUND);
	}
}

void CSCMultiplexer::Create(EBlockStyle eStyle)
{
	InitPen();

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf * 2 + 1;
	
	pPoints[2].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2 + 1 + iPlgBaseHalf * 2;
	
	pPoints[3].x = iBaseX;
	pPoints[3].y = iBaseY + iPlgBaseHalf * 2 + 1 + iPlgBaseHalf * 2 + iPlgBaseHalf * 2 + 1;

	pPoints[4].x = iBaseX;
	pPoints[4].y = iBaseY + iPlgBaseHalf * 2 + 1 + iPlgBaseHalf * 2 +  1;

	pPoints[5].x = iBaseX + iPlgBaseHalf + 1;
	pPoints[5].y = iBaseY + iPlgBaseHalf * 3 + 1;

	pPoints[6].x = iBaseX;
	pPoints[6].y = iBaseY + iPlgBaseHalf * 2;

	
	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	

	m_parrDcElement[1] = new CSCLine(	0, 
										iPlgBaseHalf+1, 
										iBaseX - 1,
										iPlgBaseHalf+1);	

	m_parrDcElement[2] = new CSCLine(	0, 
										pPoints[3].y - iPlgBaseHalf - 1, 
										iBaseX - 1,
										pPoints[3].y - iPlgBaseHalf - 1);

	m_parrDcElement[3] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y + iPlgBaseHalf, 
										pPoints[1].x + iLineLength,
										pPoints[1].y + iPlgBaseHalf);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[3].y + 1;

	Pose(eStyle);
}

wxCoord CSCMultiplexer::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCMultiplexer::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	default:
		assert(0);
		return -1;
	}
}
/*
void CSCMultiplexer::Draw()
{
	assert(sm_Pen.Ok());

	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());
	
	pDc->SetPen(sm_Pen);

	m_parrDcElement[0]->Draw();

	pDc->SetPen(crPen);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}
*/
//===============================================================================
//              CSCDriver1 
//===============================================================================

CSCDriver1::CSCDriver1(EBlockStyle eStyle)
{
	Create(eStyle);
}


CSCDriver1::CSCDriver1(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCDriver1::~CSCDriver1()
{
	ClearBlock();
}

void CSCDriver1::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );
	wxCoord iConnectOff = Unit(CONNECT_OFF);
	wxCoord iVFootL = Unit(VERT_FOOT_LEN);

	wxCoord	iBaseX = iLineLength + 1;
	wxCoord	iBaseY = iVFootL;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	

	m_parrDcElement[1] = new CSCLine(	0, 
										pPoints[0].y + iConnectOff, 
										iBaseX - 1,
										pPoints[0].y + iConnectOff);	

	m_parrDcElement[2] = new CSCLine(	0, 
										pPoints[2].y - iConnectOff, 
										iBaseX - 1,
										pPoints[2].y - iConnectOff);
		
	m_parrDcElement[4] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);

	m_Width = pPoints[1].x + iLineLength + 1;

	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX + Unit(5);
	pPoints[0].y = iBaseY + Unit(12);

	pPoints[1].x = iBaseX + Unit(7);
	pPoints[1].y = iBaseY + Unit(14);
	
	pPoints[2].x = iBaseX + Unit(7);
	pPoints[2].y = iBaseY + Unit(17);

	m_parrDcElement[3] = new CSCLines( 3, pPoints, 0, 0);

	m_Height = pPoints[2].y + 1;

	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX + Unit(9);
	pPoints[0].y = iBaseY + Unit(4);

	pPoints[1].x = iBaseX + Unit(13);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX + Unit(13);
	pPoints[2].y = 0 ;

	m_parrDcElement[5] = new CSCLines( 3, pPoints, 0, 0);

	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX + Unit(5);
	pPoints[0].y = iBaseY + Unit(2);

	pPoints[1].x = iBaseX + Unit(7);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX + Unit(7);
	pPoints[2].y = 0 ;

	m_parrDcElement[6] = new CSCLines( 3, pPoints, 0, 0);
	
	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX + Unit(9);
	pPoints[0].y = iBaseY + Unit(10);

	pPoints[1].x = iBaseX + Unit(13);
	pPoints[1].y = iBaseY + Unit(14);
	
	pPoints[2].x = iBaseX + Unit(13);
	pPoints[2].y = iBaseY + Unit(17);

	m_parrDcElement[7] = new CSCLines( 3, pPoints, 0, 0);
	

	Pose(eStyle);
}

wxCoord CSCDriver1::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 2:
		return ((CSCLines*)m_parrDcElement[3])->GetLastX();
	case 3:
		return ((CSCLines*)m_parrDcElement[7])->GetLastX();
	case 4:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	case 5:
		return ((CSCLines*)m_parrDcElement[5])->GetLastX();
	case 6:
		return ((CSCLines*)m_parrDcElement[6])->GetLastX();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCDriver1::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 2:
		return ((CSCLines*)m_parrDcElement[3])->GetLastY();
	case 3:
		return ((CSCLines*)m_parrDcElement[7])->GetLastY();
	case 4:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	case 5:
		return ((CSCLines*)m_parrDcElement[5])->GetLastY();
	case 6:
		return ((CSCLines*)m_parrDcElement[6])->GetLastY();
	default:
		assert(0);
		return -1;
	}
}
/*
void CSCDriver1::Draw()
{
	m_parrDcElement[0]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	for(int i=1; i < FIGURES; i++)
		m_parrDcElement[i]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);
}
*/
//===============================================================================
//              CSCDriverVn 
//===============================================================================

CSCDriverVn::CSCDriverVn(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCDriver1(x, y, eBaseLayout, eStyle)
{
}



wxCoord CSCDriverVn::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 2:
		return ((CSCLines*)m_parrDcElement[3])->GetLastX();
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	case 4:
		return ((CSCLines*)m_parrDcElement[5])->GetLastX();
	case 5:
		return ((CSCLines*)m_parrDcElement[6])->GetLastX();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCDriverVn::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 2:
		return ((CSCLines*)m_parrDcElement[3])->GetLastY();
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	case 4:
		return ((CSCLines*)m_parrDcElement[5])->GetLastY();
	case 5:
		return ((CSCLines*)m_parrDcElement[6])->GetLastY();
	default:
		assert(0);
		return -1;
	}
}
/*
void CSCDriverVn::Draw()
{
	m_parrDcElement[0]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	for(int i=1; i < FIGURES; i++)
		m_parrDcElement[i]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);
}
*/


//===============================================================================
//              CSCBusWidth 
//===============================================================================

	CSCBusWidth::CSCBusWidth(const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCBlkLabel(this)
{
	Create(label, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}
	
void CSCBusWidth::Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = Unit(4);

	wxCoord iBaseLn = Unit(8);

	m_parrDcElement[0] = new CSCLine(	iBaseX, 
										iBaseY, 
										iBaseX + iBaseLn,
										iBaseY);
	
	m_parrDcElement[1] = new CSCLine(	iBaseX, 
										iBaseY + Unit(4), 
										iBaseX + iBaseLn,
										0);

	m_parrDcElement[2] = new CSCLine(	0, 
										iBaseY, 
										iBaseX - 1,
										iBaseY);
		
	m_parrDcElement[3] = new CSCLine(	iBaseX + iBaseLn + 1, 
										iBaseY, 
										iBaseX + iBaseLn + iLineLength,
										iBaseY);
		
	m_parrDcElement[4] = new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[4]);

	m_Width = iBaseX + iBaseLn + iLineLength + 1;
	m_Height = iBaseY + Unit(4) + 1;
	
	Pose(eStyle);
	
	LayoutText(eLabelLayout);
}

CSCBusWidth::~CSCBusWidth()
{
	ClearBlock();
}

wxCoord CSCBusWidth::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCBusWidth::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

/*
void CSCBusWidth::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);
	
	m_parrDcElement[4]->Draw();
}
*/
//===============================================================================
//              CSCSwitch 
//===============================================================================
wxPen CSCSwitch::sm_Pen;


CSCSwitch::CSCSwitch(int iSwitchId, const char* strLabel, EState eState, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCHitBlock(),
	CSCBlkLabel(this),
	CSCCircuitId( iSwitchId ),
	CSCSwitchBase(eState)
{
	Create(strLabel, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

void CSCSwitch::InitPen()
{
	if(!sm_Pen.Ok())
	{
		sm_Pen = *sm_pBlkPen;
		sm_Pen.SetCap(wxCAP_ROUND);
	}
}
	
void CSCSwitch::Create(const char* strLabel, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	InitPen();

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );
	//wxCoord iPlgHeigth = Unit(iPlgBaseHalf) + 1;

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = Unit(6);

	wxCoord xSwitchOff = Unit(6);	
	
	// SWITCHED_OFF
	wxPoint* pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + Unit(2);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = pPoints[1].x + xSwitchOff;
	pPoints[2].y = 0;
		
	m_parrDcElement[0] = new CSCLines(3, pPoints);	

	// SWITCHED_ON
	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + Unit(2);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX + Unit(2) + iLineLength + 2 * iPlgBaseHalf + 1;
	pPoints[2].y = iBaseY - iPlgBaseHalf - 1;
		
	m_parrDcElement[1] = new CSCLines(3, pPoints);	

	//
	wxCoord iTrX = iBaseX + Unit(2) + iLineLength + 1;

	pPoints = new wxPoint[4];

	pPoints[0].x = iTrX + 2 * iPlgBaseHalf + 1 + Unit(2) - 1;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iTrX;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iTrX + iPlgBaseHalf;
	pPoints[2].y = iBaseY - iPlgBaseHalf;

	pPoints[3].x = iTrX + 2 * iPlgBaseHalf;
	pPoints[3].y = iBaseY;

	m_parrDcElement[2] = new CSCLines( 4, 
										 pPoints);	

	//In0
	m_parrDcElement[3] = new CSCLine(	0, 
										iBaseY, 
										iBaseX,
										iBaseY);

	//Out1
	m_parrDcElement[4] = new CSCLine(	pPoints[0].x, 
										iBaseY, 
										pPoints[0].x + iLineLength,
										iBaseY);


	m_Width = pPoints[0].x + iLineLength + 1;
	m_Height = iBaseY + 1;

	m_parrDcElement[5] = new CSCText(strLabel);
	SetLabelText((CSCText*)m_parrDcElement[5]);

	Pose(eStyle);
	
	if(!GetTextStr().IsEmpty())
		LayoutText(eLabelLayout);

}

CSCSwitch::~CSCSwitch()
{
	ClearBlock();
}

wxCoord CSCSwitch::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCSwitch::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCSwitch::Draw()
{
	assert(sm_Pen.Ok());
	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());

	pDc->SetPen(sm_Pen);
	
	if(GetState() == SWITCHED_OFF)
		m_parrDcElement[0]->Draw();
	else
		m_parrDcElement[1]->Draw();

	m_parrDcElement[2]->Draw();
	
	pDc->SetPen(crPen);

	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
}



CSCBlock* CSCSwitch::HitTest(const wxPoint& point)
{
	if(GetTextStr().IsEmpty())
		return NULL;

	return	CSCHitBlock::HitTest( point );
}

//===============================================================================
//              CSCSwitch2 
//===============================================================================


CSCSwitch2::CSCSwitch2(int iSwitchId, EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCHitBlock(),
	CSCCircuitId( iSwitchId ),
	CSCSwitchBase(eState)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

void CSCSwitch2::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iBaseLine = Unit(3);

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = Unit(3);

	m_parrDcElement[0] = new CSCLine(	iBaseX, 
										iBaseY, 
										iBaseX + iBaseLine + iLineLength,
										iBaseY);
//off
	m_parrDcElement[1] = new CSCLine(	iBaseX + iBaseLine + iLineLength, 
										iBaseY, 
										iBaseX + iBaseLine + iLineLength + Unit(3),
										0);
//on
	m_parrDcElement[2] = new CSCLine(	iBaseX + iBaseLine + iLineLength, 
										iBaseY - 1, 
										iBaseX + iBaseLine + iLineLength + Unit(5),
										iBaseY - 1);

	m_parrDcElement[3] = new CSCLine(	iBaseX + iBaseLine + iLineLength + Unit(5), 
										iBaseY,
										iBaseX + iBaseLine*2 + iLineLength*2 + Unit(5),
										iBaseY);



	m_Width = iBaseX + iBaseLine*2 + iLineLength*2 + Unit(5) + 1;
	m_Height =	iBaseY + 1; 

	Pose(eStyle);
}	

CSCSwitch2::~CSCSwitch2()
{
	ClearBlock();
}

wxCoord CSCSwitch2::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCSwitch2::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCSwitch2::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[3]->Draw();

	if(GetState() == SWITCHED_OFF)
		m_parrDcElement[1]->Draw();
	else
		m_parrDcElement[2]->Draw();
}



CSCBlock* CSCSwitch2::HitTest(const wxPoint& point)
{
	return	CSCHitBlock::HitTest( point );
}

//===============================================================================
//              CSCSwitch1 
//===============================================================================


CSCSwitch1::CSCSwitch1(int iSwitchId, EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCHitBlock(),
	CSCCircuitId( iSwitchId ),
	CSCSwitchBase(eState)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

void CSCSwitch1::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = Unit(6);

	wxCoord xSwitchOff = Unit(6);	
	
	// SWITCHED_OFF
	wxPoint* pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + Unit(2);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = pPoints[1].x + xSwitchOff;
	pPoints[2].y = Unit(2);
		
	m_parrDcElement[0] = new CSCLines(3, pPoints);	

	// SWITCHED_ON
	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + Unit(2);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX + Unit(2) + iLineLength + 2 * iPlgBaseHalf + 1;
	pPoints[2].y = iBaseY - iPlgBaseHalf - 1;
		
	m_parrDcElement[1] = new CSCLines(3, pPoints);	

	//
	wxCoord iTrX = iBaseX + Unit(2) + iLineLength + 1;

	pPoints = new wxPoint[4];

	pPoints[0].x = iTrX + 2 * iPlgBaseHalf + 1 + Unit(2) - 1;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iTrX;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iTrX + iPlgBaseHalf;
	pPoints[2].y = iBaseY - iPlgBaseHalf;

	pPoints[3].x = iTrX + 2 * iPlgBaseHalf;
	pPoints[3].y = iBaseY;

	m_parrDcElement[2] = new CSCLines( 4, 
										 pPoints);	

	//In0
	m_parrDcElement[3] = new CSCLine(	0, 
										iBaseY, 
										iBaseX,
										iBaseY);

	//Out1
	m_parrDcElement[4] = new CSCLine(	pPoints[0].x, 
										iBaseY, 
										Unit(13) + iLineLength*2,
										iBaseY);

	m_parrDcElement[5] = new CSCEllipse(iLineLength, 0, Unit(13), Unit(13));

//
	m_parrDcElement[6] = new CSCLine(	iBaseX + Unit(3), 
										iBaseY + Unit(2), 
										iBaseX + Unit(3) + xSwitchOff,
										iBaseY + Unit(2));

	m_parrDcElement[7] = new CSCLine(	iBaseX + Unit(3) + xSwitchOff/2, 
										iBaseY + Unit(2), 
										iBaseX + Unit(3) + xSwitchOff/2, 
										Unit(13) + iLineLength);
//

	m_Width = Unit(13) + iLineLength*2 + 1;
	m_Height = Unit(13) + iLineLength;

	Pose(eStyle);
}

CSCSwitch1::~CSCSwitch1()
{
	ClearBlock();
}

wxCoord CSCSwitch1::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	case 2:
		return ((CSCLine*)m_parrDcElement[7])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCSwitch1::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	case 2:
		return ((CSCLine*)m_parrDcElement[7])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCSwitch1::Draw()
{
	if(GetState() == SWITCHED_OFF)
		m_parrDcElement[0]->Draw();
	else
		m_parrDcElement[1]->Draw();

	m_parrDcElement[2]->Draw();
	
	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
	m_parrDcElement[6]->Draw();
	m_parrDcElement[7]->Draw();
}

//------------------------------------------
//	CSCIntersection
//------------------------------------------


CSCIntersection::CSCIntersection(wxCoord x, wxCoord y, bool bCenterCoord)
{
	Create();
	if(bCenterCoord)
	{
		x += m_Width/2;
		y += m_Height/2;
	}
	Place(x, y);
}

CSCIntersection::~CSCIntersection()
{
	ClearBlock();
}

void CSCIntersection::Create()
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord	iPlgHeigthHalf = Unit(PLG_BASE_HALF);

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = 0;

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iPlgHeigthHalf * 2;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iPlgHeigthHalf * 2;
	pPoints[2].y = iPlgHeigthHalf * 2;

	pPoints[3].x = iBaseX ;
	pPoints[3].y = iPlgHeigthHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);

	m_Width=m_Height=pPoints[1].x - pPoints[0].x + 1;
}

void CSCIntersection::Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout)
{
	CSCBlock::Place( x - m_Width/2, y - m_Height/2);	
}

wxCoord CSCIntersection::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return m_xBlk + m_Width/2;
}

wxCoord CSCIntersection::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return m_yBlk + m_Height/2;
}


//===============================================================================
//              CSCDriverD 
//===============================================================================

CSCDriverD::CSCDriverD(EBlockStyle eStyle)
{
	Create(eStyle);
}


CSCDriverD::CSCDriverD(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCDriverD::~CSCDriverD()
{
	ClearBlock();
}

void CSCDriverD::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
//	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF + CONNECT_OFF*2) - 1;
	wxCoord iPlgBaseHalf = Unit( PLG_BASE / 2 );
	wxCoord iConnectOff = Unit(CONNECT_OFF);
	wxCoord iVFootL = Unit(VERT_FOOT_LEN);

	wxCoord	iBaseX = iLineLength + 1;
	wxCoord	iBaseY = iVFootL;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	

	m_parrDcElement[1] = new CSCLine(	0, 
										pPoints[0].y + iConnectOff, 
										iBaseX - 1,
										pPoints[0].y + iConnectOff);	

	m_parrDcElement[2] = new CSCLine(	0, 
										pPoints[2].y - iConnectOff, 
										iBaseX - 1,
										pPoints[2].y - iConnectOff);

	m_parrDcElement[4] = new CSCLine(	0, 
										pPoints[1].y, 
										iBaseX - 1,
										pPoints[1].y);
		
	m_parrDcElement[5] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);


	m_parrDcElement[3] = new CSCLine(	iBaseX + Unit(5), 
										iBaseY + Unit(20), 
										iBaseX + Unit(5),
										iBaseY + Unit(26)
									);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = iBaseY + Unit(28) + 1;

	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX + Unit(9);
	pPoints[0].y = iBaseY + Unit(4);

	pPoints[1].x = iBaseX + Unit(13);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX + Unit(13);
	pPoints[2].y = Unit(1) ;

	m_parrDcElement[6] = new CSCLines( 3, pPoints, 0, 0);

	m_parrDcElement[7] = new CSCLine(	iBaseX + Unit(5), 
										iBaseY + Unit(2), 
										iBaseX + Unit(5),
										Unit(1)
									);
	
	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX + Unit(9);
	pPoints[0].y = iBaseY + Unit(18);

	pPoints[1].x = iBaseX + Unit(13);
	pPoints[1].y = iBaseY + Unit(22);
	
	pPoints[2].x = iBaseX + Unit(13);
	pPoints[2].y = iBaseY + Unit(26);

	m_parrDcElement[8] = new CSCLines( 3, pPoints, 0, 0);
	

	Pose(eStyle);
}

wxCoord CSCDriverD::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 3:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	case 4:
		return ((CSCLines*)m_parrDcElement[8])->GetLastX();
	case 5:
		return ((CSCLine*)m_parrDcElement[5])->GetX2();
	case 6:
		return ((CSCLines*)m_parrDcElement[6])->GetLastX();
	case 7:
		return ((CSCLine*)m_parrDcElement[7])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCDriverD::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 3:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	case 4:
		return ((CSCLines*)m_parrDcElement[8])->GetLastY();
	case 5:
		return ((CSCLine*)m_parrDcElement[5])->GetY2();
	case 6:
		return ((CSCLines*)m_parrDcElement[6])->GetLastY();
	case 7:
		return ((CSCLine*)m_parrDcElement[7])->GetY2();
	default:
		assert(0);
		return -1;
	}
}


///===============================================================================
//              CSCXor 
//===============================================================================


CSCXor::CSCXor(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	m_pBrush(wxColour(0x02,0xAB,0xEA), wxSOLID)

{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCXor::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iHeightHalf = Unit( ELLIPSE_HEIGTH_HALF );


	wxCoord iInnerWidth = Unit(8);
	wxCoord iOuterWidth = Unit(22);

	wxCoord iConnectOff = Unit(CONNECT_OFF);
	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
	

	m_parrDcElement[0] = new CSCEllipticArc(iBaseX - Unit(4) + 1, 
										iBaseY, 
										iInnerWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	m_parrDcElement[1] = new CSCEllipticArc(iBaseX + 1, 
										iBaseY, 
										iInnerWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);
	

	m_parrDcElement[2] = new CSCEllipticArc(iBaseX - Unit(7) + 1, 
										iBaseY, 
										iOuterWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	double a = iInnerWidth / 2;
	double b = iHeightHalf;

	double dFootY = iHeightHalf - iConnectOff;
	wxCoord iFootX = (wxCoord)(sqrt((1-(dFootY*dFootY)/(b*b)) * (a*a)) + 0.5);



	m_parrDcElement[3] = new CSCHorizFoot(	0, 
											iBaseY + iConnectOff, 
											iLineLength + iFootX + 1);	


	m_parrDcElement[4] = new CSCHorizFoot(	0, 
											iHeightHalf*2 - iConnectOff, 
											iLineLength + iFootX + 1);	

	m_parrDcElement[5] = new CSCHorizFoot(	iBaseX - Unit(7) + 1 + iOuterWidth, 
											iHeightHalf, 
											iLineLength);	

	m_Width = Unit(4) + ((CSCEllipticArc*)m_parrDcElement[2])->ArcWidth() + 2 * iLineLength;
	m_Height = ((CSCEllipticArc*)m_parrDcElement[0])->ArcHeight();
	Pose(eStyle);
}

CSCXor::~CSCXor()
{
	ClearBlock();
}


void CSCXor::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();

//	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
//	wxColor CurrClr(pen.GetColour());
//	pen.SetColour(*wxRED);
//	CSCDcElement::GetDC()->SetPen(pen);

	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();

//	pen.SetColour(CurrClr);
//	CSCDcElement::GetDC()->SetPen(pen);
}


//#define CONNECT_X(x) ((CSCLine*)m_parrDcElement[(x)])->GetX2()
//#define CONNECT_Y(x) ((CSCLine*)m_parrDcElement[(x)])->GetY2()

wxCoord CSCXor::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[5])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCXor::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[5])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCOr 
//===============================================================================

CSCOr::CSCOr(EBlockStyle eStyle) :
	m_pBrush(wxColour(0x02,0xAB,0xEA), wxSOLID)
{
	Create(eStyle);
}


CSCOr::CSCOr(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	m_pBrush(wxColour(0x02,0xAB,0xEA), wxSOLID)

{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCOr::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iHeightHalf = Unit( ELLIPSE_HEIGTH_HALF );


	wxCoord iInnerWidth = Unit(8);
	wxCoord iOuterWidth = Unit(22);


	wxCoord iConnectOff = Unit(CONNECT_OFF);
	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	


	m_parrDcElement[0] = new CSCEllipticArc(iBaseX - Unit(4) + 1, 
										iBaseY, 
										iInnerWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	m_parrDcElement[1] = new CSCEllipticArc(iBaseX - Unit(10) + 1, 
										iBaseY, 
										iOuterWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	double a = iInnerWidth / 2;
	double b = iHeightHalf;

	double dFootY = iHeightHalf - iConnectOff;
	wxCoord iFootX = (wxCoord)(sqrt((1-(dFootY*dFootY)/(b*b)) * (a*a)) + 0.5);



	m_parrDcElement[2] = new CSCHorizFoot(	0, 
											iBaseY + iConnectOff, 
											iLineLength + iFootX + 1);	


	m_parrDcElement[3] = new CSCHorizFoot(	0, 
											iHeightHalf*2 - iConnectOff, 
											iLineLength + iFootX + 1);	

	m_parrDcElement[4] = new CSCHorizFoot(	iBaseX - Unit(10) + 1 + iOuterWidth, 
											iHeightHalf, 
											iLineLength);	

	m_Width = Unit(10) + ((CSCEllipticArc*)m_parrDcElement[1])->ArcWidth() + 2 * iLineLength;
	m_Height = ((CSCEllipticArc*)m_parrDcElement[0])->ArcHeight();
	Pose(eStyle);
}

CSCOr::~CSCOr()
{
	ClearBlock();
}



wxCoord CSCOr::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCOr::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCOrXIn 
//===============================================================================


CSCOrXIn::CSCOrXIn(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, 
						EBlockStyle eStyle, unsigned int uiInCount)
{
	if(uiInCount < 2) uiInCount = 2;
	m_uiInCount = uiInCount;
	
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

int CSCOrXIn::FigureCount()
{
	return int(m_uiInCount + 3);
}

void CSCOrXIn::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ElementCount()];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iConnectStep = Unit(CONNECTION_STEP);

	wxCoord iHeightHalf = Unit( ELLIPSE_HEIGTH_HALF ) + iConnectStep/2*(m_uiInCount-2);


	wxCoord iInnerWidth = Unit(8) + Unit(m_uiInCount-2)*4;
	wxCoord iOuterWidth = Unit(22)+ Unit(m_uiInCount-2)*11;


	wxCoord iConnectOff = Unit(CONNECT_OFF);
	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	


	m_parrDcElement[0] = new CSCEllipticArc(iBaseX - iInnerWidth/2,
										iBaseY, 
										iInnerWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	m_parrDcElement[1] = new CSCEllipticArc(iBaseX - iOuterWidth/2,
										iBaseY, 
										iOuterWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	double a = iInnerWidth / 2;
	double b = iHeightHalf;

	m_parrDcElement[2] = new CSCHorizFoot(	iBaseX + iOuterWidth/2, 
											iHeightHalf, 
											iLineLength);

	for(unsigned int i = 0; i < m_uiInCount; i++)
	{
		double dFootY = iHeightHalf - iConnectOff - (i < m_uiInCount/2 ? iConnectStep*i : iConnectStep*(m_uiInCount-i-1));
		wxCoord iFootX = (wxCoord)(sqrt((1-(dFootY*dFootY)/(b*b)) * (a*a)) + 0.5);

		m_parrDcElement[i+3] = new CSCHorizFoot(	0, 
											iBaseY + iConnectOff + iConnectStep*i, 
											iLineLength + iFootX + 1);
	}


	m_Width = Unit(10) + ((CSCEllipticArc*)m_parrDcElement[1])->ArcWidth() + 2 * iLineLength;
	m_Height = ((CSCEllipticArc*)m_parrDcElement[0])->ArcHeight();
	Pose(eStyle);
}

CSCOrXIn::~CSCOrXIn()
{
	ClearBlock();
}



wxCoord CSCOrXIn::ConnectX(int iConnectInd)
{
	assert(iConnectInd < int(m_uiInCount + 1));

	if(!iConnectInd) return ((CSCLine*)m_parrDcElement[2])->GetX2();

	return ((CSCLine*)m_parrDcElement[2 + iConnectInd])->GetX();
}

wxCoord CSCOrXIn::ConnectY(int iConnectInd)
{
	assert(iConnectInd < int(m_uiInCount + 1));

	if(!iConnectInd) return ((CSCLine*)m_parrDcElement[2])->GetY2();

	return ((CSCLine*)m_parrDcElement[2 + iConnectInd])->GetY();
}

//===============================================================================
//              CSCAndXIn
//===============================================================================


CSCAndXIn::CSCAndXIn(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, 
						EBlockStyle eStyle, unsigned int uiInCount)
{
	if(uiInCount < 2) uiInCount = 2;
	m_uiInCount = uiInCount;
	
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

int CSCAndXIn::FigureCount()
{
	return int(m_uiInCount + 3);
}

void CSCAndXIn::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ElementCount()];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iConnectOff = Unit(CONNECT_OFF);
	wxCoord iConnectStep = Unit(CONNECTION_STEP);

	wxCoord iHeightHalf = Unit( ELLIPSE_HEIGTH_HALF ) + iConnectStep/2*(m_uiInCount-2);

	wxCoord iOuterWidth = iHeightHalf*2 + 1;
	
	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	
	wxPoint* pPoints = new wxPoint[4];

	pPoints[0].x = iBaseX + iHeightHalf/2 + 1 - GRID_STEP/2;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iHeightHalf * 2;

	pPoints[3].x = iBaseX + iHeightHalf/2 + 1 - GRID_STEP/2;
	pPoints[3].y = iBaseY + iHeightHalf * 2;


	m_parrDcElement[0] = new CSCLines( 4, pPoints, 0, 0);


	m_parrDcElement[1] = new CSCEllipticArc(iBaseX - iHeightHalf/2 - GRID_STEP/2, 
										iBaseY, 
										iOuterWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	//Out
	m_parrDcElement[2] = new CSCHorizFoot(	iBaseX + iOuterWidth - iHeightHalf/2 - GRID_STEP/2, 
										iBaseY + iHeightHalf, 
										iLineLength);
	
	for(unsigned int i = 0; i < m_uiInCount; i++)
	{
		//In X
		m_parrDcElement[i+3] = new CSCLine(	0, 
										iBaseY + iConnectOff + iConnectStep*i,
										iBaseX - 1,
										iBaseY + iConnectOff + iConnectStep*i);
	}



	m_Width = ((CSCEllipticArc*)m_parrDcElement[1])->ArcWidth() + 2 * iLineLength + iHeightHalf/2;
	m_Height = ((CSCEllipticArc*)m_parrDcElement[1])->ArcHeight();
	Pose(eStyle);
}

CSCAndXIn::~CSCAndXIn()
{
	ClearBlock();
}

wxCoord CSCAndXIn::ConnectX(int iConnectInd)
{
	assert(iConnectInd < int(m_uiInCount + 1));

	if(!iConnectInd) return ((CSCLine*)m_parrDcElement[2])->GetX2();

	return ((CSCLine*)m_parrDcElement[2 + iConnectInd])->GetX();
}

wxCoord CSCAndXIn::ConnectY(int iConnectInd)
{
	assert(iConnectInd < int(m_uiInCount + 1));

	if(!iConnectInd) return ((CSCLine*)m_parrDcElement[2])->GetY2();

	return ((CSCLine*)m_parrDcElement[2 + iConnectInd])->GetY();
}

//===============================================================================
//              CSCAnd2Inv1I 
//===============================================================================


CSCAnd2Inv1I::CSCAnd2Inv1I(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle) //:
//	m_pBrush(wxColour(0x02,0xAB,0xEA), wxSOLID)

{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCAnd2Inv1I::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	//wxCoord iConnectOff = Unit(CONNECT_OFF);


	wxCoord iRadius = Unit( CIRCLE_RADIUS );
	

	wxCoord iHeightHalf = Unit( ELLIPSE_HEIGTH_HALF );

	wxCoord iOuterWidth = iHeightHalf*2 + 1;
	
	wxCoord iDiameter = 2 * iRadius + 1;

	wxCoord	iBaseX = iLineLength + iDiameter;
	wxCoord	iBaseY = iRadius;

	
	wxPoint* pPoints = new wxPoint[4];

	pPoints[0].x = iBaseX + iHeightHalf + 1;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iHeightHalf * 2;

	pPoints[3].x = iBaseX + iHeightHalf + 1;
	pPoints[3].y = iBaseY + iHeightHalf * 2;


	m_parrDcElement[0] = new CSCLines( 4, pPoints, 0, 0);


	m_parrDcElement[1] = new CSCEllipticArc(iBaseX, 
										iBaseY, 
										iOuterWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	m_parrDcElement[2] = new CSCEllipse(iBaseX - iDiameter, 
										iBaseY - iRadius, 
										iDiameter,
										iDiameter);	

	m_parrDcElement[3] = new CSCEllipse(iBaseX - iDiameter, 
										iBaseY + iHeightHalf - iRadius, 
										iDiameter,
										iDiameter);	

	

	m_parrDcElement[4] = new CSCHorizFoot(0, 
										iBaseY, 
										iBaseX - iDiameter);	

	m_parrDcElement[5] = new CSCHorizFoot(0, 
										iBaseY + iHeightHalf, 
										iBaseX - iDiameter);
	
	m_parrDcElement[6] = new CSCHorizFoot(0, 
										iBaseY + iHeightHalf * 2, 
										iBaseX);

	m_parrDcElement[7] = new CSCHorizFoot(	iBaseX + iOuterWidth, 
										iBaseY + iHeightHalf, 
										iLineLength);	



	m_Width = iBaseX + iOuterWidth + iLineLength;
	m_Height = ((CSCEllipticArc*)m_parrDcElement[1])->ArcHeight() + iRadius;
	Pose(eStyle);
}

/*
void CSCAnd2Inv1I::Draw()
{
	m_parrDcElement[0]->Draw();
	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
//	pen.SetCap(wxCAP_BUTT);
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	
	m_parrDcElement[1]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);

	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
	m_parrDcElement[6]->Draw();
	m_parrDcElement[7]->Draw();	
}
*/

CSCAnd2Inv1I::~CSCAnd2Inv1I()
{
	ClearBlock();
}


wxCoord CSCAnd2Inv1I::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetX();
	case 3:
		return ((CSCLine*)m_parrDcElement[7])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCAnd2Inv1I::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetY();
	case 3:
		return ((CSCLine*)m_parrDcElement[7])->GetY2();
	default:
		assert(0);
		return -1;
	}
}


//===============================================================================
//              CSCAnd
//===============================================================================

CSCAnd::CSCAnd(EBlockStyle eStyle)
{
	Create(eStyle);
}


CSCAnd::CSCAnd(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCAnd::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iConnectOff = Unit(CONNECT_OFF);

	wxCoord iHeightHalf = Unit( ELLIPSE_HEIGTH_HALF );

	wxCoord iOuterWidth = iHeightHalf*2 + 1;
	
	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	
	wxPoint* pPoints = new wxPoint[4];

	pPoints[0].x = iBaseX + iHeightHalf + 1;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iHeightHalf * 2;

	pPoints[3].x = iBaseX + iHeightHalf + 1;
	pPoints[3].y = iBaseY + iHeightHalf * 2;


	m_parrDcElement[0] = new CSCLines( 4, pPoints, 0, 0);


	m_parrDcElement[1] = new CSCEllipticArc(iBaseX, 
										iBaseY, 
										iOuterWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	//In0
	m_parrDcElement[2] = new CSCLine(	0, 
										//iConnectOff,
										iBaseY + iHeightHalf - iConnectOff - Unit(1),
										iBaseX - 1,
										//iConnectOff);	
										iBaseY + iHeightHalf - iConnectOff - Unit(1));

	//In1
	m_parrDcElement[3] = new CSCLine(	0, 
										//pPoints[2].y - iConnectOff, 
										iBaseY + iHeightHalf + iConnectOff + Unit(1),
										iBaseX - 1,
										//pPoints[2].y - iConnectOff);
										iBaseY + iHeightHalf + iConnectOff + Unit(1));

	//Out
	m_parrDcElement[4] = new CSCHorizFoot(	iBaseX + iOuterWidth, 
										iBaseY + iHeightHalf, 
										iLineLength);	



	m_Width = iBaseX + iOuterWidth + iLineLength;
	m_Height = ((CSCEllipticArc*)m_parrDcElement[1])->ArcHeight();
	Pose(eStyle);
}

/*
void CSCAnd::Draw()
{
	m_parrDcElement[0]->Draw();
	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
//	pen.SetCap(wxCAP_BUTT);
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	
	m_parrDcElement[1]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);

	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
	m_parrDcElement[6]->Draw();
	m_parrDcElement[7]->Draw();	
}
*/

CSCAnd::~CSCAnd()
{
	ClearBlock();
}


wxCoord CSCAnd::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCAnd::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCAnd1Inv1I
//===============================================================================
wxBrush CSCAnd1Inv1I::sm_Brush;


CSCAnd1Inv1I::CSCAnd1Inv1I(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	InitBrush();
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCAnd1Inv1I::InitBrush()
{
	if( !sm_Brush.Ok())
	{
		sm_Brush =*sm_pBlkBrush;
		sm_Brush.SetColour(wxColour(0, 116, 22));
		sm_Brush.SetStyle(wxSOLID);
	}
}

void CSCAnd1Inv1I::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iConnectOff = Unit(CONNECT_OFF);

	wxCoord iHeightHalf = Unit( ELLIPSE_HEIGTH_HALF );

	wxCoord iOuterWidth = iHeightHalf*2 + 1;

	wxCoord iRadius = Unit( CIRCLE_RADIUS );
	wxCoord iDiameter = 2 * iRadius + 1;
	
	wxCoord	iBaseX = iLineLength + iDiameter;
	wxCoord	iBaseY = 0;

	
	wxPoint* pPoints = new wxPoint[4];

	pPoints[0].x = iBaseX + iHeightHalf + 1;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iHeightHalf * 2;

	pPoints[3].x = iBaseX + iHeightHalf + 1;
	pPoints[3].y = iBaseY + iHeightHalf * 2;


	//m_parrDcElement[0] = new CSCLines( 4, pPoints, 0, 0);
	m_parrDcElement[0] = new CSCPolygon(	4, 
											pPoints,
											pPoints[0].x - pPoints[1].x + 1,
											pPoints[2].y - pPoints[0].y + 1);


	m_parrDcElement[1] = new CSCEllipticArc(iBaseX, 
										iBaseY, 
										iOuterWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	//In0
	m_parrDcElement[2] = new CSCEllipse(iBaseX - iDiameter, 
										iBaseY + iHeightHalf - iConnectOff - Unit(1) - iRadius,
										iDiameter,
										iDiameter);
	
	m_parrDcElement[3] = new CSCHorizFoot(0, 
										iBaseY + iHeightHalf - iConnectOff - Unit(1),
										iBaseX - iDiameter);


	//In1
	m_parrDcElement[4] = new CSCHorizFoot(0, 
										iBaseY + iHeightHalf + iConnectOff + Unit(1),
										iBaseX);

	//Out
	m_parrDcElement[5] = new CSCHorizFoot(	iBaseX + iOuterWidth, 
										iBaseY + iHeightHalf, 
										iLineLength);	



	m_Width = iBaseX + iOuterWidth + iLineLength;
	m_Height = ((CSCEllipticArc*)m_parrDcElement[1])->ArcHeight();
	Pose(eStyle);
}


void CSCAnd1Inv1I::Draw()
{
	assert(sm_Brush.Ok());

	CSCDC* pDc = CSCDcElement::GetDC();
	wxBrush crBrush(pDc->GetBrush());
	
	pDc->SetBrush(sm_Brush);
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	pDc->SetBrush(crBrush);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
}


CSCAnd1Inv1I::~CSCAnd1Inv1I()
{
	ClearBlock();
}


wxCoord CSCAnd1Inv1I::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[5])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCAnd1Inv1I::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[5])->GetY2();
	default:
		assert(0);
		return -1;
	}
}


//===============================================================================
//              CSCAmplifier 
//===============================================================================


CSCAmplifier::CSCAmplifier(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle, bool bLarge)
{
	Create(eStyle, bLarge);
	Place(x, y, eBaseLayout);
	
}

void CSCAmplifier::Create(EBlockStyle eStyle, bool bLarge)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];
	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength()) + 1;
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF ) * (bLarge ? 2 : 1);
	

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;

	

	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);

	
	m_parrDcElement[1] = new CSCLine(	iBaseX - iLineLength,
										iBaseY + iPlgBaseHalf,
										iBaseX,
										iBaseY + iPlgBaseHalf);

	m_parrDcElement[2] = new CSCLine(	iBaseX + iPlgBaseHalf * 2 + 1,
										iBaseY + iPlgBaseHalf,
										iBaseX + iPlgBaseHalf * 2 + 1 + iLineLength,
										iBaseY + iPlgBaseHalf);

	m_Width = iBaseX + iPlgBaseHalf * 2 + 1 + iLineLength;
	m_Height = iBaseY + iPlgBaseHalf * 2;
	Pose(eStyle);
}

CSCAmplifier::~CSCAmplifier()
{
	ClearBlock();
}


wxCoord CSCAmplifier::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCAmplifier::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCAmplifier0 
//===============================================================================


CSCAmplifier0::CSCAmplifier0(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle, const char* label)
{
	Create(eStyle, label);
	Place(x, y, eBaseLayout);
}

CSCAmplifier0::~CSCAmplifier0()
{
	ClearBlock();
}

void CSCAmplifier0::Create(EBlockStyle eStyle, const char* label)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf*3/2;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf*2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	




	//In
	m_parrDcElement[1] = new CSCLine(	0, 
										pPoints[1].y, 
										iBaseX - 1,
										pPoints[1].y);

		
	//out
	m_parrDcElement[2] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;

	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(label, &textWidth, &textHeight );

	wxCoord	xText, yText;
	xText= pPoints[0].x + (pPoints[1].x - pPoints[0].x - textWidth)/2 - 2;
	yText= pPoints[1].y - textHeight / 2;

	m_parrDcElement[3] =  new CSCText(	label,
										xText,
										yText);

////
	Pose(eStyle);
}

wxCoord CSCAmplifier0::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCAmplifier0::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCInverter 
//===============================================================================


CSCInverter::CSCInverter(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	m_pBrush(wxColour(0x02,0xAB,0xEA), wxSOLID)

{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCInverter::Create(EBlockStyle eStyle)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];
	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength()) + 1;
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );
	

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	wxCoord iRadius = Unit( CIRCLE_RADIUS );
	wxCoord iDiameter = 2 * iRadius + 1;

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;

	

	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);

	m_parrDcElement[1] = new CSCEllipse(	pPoints[1].x + 1, 
											pPoints[1].y - iRadius,
											iDiameter,
											iDiameter);

	
	m_parrDcElement[2] = new CSCLine(	iBaseX - iLineLength,
										iBaseY + iPlgBaseHalf,
										iBaseX,
										iBaseY + iPlgBaseHalf);

	m_parrDcElement[3] = new CSCLine(	pPoints[1].x + iDiameter + 1,
										iBaseY + iPlgBaseHalf,
										pPoints[1].x + iDiameter + iLineLength,
										iBaseY + iPlgBaseHalf);



	m_Width = pPoints[1].x + iDiameter + iLineLength + 1;
	m_Height = iBaseY + iPlgBaseHalf * 2;
	Pose(eStyle);
}

CSCInverter::~CSCInverter()
{
	ClearBlock();
}


wxCoord CSCInverter::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCInverter::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCOr3In 
//===============================================================================


CSCOr3In::CSCOr3In(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle) //:
//	m_pBrush(wxColour(0x02,0xAB,0xEA), wxSOLID)

{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCOr3In::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iHeightHalf = Unit( ELLIPSE_HEIGTH_HALF );
	wxCoord iWingRadius = Unit(WING_RADIUS);


	wxCoord iInnerWidth = Unit(8);
	wxCoord iOuterWidth = Unit(22);
	wxCoord iWingDiameter = 2 * iWingRadius ;


	//wxCoord iConnectOff = Unit(CONNECT_OFF);
	
	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = iWingRadius;


	m_parrDcElement[0] = new CSCEllipticArc(iBaseX - iInnerWidth/2 + 1, 
										iBaseY, 
										iInnerWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);

	m_parrDcElement[1] = new CSCEllipticArc(iBaseX - iOuterWidth/2 + 1, 
										iBaseY, 
										iOuterWidth,
										iHeightHalf*2 + 1,
										ARC_START, ARC_END);
	
	
	m_parrDcElement[2] = new CSCEllipticArc(iBaseX - iWingRadius + 1, 
										iBaseY - iWingDiameter + 1, 
										iWingDiameter,
										iWingDiameter,
										WING_ARC_START1, WING_ARC_END1);
	
	m_parrDcElement[3] = new CSCEllipticArc(iBaseX - iWingRadius + 1, 
										iBaseY + iHeightHalf*2, 
										iWingDiameter,
										iWingDiameter,
										WING_ARC_START2, WING_ARC_END2);	

	m_parrDcElement[4] = new CSCHorizFoot(	0, 
										iBaseY, 
										iLineLength + 1);
	
	m_parrDcElement[5] = new CSCHorizFoot(	0, 
										iBaseY + iHeightHalf, 
										iLineLength + iInnerWidth/2 + 1);

	m_parrDcElement[6] = new CSCHorizFoot(	0, 
										iBaseY + iHeightHalf*2, 
										iBaseX + 1);	

	m_parrDcElement[7] = new CSCHorizFoot(iBaseX + iOuterWidth/2 + 1,
										iBaseY + iHeightHalf, 
										iLineLength);

	m_Width = ((CSCEllipticArc*)m_parrDcElement[1])->ArcWidth() + 2 * iLineLength;
	m_Height =	((CSCEllipticArc*)m_parrDcElement[0])->ArcHeight() + 
				((CSCEllipticArc*)m_parrDcElement[2])->ArcHeight() +
				((CSCEllipticArc*)m_parrDcElement[3])->ArcHeight();

	Pose(eStyle);
}

CSCOr3In::~CSCOr3In()
{
	ClearBlock();
}



wxCoord CSCOr3In::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetX();
	case 3:
		return ((CSCLine*)m_parrDcElement[7])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCOr3In::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetY();
	case 3:
		return ((CSCLine*)m_parrDcElement[7])->GetY2();
	default:
		assert(0);
		return -1;
	}
}
/*
void CSCOr3In::Draw()
{
	
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
	m_parrDcElement[6]->Draw();
	m_parrDcElement[7]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);
}
*/
//----------------------------------------
//	CENTRAL RESOURCES
//----------------------------------------

//===============================================================================
//              CSCResistor
//===============================================================================


CSCResistor::CSCResistor(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCResistor::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iHeightHalf = Unit( HEIGTH_HALF );
	wxCoord iHorizStep = Unit(HORIZ_STEP);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;


	wxPoint* pPoints = new wxPoint[RES_PNT_COUNT];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY + iHeightHalf;

	pPoints[1].x = pPoints[0].x + iHorizStep/2;
	pPoints[1].y = pPoints[0].y - iHeightHalf;
	
	pPoints[2].x = pPoints[1].x + iHorizStep;
	pPoints[2].y = pPoints[1].y + iHeightHalf*2 + 1;

	pPoints[3].x = pPoints[2].x + iHorizStep;
	pPoints[3].y = pPoints[2].y - iHeightHalf*2 - 1;

	pPoints[4].x = pPoints[3].x + iHorizStep;
	pPoints[4].y = pPoints[3].y + iHeightHalf*2 + 1;

	pPoints[5].x = pPoints[4].x + iHorizStep;
	pPoints[5].y = pPoints[4].y - iHeightHalf*2 - 1;

	pPoints[6].x = pPoints[5].x + iHorizStep;
	pPoints[6].y = pPoints[5].y + iHeightHalf*2 + 1;

	pPoints[7].x = pPoints[6].x + iHorizStep/2;
	pPoints[7].y = pPoints[0].y;//pPoints[6].y - iHeightHalf;

	
	m_parrDcElement[0] = new CSCLines( 8, pPoints, 0, 0);

	

	m_parrDcElement[1] = new CSCHorizFoot(	pPoints[0].x - iLineLength, 
										pPoints[0].y, 
										iLineLength + 1);
	
	m_parrDcElement[2] = new CSCHorizFoot(	pPoints[7].x, 
										pPoints[7].y, 
										iLineLength + 1);

	m_Width = pPoints[7].x + iLineLength + 1;
	m_Height =	pPoints[2].y + 1; 


	
	Pose(eStyle);
}

CSCResistor::~CSCResistor()
{
	ClearBlock();
}


wxCoord CSCResistor::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCResistor::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

/*
void CSCResistor::Draw()
{
	
	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	wxColor CurrClr(pen.GetColour());
	pen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(pen);

	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();

	pen.SetColour(CurrClr);
	CSCDcElement::GetDC()->SetPen(pen);
}
*/


CSCResistor0::CSCResistor0(int iResistorId, bool bState, const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCircuitId( iResistorId ),
	CSCBlkLabel(this)
{
	Create(label, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
	SetState(bState);
}

void CSCResistor0::Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iHeightHalf = Unit( HEIGTH_HALF );
	wxCoord iHorizStep = Unit(HORIZ_STEP);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;


	wxPoint* pPoints = new wxPoint[RES_PNT_COUNT];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY + iHeightHalf;

	pPoints[1].x = pPoints[0].x + iHorizStep/2;
	pPoints[1].y = pPoints[0].y - iHeightHalf;
	
	pPoints[2].x = pPoints[1].x + iHorizStep;
	pPoints[2].y = pPoints[1].y + iHeightHalf*2 + 1;

	pPoints[3].x = pPoints[2].x + iHorizStep;
	pPoints[3].y = pPoints[2].y - iHeightHalf*2 - 1;

	pPoints[4].x = pPoints[3].x + iHorizStep;
	pPoints[4].y = pPoints[3].y + iHeightHalf*2 + 1;

	pPoints[5].x = pPoints[4].x + iHorizStep;
	pPoints[5].y = pPoints[4].y - iHeightHalf*2 - 1;

	pPoints[6].x = pPoints[5].x + iHorizStep;
	pPoints[6].y = pPoints[5].y + iHeightHalf*2 + 1;

	pPoints[7].x = pPoints[6].x + iHorizStep/2;
	pPoints[7].y = pPoints[0].y;//pPoints[6].y - iHeightHalf;

	
	m_parrDcElement[0] = new CSCLines( 8, pPoints, 0, 0);

	

	m_parrDcElement[1] = new CSCHorizFoot(	pPoints[0].x - iLineLength, 
										pPoints[0].y, 
										iLineLength + 1);
	
	m_parrDcElement[2] = new CSCHorizFoot(	pPoints[7].x, 
										pPoints[7].y, 
										iLineLength + 1);

	m_Width = pPoints[7].x + iLineLength + 1;
	m_Height =	pPoints[2].y + 1; 
	
	Pose(eStyle);
	m_parrDcElement[3]=new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[3]);
	
	LayoutText(eLabelLayout);
}

CSCResistor0::~CSCResistor0()
{
	ClearBlock();
}

wxCoord CSCResistor0::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCResistor0::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCResistor0::Draw()
{
	wxPen CurrPen(CSCDcElement::GetDC()->GetPen()); 
	wxPen Pen(CurrPen);

	if(GetState() == true)
		Pen.SetColour(wxColor(0,191,0));
	
	CSCDcElement::GetDC()->SetPen(Pen);

	m_parrDcElement[0]->Draw();

	CSCDcElement::GetDC()->SetPen(CurrPen);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}


//===============================================================================
//              CSCResistor1 
//===============================================================================


CSCResistor1::CSCResistor1(int iResistorId, bool bState, const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCircuitId( iResistorId ),
	CSCBlkLabel(this)
{
	Create(label, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
	SetState(bState);
}

void CSCResistor1::Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iHeightHalf = Unit( HEIGTH_HALF );
	wxCoord iWidth = Unit(RECT_WIDTH);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;


	m_parrDcElement[0] = new CSCRectangle(	iBaseX, iBaseY,
											iWidth, iHeightHalf*2 + 1);

	

	m_parrDcElement[1] = new CSCHorizFoot(	0, iHeightHalf, 
										iLineLength);
	
	m_parrDcElement[2] = new CSCHorizFoot(	iBaseX + iWidth, iHeightHalf,
										iLineLength);

	m_Width = iBaseX + iWidth + iLineLength + 1;
	m_Height =	iHeightHalf*2 + 1; 
	
	Pose(eStyle);
	m_parrDcElement[3]=new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[3]);
	
	LayoutText(eLabelLayout);
}

CSCResistor1::~CSCResistor1()
{
	ClearBlock();
}

wxCoord CSCResistor1::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCResistor1::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCResistor1::Draw()
{
	wxPen CurrPen(CSCDcElement::GetDC()->GetPen()); 
	wxPen Pen(CurrPen);

	if(GetState() == true)
		Pen.SetColour(wxColor(0,191,0));
	
	CSCDcElement::GetDC()->SetPen(Pen);

	m_parrDcElement[0]->Draw();

	CSCDcElement::GetDC()->SetPen(CurrPen);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}
//===============================================================================
//              CSCGround
//===============================================================================

CSCGround::CSCGround(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCGround::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iHorizStep = Unit(HORIZ_STEP);
	wxCoord iBaseLine = Unit(BASE_HORIZ_LINE);

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = iLineLength;

	m_parrDcElement[0] = new CSCLine(	iBaseX, 
										iBaseY, 
										iBaseX + iBaseLine,
										iBaseY);

	m_parrDcElement[1] = new CSCLine(	iBaseX + iHorizStep, 
										iBaseY + Unit(2), 
										iBaseX + iBaseLine - iHorizStep,
										iBaseY + Unit(2));

	m_parrDcElement[2] = new CSCLine(	iBaseX + iHorizStep*2, 
										iBaseY + Unit(4), 
										iBaseX + iBaseLine - iHorizStep*2,
										iBaseY + Unit(4));

	m_parrDcElement[3] = new CSCLine(	iBaseX + iHorizStep*3, 
										iBaseY + Unit(6), 
										iBaseX + iBaseLine - iHorizStep*3,
										iBaseY + Unit(6));
	

	m_parrDcElement[4] = new CSCLine(	iBaseX + iBaseLine/2, 
										iBaseY, 
										iBaseX + iBaseLine/2,
										iBaseY - iLineLength);

	m_Width = iBaseX + iBaseLine + 1;
	m_Height =	iBaseY + Unit(6) + 1; 


	
	Pose(eStyle);
}

CSCGround::~CSCGround()
{
	ClearBlock();
}


wxCoord CSCGround::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCGround::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	default:
		assert(0);
		return -1;
	}
}


//===============================================================================
//              CSCBaseRelay
//===============================================================================
CSCBaseRelay::CSCBaseRelay(int RelayWidth, EBlockStyle eStyle):
m_iRelayWidth(RelayWidth)
{
	Create(eStyle);
}


void CSCBaseRelay::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iBaseLine = Unit(m_iRelayWidth);

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = Unit(3);

	m_parrDcElement[0] = new CSCLine(	iBaseX, 
										iBaseY, 
										iBaseX + iBaseLine + iLineLength,
										iBaseY);
//off
	m_parrDcElement[1] = new CSCLine(	iBaseX + iBaseLine + iLineLength, 
										iBaseY, 
										iBaseX + iBaseLine + iLineLength + Unit(3),
										0);
//on
	m_parrDcElement[2] = new CSCLine(	iBaseX + iBaseLine + iLineLength, 
										iBaseY - 1, 
										iBaseX + iBaseLine + iLineLength + Unit(5),
										iBaseY - 1);

	m_parrDcElement[3] = new CSCLine(	iBaseX + iBaseLine + iLineLength + Unit(5), 
										iBaseY,
										iBaseX + iBaseLine*2 + iLineLength*2 + Unit(5),
										iBaseY);



	m_Width = iBaseX + iBaseLine*2 + iLineLength*2 + Unit(5) + 1;
	m_Height =	iBaseY + 1; 


	
	Pose(eStyle);
}

CSCBaseRelay::~CSCBaseRelay()
{
	ClearBlock();
}



wxCoord CSCBaseRelay::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCBaseRelay::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCBaseRelay::Draw(EState state)
{
	m_parrDcElement[0]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	int CurrWidth = pen.GetWidth();
	pen.SetWidth(2);
	CSCDcElement::GetDC()->SetPen(pen);

	if(state == SWITCHED_OFF)
		m_parrDcElement[1]->Draw();
	else
		m_parrDcElement[2]->Draw();

	pen.SetWidth(CurrWidth);
	CSCDcElement::GetDC()->SetPen(pen);
	
	m_parrDcElement[3]->Draw();
}



//===============================================================================
//              CSCRelay
//===============================================================================

CSCRelay::CSCRelay(int RelayWidth, int iRlyIndx, EState eState, EBlockType eType, EBlockStyle eStyle):
	CSCBaseRelay(RelayWidth),
	CSCCircuitId( 0 ),
	CSCSwitchBase(eState),
	m_eType(eType),
	m_iRlyIndx(iRlyIndx)
{
}

CSCRelay::CSCRelay(int RelayWidth, int iRlyIndx, EState eState, wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockType eType, EBlockStyle eStyle):
	CSCBaseRelay(RelayWidth),
	CSCCircuitId( 0 ),
	CSCSwitchBase(eState),
	m_eType(eType),
	m_iRlyIndx(iRlyIndx)
{
	Place(x, y, eBaseLayout);
}

CSCRelay::~CSCRelay()
{
}

//===============================================================================
//              CSCParallelRelay
//===============================================================================


CSCParallelRelay::CSCParallelRelay(int iCircuitId, int iRelayWidth, int iRelayCount, EState eState, wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle, EBlockType eType) :
	CSCCircuitId(iCircuitId),
	CSCSwitchBase(eState),
	m_iRelayWidth(iRelayWidth),
	m_iRelayCnt(iRelayCount),
	m_eType(eType)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

void CSCParallelRelay::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	
	wxCoord iRectHeight = Unit(VERT_STEP)* (m_iRelayCnt+1);
	wxCoord iRectWidth = Unit(m_iRelayWidth*2 + 5) + 1;
	m_iVertStep = Unit( VERT_STEP );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
	wxCoord iJoinOffset = Unit(m_iRelayWidth);

	
	m_parrDcElement[0] = new CSCRectangle(	iBaseX, 
										iBaseY, 
										iRectWidth,
										iRectHeight);
	//off
	m_parrDcElement[1] = new CSCLine(	iBaseX + iJoinOffset + Unit(1), 
										iBaseY + Unit(7), 
										iBaseX + iJoinOffset + Unit(1),
										iBaseY + Unit(7) + m_iVertStep*(GetRelayCnt()-1));

	m_parrDcElement[2] = new CSCLine(	iBaseX + iJoinOffset + Unit(2), 
										iBaseY + Unit(6), 
										iBaseX + iJoinOffset + Unit(2),
										iBaseY + Unit(6) + m_iVertStep*(GetRelayCnt()-1));

	//on
	m_parrDcElement[3] = new CSCLine(	iBaseX + iJoinOffset + Unit(2), 
										iBaseY + Unit(8), 
										iBaseX + iJoinOffset + Unit(2),
										iBaseY + Unit(8) + m_iVertStep*(GetRelayCnt()-1) - 1);

	m_parrDcElement[4] = new CSCLine(	iBaseX + iJoinOffset + Unit(3), 
										iBaseY + Unit(8), 
										iBaseX + iJoinOffset + Unit(3),
										iBaseY + Unit(8) + m_iVertStep*(GetRelayCnt()-1) - 1);

	m_parrBlockElement = new CSCBaseRelay* [GetRelayCnt()];

	for(int i = 0; i < GetRelayCnt(); i++)
		m_parrBlockElement[i] = new CSCBaseRelay(m_iRelayWidth);

	m_Width = iBaseX + iRectWidth + iLineLength + 1;
	m_Height =	iBaseY + iRectHeight + 1; 

	
	Pose(eStyle);
}

CSCParallelRelay::~CSCParallelRelay()
{
	ClearBlock();
	for(int i=0; i < GetRelayCnt(); i++)
		delete m_parrBlockElement[i];
	
	delete [] m_parrBlockElement;
}


// 32_to_64_porting
wxCoord CSCParallelRelay::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return m_parrBlockElement[0]->ConnectX(0);
	case 1:
		return m_parrBlockElement[1]->ConnectX(0);
	case 2:
		return m_parrBlockElement[2]->ConnectX(0);
	case 3:
		return m_parrBlockElement[0]->ConnectX(1);
	case 4:
		return m_parrBlockElement[1]->ConnectX(1);
	case 5:
		return m_parrBlockElement[2]->ConnectX(1);


	default:
		assert(0);
		return -1;
	}
}

// 32_to_64_porting
wxCoord CSCParallelRelay::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return m_parrBlockElement[0]->ConnectY(0);
	case 1:
		return m_parrBlockElement[1]->ConnectY(0);
	case 2:
		return m_parrBlockElement[2]->ConnectY(0);
	case 3:
		return m_parrBlockElement[0]->ConnectY(1);
	case 4:
		return m_parrBlockElement[1]->ConnectY(1);
	case 5:
		return m_parrBlockElement[2]->ConnectY(1);

	default:
		assert(0);
		return -1;
	}
}

void CSCParallelRelay::Place(wxCoord xStart, wxCoord yStart, EBaseLayout eBaseLayout)
{
	for(int i = 0; i < GetRelayCnt(); i++)
		m_parrBlockElement[i]->Place(xStart, yStart+Unit(VERT_STEP*(i)) + Unit(5), eBaseLayout);

	CSCBlock::Place(xStart, yStart, eBaseLayout);
}

void CSCParallelRelay::Draw()
{
	
	for(int j = 0; j < GetRelayCnt(); j++)
	{
		m_parrBlockElement[j]->Draw(GetState());
	}

	m_parrDcElement[0]->Draw();
	
	if (GetState() == SWITCHED_OFF)
	{
		m_parrDcElement[1]->Draw();
		m_parrDcElement[2]->Draw();
	}
	else
	{
		m_parrDcElement[3]->Draw();
		m_parrDcElement[4]->Draw();
	}


}

//===============================================================================
//              CSCGroupRelay
//===============================================================================

CSCGroupRelay::CSCGroupRelay(int iRelayWidth, int iRelayCount, wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle, EBlockType eType):
m_iRelayWidth(iRelayWidth),
m_iRelayCnt(iRelayCount),
m_eType(eType)

{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCGroupRelay::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	
	wxCoord iRectHeight = Unit(VERT_STEP)* (m_iRelayCnt+1);
	wxCoord iRectWidth = Unit(m_iRelayWidth*2 + 5) + 1;
	m_iVertStep = Unit( VERT_STEP );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	
	m_parrDcElement[0] = new CSCRectangle(	iBaseX, 
										iBaseY, 
										iRectWidth,
										iRectHeight);
	
	m_parrBlockElement = new CSCRelay* [GetRelayCnt()];

	for(int i = 0; i < GetRelayCnt(); i++)
		m_parrBlockElement[i] = new CSCRelay(m_iRelayWidth, i, CSCSwitchState::SWITCHED_OFF, m_eType, eStyle );
		

	m_Width = iBaseX + iRectWidth + iLineLength + 1;
	m_Height =	iBaseY + iRectHeight + 1; 

	
	Pose(eStyle);
}

CSCGroupRelay::~CSCGroupRelay()
{
	ClearBlock();
	for(int i=0; i < GetRelayCnt(); i++)
		delete m_parrBlockElement[i];
	delete [] m_parrBlockElement;
}

// 32_to_64_porting
wxCoord CSCGroupRelay::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return m_parrBlockElement[0]->ConnectX(0);
	case 1:
		return m_parrBlockElement[1]->ConnectX(0);
	case 2:
		return m_parrBlockElement[2]->ConnectX(0);
	case 3:
		return m_parrBlockElement[3]->ConnectX(0);
	case 4:
		return m_parrBlockElement[4]->ConnectX(0);
	case 5:
		return m_parrBlockElement[5]->ConnectX(0);
	case 6:
		return m_parrBlockElement[6]->ConnectX(0);
	case 7:
		return m_parrBlockElement[7]->ConnectX(0);
	case 8:
		return m_parrBlockElement[0]->ConnectX(1);
	case 9:
		return m_parrBlockElement[1]->ConnectX(1);
	case 10:
		return m_parrBlockElement[2]->ConnectX(1);
	case 11:
		return m_parrBlockElement[3]->ConnectX(1);
	case 12:
		return m_parrBlockElement[4]->ConnectX(1);
	case 13:
		return m_parrBlockElement[5]->ConnectX(1);
	case 14:
		return m_parrBlockElement[6]->ConnectX(1);
	case 15:
		return m_parrBlockElement[7]->ConnectX(1);
	default:
		assert(0);
		return -1;
	}
}

// 32_to_64_porting
wxCoord CSCGroupRelay::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return m_parrBlockElement[0]->ConnectY(0);
	case 1:
		return m_parrBlockElement[1]->ConnectY(0);
	case 2:
		return m_parrBlockElement[2]->ConnectY(0);
	case 3:
		return m_parrBlockElement[3]->ConnectY(0);
	case 4:
		return m_parrBlockElement[4]->ConnectY(0);
	case 5:
		return m_parrBlockElement[5]->ConnectY(0);
	case 6:
		return m_parrBlockElement[6]->ConnectY(0);
	case 7:
		return m_parrBlockElement[7]->ConnectY(0);
	case 8:
		return m_parrBlockElement[0]->ConnectY(1);
	case 9:
		return m_parrBlockElement[1]->ConnectY(1);
	case 10:
		return m_parrBlockElement[2]->ConnectY(1);
	case 11:
		return m_parrBlockElement[3]->ConnectY(1);
	case 12:
		return m_parrBlockElement[4]->ConnectY(1);
	case 13:
		return m_parrBlockElement[5]->ConnectY(1);
	case 14:
		return m_parrBlockElement[6]->ConnectY(1);
	case 15:
		return m_parrBlockElement[7]->ConnectY(1);
	default:
		assert(0);
		return -1;
	}
}

void CSCGroupRelay::Place(wxCoord xStart, wxCoord yStart, EBaseLayout eBaseLayout)
{
	for(int i = 0; i < GetRelayCnt(); i++)
		m_parrBlockElement[i]->Place(xStart, yStart+Unit(VERT_STEP*(i) + Unit(3) - 1), eBaseLayout);

	CSCBlock::Place(xStart, yStart,eBaseLayout);
}

void CSCGroupRelay::Draw()
{
	
	for(int j = 0; j < GetRelayCnt(); j++)
	{
		m_parrBlockElement[j]->Draw(m_parrBlockElement[j]->GetState());
	}


	m_parrDcElement[0]->Draw();


}

CSCBlock* CSCGroupRelay::HitTest(const wxPoint& point)
{
	assert(GetRelayCnt());
	
	CSCBlock* pBlk = NULL;

	for(int i=0; i < GetRelayCnt(); i++)
	{
		if((pBlk = m_parrBlockElement[i]->HitTest(point)))
			break;
	}
	return pBlk;

}

//===============================================================================
//              CSCCentralDac 
//===============================================================================

CSCCentralDac::CSCCentralDac(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle) :
	CSCCircuitId( iDacId ),
	CSCBlkValue(this)
{
	Create(label, value, eLabelLayout, eStyle);
}

CSCCentralDac::CSCCentralDac(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCircuitId( iDacId ),
	CSCBlkValue(this)
{
	Create(label, value, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}


void CSCCentralDac::Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgHeigthHalf = Unit( PLG_HEIGTH_HALF );

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgHeigthHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgHeigthHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgHeigthHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	//out
	m_parrDcElement[1] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;


	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(label, &textWidth, &textHeight );


	wxCoord	xText, yText;
	xText= iBaseX + (iPlgHeigthHalf - textWidth) / 2 + Unit(2);
	yText= iBaseY + (iPlgHeigthHalf*2 - textHeight) / 2;


	m_parrDcElement[2] =  new CSCText(	label,
										xText,
										yText);
	
	m_parrDcElement[3] = new CSCText(value);
	SetLabelText((CSCText*)m_parrDcElement[3]);

	Pose(eStyle);
	
	LayoutText(eLabelLayout);
}

CSCCentralDac::~CSCCentralDac()
{
	ClearBlock();
}

wxCoord CSCCentralDac::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCCentralDac::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCCentralDac::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}

void CSCCentralDac::SetValue(unsigned int uiValue, const char* pchValue)
{
   m_uiValue = uiValue;
   SetBlockDataStr(pchValue);
}

//===============================================================================
//              CSCCentralADC 
//===============================================================================

CSCCentralADC::CSCCentralADC(int iAdcId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCircuitId( iAdcId ),
	CSCBlkValue(this)
{
	Create(label, value, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}



void CSCCentralADC::Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iRectHeight = Unit(RECT_HEIGHT);
	wxCoord iRectWidth =  Unit(RECT_WIDTH);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											iRectWidth,
											iRectHeight);	
	//out
	m_parrDcElement[1] = new CSCLine(	0, 
										iBaseY + iRectHeight/2 , 
										iBaseX,
										iBaseY + iRectHeight/2);

	
	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(label, &textWidth, &textHeight );


	wxCoord	xText, yText;
	xText= iBaseX + (iRectWidth - textWidth) / 2;
	yText= iBaseY + (iRectHeight - textHeight) / 2;


	m_parrDcElement[2] = new CSCText(	label,
										xText,
										yText);

	m_parrDcElement[3] = new CSCText(value);
	SetLabelText((CSCText*)m_parrDcElement[3]);

	m_Width = iRectWidth + iLineLength ;
	m_Height = iRectHeight;

	Pose(eStyle);
	
	LayoutText(eLabelLayout);
}

CSCCentralADC::~CSCCentralADC()
{
	ClearBlock();
}

wxCoord CSCCentralADC::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCCentralADC::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	default:
		assert(0);
		return -1;
	}
}

void CSCCentralADC::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}

void CSCCentralADC::SetValue(unsigned int uiValue, const char* pchValue)
{
   m_uiValue = uiValue;
   SetBlockDataStr(pchValue);
}

//-----------------------------------
//		CSCTextBlock
//-----------------------------------
CSCTextBlock::CSCTextBlock(const char* label, wxCoord x, wxCoord y, ETextLayout eTxtLayout, EBlockStyle eStyle) :
 CSCBlock(x, y)
{
	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(label, &textWidth, &textHeight );

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	switch(eTxtLayout)
	{
		case TXT_TOP_LEFT:
			x -= textWidth;
			y -= textHeight;
			break;
		case TXT_TOP_RIGHT:
			y -= textHeight;
			break;
		case TXT_BOTTOM_LEFT:
			x -= textWidth;
			break;
		case TXT_BOTTOM_RIGHT:
			break;
		case TXT_CENTER:
			x -= textWidth/2;
			y -= textHeight/2;
			break;
		case TXT_TOP_CENTER:
			x -= textWidth/2;
			y -= textHeight;
			break;
		case TXT_BOTTOM_CENTER:
			x -= textWidth/2;
			break;
		case TXT_LEFT_CENTER:
			x -= textWidth;
			y -= textHeight/2;
			break;
		case TXT_RIGHT_CNETER:
			y -= textHeight/2;
			break;
	};
	
	m_parrDcElement[0] = new CSCText(label) ;	

	m_Width = textWidth;
	m_Height= textHeight;

	Pose(eStyle);

	Place(x, y);
}
CSCTextBlock::~CSCTextBlock()
{
	ClearBlock();
}

void CSCTextBlock::ChangeLabel(const char* label, ETextLayout eTxtLayout)
{
	((CSCText*)m_parrDcElement[0])->SetText(label);
	
	wxCoord	newTextWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(label, &newTextWidth, &textHeight );
	
	wxCoord deltaW = m_Width - newTextWidth;
	m_Width = newTextWidth;
	
	switch(eTxtLayout)
	{
		case TXT_TOP_LEFT:
		case TXT_BOTTOM_LEFT:
		case TXT_LEFT_CENTER:
			m_xBlk += deltaW;
			((CSCDcElement*)m_parrDcElement[0])->AddToX(deltaW);
			break;
		case TXT_CENTER:
		case TXT_TOP_CENTER:
		case TXT_BOTTOM_CENTER:
			m_xBlk += deltaW/2;
			((CSCDcElement*)m_parrDcElement[0])->AddToX(deltaW/2);
			break;
		default:
			break;
	};
}

void CSCTextBlock::SetString(const char* label)
{
   ((CSCText*)m_parrDcElement[0])->SetText(label);
}
const char* CSCTextBlock::GetString()
{
   return ((CSCText*)m_parrDcElement[0])->GetText().c_str();
}

//===============================================================================
//              CSCMux 
//===============================================================================
wxPen CSCMux::sm_Pen;

CSCMux::CSCMux(EState eState, EBlockStyle eStyle, bool ConnectLeft):
	CSCSwitchBase(eState),
	m_bConnectLeft(ConnectLeft)

{
	Create(eStyle);
}

CSCMux::CSCMux(EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle, bool ConnectLeft):
	CSCSwitchBase(eState),
	m_bConnectLeft(ConnectLeft)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCMux::~CSCMux()
{
	ClearBlock();
}

void CSCMux::InitPen()
{
	if(!sm_Pen.Ok())
	{
		sm_Pen = *sm_pBlkPen;
		sm_Pen.SetCap(wxCAP_ROUND);
	}
}

void CSCMux::Create(EBlockStyle eStyle)
{
	InitPen();

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf * 2 + 1;
	
	pPoints[2].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2 + 1 + iPlgBaseHalf * 2;
	
	pPoints[3].x = iBaseX;
	pPoints[3].y = iBaseY + iPlgBaseHalf * 2 + 1 + iPlgBaseHalf * 2 + iPlgBaseHalf * 2 + 1;

	pPoints[4].x = iBaseX;
	pPoints[4].y = iBaseY + iPlgBaseHalf * 2 + 1 + iPlgBaseHalf * 2 +  1;

	pPoints[5].x = iBaseX + iPlgBaseHalf + 1;
	pPoints[5].y = iBaseY + iPlgBaseHalf * 3 + 1;

	pPoints[6].x = iBaseX;
	pPoints[6].y = iBaseY + iPlgBaseHalf * 2;

	
	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	

	m_parrDcElement[1] = new CSCLine(	0, 
										iPlgBaseHalf+1, 
										iBaseX - 1,
										iPlgBaseHalf+1);	

	m_parrDcElement[2] = new CSCLine(	0, 
										pPoints[3].y - iPlgBaseHalf - 1, 
										iBaseX - 1,
										pPoints[3].y - iPlgBaseHalf - 1);

	m_parrDcElement[3] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y + iPlgBaseHalf, 
										pPoints[1].x + iLineLength,
										pPoints[1].y + iPlgBaseHalf);

	m_parrDcElement[4] = new CSCLine(	pPoints[0].x + 1, 
										pPoints[0].y + iPlgBaseHalf + 1, 
										pPoints[1].x - 1 ,
										pPoints[1].y + iPlgBaseHalf - 1);

	m_parrDcElement[5] = new CSCLine(	pPoints[3].x + 1, 
										pPoints[3].y - iPlgBaseHalf - 1, 
										pPoints[1].x - 1,
										pPoints[1].y + iPlgBaseHalf + 1);

	m_parrDcElement[6] = new CSCLine(	pPoints[0].x + iPlgBaseHalf, 
										pPoints[0].y + iPlgBaseHalf, 
										pPoints[0].x + iPlgBaseHalf,
										pPoints[0].y + iPlgBaseHalf - iLineLength);

	m_parrDcElement[7] = new CSCLine(	pPoints[3].x + iPlgBaseHalf, 
										pPoints[3].y - iPlgBaseHalf, 
										pPoints[3].x + iPlgBaseHalf,
										pPoints[3].y - iPlgBaseHalf + iLineLength);

	
	m_parrDcElement[8] = new CSCFootChar( "0", CSCFootChar::FOOT_LEFT);

	m_parrDcElement[9] = new CSCFootChar( "1", CSCFootChar::FOOT_LEFT);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[3].y + 1;

	Pose(eStyle);

   ((CSCFootChar*)m_parrDcElement[8])->Layout(  ((CSCLine*)m_parrDcElement[1])->GetX2(), 
                                                ((CSCLine*)m_parrDcElement[1])->GetY2());
   
   ((CSCFootChar*)m_parrDcElement[9])->Layout(  ((CSCLine*)m_parrDcElement[2])->GetX2(), 
                                                ((CSCLine*)m_parrDcElement[2])->GetY2());
}

wxCoord CSCMux::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	case 3:
		return ((CSCLine*)m_parrDcElement[(m_bConnectLeft)?6:7])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCMux::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	case 3:
		return ((CSCLine*)m_parrDcElement[(m_bConnectLeft)?6:7])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCMux::Draw()
{
	assert(sm_Pen.Ok());

	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());
	


	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();

	sm_Pen.SetStyle(wxLONG_DASH);
	pDc->SetPen(sm_Pen);

	if(GetState() != SWITCHED_UNKNOWN)
	{
		if(GetState() == SWITCHED_OFF)
			m_parrDcElement[4]->Draw();
		else
			m_parrDcElement[5]->Draw();

		m_parrDcElement[8]->Draw();
		m_parrDcElement[9]->Draw();
	}
	
	pDc->SetPen(crPen);

	if (m_bConnectLeft)
		m_parrDcElement[6]->Draw();
	else
		m_parrDcElement[7]->Draw();
}

//===============================================================================
//              CSCMuxClr 
//===============================================================================
wxBrush CSCMuxClr::sm_Brush;

CSCMuxClr::CSCMuxClr(EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle, bool ConnectLeft) :
	CSCMux(eState, x, y, eBaseLayout, eStyle, ConnectLeft)
{
	InitBrush();
}

void CSCMuxClr::InitBrush()
{
	if( !sm_Brush.Ok())
	{
		sm_Brush =*sm_pBlkBrush;
		sm_Brush.SetColour(wxColour(0, 116, 22));
		sm_Brush.SetStyle(wxSOLID);
	}
}

void CSCMuxClr::Draw()
{
	assert(sm_Brush.Ok());

	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());
	wxBrush crBrush(pDc->GetBrush());
	
	pDc->SetBrush(sm_Brush);
	m_parrDcElement[0]->Draw();
	pDc->SetBrush(crBrush);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();

	wxPen Pen(sm_Pen);
	Pen.SetStyle(wxLONG_DASH);
	Pen.SetColour(wxColour(*wxWHITE));
	pDc->SetPen(Pen);
	
	if(GetState() != SWITCHED_UNKNOWN)
		if(GetState() == SWITCHED_OFF)
			m_parrDcElement[4]->Draw();
		else
			m_parrDcElement[5]->Draw();

	pDc->SetPen(crPen);

	if (m_bConnectLeft)
		m_parrDcElement[6]->Draw();
	else
		m_parrDcElement[7]->Draw();

	m_parrDcElement[8]->Draw();
	m_parrDcElement[9]->Draw();
}

//===============================================================================
//              CSCCpuReg 
//===============================================================================
wxPen CSCCpuReg::sm_Pen;


CSCCpuReg::CSCCpuReg(int iSwitchId, const char* strLabel, bool bState, ELabelLayout eLabelLayout, EBlockType eBlkType, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCHitBlock(),
	CSCBlkLabel(this),
	CSCCircuitId( iSwitchId ),
	CSCRegisterBase(bState),
	m_pPen(wxColour(*wxBLUE), PEN_WIDTH, wxSOLID),
	m_pBrush(wxColour(*wxBLUE), wxSOLID),
	m_BlockType(eBlkType)

{
	Create(strLabel, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

void CSCCpuReg::InitPen()
{
	if(!sm_Pen.Ok())
	{
		sm_Pen = *sm_pBlkPen;
		sm_Pen.SetCap(wxCAP_ROUND);
	}
}
	
void CSCCpuReg::Create(const char* strLabel, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	InitPen();

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgHeigthHalf = Unit( PLG_BASE_HALF );

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = 0;

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iPlgHeigthHalf * 2;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iPlgHeigthHalf * 2;
	pPoints[2].y = iPlgHeigthHalf * 2;

	pPoints[3].x = iBaseX ;
	pPoints[3].y = iPlgHeigthHalf * 2;



	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	//out
	m_parrDcElement[1] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y + iPlgHeigthHalf , 
										pPoints[1].x + iLineLength,
										pPoints[1].y + iPlgHeigthHalf);

	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;

	m_parrDcElement[2] = new CSCText(strLabel);
	SetLabelText((CSCText*)m_parrDcElement[2]);

	Pose(eStyle);
	
	if(!GetTextStr().IsEmpty())
		LayoutText(eLabelLayout);

}

CSCCpuReg::~CSCCpuReg()
{
	ClearBlock();
}

wxCoord CSCCpuReg::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCCpuReg::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCCpuReg::Draw()
{
	wxPen CurrPen(CSCDcElement::GetDC()->GetPen()); 
	wxBrush CurrBrush(CSCDcElement::GetDC()->GetBrush());
	
	if (BlockType() == BLK_CPU_REG_EN)
	{
		if(GetState() == TRUE)
		{
			m_pPen.SetColour(0x0F,0x73,0x24);
			m_pBrush.SetColour(0x0F,0x73,0x24);
		}
		else
			if(GetState() == FALSE)
			{
				m_pPen.SetColour(*wxRED);
				m_pBrush.SetColour(*wxRED);
			}
	}
	
	CSCDcElement::GetDC()->SetPen(m_pPen);
	CSCDcElement::GetDC()->SetBrush(m_pBrush);

	m_parrDcElement[0]->Draw();

	CSCDcElement::GetDC()->SetPen(CurrPen);
	CSCDcElement::GetDC()->SetBrush(CurrBrush);

	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
}

CSCBlock* CSCCpuReg::HitTest(const wxPoint& point)
{
	if(GetTextStr().IsEmpty())
		return NULL;

	return	CSCHitBlock::HitTest( point );
}

//===============================================================================
//              CSCPpmuComp 
//===============================================================================


CSCPpmuComp::CSCPpmuComp(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCPpmuComp::~CSCPpmuComp()
{
	ClearBlock();
}

void CSCPpmuComp::Create(EBlockStyle eStyle)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );
	wxCoord iConnectOff = Unit(CONNECT_OFF);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);	
	



	wxCoord iWing = Unit(WING);
	wxCoord xSignOff = Unit( SIGN_OFF_X );
	wxCoord ySignOff = Unit( SIGN_OFF_Y );

	wxCoord hPlusX0 = iBaseX + xSignOff;
	wxCoord hPlusY0 = iBaseY + ySignOff;


	// (+)
	m_parrDcElement[1] = new CSCLine(	hPlusX0, 
										hPlusY0, 
										hPlusX0 + iWing * 2,
										hPlusY0);

	m_parrDcElement[2] = new CSCLine(	hPlusX0 + iWing, 
										hPlusY0 - iWing, 
										hPlusX0 + iWing,
										hPlusY0 + iWing );

	//(-)
	m_parrDcElement[3] = new CSCLine(	pPoints[2].x + xSignOff, 
										pPoints[2].y - ySignOff, 
										pPoints[2].x + xSignOff + iWing * 2,
										pPoints[2].y - ySignOff);


	//In0
	m_parrDcElement[4] = new CSCLine(	0, 
										iConnectOff, 
										iBaseX - 1,
										iConnectOff);	

	//In1
	m_parrDcElement[5] = new CSCLine(	0, 
										pPoints[2].y - iConnectOff, 
										iBaseX - 1,
										pPoints[2].y - iConnectOff);
	
	//out2
	m_parrDcElement[6] = new CSCLine(	pPoints[1].x + 1, 
										pPoints[1].y , 
										pPoints[1].x + iLineLength,
										pPoints[1].y);

	//out3
	m_parrDcElement[7] = new CSCLine(	pPoints[0].x + iPlgBaseHalf, 
										pPoints[0].y + Unit(3) , 
										pPoints[0].x + iPlgBaseHalf,
										pPoints[0].y + Unit(3) - iLineLength);


	m_Width = pPoints[1].x + iLineLength + 1;
	m_Height = pPoints[2].y + 1;

////
	Pose(eStyle);
}

wxCoord CSCPpmuComp::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetX2();
	case 3:
		return ((CSCLine*)m_parrDcElement[7])->GetX2();	
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCPpmuComp::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[5])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[6])->GetY2();
	case 3:
		return ((CSCLine*)m_parrDcElement[7])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCCpuBusBlue 
//===============================================================================

CSCCpuBusBlue::CSCCpuBusBlue(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle) :
	CSCCircuitId( iDacId ),
	CSCBlkLabelValue(this),
	m_pPen(wxColour(*wxBLUE), PEN_WIDTH, wxSOLID),
	m_pBrush(wxColour(*wxBLUE), wxSOLID)
{
	Create(label, value, eLabelLayout, eStyle);
}

CSCCpuBusBlue::CSCCpuBusBlue(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCircuitId( iDacId ),
	CSCBlkLabelValue(this),
	m_pPen(wxColour(*wxBLUE), PEN_WIDTH, wxSOLID),
	m_pBrush(wxColour(*wxBLUE), wxSOLID)
{
	Create(label, value, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

CSCCpuBusBlue::CSCCpuBusBlue (int iDacId, const char* label, ELabelLayout eLabelLayout, const char* value, EValueLayout eValueLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCircuitId( iDacId ),
	CSCBlkLabelValue(this),
	m_pPen(wxColour(*wxBLUE), PEN_WIDTH, wxSOLID),
	m_pBrush(wxColour(*wxBLUE), wxSOLID)
{
	Create(label, value, eLabelLayout, eStyle, eValueLayout);
	Place(x, y, eBaseLayout);
}

void CSCCpuBusBlue::Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle, EValueLayout eValueLayout)
{
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgHeigthHalf = Unit( PLG_HEIGTH_HALF );

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iPlgHeigthHalf * 2;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iPlgHeigthHalf * 2;
	pPoints[2].y = iPlgHeigthHalf * 2;

	pPoints[3].x = iBaseX ;
	pPoints[3].y = iPlgHeigthHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);

	

	//out
	m_parrDcElement[1] = new CSCLine(	pPoints[1].x, 
										pPoints[1].y + iPlgHeigthHalf, 
										pPoints[1].x + iLineLength + 1,
										pPoints[1].y + iPlgHeigthHalf);


	m_Width = pPoints[1].x + iLineLength*2 + 1;
	m_Height = pPoints[2].y + 1;// + iLineLength + 1;


	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(label, &textWidth, &textHeight );

	m_parrDcElement[2] = new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[2]);
	m_parrDcElement[3] = new CSCText(value);
	SetValueText((CSCText*)m_parrDcElement[3]);

	Pose(eStyle);
	
	LayoutLabelValue(eLabelLayout, eValueLayout);
}

CSCCpuBusBlue::~CSCCpuBusBlue()
{
	ClearBlock();
}

wxCoord CSCCpuBusBlue::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCCpuBusBlue::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCCpuBusBlue::Draw()
{
	wxPen CurrPen(CSCDcElement::GetDC()->GetPen()); 
	wxBrush CurrBrush(CSCDcElement::GetDC()->GetBrush()); 

	CSCDcElement::GetDC()->SetPen(m_pPen);
	CSCDcElement::GetDC()->SetBrush(m_pBrush);
	
	m_parrDcElement[0]->Draw();
	
	m_pPen.SetWidth(3);
	CSCDcElement::GetDC()->SetPen(m_pPen);
	m_parrDcElement[1]->Draw();
	m_pPen.SetWidth(1);

	CSCDcElement::GetDC()->SetBrush(CurrBrush);
	CSCDcElement::GetDC()->SetPen(CurrPen);
	
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}

void CSCCpuBusBlue::SetIntValue(unsigned int uiValue, const char* pchValue, wxDC *pDc)
{
   m_uiValue = uiValue;
   SetBlockDataStr(pchValue, pDc);
}

//===============================================================================
//              CSCCpuBusRed
//===============================================================================

CSCCpuBusRed::CSCCpuBusRed(int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCCpuBusBlue(iDacId, label, value, eLabelLayout, x, y, eBaseLayout, eStyle)	
{
	m_pBrush.SetColour(wxColour(*wxRED));
}

void CSCCpuBusRed::Draw()
{
	wxPen CurrPen(CSCDcElement::GetDC()->GetPen()); 
	wxBrush CurrBrush(CSCDcElement::GetDC()->GetBrush()); 

	CSCDcElement::GetDC()->SetPen(m_pPen);
	CSCDcElement::GetDC()->SetBrush(m_pBrush);
	
	m_pPen.SetWidth(3);
	CSCDcElement::GetDC()->SetPen(m_pPen);
	m_parrDcElement[1]->Draw();
	m_pPen.SetWidth(1);


	m_pPen.SetColour(*wxRED);
	CSCDcElement::GetDC()->SetPen(m_pPen);	
	m_parrDcElement[0]->Draw();
	m_pPen.SetColour(*wxBLUE);

	CSCDcElement::GetDC()->SetBrush(CurrBrush);
	CSCDcElement::GetDC()->SetPen(CurrPen);
	
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();
}

//===============================================================================
//              CSCExternalSignal
//===============================================================================


CSCExternalSignal::CSCExternalSignal( const char* label, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle ) :
   CSCBlock(x, y)
{
	Create(label, eStyle);
	Place(x, y, eBaseLayout);
}


void CSCExternalSignal::Create(const char* label, EBlockStyle eStyle)
{
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iHalf = Unit(CONNECTION_STEP - 4) / 2;

   wxCoord	iBaseX = 0;
	wxCoord	iBaseY = iHalf;
	wxCoord iLineLength = Unit(getFootLength());

	m_parrDcElement[0] = new CSCLine(	iBaseX+1, iBaseY, iBaseX + iLineLength + 1, iBaseY);
	m_parrDcElement[1] = new CSCLine(	iBaseX, 0, iBaseX, iHalf*2);

	m_Width = iBaseX + iLineLength + 1;
	m_Height = iHalf * 2 + 1;

   m_parrDcElement[2]=new CSCFootChar(label, CSCFootChar::FOOT_RIGHT);
	
	Pose(eStyle);
	
	((CSCFootChar*)m_parrDcElement[2])->Layout(((CSCLine*)m_parrDcElement[0])->GetX(), 
                                              ((CSCLine*)m_parrDcElement[0])->GetY());
}

CSCExternalSignal::~CSCExternalSignal()
{
	ClearBlock();
}
wxCoord CSCExternalSignal::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCExternalSignal::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetY2();
	default:
		assert(0);
		return -1;
	}
}
void CSCExternalSignal::Draw()
{
  	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());
   
   wxPen pen(crPen);
   pen.SetColour(*wxRED);
	pDc->SetPen(pen);

	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();

	pDc->SetPen(crPen);

	m_parrDcElement[2]->Draw();
}

//-------------------------------------------------------------------------------
//              CSCVenusSwitch
//-------------------------------------------------------------------------------
wxPen CSCVenusSwitch::sm_Pen;


CSCVenusSwitch::CSCVenusSwitch(int iSwitchId, const char* strLabel, char* strValue, CSCSwitchState::EState eState, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCHitBlock(),
	CSCBlkLabelValue(this),
	CSCCircuitId( iSwitchId ),
	m_iState(eState)
{
	Create(strLabel, strValue, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}


CSCVenusSwitch::~CSCVenusSwitch()
{
	ClearBlock();
}

void CSCVenusSwitch::InitPen()
{
	if(!sm_Pen.Ok())
	{
		sm_Pen = *sm_pBlkPen;
		sm_Pen.SetCap(wxCAP_ROUND);
	}
}
	
void CSCVenusSwitch::Create(const char* strLabel, char* strValue, ELabelLayout eLabelLayout, EBlockStyle eStyle, EValueLayout eValueLayout)
{
	InitPen();

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = Unit(6);

	wxCoord xSwitchOff = Unit(6);	
	
	// SWITCHED_OFF
	wxPoint* pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + Unit(2);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = pPoints[1].x + xSwitchOff;
	pPoints[2].y = 0;
		
	m_parrDcElement[0] = new CSCLines(3, pPoints);	

	// SWITCHED_ON
	pPoints = new wxPoint[3];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + Unit(2);
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iBaseX + Unit(2) + iLineLength + 2 * iPlgBaseHalf + 1;
	pPoints[2].y = iBaseY - iPlgBaseHalf - 1;
		
	m_parrDcElement[1] = new CSCLines(3, pPoints);	

	//
	wxCoord iTrX = iBaseX + Unit(2) + iLineLength + 1;

	pPoints = new wxPoint[4];

	pPoints[0].x = iTrX + 2 * iPlgBaseHalf + 1 + Unit(2) - 1;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iTrX;
	pPoints[1].y = iBaseY;
	
	pPoints[2].x = iTrX + iPlgBaseHalf;
	pPoints[2].y = iBaseY - iPlgBaseHalf;

	pPoints[3].x = iTrX + 2 * iPlgBaseHalf;
	pPoints[3].y = iBaseY;

	m_parrDcElement[2] = new CSCLines( 4, 
										 pPoints);	

	//In0
	m_parrDcElement[3] = new CSCLine(	0, 
										iBaseY, 
										iBaseX,
										iBaseY);

	//Out1
	m_parrDcElement[4] = new CSCLine(	pPoints[0].x, 
										iBaseY, 
										pPoints[0].x + iLineLength,
										iBaseY);


	m_Width = pPoints[0].x + iLineLength + 1;
	m_Height = iBaseY + 1;
	
	m_parrDcElement[5] = new CSCText(strLabel);
	SetLabelText((CSCText*)m_parrDcElement[5]);
	m_parrDcElement[6] = new CSCText(strValue);
	SetValueText((CSCText*)m_parrDcElement[6]);

	Pose(eStyle);
	
	LayoutLabelValue(eLabelLayout, eValueLayout);
}

void CSCVenusSwitch::Draw()
{
	assert(sm_Pen.Ok());
	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());
	
	pDc->SetPen(sm_Pen);
	
	if(m_iState & 1)
		m_parrDcElement[1]->Draw();
	else
		m_parrDcElement[0]->Draw();
	
	m_parrDcElement[2]->Draw();
	
	pDc->SetPen(crPen);
	
	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
	
	wxFont CurrentFont = pDc->GetFont();
	wxFont font = CurrentFont;
	font.SetPointSize( int( CurrentFont.GetPointSize() * 1.5 ) );
	pDc->SetFont(font);
	m_parrDcElement[6]->Draw();
	pDc->SetFont(CurrentFont);
}

void CSCVenusSwitch::SetState(int iState) 
{ 
   m_iState = iState;
   ((CSCText*)m_parrDcElement[6])->SetText(m_iState & 2 ? "?" : "");
}

wxCoord CSCVenusSwitch::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCVenusSwitch::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	default:
		assert(0);
		return -1;
	}
}
CSCBlock* CSCVenusSwitch::HitTest(const wxPoint& point)
{
#ifdef INTERACTIVE_SV_SWITCH

	if(m_iState & 2)
		return NULL;

	return	CSCHitBlock::HitTest( point );
#else
   return NULL;
#endif
}


//===============================================================================
//              CSCClampsModule 
//===============================================================================

	CSCClampsModule::CSCClampsModule(const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle) :
	CSCBlkLabel(this)
{
	Create(label, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

CSCClampsModule::~CSCClampsModule()
{
	ClearBlock();
}

void CSCClampsModule::Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord irectWidth = Unit(RECT_WIDTH);
	wxCoord irectHeight = Unit(RECT_HEIGHT);
	wxCoord iConnectStep = Unit(CONNECTION_STEP*2);
	wxCoord iConnOff = Unit(CONNECT_OFF);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											irectWidth,
											irectHeight + 1 );

	m_parrDcElement[1] = new CSCLine(	0, 
										iBaseY + iConnOff, 
										iBaseX,
										iBaseY + iConnOff);

	m_parrDcElement[2] = new CSCLine(	0, 
										iBaseY + iConnOff + iConnectStep, 
										iBaseX,
										iBaseY + iConnOff + iConnectStep);

	m_parrDcElement[3] = new CSCLine(	0, 
										iBaseY + iConnOff + iConnectStep*2, 
										iBaseX,
										iBaseY + iConnOff + iConnectStep*2);

	m_parrDcElement[4] = new CSCLine(	iBaseX + irectWidth, 
										iBaseY + iConnOff + iConnectStep,
										iBaseX + irectWidth + iLineLength - 1,
										iBaseY + iConnOff + iConnectStep);	

	m_Width = irectWidth + iLineLength*2 + 1;
	m_Height = irectHeight + 1;

	m_parrDcElement[5] = new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[5]);

	Pose(eStyle);
	
	if(!GetTextStr().IsEmpty())
		LayoutText(eLabelLayout);
}

wxCoord CSCClampsModule::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetX();
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCClampsModule::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetY();
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	default:
		assert(0);
		return -1;
	}
}


//===============================================================================
//              CSCISense 
//===============================================================================

//IMPLEMENT_CLASS_COUNT(CSCISense)


CSCISense::CSCISense(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	
	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCISense::~CSCISense()
{
//	DEC_CLASS_COUNT(CSCISense)

	ClearBlock();
}

void CSCISense::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iRectHeight = Unit(CONNECT_OFF*2 + 1);
	wxCoord iRectWidth = iRectHeight * 3;

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = iLineLength;//0;
		


	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											iRectWidth,
											iRectHeight);
	
	m_parrDcElement[1] = new CSCLine(	iBaseX, 
										iBaseY + iRectHeight/2, 
										iBaseX - iLineLength,
										iBaseY + iRectHeight/2);	
	
	m_parrDcElement[2] = new CSCLine(	iBaseX + iRectWidth, 
										iBaseY + iRectHeight/2, 
										iBaseX + iRectWidth + iLineLength,
										iBaseY  + iRectHeight/2);

	m_parrDcElement[3] = new CSCLine(	iBaseX + iRectWidth/2, 
										iBaseY + iRectHeight, 
										iBaseX + iRectWidth/2,
										iBaseY + iRectHeight + iLineLength);

	m_parrDcElement[4] = new CSCLine(	iBaseX + iRectWidth/2, 
										iBaseY - 1, 
										iBaseX + iRectWidth/2,
										iBaseY - iLineLength + 1);

	m_Width = iRectWidth + iLineLength ;
	m_Height = iRectHeight;

	Pose(eStyle);

}

void CSCISense::Draw()
{
	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();
	m_parrDcElement[2]->Draw();
	m_parrDcElement[3]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	pen.SetWidth(3);
	CSCDcElement::GetDC()->SetPen(pen);
	m_parrDcElement[4]->Draw();
	pen.SetWidth(PEN_WIDTH);
	CSCDcElement::GetDC()->SetPen(pen);
}

wxCoord CSCISense::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetX2();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
		break;
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
		break;
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCISense::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[1])->GetY2();
	case 1:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
	case 2:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
		break;
	case 3:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
		break;
	default:
		assert(0);
		return -1;
	}
}


CSCPpmuSwitch::CSCPpmuSwitch( CSCSwitchState::EState eState, wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	SetState(eState);
}

void CSCPpmuSwitch::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iBaseLine = Unit(5);

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = Unit(3);

	m_parrDcElement[0] = new CSCLine(	iBaseX, 
										iBaseY, 
										iBaseX + iBaseLine + iLineLength,
										iBaseY);
//off
	m_parrDcElement[1] = new CSCLine(	iBaseX + iBaseLine + iLineLength, 
										iBaseY, 
										iBaseX + iBaseLine + iLineLength + Unit(7),
										Unit(1));
//on
	m_parrDcElement[2] = new CSCLine(	iBaseX + iBaseLine + iLineLength, 
										iBaseY - 1, 
										iBaseX + iBaseLine + iLineLength + Unit(8),
										iBaseY - 1);

	m_parrDcElement[3] = new CSCLine(	iBaseX + iBaseLine + iLineLength + Unit(8), 
										iBaseY,
										iBaseX + iBaseLine*2 + iLineLength*2 + Unit(8),
										iBaseY);


	wxCoord iRectWidth = Unit(12);
	wxCoord iRectHeight = Unit(7);

	m_parrDcElement[4] = new CSCRectangle(	iBaseX + Unit(8),
											iBaseY - Unit(3), 
											iRectWidth, 
											iRectHeight);
	
	m_parrDcElement[5] = new CSCLine(	iBaseX + iBaseLine + iLineLength + Unit(8)/2, 
										iBaseY - Unit(3),
										iBaseX + iBaseLine + iLineLength + Unit(8)/2,
										iBaseY - Unit(3) - iLineLength);

	const wxString title = "?";
	m_parrDcElement[6] = new CSCText(title);

	m_Width = iBaseX + iBaseLine*2 + iLineLength*2 + Unit(8) + 1;
	m_Height =	iRectHeight + 1; 
	
	Pose(eStyle);

	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(title, &textWidth, &textHeight );
	wxCoord	xText, yText;
	xText = m_parrDcElement[4]->GetX() + ( ((CSCRectangle*)m_parrDcElement[4])->GetWidth() - textWidth ) / 2;
	yText = m_parrDcElement[4]->GetY() + ( ((CSCRectangle*)m_parrDcElement[4])->GetHeight() - textHeight ) / 2;
	m_parrDcElement[6]->SetX(xText);
	m_parrDcElement[6]->SetY(yText);
	
}

CSCPpmuSwitch::~CSCPpmuSwitch()
{
   ClearBlock();
}

void CSCPpmuSwitch::Draw()
{
	CSCSwitchState::EState state = GetState();
	
	m_parrDcElement[0]->Draw();

	wxPen pen(CSCDcElement::GetDC()->GetPen()); 
	int CurrWidth = pen.GetWidth();
	pen.SetWidth(1);
	CSCDcElement::GetDC()->SetPen(pen);

	switch(state)
	{
		case CSCSwitchState::SWITCHED_OFF :
			m_parrDcElement[1]->Draw();
			break;
		case CSCSwitchState::SWITCHED_ON :
			m_parrDcElement[2]->Draw();
			break;
		case CSCSwitchState::SWITCHED_UNKNOWN :
			m_parrDcElement[6]->Draw();
		break;
	}

	pen.SetWidth(CurrWidth);
	CSCDcElement::GetDC()->SetPen(pen);
		
	m_parrDcElement[3]->Draw();
	m_parrDcElement[4]->Draw();
	m_parrDcElement[5]->Draw();
}

wxCoord CSCPpmuSwitch::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetX2();
	case 2:
		return ((CSCLine*)m_parrDcElement[5])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCPpmuSwitch::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[3])->GetY2();
	case 2:
		return ((CSCLine*)m_parrDcElement[5])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCExternalSvSignal
//===============================================================================
CSCExternalSvSignal::CSCExternalSvSignal( int iSwitchId, const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle ) :
	CSCCircuitId( iSwitchId ),
	CSCBlkLabel(this),
	m_pPen(wxColour(*wxRED), PEN_WIDTH, wxCAP_PROJECTING),
   m_iState(0)
{
	Create(label, eLabelLayout, eStyle);
	Place(x, y, eBaseLayout);
}

void CSCExternalSvSignal::Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle)
{
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint pPoints[2];

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = CONNECTION_STEP/2;
	wxCoord iLineLength = Unit(getFootLength());

	pPoints[0] = wxPoint(iBaseX,iBaseY);
	pPoints[1] = wxPoint(iBaseX + iLineLength + 1,iBaseY);

	m_parrDcElement[0] = new CSCLine(	pPoints[0].x, pPoints[0].y, pPoints[1].x, pPoints[1].y);
	m_parrDcElement[1] = new CSCLine(	pPoints[0].x, pPoints[0].y - CONNECTION_STEP/2, pPoints[0].x, pPoints[0].y + CONNECTION_STEP/2 + 1);

	m_Width = iBaseX + iLineLength + 1;
	m_Height = CONNECTION_STEP + 1;
	
	Pose(eStyle);
	m_parrDcElement[2]=new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[2]);
	
	LayoutText(eLabelLayout);

}

CSCExternalSvSignal::~CSCExternalSvSignal()
{
	ClearBlock();
}
wxCoord CSCExternalSvSignal::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetX2();
	default:
		assert(0);
		return -1;
	}
};

wxCoord CSCExternalSvSignal::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[0])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

void CSCExternalSvSignal::Draw()
{
	wxPen CurrPen(CSCDcElement::GetDC()->GetPen());
	CSCDcElement::GetDC()->SetPen(m_pPen);

	m_parrDcElement[0]->Draw();
	m_parrDcElement[1]->Draw();

	CSCDcElement::GetDC()->SetPen(CurrPen);

	m_parrDcElement[2]->Draw();
}

CSCBlock* CSCExternalSvSignal::HitTest(const wxPoint& point)
{
#ifdef INTERACTIVE_SV_SWITCH
	if(m_iState & 2)
		return NULL;

	return	CSCHitBlock::HitTest( point );
#else
   return NULL;
#endif
}

//===============================================================================
//              CSCDPS16ExtDMMBlock 
//===============================================================================

//IMPLEMENT_CLASS_COUNT(CSCDPS16ExtDMMBlock)


CSCDPS16ExtDMMBlock::CSCDPS16ExtDMMBlock(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
//	INC_CLASS_COUNT(CSCDPS16ExtDMMBlock)

	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCDPS16ExtDMMBlock::~CSCDPS16ExtDMMBlock()
{
//	DEC_CLASS_COUNT(CSCDPS16ExtDMMBlock)

	ClearBlock();
}

void CSCDPS16ExtDMMBlock::Create(EBlockStyle eStyle)
{
	const wxString title = "Ext DMM";
	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent( title, &textWidth, &textHeight );
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iRectHeight = Unit(RECT_HEIGHT);
	wxCoord iRectWidth =  iRectHeight * 3 / 2;

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = 0;
		


	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											iRectWidth,
											iRectHeight);
	
	m_parrDcElement[1] = new CSCLine(	iBaseX + iRectWidth, 
										iRectHeight - Unit(LINE_LENGTH), 
										iBaseX + iRectWidth + iLineLength - 1,
										iRectHeight - Unit(LINE_LENGTH));

	
	wxCoord	xText, yText;
	xText= iBaseX + (iRectWidth - textWidth) / 2;
	yText= iBaseY + (iRectHeight - textHeight) / 2;


	m_parrDcElement[2] = new CSCText(	title,
										xText,
										yText);

	m_Width = iRectWidth + iLineLength ;
	m_Height = iRectHeight;

	Pose(eStyle);

}

wxCoord CSCDPS16ExtDMMBlock::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return ((CSCLine*)m_parrDcElement[1])->GetX2();
}

wxCoord CSCDPS16ExtDMMBlock::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return ((CSCLine*)m_parrDcElement[1])->GetY2();
}

//===============================================================================
//              CSCDPS163VReferenceBlock 
//===============================================================================

//IMPLEMENT_CLASS_COUNT(CSCDPS163VReferenceBlock)


CSCDPS163VReferenceBlock::CSCDPS163VReferenceBlock(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
//	INC_CLASS_COUNT(CSCDPS163VReferenceBlock)

	Create(eStyle);
	Place(x, y, eBaseLayout);
}

CSCDPS163VReferenceBlock::~CSCDPS163VReferenceBlock()
{
//	DEC_CLASS_COUNT(CSCDPS163VReferenceBlock)

	ClearBlock();
}

void CSCDPS163VReferenceBlock::Create(EBlockStyle eStyle)
{
	const wxString title0 = "3.0V";
	wxCoord	textWidth0, textHeight0;
	CSCDcElement::GetDC()->GetTextExtent( title0, &textWidth0, &textHeight0 );

	const wxString title1 = "Reference";
	wxCoord	textWidth1, textHeight1;
	CSCDcElement::GetDC()->GetTextExtent( title1, &textWidth1, &textHeight1 );
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxCoord iLineLength = Unit(getFootLength());

	wxCoord iRectWidth = Unit(RECT_WIDTH) * 3;
	wxCoord iRectHeight = iRectWidth;

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = iLineLength;
		


	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											iRectWidth,
											iRectHeight);
	
	m_parrDcElement[1] = new CSCLine(	iBaseX + Unit(LINE_LENGTH),
										iBaseY - iLineLength, 
										iBaseX + Unit(LINE_LENGTH),
										iBaseY);

	
	wxCoord	xText0, yText0;
	xText0 = iBaseX + (iRectWidth - textWidth0) / 2;
	yText0 = iBaseY + iRectHeight / 2 - textHeight0;


	m_parrDcElement[2] = new CSCText(	title0,
										xText0,
										yText0);

	wxCoord	xText1, yText1;
	xText1 = iBaseX + (iRectWidth - textWidth1) / 2;
	yText1 = yText0 + textHeight0;


	m_parrDcElement[3] = new CSCText(	title1,
										xText1,
										yText1);

	m_Width = iRectWidth;
	m_Height = iRectHeight + iLineLength;

	Pose(eStyle);

}

wxCoord CSCDPS163VReferenceBlock::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return ((CSCLine*)m_parrDcElement[1])->GetX();
}

wxCoord CSCDPS163VReferenceBlock::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return ((CSCLine*)m_parrDcElement[1])->GetY();
}

//===============================================================================
//              CSCDPS16DotRectBlock 
//===============================================================================

//IMPLEMENT_CLASS_COUNT(CSCDPS16DotRectBlock)


CSCDPS16DotRectBlock::CSCDPS16DotRectBlock(const char*  pLabel, wxCoord x, wxCoord y, wxCoord w, wxCoord h, EBaseLayout eBaseLayout, EBlockStyle eStyle, bool b)
{
//	INC_CLASS_COUNT(CSCDPS16DotRectBlock)
	Create(pLabel, w, h, b, eStyle);
	Place(x, y, eBaseLayout);
}

CSCDPS16DotRectBlock::~CSCDPS16DotRectBlock()
{
//	DEC_CLASS_COUNT(CSCDPS16DotRectBlock)
	ClearBlock();
}

void CSCDPS16DotRectBlock::InitPen()
{
	if(!m_Pen.Ok())
	{
		m_Pen = *sm_pBlkPen;
		m_Pen.SetCap(wxCAP_ROUND);
	}
}

void CSCDPS16DotRectBlock::Create(const char*  pLabel, wxCoord w, wxCoord h, bool b, EBlockStyle eStyle)
{
	InitPen();
	const wxString title(pLabel);
	CSCDcElement::GetDC()->GetTextExtent( title, &m_TextWidth, &m_TextHeight );
	
	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	w *= Unit(CONNECTION_STEP);
	h *= Unit(CONNECTION_STEP);

	wxCoord	iBaseX = 0;
	wxCoord	iBaseY = (b ? 0 : m_TextHeight);
		


	m_parrDcElement[0] = new CSCRectangle(	iBaseX,
											iBaseY,
											w,
											h);
	
	wxCoord	xText, yText;
	xText = iBaseX + (w - m_TextWidth) / 2;
	yText = ( b ? (h - m_TextHeight) : 0 );


	m_parrDcElement[1] = new CSCText(	title,
										xText,
										yText);

	m_Width = w;
	m_Height = ( b ? h : (h + m_TextHeight) );

	Pose(eStyle);

}

bool CSCDPS16DotRectBlock::IsPointInBlock(wxPoint pnt)
{
	wxRect rect(m_parrDcElement[1]->GetX(), m_parrDcElement[1]->GetY(), m_TextWidth, m_TextHeight);
	return rect.Contains(pnt);
}

void CSCDPS16DotRectBlock::Draw()
{
	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());

	m_Pen.SetStyle(wxLONG_DASH);
	pDc->SetPen(m_Pen);
	m_parrDcElement[0]->Draw();
	pDc->SetPen(crPen);
	m_parrDcElement[1]->Draw();
}

//===============================================================================
//              CSCDPS16Arrow 
//===============================================================================


CSCDPS16Arrow::CSCDPS16Arrow(wxCoord x, wxCoord y,EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCDPS16Arrow::Create(EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ELEMENTS];
	wxPoint pPoints[3];

	wxCoord iLineLength = Unit(getFootLength()) + 1;

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iLineLength;
	pPoints[1].y = iBaseY + iLineLength;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iLineLength*2;

	

	m_parrDcElement[0] = new CSCLine(	pPoints[0].x, pPoints[0].y,
													pPoints[1].x, pPoints[1].y
												);

	m_parrDcElement[1] = new CSCLine(	pPoints[2].x, pPoints[2].y,
													pPoints[1].x, pPoints[1].y
												);

	m_parrDcElement[2] = new CSCLine(	pPoints[1].x,
										pPoints[1].y,
										pPoints[1].x  - iLineLength*2,
										pPoints[1].y);

	m_Width = iLineLength*2 + 1;
	m_Height = iLineLength*2 + 1;
	Pose(eStyle);
}

CSCDPS16Arrow::~CSCDPS16Arrow()
{
	ClearBlock();
}

wxCoord CSCDPS16Arrow::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCDPS16Arrow::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[2])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCWidgetBlk 
//===============================================================================

CSCWidgetBlk::CSCWidgetBlk(const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, EWidgetValueLayout eValLayout, EWidgetConnectType eConType, EBlockStyle eStyle) :
	CSCBlkValue(this),
	m_eConnectionType(eConType)
{
	Create(label, value, w, eLabelLayout, eValLayout, eStyle);
}

CSCWidgetBlk::CSCWidgetBlk(const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EWidgetValueLayout eValLayout, EWidgetConnectType eConType, EBlockStyle eStyle) :
	CSCBlkValue(this),
	m_eConnectionType(eConType)
{
	Create(label, value, w, eLabelLayout, eValLayout, eStyle);
	Place(x, y, eBaseLayout);
}

int
CSCWidgetBlk::FigureCount()
{
	int iRetVal;

	switch(m_eConnectionType)
	{
		case NO_CONNECTION:
			iRetVal = 2;
			break;

		case FOUR_CONNECTIONS:
			iRetVal = 6;
			break;

		default: // LEFT_CONNECTION, RIGHT_CONNECTION, TOP_CONNECTION, BOTTOM_CONNECTION
			iRetVal = 3;
			break;
	}

	return iRetVal;
}

void
CSCWidgetBlk::SetValueStr(wxString str)
{
	m_pTextValue->SetText(str.c_str());
}

wxString
CSCWidgetBlk::GetValueStr()
{
	return m_pTextValue->GetText();
}

void CSCWidgetBlk::Create(const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, EWidgetValueLayout eValLayout, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ElementCount()];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iRectWidth = w * Unit(CONNECTION_STEP) + int( m_eConnectionType == TOP_CONNECTION || m_eConnectionType == BOTTOM_CONNECTION || m_eConnectionType == FOUR_CONNECTIONS );
	wxCoord iRectHeightHalf = Unit( RECT_HEIGHT_HALF );
	wxCoord iRectHeight = iRectHeightHalf*2 + int( m_eConnectionType == LEFT_CONNECTION ||m_eConnectionType == RIGHT_CONNECTION );

	wxCoord	iBaseX = ( m_eConnectionType == LEFT_CONNECTION ? iLineLength : 0 );
	wxCoord	iBaseY = ( m_eConnectionType == TOP_CONNECTION ? iLineLength : 0 );

	unsigned int uiBlockNum = 0;

	m_parrDcElement[uiBlockNum++] = new CSCRectangle(	iBaseX, iBaseY,
														iRectWidth, iRectHeight);

	switch(m_eConnectionType)
	{
		case CSCWidgetBlk::LEFT_CONNECTION:
			m_parrDcElement[uiBlockNum++] = new CSCLine( 0, iRectHeightHalf, iLineLength, iRectHeightHalf);
			break;

		case CSCWidgetBlk::RIGHT_CONNECTION:
			m_parrDcElement[uiBlockNum++] = new CSCLine( iRectWidth + iLineLength - 1, iRectHeightHalf, iRectWidth, iRectHeightHalf);
			break;

		case CSCWidgetBlk::TOP_CONNECTION:
			m_parrDcElement[uiBlockNum++] = new CSCLine( iRectWidth / 2, 0, iRectWidth / 2, iLineLength);
			break;

		case CSCWidgetBlk::BOTTOM_CONNECTION:
			m_parrDcElement[uiBlockNum++] = new CSCLine( iRectWidth / 2, iRectHeight + iLineLength - 1, iRectWidth / 2, iRectHeight);
			break;

		case CSCWidgetBlk::FOUR_CONNECTIONS:
			{
				wxCoord iConnectOffset = ( iRectWidth - Unit(CONNECTION_STEP) * 3 ) / 2;
				m_parrDcElement[uiBlockNum++] = new CSCLine( iConnectOffset, iRectHeight + iLineLength - 1, iConnectOffset, iRectHeight);
				m_parrDcElement[uiBlockNum++] = new CSCLine( iConnectOffset + Unit(CONNECTION_STEP), iRectHeight + iLineLength - 1, iConnectOffset + Unit(CONNECTION_STEP), iRectHeight);
				m_parrDcElement[uiBlockNum++] = new CSCLine( iConnectOffset + Unit(CONNECTION_STEP) * 2, iRectHeight + iLineLength - 1, iConnectOffset + Unit(CONNECTION_STEP) * 2, iRectHeight);
				m_parrDcElement[uiBlockNum++] = new CSCLine( iConnectOffset + Unit(CONNECTION_STEP) * 3, iRectHeight + iLineLength - 1, iConnectOffset + Unit(CONNECTION_STEP) * 3, iRectHeight);
			}
			break;

		default:
			break;
	}

	m_Width = iRectWidth + ( (m_eConnectionType == LEFT_CONNECTION || m_eConnectionType == RIGHT_CONNECTION) ? iLineLength : 0 );
	m_Height = iRectHeight + ( (m_eConnectionType == TOP_CONNECTION || m_eConnectionType == BOTTOM_CONNECTION || m_eConnectionType == FOUR_CONNECTIONS) ? iLineLength : 0 );

	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(value, &textWidth, &textHeight );
	
	wxCoord	xText = 0, yText;
	
	switch(eValLayout)
	{
		case LEFT_LAYOUT:
			xText= iBaseX + Unit(2);
			break;
		case CENTER_LAYOUT:
			xText= iBaseX + (iRectWidth - textWidth) / 2;
			break;
		case RIGHT_LAYOUT:
			xText= iBaseX + iRectWidth - textWidth - Unit(2);
			break;
	}
	
	yText= iBaseY + iRectHeightHalf - textHeight / 2;

	m_parrDcElement[uiBlockNum++] =  new CSCText(	value,
										xText,
										yText);

	m_pTextValue = (CSCText*)m_parrDcElement[uiBlockNum-1];

	m_parrDcElement[uiBlockNum] = new CSCText(label);
	SetLabelText((CSCText*)m_parrDcElement[uiBlockNum]);

	Pose(eStyle);
	
	LayoutText(eLabelLayout);
}

CSCWidgetBlk::~CSCWidgetBlk()
{
	ClearBlock();
}

wxCoord CSCWidgetBlk::ConnectX(int iConnectInd)
{
	int iConnections = 1;

	switch(m_eConnectionType)
	{
		case NO_CONNECTION:
			iConnections = 0;
			break;
		case FOUR_CONNECTIONS:
			iConnections = 4;
			break;
		default:
			break;
	}

	assert(iConnectInd < iConnections);

	return ((CSCLine*)m_parrDcElement[iConnectInd + 1])->GetX();
};

wxCoord CSCWidgetBlk::ConnectY(int iConnectInd)
{
	int iConnections = 1;

	switch(m_eConnectionType)
	{
		case NO_CONNECTION:
			iConnections = 0;
			break;
		case FOUR_CONNECTIONS:
			iConnections = 4;
			break;
		default:
			break;
	}

	assert(iConnectInd < iConnections);
	
	return ((CSCLine*)m_parrDcElement[iConnectInd + 1])->GetY();
}

//===============================================================================
//              CSCWidgetBlkCombo 
//===============================================================================


CSCWidgetBlkCombo::CSCWidgetBlkCombo(const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EWidgetValueLayout eValLayout, EWidgetConnectType eConType, EBlockStyle eStyle) :
	CSCWidgetBlk(label, value, w, eLabelLayout, x, y, eBaseLayout, eValLayout, eConType, eStyle)
{
}

CSCWidgetBlkCombo::~CSCWidgetBlkCombo()
{
}
	
void
CSCWidgetBlkCombo::SetComboValue(int i)
{ 
	assert( (m_iArrayElementsCount > i) && (i >= 0) ); 
	SetValueStr(m_psArray[i]); 
	m_iValue = i; 
}


//===============================================================================
//              CSCWidgetBlkDouble 
//===============================================================================


CSCWidgetBlkDouble::CSCWidgetBlkDouble(const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EWidgetValueLayout eValLayout, EWidgetConnectType eConType, EBlockStyle eStyle) :
	CSCWidgetBlk(label, value, w, eLabelLayout, x, y, eBaseLayout, eValLayout, eConType, eStyle),
	m_iPrecision(3),
	m_sMeasure("V")
{
}

CSCWidgetBlkDouble::~CSCWidgetBlkDouble()
{
}

void
CSCWidgetBlkDouble::SetDataType(int iPrecision, wxString sMeasure)
{
	m_iPrecision = iPrecision;
	m_sMeasure = sMeasure;
}
//===============================================================================
//              CSCVIS16VForce 
//===============================================================================


CSCVIS16VForce::CSCVIS16VForce(wxCoord w, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(w, eStyle);
	Place(x, y, eBaseLayout);
}

CSCVIS16VForce::~CSCVIS16VForce()
{
	ClearBlock();
}

void CSCVIS16VForce::Create(wxCoord w, EBlockStyle eStyle)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgWidth = w * Unit(CONNECTION_STEP);

	wxCoord iConnectStep = Unit(CONNECTION_STEP);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = iLineLength;
		
	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgWidth;
	pPoints[1].y = iBaseY + iPlgWidth/2;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgWidth;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											iPlgWidth + 1,
											iPlgWidth + 1);	
	

	//0

	wxCoord iConnectOffset = ( iPlgWidth - iConnectStep * 3 ) / 2;
	m_parrDcElement[1] = new CSCLine( 0, iBaseY + iConnectOffset, iBaseX, iBaseY + iConnectOffset);
	m_parrDcElement[2] = new CSCLine( 0, iBaseY + iConnectOffset + iConnectStep, iBaseX, iBaseY + iConnectOffset + iConnectStep);
	m_parrDcElement[3] = new CSCLine( 0, iBaseY + iConnectOffset + iConnectStep * 2, iBaseX, iBaseY + iConnectOffset + iConnectStep * 2);
	m_parrDcElement[4] = new CSCLine( 0, iBaseY + iConnectOffset + iConnectStep * 3, iBaseX, iBaseY + iConnectOffset + iConnectStep * 3);

	m_parrDcElement[5] = new CSCLine( iBaseX + iConnectStep, 0, iBaseX + iConnectStep, iBaseY + iConnectStep/2 );
	m_parrDcElement[6] = new CSCLine( iBaseX + iConnectStep*4, 0, iBaseX + iConnectStep*4, iBaseY + iConnectStep*2 );
	
	m_parrDcElement[7] = new CSCLine( pPoints[1].x - iConnectStep, 0, pPoints[1].x - iConnectStep, pPoints[1].y - iConnectStep/2 );
	m_parrDcElement[8] = new CSCLine( pPoints[1].x - iConnectStep*4, 0, pPoints[1].x - iConnectStep*4, pPoints[1].y - iConnectStep*2);
	m_parrDcElement[9] = new CSCLine( pPoints[1].x - iConnectStep, iBaseY + iPlgWidth + iLineLength, pPoints[1].x - iConnectStep, pPoints[1].y + iConnectStep/2);
	m_parrDcElement[10] = new CSCLine( pPoints[1].x - iConnectStep*4, iBaseY + iPlgWidth + iLineLength, pPoints[1].x - iConnectStep*4, pPoints[1].y + iConnectStep*2);

	m_Width = iLineLength + iPlgWidth + 1;
	m_Height = iLineLength*2 + iPlgWidth + 1;

	Pose(eStyle);
}

wxCoord CSCVIS16VForce::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return ((CSCLine*)m_parrDcElement[iConnectInd+1])->GetX();
}

wxCoord CSCVIS16VForce::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);
	return ((CSCLine*)m_parrDcElement[iConnectInd+1])->GetY();
}

//===============================================================================
//              CSCClamp 
//===============================================================================

CSCClamp::CSCClamp(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle)
{
	Create(eStyle);
	Place(x, y, eBaseLayout);
	
}

void CSCClamp::Create(EBlockStyle eStyle)
{

	m_parrDcElement = new CSCDcElement* [ELEMENTS];
	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgBaseHalf = Unit( PLG_BASE_HALF );
	

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;

	pPoints[1].x = iBaseX + iPlgBaseHalf * 2 + 1;
	pPoints[1].y = iBaseY + iPlgBaseHalf;
	
	pPoints[2].x = iBaseX;
	pPoints[2].y = iBaseY + iPlgBaseHalf * 2;


	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											pPoints[1].x - pPoints[0].x + 1,
											pPoints[2].y - pPoints[0].y + 1);

	m_parrDcElement[1] = new CSCLine(	pPoints[1].x,
										pPoints[0].y,
										pPoints[1].x,
										pPoints[2].y);

	m_parrDcElement[2] = new CSCLine(	pPoints[1].x + 1,
										pPoints[0].y,
										pPoints[1].x + 1,
										pPoints[2].y);

	wxPoint* pPoints1 = new wxPoint[PLG_PNT_COUNT];
	pPoints1[0].x = pPoints[1].x + 1;
	pPoints1[0].y = pPoints[1].y;

	pPoints1[1].x = pPoints1[0].x + iPlgBaseHalf*2 + 1;
	pPoints1[1].y = pPoints1[0].y - iPlgBaseHalf;

	pPoints1[2].x = pPoints1[1].x;
	pPoints1[2].y = pPoints1[1].y + iPlgBaseHalf * 2;

	m_parrDcElement[3] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints1,
											iPlgBaseHalf*2 + 1,
											iPlgBaseHalf * 2 + 1);

	m_parrDcElement[4] = new CSCLine(	0, iPlgBaseHalf,
										pPoints1[1].x + iLineLength, iPlgBaseHalf);

	m_Width = pPoints1[1].x + iLineLength + 1;
	m_Height = pPoints1[2].y + 1;
	Pose(eStyle);
}

CSCClamp::~CSCClamp()
{
	ClearBlock();
}

wxCoord CSCClamp::ConnectX(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetX();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetX2();
	default:
		assert(0);
		return -1;
	}
}

wxCoord CSCClamp::ConnectY(int iConnectInd)
{
	assert(iConnectInd < CONNECTIONS);

	switch(iConnectInd) 
	{
	case 0:
		return ((CSCLine*)m_parrDcElement[4])->GetY();
	case 1:
		return ((CSCLine*)m_parrDcElement[4])->GetY2();
	default:
		assert(0);
		return -1;
	}
}

//===============================================================================
//              CSCRectBlk 
//===============================================================================


CSCRectBlk::CSCRectBlk(wxCoord w, wxCoord h, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, ERectBlkConnectType eConType, EBlockStyle eStyle) :
	m_eConnectionType(eConType)
{
	Create(w, h, eStyle);
	Place(x, y, eBaseLayout);
}

int CSCRectBlk::FigureCount()
{
	int iRetVal;

	switch(m_eConnectionType)
	{
		case NO_CONNECTION:
			iRetVal = 1;
			break;

		default: // LEFT_CONNECTION, RIGHT_CONNECTION, TOP_CONNECTION, BOTTOM_CONNECTION
			iRetVal = 2;
			break;
	}

	return iRetVal;
}

void CSCRectBlk::Create(wxCoord w, wxCoord h, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ElementCount()];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iRectWidth = w * Unit(CONNECTION_STEP) + int( m_eConnectionType != NO_CONNECTION);
	wxCoord iRectHeight = h * Unit(CONNECTION_STEP) + int( m_eConnectionType != NO_CONNECTION);

	wxCoord	iBaseX = ( m_eConnectionType == LEFT_CONNECTION ? iLineLength : 0 );
	wxCoord	iBaseY = ( m_eConnectionType == TOP_CONNECTION ? iLineLength : 0 );

	m_parrDcElement[0] = new CSCRectangle(	iBaseX, iBaseY,
														iRectWidth, iRectHeight);

	switch(m_eConnectionType)
	{
		case CSCRectBlk::LEFT_CONNECTION:
			m_parrDcElement[1] = new CSCLine( 0, iRectHeight / 2, iLineLength, iRectHeight / 2);
			break;

		case CSCRectBlk::RIGHT_CONNECTION:
			m_parrDcElement[1] = new CSCLine( iRectWidth + iLineLength - 1, iRectHeight / 2, iRectWidth, iRectHeight / 2);
			break;

		case CSCRectBlk::TOP_CONNECTION:
			m_parrDcElement[1] = new CSCLine( iRectWidth / 2, 0, iRectWidth / 2, iLineLength);
			break;

		case CSCRectBlk::BOTTOM_CONNECTION:
			m_parrDcElement[1] = new CSCLine( iRectWidth / 2, iRectHeight + iLineLength - 1, iRectWidth / 2, iRectHeight);
			break;

		default:
			break;
	}

	m_Width = iRectWidth + ( (m_eConnectionType == LEFT_CONNECTION || m_eConnectionType == RIGHT_CONNECTION) ? iLineLength : 0 );
	m_Height = iRectHeight + ( (m_eConnectionType == TOP_CONNECTION || m_eConnectionType == BOTTOM_CONNECTION) ? iLineLength : 0 );

	Pose(eStyle);
}

CSCRectBlk::~CSCRectBlk()
{
	ClearBlock();
}

wxCoord CSCRectBlk::ConnectX(int iConnectInd)
{
	int iConnections = 1;

	if(m_eConnectionType == NO_CONNECTION)
		iConnections = 0;

	assert(iConnectInd < iConnections);

	return ((CSCLine*)m_parrDcElement[1])->GetX();
};

wxCoord CSCRectBlk::ConnectY(int iConnectInd)
{
	int iConnections = 1;

	if(m_eConnectionType == NO_CONNECTION)
		iConnections = 0;

	assert(iConnectInd < iConnections);
	
	return ((CSCLine*)m_parrDcElement[1])->GetY();
}


//===============================================================================
//              CSCMultiMux 
//===============================================================================

CSCMultiMux::CSCMultiMux(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, int iInCount, int iValue, EBlockStyle eStyle, bool bMuxConnectedLeft)
{
	SetInCount(iInCount);
	SetValue(iValue);
	
	Create(bMuxConnectedLeft, eStyle);
	Place(x, y, eBaseLayout);
}

CSCMultiMux::~CSCMultiMux()
{
	ClearBlock();
}

void CSCMultiMux::SetInCount(int iInCount)
{
	if(iInCount < 3 || iInCount > 32)
	{
		assert(0);

		m_iInCount = 4; //default in count
		return;
	}

	m_iInCount = iInCount;
}

void CSCMultiMux::SetValue(int iValue)
{
	if(iValue >= m_iInCount || iValue < -2)
	{
		assert(0);

		m_iValue = 0; //default value
		return;
	}

	m_iValue = iValue;
}

void CSCMultiMux::Create(bool bMuxConnectedLeft, EBlockStyle eStyle)
{
	m_parrDcElement = new CSCDcElement* [ElementCount()];

	wxCoord iLineLength = Unit(getFootLength());
	wxCoord iPlgWidth = Unit(PLG_WIDTH) + 1;
	wxCoord iPlgHeight = Unit(CONNECTION_STEP*(m_iInCount - 1) + CONNECT_OFF*2);
	wxCoord iConnectStep = Unit(CONNECTION_STEP);
	wxCoord iConnOff = Unit(CONNECT_OFF);

	wxCoord	iBaseX = iLineLength;
	wxCoord	iBaseY = 0;

	wxPoint* pPoints = new wxPoint[PLG_PNT_COUNT];

	pPoints[0].x = iBaseX;
	pPoints[0].y = iBaseY;
	pPoints[1].x = iBaseX;
	pPoints[1].y = iBaseY + iPlgHeight;
	pPoints[2].x = iBaseX + iPlgWidth;
	pPoints[2].y = iPlgHeight - iPlgWidth;
	pPoints[3].x = iBaseX + iPlgWidth;
	pPoints[3].y = iPlgWidth;

	m_parrDcElement[0] = new CSCPolygon(	PLG_PNT_COUNT, 
											pPoints,
											iPlgWidth + 1,
											iPlgHeight + 1);

	int i;

	for(i = 1; i < (m_iInCount + 1); i++)
		m_parrDcElement[i] = new CSCLine(	0,
										iBaseY + iConnOff + iConnectStep*(i-1), 
										iBaseX,
										iBaseY + iConnOff + iConnectStep*(i-1));

	for(i = (m_iInCount + 1); i < (m_iInCount*2 + 1); i++)
		m_parrDcElement[i] = new CSCLine(iBaseX,
										iBaseY + iConnOff + iConnectStep*(i-1-m_iInCount),
										iBaseX + iPlgWidth,
										iPlgHeight/2);

	m_parrDcElement[m_iInCount*2 + 1] = new CSCLine(	iBaseX + iPlgWidth + iLineLength + 1,
										iPlgHeight/2, 
										iBaseX + iPlgWidth,
										iPlgHeight/2);

	for(i = (m_iInCount*2 + 2); i < (m_iInCount*3 + 2); i++)
		m_parrDcElement[i] = new CSCFootChar( wxString::Format("%i", i-(m_iInCount*2 + 2)), CSCFootChar::FOOT_LEFT);

	if(bMuxConnectedLeft)
		m_parrDcElement[m_iInCount*3 + 2] = new CSCLine(	iBaseX + iPlgWidth/2, 
											iBaseY + Unit(1), 
											iBaseX + iPlgWidth/2,
											iPlgWidth/2 - Unit(1));
	else
		m_parrDcElement[m_iInCount*3 + 2] = new CSCLine(	iBaseX + iPlgWidth/2, 
											iPlgHeight - Unit(1), 
											iBaseX + iPlgWidth/2,
											iPlgHeight - iPlgWidth/2 + Unit(1));

	const wxString title = "?";
	m_parrDcElement[m_iInCount*3 + 3] = new CSCText(title);

	m_Width = iPlgWidth + iLineLength*2 + 1;
	m_Height = iPlgHeight + 1;

	Pose(eStyle);

   for(i = (m_iInCount*2 + 2); i < (m_iInCount*3 + 2); i++)
      ((CSCFootChar*)m_parrDcElement[i])->Layout(  
								((CSCLine*)m_parrDcElement[i-(m_iInCount*2 + 1)])->GetX2(), 
								((CSCLine*)m_parrDcElement[i-(m_iInCount*2 + 1)])->GetY2());

	wxCoord	textWidth, textHeight;
	CSCDcElement::GetDC()->GetTextExtent(title, &textWidth, &textHeight );
	wxCoord	xText, yText;
	xText = iBaseX + ( iPlgWidth + 1 - textWidth ) / 2;
	yText = iBaseY + ( iPlgHeight + 1 - textHeight ) / 2;
	m_parrDcElement[m_iInCount*3 + 3]->SetX(xText);
	m_parrDcElement[m_iInCount*3 + 3]->SetY(yText);
}

void CSCMultiMux::Draw()
{
	int i;
	CSCDC* pDc = CSCDcElement::GetDC();
	wxPen crPen(pDc->GetPen());

	for(i = 0; i < (m_iInCount + 1); i++)
		m_parrDcElement[i]->Draw();

	if(m_iValue > -1)
	{
		wxPen pen(crPen);
		pen.SetStyle(wxLONG_DASH);
		pDc->SetPen(pen);
		m_parrDcElement[m_iInCount + 1 + m_iValue]->Draw();
		pDc->SetPen(crPen);
	}

	for(i = (m_iInCount*2 + 1); i < (m_iInCount*3 + 2); i++)
		m_parrDcElement[i]->Draw();

	

	if(m_iValue == -2)
		m_parrDcElement[m_iInCount*3 + 3]->Draw();

	wxPen pen(crPen);
	pen.SetWidth(3);
	CSCDcElement::GetDC()->SetPen(pen);
	m_parrDcElement[m_iInCount*3 + 2]->Draw();
	CSCDcElement::GetDC()->SetPen(crPen);
}

wxCoord CSCMultiMux::ConnectX(int iConnectInd)
{
	assert( iConnectInd < (m_iInCount+2) );

	if(iConnectInd < m_iInCount)
		return ((CSCLine*)m_parrDcElement[iConnectInd + 1])->GetX();
	else
		if(iConnectInd==m_iInCount)
			return ((CSCLine*)m_parrDcElement[m_iInCount*2 + 1])->GetX();
		else
			return ((CSCLine*)m_parrDcElement[m_iInCount*3 + 2])->GetX();

	return -1;
}

wxCoord CSCMultiMux::ConnectY(int iConnectInd)
{
	assert( iConnectInd < (m_iInCount+2) );

	if(iConnectInd < m_iInCount)
		return ((CSCLine*)m_parrDcElement[iConnectInd + 1])->GetY();
	else
		if(iConnectInd==m_iInCount)
			return ((CSCLine*)m_parrDcElement[m_iInCount*2 + 1])->GetY();
		else
			return ((CSCLine*)m_parrDcElement[m_iInCount*3 + 2])->GetY();

	return -1;
}
