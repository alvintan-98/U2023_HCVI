// Block.h: interface for the CSCBlock class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BLOCK_H__6C2E26C1_16A4_4815_B82A_517D594C2D26__INCLUDED_)
#define AFX_BLOCK_H__6C2E26C1_16A4_4815_B82A_517D594C2D26__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <wx/pen.h>
#include <wx/brush.h>
#include <wx/log.h>

class wxDC;
class CSCDcElement;
class CSCText;
class CSCRelay;

#define DECLARE_CLASS_COUNT(name) \
public:                           \
	static int Count##name ()     \
		{return sm_n##name;}      \
private:                          \
	static int sm_n##name;

#define IMPLEMENT_CLASS_COUNT(name) \
int CSC##name::sm_n##name = 0;

#define INC_CLASS_COUNT(name) \
    ++sm_n##name;

#define DEC_CLASS_COUNT(name) \
    --sm_n##name;



#define CONNECTION_STEP 8 // 7 + 1
#define UNIT CONNECTION_STEP / 8

#define FOOT 5

class CSCBlock;

//#define INTERACTIVE_SV_SWITCH

//-------------------------------------------------------------------------------
//              CSCBlockBase
//-------------------------------------------------------------------------------

class CSCBlockBase  
{
public:
	enum EBaseLayout
	{
		BASE_XY,
		CONNECT_0,
		CONNECT_1,
		CONNECT_2,
		CONNECT_3,
		CONNECT_4,
		CONNECT_5,
		CONNECT_6,
		CONNECT_7,
		CONNECT_8,
		CONNECT_9,
		CONNECT_10,
		CONNECT_11,
		CONNECT_12,
		CONNECT_13,
		CONNECT_14,
		CONNECT_15,
		CONNECT_16
	};

	virtual wxCoord BaseX() 
	{
#ifndef DIAGRAM_EDITOR
		wxLogDebug("!!! BaseX() call error!"); assert(false); 
#endif // DIAGRAM_EDITOR
		return -1;
	}; 
	virtual wxCoord BaseY() 
	{
#ifndef DIAGRAM_EDITOR
		wxLogDebug("!!! BaseY() call error!"); assert(false); 
#endif // DIAGRAM_EDITOR
		return -1;
	}; 
	virtual wxCoord BaseWidth() 
	{
#ifndef DIAGRAM_EDITOR
		wxLogDebug("!!! BaseWidth() call error!"); assert(false); 
#endif // DIAGRAM_EDITOR
		return -1;
	}; 
	virtual wxCoord BaseHeight() 
	{
#ifndef DIAGRAM_EDITOR
		wxLogDebug("!!! BaseHeight() call error!"); assert(false); 
#endif // DIAGRAM_EDITOR
		return -1;
	}; 

	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout=BASE_XY) = 0;

	virtual ~CSCBlockBase(){};
};

//-------------------------------------------------------------------------------
//              CSCBlock 
//-------------------------------------------------------------------------------

class CSCBlock : public CSCBlockBase
{
public:
	static void setBlockScale( double dBlockScale) {sm_dBlockScale = dBlockScale;};
	static wxCoord Unit(wxCoord coord) {return (wxCoord)(coord * sm_dBlockScale + 0.5);};

	static void setFootLength( wxCoord lnFoot) {sm_FootLength = lnFoot;};
	static wxCoord getFootLength() {return sm_FootLength;};
	
	static void setBlkPen( const wxPen* pen) {sm_pBlkPen = pen;};
	static const wxPen* getBlkPen( ) {return sm_pBlkPen;};

	static void setBlkBrush( const wxBrush* brush) {sm_pBlkBrush = brush;};
	static const wxBrush* getBlkBrush( ) {return sm_pBlkBrush;};

protected: 
	static double sm_dBlockScale;
	static wxCoord sm_FootLength;
	static const wxPen* sm_pBlkPen;
	static const wxBrush* sm_pBlkBrush;

public:

	enum EBlockType
	{
		BLK_NULL,
		BLK_DAC,
		BLK_SWITCH,
		BLK_VENUS_SWITCH, 
		BLK_PPMU_SWITCH,
		BLK_EXTERNAL_SIGNAL, 
		BLK_RELAY,
		BLK_CAL_RELAY,
		BLK_PARALLEL_RELAY,
		BLK_CENTRAL_DAC,
		BLK_CENTRAL_ADC,
		CAL_BUS_RELAY,
		BLK_CPU_REG_SEL,
		BLK_CPU_REG_DATA,
		BLK_CPU_REG_EN = BLK_CPU_REG_DATA,
		BLK_CPU_BUS,
		BLK_RESISTOR,
		BLK_WIDGET_COMBO,
		BLK_WIDGET_DOUBLE,

	};

	enum EBlockStyle
	{
		ORIGIN		= 0x0,
		REFLECTION	= 0x1,

		R0			= 0x0,
		R90			= 0x2,
		R180		= 0x4,
		R270		= 0x6,

		ROTATE_90	= R90  | ORIGIN,
		ROTATE_180	= R180 | ORIGIN,
		ROTATE_270	= R270 | ORIGIN,

		RFLCT_R90	= R90  | REFLECTION,
		RFLCT_R180	= R180 | REFLECTION,
		RFLCT_R270	= R270 | REFLECTION,
		
		FLIP_V		= R180 | REFLECTION,
		FLIP_H		= R0   | REFLECTION,
	};


	CSCBlock();
	CSCBlock(wxCoord xStart, wxCoord yStart);
	virtual ~CSCBlock();

	virtual EBlockType BlockType(){return BLK_NULL;};

	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout=BASE_XY);

#ifdef DIAGRAM_EDITOR
	void Replace(wxCoord x, wxCoord y);
#endif // DIAGRAM_EDITOR

	void PlaceBase(wxCoord xBase, wxCoord yBase);

	virtual void Draw();

	virtual int FigureCount() {assert(0);return 0;};
	virtual int LabelCount() {assert(0);return 0;};
	virtual int ElementCount() {assert(0);return 0;};

	virtual CSCBlock* HitTest(const wxPoint& point) { return NULL;};


	virtual wxCoord ConnectX(int iConnectInd){assert(0);return -1;};
	virtual wxCoord ConnectY(int iConnectInd){assert(0);return -1;};

	wxCoord BlockX() {return m_xBlk;}; 
	void SetBlockX(wxCoord xBlk) {m_xBlk = xBlk;}; 

	wxCoord BlockY() {return m_yBlk;};
	void SetBlockY(wxCoord yBlk) {m_yBlk = yBlk;};
	
	wxCoord Width() {return m_Width;};
	void  SetWidth(wxCoord width) {m_Width = width;};
	void  AddWidth(wxCoord width) {m_Width += width;};

	wxCoord Height() {return m_Height;};
	void SetHeight(wxCoord height) { m_Height = height;};
	void AddHeight(wxCoord height) { m_Height += height;};

	virtual bool IsPointInBlock(wxPoint pnt);

protected:
	void ClearBlock();
	void Pose(EBlockStyle eStyle);


	virtual void Rotate90() ;
	virtual void Rotate180() ;
	virtual void Rotate270() ;
	virtual void Reflection( );
	virtual void ReflectRotate90( );
	virtual void ReflectRotate180( ); 
	virtual void ReflectRotate270( );

	virtual void FlipH() {Reflection( );};
	virtual void FlipV() {ReflectRotate180( );};

	virtual void Stretch(int iPercent){};

protected:
	void ExchangeWH() 
	{
		wxCoord tmp = m_Width;
		m_Width = m_Height;
		m_Height = tmp;
	};

protected:
	wxCoord m_xBlk; 
	wxCoord m_yBlk; 
	wxCoord m_Width;
	wxCoord m_Height;

	CSCDcElement** m_parrDcElement;
};


//-------------------------------------------------------------------------------
//              CSCHitBlock 
//-------------------------------------------------------------------------------

class CSCHitBlock : public CSCBlock 
{
public:
	CSCHitBlock();
	virtual CSCBlock* HitTest(const wxPoint& point);
};

//-------------------------------------------------------------------------------
//              CSCSwitchState
//-------------------------------------------------------------------------------

class CSCSwitchState  
{
public:
	enum EState
	{
		SWITCHED_OFF = 0,
		SWITCHED_ON	 = 1,
		SWITCHED_UNKNOWN
	};
};


//-------------------------------------------------------------------------------
//              CSCSwitchBase
//-------------------------------------------------------------------------------

class CSCSwitchBase : public CSCSwitchState
{
public:
	CSCSwitchBase(EState state=SWITCHED_OFF) : m_eSwitch(state) {};

	void SetState(EState state) {m_eSwitch = state;};
	EState GetState() {return m_eSwitch;};

	void SetState(bool bState) {m_eSwitch = bState ? CSCSwitchState::SWITCHED_ON : CSCSwitchState::SWITCHED_OFF;};

private:
	EState m_eSwitch;
};

//-------------------------------------------------------------------------------
//              CSCRegisterBase
//-------------------------------------------------------------------------------

class CSCRegisterBase
{
public:
	CSCRegisterBase(bool state=FALSE) : m_bRegister(state) {};

	void SetState(bool state) {m_bRegister = state;};
	bool GetState() {return m_bRegister;};

private:
	bool m_bRegister;
};


//-------------------------------------------------------------------------------
//              CSCCircuitId
//-------------------------------------------------------------------------------
class CSCCircuitId 
{
public:
	CSCCircuitId(int iId) : m_iCircuitId(iId) {};

	int CircuitId() {return m_iCircuitId;};
	void SetCircuitId(int iId) {m_iCircuitId = iId;};
	
private:
	int m_iCircuitId;
};

//-------------------------------------------------------------------------------
//              CSCBlkLabel
//-------------------------------------------------------------------------------
class CSCBlkLabel : public CSCBlockBase
{
public:

	enum ELabelLayout
	{
		LBL_TOP_LEFT = 0,
		LBL_TOP_CENTER,
		LBL_TOP_RIGHT,
		LBL_BOTTOM_LEFT,
		LBL_BOTTOM_CENTER,
		LBL_BOTTOM_RIGHT,
		LBL_LEFT_TOP,
		LBL_LEFT_CENTER,
		LBL_LEFT_BOTTOM,
		LBL_RIGHT_TOP,
		LBL_RIGHT_CENTER,
		LBL_RIGHT_BOTTOM,

		LBL_TOP		= LBL_TOP_CENTER,
		LBL_BOTTOM	= LBL_BOTTOM_CENTER,
		LBL_LEFT	= LBL_LEFT_CENTER,
		LBL_RIGHT	= LBL_RIGHT_CENTER,
	};
	
	CSCBlkLabel(CSCBlock *pBlk);
	
	virtual ~CSCBlkLabel();

	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout);
	
	virtual wxCoord BaseX() {return m_xBase;}; 
	virtual wxCoord BaseY() {return m_yBase;}; 

	// The values now used as point, but they coud be used 
	// as coefficient of font metrics
	enum ELabelMargin
	{
		MARGIN_COMMON = 2,

		MARGIN_V		= MARGIN_COMMON,
		MARGIN_H		= MARGIN_COMMON,

		MARGIN_TOP		= MARGIN_COMMON,
		MARGIN_BOTTOM	= MARGIN_COMMON,
		MARGIN_LEFT		= MARGIN_COMMON + 5,
		MARGIN_RIGHT	= MARGIN_COMMON + 5,
	};

	void LayoutText(ELabelLayout eLabelLayout, const wxString* pValue=NULL, unsigned char ucValLayout = 0);

	wxCoord TextWidth() {return m_txtWidth;};
	wxCoord TextHeight() {return m_txtHeight;};

	virtual wxCoord BaseWidth() {return m_BaseWidth;}; 
	virtual wxCoord BaseHeight() {return m_BaseHeight;}; 

	void SetLabelText(CSCText* pText) {m_pText = pText;};
	CSCText* GetLabelText() {return m_pText;};
	
	void SetTextStr(const char* str) ;
	const wxString GetTextStr() ;

protected:
	void PlaceBlkBase(wxCoord xBase, wxCoord yBase);

protected:
	CSCBlock* m_pBlk;
	wxCoord m_xBase; 
	wxCoord m_yBase; 
	wxCoord m_BaseWidth; 
	wxCoord m_BaseHeight; 

	CSCText* m_pText;
	wxCoord m_txtWidth;
	wxCoord m_txtHeight;
};

//-------------------------------------------------------------------------------
//              CSCBlkValue 
//-------------------------------------------------------------------------------

class CSCBlkValue : public CSCBlkLabel 
{
public:
	CSCBlkValue(CSCBlock *pBlk);
	
	virtual ~CSCBlkValue();

	void SetBlockDataStr(wxString value) { SetTextStr(value);};
	wxString GetBlockDataStr() { return GetTextStr();};

protected:
	virtual void LayoutValue(wxDC *pDc);
};

//-------------------------------------------------------------------------------
//              CSCBlkLabelValue 
//-------------------------------------------------------------------------------

class CSCBlkLabelValue : public CSCBlkLabel 
{
public:

	enum EValueLayout
	{
		VAL_BOTTOM = 0,
		VAL_TOP,
		VAL_LEFT,
		VAL_RIGHT,
	};

	CSCBlkLabelValue(CSCBlock *pBlk);

	virtual ~CSCBlkLabelValue();

	void LayoutLabelValue(ELabelLayout eLabelLayout, EValueLayout eValueLayout);
	wxString GetBlockDataStr();
	
	void SetBlockDataStr(wxString value, wxDC *pDc);

	void SetValueText(CSCText* pText) {m_Value = pText;};
	CSCText* GetValueText() {return m_Value;};

protected:
	virtual void LayoutValue(wxDC *pDc);

protected:
	CSCText* m_Value;
	unsigned char m_ucLabValLayouts;
};



//###############################################################################
//-------------------------------------------------------------------------------
//              CSCWire
//-------------------------------------------------------------------------------
class CSCWire  
{
public:
	CSCWire(wxCoord x1, wxCoord y1, wxCoord x2, wxCoord y2);
	CSCWire(int n, wxPoint points[], wxCoord xoffset = 0, wxCoord yoffset = 0);

	virtual ~CSCWire();

	virtual void Draw();

protected:
	int m_nElement;
	CSCDcElement* m_pDcElement;
};


//-------------------------------------------------------------------------------
//              CSCPort
//-------------------------------------------------------------------------------

class CSCPort : public CSCBlock, public CSCBlkLabel
{
public:
	CSCPort(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);
	CSCPort(const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCPort();

	virtual void Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);
	
	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};


	enum EPortMetrics
	{

		FIGURES = 2,
		LABELS = 1,

		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		CIRCLE_RADIUS =  3,

		LINE_LENGTH = FOOT,


		CONNECTIONS = 1,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};
//-------------------------------------------------------------------------------
//              CSCPortClr
//-------------------------------------------------------------------------------

class CSCPortClr : public CSCPort
{
public:
	static void InitBrush();

private:
	static wxBrush sm_Brush;

public:
	CSCPortClr(const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual void Draw();
};


//-------------------------------------------------------------------------------
//              CSCPmuModule
//-------------------------------------------------------------------------------

class CSCPmuModule : public CSCBlkLabel, public CSCBlock
{
public:
	CSCPmuModule(ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCPmuModule();

	void Create(ELabelLayout eLabelLayout, CSCBlock::EBlockStyle eStyle=CSCBlock::ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	enum ESwitchMetrics
	{
		FIGURES = 7,
		LABELS = 1,
		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		LINE_LENGTH = FOOT,

		CONNECT_OFF = 3,
		RECT_HEIGHT = CONNECTION_STEP*3 + CONNECT_OFF*2,
		RECT_WIDTH = RECT_HEIGHT/2,

		CONNECTIONS = 6
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual int LabelCount() {return LABELS;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};


//-------------------------------------------------------------------------------
//              CSCOnChipTerm
//-------------------------------------------------------------------------------

class CSCOnChipTerm : public CSCBlock
{

public:
	CSCOnChipTerm(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCOnChipTerm();
	void Create(EBlockStyle eStyle);
	enum EModuleMetrics
	{
		FIGURES = 4,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		CONNECTIONS = 3,

		PEN_WIDTH = 1,
	
		LINE_LENGTH = FOOT,

		BASE_HALF = 4,

	};

	virtual int FigureCount() {return ElementCount();};
	virtual int ElementCount() { return ELEMENTS;}; 
	

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCOneShotModule
//-------------------------------------------------------------------------------

class CSCOneShotModule : public CSCBlkLabel, public CSCBlock
{
public:
	CSCOneShotModule(ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCOneShotModule();

	void Create(ELabelLayout eLabelLayout, CSCBlock::EBlockStyle eStyle=CSCBlock::ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	enum EOneShotModuleMetrics
	{
		FIGURES = 3,
		LABELS = 1,
		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		LINE_LENGTH = FOOT,

		PLG_BASE_HALF = 5,

		CONNECTIONS = 2,

	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual int LabelCount() {return LABELS;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};


/*
class CSCBlcTest : public CSCBlock
{
public:
	CSCBlcTest(EBlockStyle eStyle=ORIGIN);
	CSCBlcTest(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCBlcTest();

	void Create(EBlockStyle eStyle);

	enum EBlcTestMetrics
	{
		ELEMENTS = 3,
		PLG_PNT_COUNT = 4,
		PLG_SIDE = 2
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return ElementCount();};
//	virtual wxCoord ConnectX(int iConnectInd);
//	virtual wxCoord ConnectY(int iConnectInd);

//	virtual void Draw(wxDC* pDc);
	virtual void Draw();
};
*/


//-------------------------------------------------------------------------------
//              CSCDelay
//-------------------------------------------------------------------------------

class CSCDelay : public CSCBlock
{
public:
	enum EDelayType
	{
		NO_BUS = 0,
		TOP_BUS,
		BOTTOM_BUS,
	};
	CSCDelay(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, EDelayType eType=NO_BUS);

	virtual ~CSCDelay();
	void Create(EBlockStyle eStyle);
	
	enum EDelayMetrics
	{
		FIGURES = 8,
		ELEMENTS = FIGURES, 
		CONNECTIONS = 3,

		PEN_WIDTH = 1,

		LINE_LENGTH = FOOT,

		PLG_BASE_HALF = 7,
		PLG_PNT_COUNT = 3,
		
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() {return FIGURES;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	virtual void Draw();

private:
	EDelayType m_eBusType;
};

//-------------------------------------------------------------------------------
//              CSCDac
//-------------------------------------------------------------------------------

class CSCDac : public CSCHitBlock, public CSCCircuitId, public CSCBlkLabelValue
{
public:
	void InitPen();

protected:
	static wxPen sm_Pen;

public:
	virtual EBlockType BlockType(){return BLK_DAC;};
	CSCDac (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);
	CSCDac (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	CSCDac (int iDacId, const char* label, ELabelLayout eLabelLayout, const char* value, EValueLayout eValueLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCDac();

	void Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN, EValueLayout eValueLayout=VAL_BOTTOM);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};

	enum EDacMetrics
	{
		FIGURES = 2,
		LABELS = 2,

		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,

		PLG_PNT_COUNT = 5,

		PLG_HEIGTH_HALF = 4,

		CONNECTIONS = 1,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	
	virtual void Draw();

   void SetIntValue(unsigned int uiValue, const char* pchValue, wxDC *pDc);
   unsigned int GetIntValue(){return m_uiValue;};

private:
   unsigned int m_uiValue;

};

//-------------------------------------------------------------------------------
//              CSCDac0
//-------------------------------------------------------------------------------

class CSCDac0 : public CSCHitBlock, public CSCCircuitId, public CSCBlkValue
{

public:
	virtual EBlockType BlockType(){return BLK_DAC;};
	CSCDac0 (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, bool bGain = false, bool bBig = false);
	virtual ~CSCDac0();

	void Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN, bool bBig = false);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	virtual void Draw();
	
	enum EDac0Metrics
	{
		FIGURES = 5,
		LABELS = 1,

		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,


		PLG_PNT_COUNT = 5,


		PLG_HEIGTH_HALF = 22,


		CONNECTIONS = 2,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	
   void SetValue(double dValue, const char* pchValue);
   double GetValue(){return m_dValue;};
   wxString GetLabelText();

private:
   double m_dValue;
	bool m_bGain;
};

//-------------------------------------------------------------------------------
//              CSCDacClr
//-------------------------------------------------------------------------------

class CSCDacClr : public CSCDac
{
public:
	void InitBrush();

private:
	static wxBrush sm_Brush;

public:
	CSCDacClr (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCComparator
//-------------------------------------------------------------------------------

class CSCComparator : public CSCBlock
{
public:
	CSCComparator(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCComparator();
	void Create(EBlockStyle eStyle);
	enum EComparatorMetrics
	{

		FIGURES = 7,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,

		PLG_PNT_COUNT = 3,

		PLG_BASE_HALF = CONNECTION_STEP - 1,

		PLG_HEIGHT = (PLG_BASE_HALF << 1),
		PLG_WIDTH =  PLG_HEIGHT,

		CONNECT_OFF = 3,

		WING = 1,
		SIGN_OFF_X = 2,
		SIGN_OFF_Y = 4,
		
//		WIDTH = PLG_WIDTH + (LINE_LENGTH << 1),
//		HEIGHT = PLG_HEIGHT,

		CONNECTIONS = 3,


	};
	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCComparator0
//-------------------------------------------------------------------------------

class CSCComparator0 : public CSCBlock
{
public:
	CSCComparator0(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, const char* label=NULL, bool bBig=false);
	virtual ~CSCComparator0();
	void Create(EBlockStyle eStyle, const char* label=NULL, bool bBig=false);

	enum EComparator0Metrics
	{

		FIGURES = 8,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,

		PLG_PNT_COUNT = 3,

		PLG_BASE_HALF = 16,

		CONNECT_OFF = 3,

		WING = 1,
		SIGN_OFF_X = 2,
		SIGN_OFF_Y = 6,
		
		CONNECTIONS = 3,

	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCComparator1
//-------------------------------------------------------------------------------

class CSCComparator1 : public CSCBlock
{
public:
	CSCComparator1(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCComparator1();
	void Create(EBlockStyle eStyle);

	enum EComparator1Metrics
	{

		FIGURES = 4,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,

		PLG_PNT_COUNT = 3,

		PLG_BASE_HALF = 16,

		CONNECT_OFF = 3,
		
		CONNECTIONS = 3,

	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCDiffOutput
//-------------------------------------------------------------------------------

class CSCDiffOutput : public CSCBlock
{
public:
	CSCDiffOutput(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCDiffOutput();
	
	void Create(EBlockStyle eStyle);
	
	enum EBufferMetrics
	{
		FIGURES = 7,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,
		BUS_PEN_WIDTH = 3,

		PLG_PNT_COUNT = 3,

		LINE_LENGTH = FOOT,

		PLG_BASE_HALF = CONNECTION_STEP - 1,

		CONNECTIONS = 5,

		CONNECT_OFF = 3,

		CIRCLE_RADIUS =  1,
	};
	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	virtual void Draw();
};



//-------------------------------------------------------------------------------
//              CSCMultiplexer
//-------------------------------------------------------------------------------

class CSCMultiplexer : public CSCBlock
{
public:
	void InitPen();

protected:
	static wxPen sm_Pen;

public:
	CSCMultiplexer(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCMultiplexer();
	void Create(EBlockStyle eStyle);
	enum EMultiplexerMetrics
	{
		FIGURES = 4,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		PLG_BASE_HALF = 4,


		PEN_WIDTH = 1,

		BASE_X = FOOT, 
		BASE_Y = 0,
		LINE_LENGTH = FOOT,
		PLG_PNT_COUNT = 7,
		CONNECTIONS = 3,
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	//virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCDriver1
//-------------------------------------------------------------------------------

class CSCDriver1 : public CSCBlock
{
public:
	CSCDriver1(EBlockStyle eStyle=ORIGIN);
	CSCDriver1(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCDriver1();
	
	void Create(EBlockStyle eStyle);
	
	enum EDriverMetrics
	{
		FIGURES = 8, 
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,
		CONNECT_OFF = 3,

		LINE_LENGTH = FOOT,
		PLG_PNT_COUNT = 3,
		PLG_BASE_HALF = CONNECTION_STEP - 1,

		VERT_FOOT_LEN = 4,

		CONNECTIONS = 7,
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
//	virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCDriverVn
//-------------------------------------------------------------------------------

class CSCDriverVn : public CSCDriver1
{
public:
	CSCDriverVn(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	
	void Create(EBlockStyle eStyle);
	
	enum EDriverVnMetrics
	{
		FIGURES = 7, 

		ELEMENTS = FIGURES, 

		CONNECTIONS = 6,
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
//	virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCBusWidth
//-------------------------------------------------------------------------------

class CSCBusWidth : public CSCBlock, public CSCBlkLabel
{
public:
	CSCBusWidth (const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCBusWidth();
	
	void Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};


	enum EBusWidthMetrics
	{
		FIGURES = 4,
		LABELS = 1,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,

		LINE_LENGTH = FOOT,

		CONNECTIONS = 2,
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
//	virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCSwitch
//-------------------------------------------------------------------------------

class CSCSwitch : public CSCHitBlock, public CSCBlkLabel, public CSCCircuitId, public CSCSwitchBase
{
public:
	void InitPen();

protected:
	static wxPen sm_Pen;

public:
	virtual EBlockType BlockType(){return BLK_SWITCH;};
	CSCSwitch(int iSwitchId, const char* strLabel, EState eState, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCSwitch();

	void Create(const char* strLabel, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	enum ESwitchMetrics
	{
		FIGURES = 5,
		LABELS = 1,
		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		BASE_X = 0,
		BASE_Y = 7,
		LINE_LENGTH = FOOT,

		PLG_PNT_COUNT = 4, 
		PLG_BASE_HALF = 1,

		CONNECTIONS = 2,

	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual int LabelCount() {return LABELS;};

	virtual void Draw();
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	virtual CSCBlock* HitTest(const wxPoint& point);
};

//-------------------------------------------------------------------------------
//              CSCSwitch2
//-------------------------------------------------------------------------------

class CSCSwitch2 : public CSCHitBlock, public CSCCircuitId, public CSCSwitchBase
{
public:
	virtual EBlockType BlockType(){return BLK_SWITCH;};
	CSCSwitch2(int iSwitchId, EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCSwitch2();

	void Create(EBlockStyle eStyle=ORIGIN);

	enum ESwitchMetrics
	{
		FIGURES = 4,
		LABELS = 0,
		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		BASE_X = 0,
		BASE_Y = 7,
		LINE_LENGTH = FOOT,

		PLG_PNT_COUNT = 4, 
		PLG_BASE_HALF = 1,

		CONNECTIONS = 2,

	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual int LabelCount() {return LABELS;};

	virtual void Draw();
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	virtual CSCBlock* HitTest(const wxPoint& point);
};

//-------------------------------------------------------------------------------
//              CSCSwitch1
//-------------------------------------------------------------------------------

class CSCSwitch1 : public CSCHitBlock, public CSCCircuitId, public CSCSwitchBase
{
public:
	virtual EBlockType BlockType(){return BLK_SWITCH;};
	CSCSwitch1(int iSwitchId, EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCSwitch1();

	void Create(EBlockStyle eStyle=ORIGIN);

	enum ESwitch1Metrics
	{
		FIGURES = 8,
		LABELS = 0,
		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		BASE_X = 0,
		BASE_Y = 7,
		LINE_LENGTH = FOOT,

		PLG_PNT_COUNT = 4, 
		PLG_BASE_HALF = 1,

		CONNECTIONS = 3,
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual int LabelCount() {return LABELS;};

	virtual void Draw();
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};


//-------------------------------------------------------------------------------
//              CSCIntersection
//-------------------------------------------------------------------------------

class CSCIntersection : public CSCBlock
{
public:
	CSCIntersection(wxCoord x, wxCoord y, bool bCenterCoord = false);
	virtual ~CSCIntersection();
	
	enum EIntersectionMetrics
	{
		FIGURES = 1,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,

		PLG_PNT_COUNT = 4,

		PLG_BASE_HALF = 1,

		CONNECTIONS = 1
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	
	void Create();
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout=BASE_XY);
};

//-------------------------------------------------------------------------------
//              CSCDriverD
//-------------------------------------------------------------------------------

class CSCDriverD : public CSCBlock
{
public:
	CSCDriverD(EBlockStyle eStyle=ORIGIN);
	CSCDriverD(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCDriverD();
	
	void Create(EBlockStyle eStyle);
	
	enum EDriverMetrics
	{
		FIGURES = 9, 
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,
		CONNECT_OFF = 3,

		LINE_LENGTH = FOOT,
		PLG_PNT_COUNT = 3,
//		PLG_BASE_HALF = CONNECTION_STEP - 1,
		PLG_BASE = CONNECT_OFF* 2 + CONNECTION_STEP * 2,

		VERT_FOOT_LEN = 4,

		CONNECTIONS = 8,
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCXor
//-------------------------------------------------------------------------------

class CSCXor : public CSCBlock
{
public:
	CSCXor(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCXor();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 6,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		ARC_START = -90,
		ARC_END = 90,

		PEN_WIDTH = 1,
		CONNECT_OFF = 3,
		ELLIPSE_HEIGTH_HALF = CONNECTION_STEP - 1,
		


		LINE_LENGTH = FOOT,


		CONNECTIONS = 3,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 

//	virtual void Draw(wxDC* pDc);
	virtual void Draw();


	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	wxBrush m_pBrush;
};

//-------------------------------------------------------------------------------
//              CSCOr
//-------------------------------------------------------------------------------

class CSCOr : public CSCBlock
{
public:
	CSCOr(EBlockStyle eStyle=ORIGIN);
	CSCOr(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCOr();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EOrMetrics
	{

		FIGURES = 5,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		ARC_START = -90,
		ARC_END = 90,
		
		PEN_WIDTH = 1,
		CONNECT_OFF = 3,
		ELLIPSE_HEIGTH_HALF = CONNECTION_STEP - 1,
		


		LINE_LENGTH = FOOT,


		CONNECTIONS = 3,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	wxBrush m_pBrush;
};

//-------------------------------------------------------------------------------
//              CSCOrXIn
//-------------------------------------------------------------------------------

class CSCOrXIn : public CSCBlock
{
public:
	CSCOrXIn(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, 
						EBlockStyle eStyle=ORIGIN, unsigned int uiInCount=2);

	virtual ~CSCOrXIn();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EOrXInMetrics
	{
		ARC_START = -90,
		ARC_END = 90,
		
		PEN_WIDTH = 1,
		CONNECT_OFF = 3,
		ELLIPSE_HEIGTH_HALF = CONNECTION_STEP - 1,

		LINE_LENGTH = FOOT
	};

	virtual int FigureCount();
	virtual int ElementCount() { return FigureCount(); };


	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

protected:
	unsigned int m_uiInCount;

};

//-------------------------------------------------------------------------------
//              CSCAndXIn
//-------------------------------------------------------------------------------

class CSCAndXIn : public CSCBlock
{
public:
	CSCAndXIn(wxCoord x, wxCoord y, EBaseLayout eBaseLayout,
		EBlockStyle eStyle=ORIGIN, unsigned int uiInCount=2);

	virtual ~CSCAndXIn();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EAndXInMetrics
	{
		ARC_START = -90,
		ARC_END = 90,

		CONNECT_OFF = 3,
		ELLIPSE_HEIGTH_HALF = CONNECTION_STEP - 1,

		LINE_LENGTH = FOOT
	};

	virtual int FigureCount();
	virtual int ElementCount() { return FigureCount(); };


	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

protected:
	unsigned int m_uiInCount;
};

//-------------------------------------------------------------------------------
//              CSCAnd2Inv1I
//-------------------------------------------------------------------------------

class CSCAnd2Inv1I : public CSCBlock
{
public:
	CSCAnd2Inv1I(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCAnd2Inv1I();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 8,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		ARC_START = -90,
		ARC_END = 90,

		PEN_WIDTH = 1,
		CONNECT_OFF = 3,
		ELLIPSE_HEIGTH_HALF = CONNECTION_STEP,
		CIRCLE_RADIUS =  1,
		


		LINE_LENGTH = FOOT,


		CONNECTIONS = 4,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 


	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

//	wxBrush m_pBrush;
};

//-------------------------------------------------------------------------------
//              CSCAnd
//-------------------------------------------------------------------------------

class CSCAnd : public CSCBlock
{
public:
	CSCAnd(EBlockStyle eStyle=ORIGIN);
	CSCAnd(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCAnd();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 5,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		ARC_START = -90,
		ARC_END = 90,

		PEN_WIDTH = 1,
		CONNECT_OFF = 3,
		ELLIPSE_HEIGTH_HALF = CONNECTION_STEP,

		LINE_LENGTH = FOOT,

		CONNECTIONS = 3,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 


	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCAnd1Inv1I
//-------------------------------------------------------------------------------

class CSCAnd1Inv1I : public CSCBlock
{
public:
	CSCAnd1Inv1I(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCAnd1Inv1I();

	void InitBrush();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 6,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		ARC_START = -90,
		ARC_END = 90,

		PEN_WIDTH = 1,
		CONNECT_OFF = 3,
		ELLIPSE_HEIGTH_HALF = CONNECTION_STEP,

		CIRCLE_RADIUS =  1,

		LINE_LENGTH = FOOT,

		CONNECTIONS = 3,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 

	void Draw();
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

private:
	static wxBrush sm_Brush;
};

//-------------------------------------------------------------------------------
//              CSCAmplifier
//-------------------------------------------------------------------------------

class CSCAmplifier : public CSCBlock
{
public:
	CSCAmplifier(EBlockStyle eStyle=ORIGIN, bool bLarge=false);
	CSCAmplifier(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, bool bLarge=false);

	virtual ~CSCAmplifier();

	void Create(EBlockStyle eStyle, bool bLarge);
	enum EAmplifierMetrics
	{

		FIGURES = 3,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		PLG_BASE_HALF = 3,
		PLG_PNT_COUNT = 3,

		PEN_WIDTH = 1,
		CONNECT_OFF = 3,

		LINE_LENGTH = FOOT,


		CONNECTIONS = 2,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 

	wxCoord Width();
	wxCoord Hight(); 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCAmplifier0
//-------------------------------------------------------------------------------

class CSCAmplifier0 : public CSCBlock
{
public:
	CSCAmplifier0(EBlockStyle eStyle=ORIGIN, const char* label=NULL);
	CSCAmplifier0(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, const char* label=NULL);
	virtual ~CSCAmplifier0();
	void Create(EBlockStyle eStyle, const char* label=NULL);

	enum EAmplifier0Metrics
	{

		FIGURES = 4,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,

		PLG_PNT_COUNT = 3,

		PLG_BASE_HALF = 16,
		
		CONNECTIONS = 2,

	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCInverter
//-------------------------------------------------------------------------------

class CSCInverter : public CSCBlock
{
public:
	CSCInverter(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCInverter();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 4,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		PLG_BASE_HALF = 3,
		PLG_PNT_COUNT = 3,

		PEN_WIDTH = 1,
		CONNECT_OFF = 3,

		LINE_LENGTH = FOOT,

		CONNECTIONS = 2,

		CIRCLE_RADIUS =  1,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	wxBrush m_pBrush;
};

//-------------------------------------------------------------------------------
//              CSCOr3In
//-------------------------------------------------------------------------------

class CSCOr3In : public CSCBlock
{
public:
	CSCOr3In(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCOr3In();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 8,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,

		
		ARC_START = -90,
		ARC_END = 90,

		WING_ARC_START1 = - 90,
		WING_ARC_END1 = 0,

		WING_ARC_START2 =  0,
		WING_ARC_END2 = 90,


		PEN_WIDTH = 1,
		CONNECT_OFF = 3,
		WING_RADIUS = 4,
		ELLIPSE_HEIGTH_HALF = CONNECTION_STEP - 1,
		


		LINE_LENGTH = FOOT,


		CONNECTIONS = 4,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 

	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

//	wxBrush m_pBrush;
};

//----------------------------------------
//	CENTRAL RESOURCES
//----------------------------------------

//-------------------------------------------------------------------------------
//              CSCResistor
//-------------------------------------------------------------------------------

class CSCResistor : public CSCBlock
{
public:
	CSCResistor(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCResistor();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 3,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,

		HEIGTH_HALF = 2,
		HORIZ_STEP = 2,

		RES_PNT_COUNT = 8,

	
		PEN_WIDTH = 1,
		
		LINE_LENGTH = FOOT,


		CONNECTIONS = 2,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 

//	void Draw();
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCResistor0
//-------------------------------------------------------------------------------

class CSCResistor0 : public CSCHitBlock, public CSCCircuitId, public CSCRegisterBase, public CSCBlkLabel
{
public:
	virtual EBlockType BlockType(){return BLK_RESISTOR;};

	CSCResistor0(int iResistorId, bool bState, const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCResistor0();

	virtual void Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);
	
	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout=CSCBlock::BASE_XY) {CSCBlkLabel::Place(x, y, eBaseLayout);};

	virtual void Draw();

	enum EPortMetrics
	{

		FIGURES = 3,
		LABELS = 1,

		ELEMENTS = FIGURES + LABELS,

		HEIGTH_HALF = 2,
		HORIZ_STEP = 2,

		RES_PNT_COUNT = 8,

	
		PEN_WIDTH = 1,
		
		LINE_LENGTH = FOOT,


		CONNECTIONS = 2,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCResistor1
//-------------------------------------------------------------------------------

class CSCResistor1 : public CSCHitBlock, public CSCCircuitId, public CSCRegisterBase, public CSCBlkLabel
{
public:
	virtual EBlockType BlockType(){return BLK_RESISTOR;};
	CSCResistor1(int iResistorId, bool bState, const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCResistor1();

	virtual void Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);
	
	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout=CSCBlock::BASE_XY) {CSCBlkLabel::Place(x, y, eBaseLayout);};

	virtual void Draw();

	enum EResistor1Metrics
	{

		FIGURES = 3,
		LABELS = 1,

		ELEMENTS = FIGURES + LABELS,

		HEIGTH_HALF = 3,
		RECT_WIDTH = 13,

	
		PEN_WIDTH = 1,
		
		LINE_LENGTH = FOOT,


		CONNECTIONS = 2,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCGround
//-------------------------------------------------------------------------------

class CSCGround : public CSCBlock
{
public:
	CSCGround(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCGround();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 5,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,

		HORIZ_STEP = 1,
		BASE_HORIZ_LINE = 6,

		PEN_WIDTH = 1,
		
		LINE_LENGTH = FOOT,


		CONNECTIONS = 1,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 

//	void Draw();
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

};


//-------------------------------------------------------------------------------
//              CSCBaseRelay
//-------------------------------------------------------------------------------

class CSCBaseRelay : public CSCHitBlock, public CSCSwitchState
{
public:
	CSCBaseRelay();
	CSCBaseRelay(int RelayWidth, EBlockStyle eStyle=ORIGIN);
	
	virtual EBlockType BlockType(){return BLK_RELAY;};

	virtual ~CSCBaseRelay();

	virtual void Draw(EState state);

	void Create(EBlockStyle eStyle=ORIGIN);
	enum ERelayMetrics
	{

		FIGURES = 4,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,

		PEN_WIDTH = 1,
		
		LINE_LENGTH = FOOT,


		CONNECTIONS = 2,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

protected:
	int m_iRelayWidth;
};

//-------------------------------------------------------------------------------
//              CSCRelay
//-------------------------------------------------------------------------------

class CSCRelay : public CSCBaseRelay, public CSCCircuitId, public CSCSwitchBase
{
public:

	CSCRelay();
	CSCRelay(int RelayWidth, int iRlyIndx, EState eState, EBlockType eType, EBlockStyle eStyle=ORIGIN);
	CSCRelay(int RelayWidth, int iRlyIndx, EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockType eType, EBlockStyle eStyle=ORIGIN );
	virtual ~CSCRelay();
	
	virtual EBlockType BlockType(){return m_eType;};


	void SetName(wxString strName) {m_strName = strName;};
	const wxString& GetName(){return m_strName;};
	int RlyIndx() { return m_iRlyIndx;}
	
private:
	EBlockType m_eType;
	wxString m_strName;
	int m_iRlyIndx;
};

//-------------------------------------------------------------------------------
//              CSCParallelRelay
//-------------------------------------------------------------------------------

class CSCParallelRelay : public CSCHitBlock, public CSCCircuitId, public CSCSwitchBase
{
public:
	CSCParallelRelay(int iCircuitId, int iRelayWidth, int iRelayCount, EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, EBlockType eType = BLK_PARALLEL_RELAY);

	virtual EBlockType BlockType(){return m_eType;};

	virtual ~CSCParallelRelay();



	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 5,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,

		VERT_STEP = 8,

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,

		CONNECTIONS = 6,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 


	void Draw();
	void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout);
	
	int GetRelayCnt(){return m_iRelayCnt;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

protected:
	CSCBaseRelay** m_parrBlockElement;
private:
	int m_iVertStep;
	int m_iRelayWidth;
	int m_iRelayCnt;
	EBlockType m_eType;
};

//-------------------------------------------------------------------------------
//              CSCGroupRelay
//-------------------------------------------------------------------------------

class CSCGroupRelay : public CSCBlock, public CSCSwitchState
{
public:

	CSCGroupRelay(int iRelayWidth, int iRelayCount, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, EBlockType eType = BLK_RELAY);

	virtual EBlockType BlockType(){return m_eType;};

	virtual ~CSCGroupRelay();


	void Create(EBlockStyle eStyle=ORIGIN);
	enum EPortMetrics
	{

		FIGURES = 1,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,

		VERT_STEP = 8,



		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,

		CONNECTIONS = 16,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 


	void Draw();
	void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout);
	
	virtual int GetRelayCnt(){return m_iRelayCnt;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	virtual CSCBlock* HitTest(const wxPoint& point);
	void SetRelayCircuitId(int iRly, int iRelayId){m_parrBlockElement[iRly]->SetCircuitId(iRelayId);};
	void SetRelayName(int iRly, const char* pstrName){m_parrBlockElement[iRly]->SetName(pstrName);};

	void SetRelayState(int iRly, EState eState) {m_parrBlockElement[iRly]->SetState(eState);};
	EState GetRelayState(int iRly) {return m_parrBlockElement[iRly]->GetState();};

	CSCBlock* GetRelayBlkPtr(int iRly) { return m_parrBlockElement[iRly]; }

protected:
	CSCRelay** m_parrBlockElement;

private:
	int m_iVertStep;
	int m_iRelayWidth;
	int m_iRelayCnt;
	EBlockType m_eType;
};

//-------------------------------------------------------------------------------
//              CSCCentralDac
//-------------------------------------------------------------------------------

class CSCCentralDac : public CSCHitBlock, public CSCCircuitId, public CSCBlkValue
{

public:
	virtual EBlockType BlockType(){return BLK_CENTRAL_DAC;};
	CSCCentralDac (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);
	CSCCentralDac (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCCentralDac();

	void Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	enum EDacMetrics
	{
		FIGURES = 2,
		LABELS = 2,

		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,


		PLG_PNT_COUNT = 3,


		PLG_HEIGTH_HALF = 20,


		CONNECTIONS = 1,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	
	virtual void Draw();

   void SetValue(unsigned int uiValue, const char* pchValue);
   unsigned int GetValue(){return m_uiValue;};

private:
   unsigned int m_uiValue;
};

//-------------------------------------------------------------------------------
//              CSCCentralADC
//-------------------------------------------------------------------------------

class CSCCentralADC : public CSCHitBlock, public CSCCircuitId, public CSCBlkValue
{

public:
	virtual EBlockType BlockType(){return BLK_CENTRAL_ADC;};
	CSCCentralADC (int iAdcId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCCentralADC();

	void Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};

	enum EDacMetrics
	{
		FIGURES = 2,
		LABELS = 2,

		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,

		RECT_HEIGHT = 40,
		RECT_WIDTH = 65,


		CONNECTIONS = 1,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	
	virtual void Draw();

   void SetValue(unsigned int uiValue, const char* pchValue);
   unsigned int GetValue(){return m_uiValue;};

private:
   unsigned int m_uiValue;
};


//-------------------------------------------------------------------------------
//              CSCTextBlock
//-------------------------------------------------------------------------------

class CSCTextBlock : public CSCBlock
{
public:
	enum ETextLayout
	{
		TXT_TOP_LEFT,
		TXT_TOP_RIGHT,
		TXT_BOTTOM_LEFT,
		TXT_BOTTOM_RIGHT,
		TXT_CENTER,
		TXT_TOP_CENTER,
		TXT_BOTTOM_CENTER,
		TXT_LEFT_CENTER,
		TXT_RIGHT_CNETER
	};
	
	CSCTextBlock(){};
	CSCTextBlock(const char* label, wxCoord x, wxCoord y, ETextLayout eTxtLayout = TXT_TOP_LEFT, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCTextBlock();
	
	enum EIntersectionMetrics
	{
		FIGURES = 1,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};

   void ChangeLabel(const char* label, ETextLayout eTxtLayout = TXT_TOP_LEFT);

   void SetString(const char* label);
   const char* GetString();

};

//-------------------------------------------------------------------------------
//              CSCMux
//-------------------------------------------------------------------------------

class CSCMux : public CSCBlock, public CSCSwitchBase
{
public:
	void InitPen();

protected:
	static wxPen sm_Pen;

public:
	CSCMux(EState eState, EBlockStyle eStyle=ORIGIN, bool ConnectLeft = TRUE);
	CSCMux(EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, bool ConnectLeft = TRUE);
	virtual ~CSCMux();
	void Create(EBlockStyle eStyle);
	enum EMultiplexerMetrics
	{
		FIGURES = 10,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		PLG_BASE_HALF = 4,


		PEN_WIDTH = 1,

		BASE_X = FOOT, 
		BASE_Y = 0,
		LINE_LENGTH = FOOT,
		PLG_PNT_COUNT = 7,
		CONNECTIONS = 4,
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	virtual void Draw();
protected:
	bool m_bConnectLeft;
};

//-------------------------------------------------------------------------------
//              CSCMuxClr
//-------------------------------------------------------------------------------

class CSCMuxClr : public CSCMux
{
public:
	void InitBrush();

private:
	static wxBrush sm_Brush;

public:
	CSCMuxClr(EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, bool ConnectLeft = TRUE);
	virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCCpuReg
//-------------------------------------------------------------------------------

class CSCCpuReg : public CSCHitBlock, public CSCBlkLabel, public CSCCircuitId, public CSCRegisterBase
{
public:
	void InitPen();

protected:
	static wxPen sm_Pen;

public:
	virtual EBlockType BlockType(){return m_BlockType;};

	CSCCpuReg(int iSwitchId, const char* strLabel, bool bState, ELabelLayout eLabelLayout, EBlockType eBlkType, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCCpuReg();

	void Create(const char* strLabel, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	enum ESwitchMetrics
	{
		FIGURES = 2,
		LABELS = 1,
		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		BASE_X = 0,
		BASE_Y = 7,
		LINE_LENGTH = FOOT,

		PLG_PNT_COUNT = 4, 
		PLG_BASE_HALF = 2,

		CONNECTIONS = 1,

	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual int LabelCount() {return LABELS;};

	virtual void Draw();
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	wxPen m_pPen;
	wxBrush m_pBrush;
	EBlockType m_BlockType;


	virtual CSCBlock* HitTest(const wxPoint& point);
};

//-------------------------------------------------------------------------------
//              CSCPpmuComp
//-------------------------------------------------------------------------------

class CSCPpmuComp : public CSCBlock
{
public:
	CSCPpmuComp(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCPpmuComp();
	void Create(EBlockStyle eStyle);
	enum EComparatorMetrics
	{

		FIGURES = 8,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 
		PEN_WIDTH = 1,

		PLG_PNT_COUNT = 3,

		PLG_BASE_HALF = CONNECTION_STEP - 1,

		PLG_HEIGHT = (PLG_BASE_HALF << 1),
		PLG_WIDTH =  PLG_HEIGHT,

		CONNECT_OFF = 3,

		WING = 1,
		SIGN_OFF_X = 2,
		SIGN_OFF_Y = 4,
		
//		WIDTH = PLG_WIDTH + (LINE_LENGTH << 1),
//		HEIGHT = PLG_HEIGHT,

		CONNECTIONS = 4,


	};
	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCCpuBusBlue
//-------------------------------------------------------------------------------

class CSCCpuBusBlue : public CSCHitBlock, public CSCCircuitId, public CSCBlkLabelValue
{

public:
	virtual EBlockType BlockType(){return BLK_CPU_BUS;};
	CSCCpuBusBlue (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);
	CSCCpuBusBlue (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	CSCCpuBusBlue (int iDacId, const char* label, ELabelLayout eLabelLayout, const char* value, EValueLayout eValueLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCCpuBusBlue();

	void Create(const char* label, const char* value, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN, EValueLayout eValueLayout=VAL_BOTTOM);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	enum EDacMetrics
	{
		FIGURES = 2,
		LABELS = 2,

		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,


		PLG_PNT_COUNT = 4,

		PLG_HEIGTH_HALF = 3,



		CONNECTIONS = 1,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	
	virtual void Draw();
	wxPen m_pPen;
	wxBrush m_pBrush; 

   void SetIntValue(unsigned int uiValue, const char* pchValue, wxDC *pDc);
   unsigned int GetIntValue(){return m_uiValue;};

private:
   unsigned int m_uiValue;

};

//-------------------------------------------------------------------------------
//              CSCCpuBusRed
//-------------------------------------------------------------------------------

class CSCCpuBusRed : public CSCCpuBusBlue
{
public:
	CSCCpuBusRed (int iDacId, const char* label, const char* value, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCExternalSignal
//-------------------------------------------------------------------------------

class  CSCExternalSignal : public CSCBlock
{
	public:
	CSCExternalSignal( const char* label, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle = ORIGIN );
	~CSCExternalSignal();

	void Create(const char* label, EBlockStyle eStyle=ORIGIN);
	virtual void Draw();

	enum EDacMetrics
	{
		FIGURES = 3,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,

		CONNECTIONS = 1,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

};

//-------------------------------------------------------------------------------
//              CSCVenusSwitch
//-------------------------------------------------------------------------------

class CSCVenusSwitch : public CSCHitBlock, public CSCBlkLabelValue, public CSCCircuitId
{
public:
	virtual EBlockType BlockType(){return BLK_VENUS_SWITCH;};
	CSCVenusSwitch(int iSwitchId, const char* strLabel, char* strValue, CSCSwitchState::EState eState, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCVenusSwitch();

	void InitPen();

	void Create(const char* strLabel, char* strValue, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN, EValueLayout eValueLayout=VAL_BOTTOM);

	virtual wxCoord BaseX(){return CSCBlkLabelValue::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabelValue::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabelValue::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabelValue::BaseHeight();};  
   virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabelValue::Place(x, y, eBaseLayout);};

   CSCBlock* HitTest(const wxPoint& point);

	void SetState(int iState);
   int GetState() { return m_iState;};

	enum ESwitchMetrics
	{
		FIGURES = 5,
		LABELS = 2,
		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		BASE_X = 0,
		BASE_Y = 7,
		LINE_LENGTH = FOOT,

		PLG_PNT_COUNT = 4, 
		PLG_BASE_HALF = 1,

		CONNECTIONS = 2,

	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual int LabelCount() {return LABELS;};

	virtual void Draw();
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

protected:
	static wxPen sm_Pen;
	int m_iState;

};


//-------------------------------------------------------------------------------
//              CSCClampsModule
//-------------------------------------------------------------------------------

class CSCClampsModule : public CSCBlkLabel, public CSCBlock
{
public:
	CSCClampsModule(const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCClampsModule();

	void Create(const char* label, ELabelLayout eLabelLayout, CSCBlock::EBlockStyle eStyle=CSCBlock::ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	enum ESwitchMetrics
	{
		FIGURES = 5,
		LABELS = 1,
		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,

		LINE_LENGTH = FOOT,

		CONNECT_OFF = 3,
		RECT_HEIGHT = CONNECTION_STEP*4 + CONNECT_OFF*2,
		RECT_WIDTH = RECT_HEIGHT/2,

		CONNECTIONS = 4
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual int LabelCount() {return LABELS;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};


//-------------------------------------------------------------------------------
//              CSCISense
//-------------------------------------------------------------------------------

class CSCISense : public CSCBlock
{
//	DECLARE_CLASS_COUNT(CSCISense)

public:
	CSCISense(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCISense();
	void Create(EBlockStyle eStyle);
	enum EISenseMetrics
	{
		FIGURES = 5,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		CONNECTIONS = 4,

		PEN_WIDTH = 1,

		CONNECT_OFF = 3,
	
		LINE_LENGTH = FOOT,

	};

	virtual int FigureCount() {return ElementCount();};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;};
	
	virtual void Draw();
	

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCPpmuSwitch
//-------------------------------------------------------------------------------

class CSCPpmuSwitch : public CSCHitBlock, public CSCSwitchBase
{
public:
	CSCPpmuSwitch( EState eState, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	
	virtual EBlockType BlockType(){return BLK_PPMU_SWITCH;};

	virtual ~CSCPpmuSwitch();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum ERelayMetrics
	{

		FIGURES = 6,
		LABELS = 1,

		ELEMENTS = FIGURES + LABELS,

		PEN_WIDTH = 1,
		
		LINE_LENGTH = FOOT,


		CONNECTIONS = 3,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	virtual void Draw();

};

//-------------------------------------------------------------------------------
//              CSCExternalSvSignal
//-------------------------------------------------------------------------------

class  CSCExternalSvSignal : public CSCHitBlock, public CSCCircuitId, public CSCBlkLabel
{
	public:
	virtual EBlockType BlockType(){return BLK_EXTERNAL_SIGNAL;};
	CSCExternalSvSignal( int iSwitchId, const char* label, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle = ORIGIN );
	~CSCExternalSvSignal();

	void Create(const char* label, ELabelLayout eLabelLayout, EBlockStyle eStyle=ORIGIN);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};

   CSCBlock* HitTest(const wxPoint& point);

	enum EDacMetrics
	{
		FIGURES = 2,
		LABELS = 1,

		ELEMENTS = FIGURES + LABELS, 

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,

		CONNECTIONS = 1,
	};

	virtual int FigureCount() {return FIGURES;};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
	
	virtual void Draw();

   void SetState(int iState){ m_iState = iState;};
   int GetState() { return m_iState;};

private:
   wxString m_sValue;
   wxPen m_pPen;
   int m_iState;
};

//-------------------------------------------------------------------------------
//              CSCDPS16ExtDMMBlock
//-------------------------------------------------------------------------------

class CSCDPS16ExtDMMBlock : public CSCBlock
{
//	DECLARE_CLASS_COUNT(CSCDPS16ExtDMMBlock)

public:
	CSCDPS16ExtDMMBlock(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCDPS16ExtDMMBlock();
	void Create(EBlockStyle eStyle);
	
	enum ECSCDPS16ExtDMMBlockMetrics
	{
		FIGURES = 3,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		CONNECTIONS = 1,

		PEN_WIDTH = 1,

		RECT_HEIGHT = (CONNECTION_STEP << 2),
	
		LINE_LENGTH = FOOT,

	};

	virtual int FigureCount() {return ElementCount();};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCDPS163VReferenceBlock
//-------------------------------------------------------------------------------

class CSCDPS163VReferenceBlock : public CSCBlock
{
//	DECLARE_CLASS_COUNT(CSCDPS163VReferenceBlock)

public:
	CSCDPS163VReferenceBlock(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCDPS163VReferenceBlock();
	void Create(EBlockStyle eStyle);
	
	enum EDPS163VReferenceBlockMetrics
	{
		FIGURES = 4,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		CONNECTIONS = 1,

		PEN_WIDTH = 1,

		RECT_WIDTH = (CONNECTION_STEP << 1),
	
		LINE_LENGTH = FOOT,

	};

	virtual int FigureCount() {return ElementCount();};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 
	

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCDPS16DotRectBlock
//-------------------------------------------------------------------------------

class CSCDPS16DotRectBlock : public CSCBlock
{
//	DECLARE_CLASS_COUNT(CSCDPS163VReferenceBlock)

public:
	void InitPen();

protected:
	wxPen m_Pen;
	wxCoord m_TextWidth;
	wxCoord m_TextHeight;

public:
	CSCDPS16DotRectBlock(const char*  pLabel, wxCoord x, wxCoord y, wxCoord w, wxCoord h, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN, bool b=false);
	virtual ~CSCDPS16DotRectBlock();
	void Create(const char*  pLabel, wxCoord w, wxCoord h, bool b, EBlockStyle eStyle);
	
	enum EDPS163DPS16DotRectBlockMetrics
	{
		FIGURES = 2,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		CONNECTIONS = 0,

		PEN_WIDTH = 1,

	};

	virtual int FigureCount() {return ElementCount();};
	virtual int LabelCount() {return LABELS;};
	virtual int ElementCount() { return ELEMENTS;}; 

	virtual bool IsPointInBlock(wxPoint pnt);
	virtual void Draw();
};

//-------------------------------------------------------------------------------
//              CSCDPS16Arrow
//-------------------------------------------------------------------------------

class CSCDPS16Arrow : public CSCBlock
{
public:
	CSCDPS16Arrow(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCDPS16Arrow();

	void Create(EBlockStyle eStyle=ORIGIN);
	enum EDPS16ArrowMetrics
	{

		FIGURES = 3,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		PEN_WIDTH = 1,

		LINE_LENGTH = FOOT,

		CONNECTIONS = 1,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCWidgetBlk
//-------------------------------------------------------------------------------

class CSCWidgetBlk : public CSCHitBlock, public CSCBlkValue
{
public:

	enum EWidgetConnectType
	{
		NO_CONNECTION = 0,
		LEFT_CONNECTION,
		RIGHT_CONNECTION,
		TOP_CONNECTION,
		BOTTOM_CONNECTION,
		FOUR_CONNECTIONS
	};

	enum EWidgetValueLayout
	{
		LEFT_LAYOUT = 0,
		CENTER_LAYOUT,
		RIGHT_LAYOUT
	};

	virtual EBlockType BlockType(){ assert(0); return BLK_NULL; };
	CSCWidgetBlk (const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, EWidgetValueLayout eValLayout=LEFT_LAYOUT, EWidgetConnectType eConType=NO_CONNECTION, EBlockStyle eStyle=ORIGIN);
	CSCWidgetBlk (const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EWidgetValueLayout eValLayout=LEFT_LAYOUT, EWidgetConnectType eConType=NO_CONNECTION, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCWidgetBlk();

	void Create(const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, EWidgetValueLayout eValLayout, EBlockStyle eStyle);

	virtual wxCoord BaseX(){return CSCBlkLabel::BaseX();}; 
	virtual wxCoord BaseY() {return CSCBlkLabel::BaseY();};  
	virtual wxCoord BaseWidth() {return CSCBlkLabel::BaseWidth();};  
	virtual wxCoord BaseHeight() {return CSCBlkLabel::BaseHeight();};  
	virtual void Place(wxCoord x, wxCoord y, EBaseLayout eBaseLayout) {CSCBlkLabel::Place(x, y, eBaseLayout);};
	
	enum EWidgetBlkMetrics
	{
		LABELS = 1,

		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,

		RECT_HEIGHT_HALF = 6,
	};

	virtual int FigureCount();
	virtual int LabelCount() { return LABELS; };
	virtual int ElementCount() { return FigureCount() + LABELS; }; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	virtual void SetValueStr(wxString str);
	wxString GetValueStr();

private:
	EWidgetConnectType m_eConnectionType;
	CSCText* m_pTextValue;
};

//-------------------------------------------------------------------------------
//              CSCWidgetBlkCombo
//-------------------------------------------------------------------------------

class CSCWidgetBlkCombo : public CSCWidgetBlk
{
public:
	CSCWidgetBlkCombo (const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EWidgetValueLayout eValLayout=LEFT_LAYOUT, EWidgetConnectType eConType=NO_CONNECTION, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCWidgetBlkCombo();

	virtual EBlockType BlockType(){ return BLK_WIDGET_COMBO; };

	void InitCombo(wxString* pArray, int iElementCount)
	{
		m_psArray = pArray;
		m_iArrayElementsCount = iElementCount;
	};

	wxString* GetArrayPtr() { return m_psArray; };
	int GetArrayElementsCount() { return m_iArrayElementsCount; };
	void SetComboValue(int i);
	int GetComboValue() { return m_iValue; };

private:
	wxString* m_psArray;
	int m_iValue;
	int m_iArrayElementsCount;
};

//-------------------------------------------------------------------------------
//              CSCWidgetBlkDouble
//-------------------------------------------------------------------------------

class CSCWidgetBlkDouble : public CSCWidgetBlk
{
public:
	CSCWidgetBlkDouble (const char* label, const char* value, wxCoord w, ELabelLayout eLabelLayout, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EWidgetValueLayout eValLayout=LEFT_LAYOUT, EWidgetConnectType eConType=NO_CONNECTION, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCWidgetBlkDouble();

	virtual EBlockType BlockType(){ return BLK_WIDGET_DOUBLE; };
	void SetDataType(int iPrecision, wxString sMeasure);
	wxString GetMeasure() { return m_sMeasure; };
	int GetPrecision() { return m_iPrecision; };

private:
	int m_iPrecision;
	wxString m_sMeasure;
};

//-------------------------------------------------------------------------------
//              CSCVIS16VForce
//-------------------------------------------------------------------------------

class CSCVIS16VForce : public CSCBlock
{
public:
	CSCVIS16VForce(wxCoord w, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCVIS16VForce();
	void Create(wxCoord w, EBlockStyle eStyle);

	enum ECSCVIS16VForceMetrics
	{

		FIGURES = 11,
		LABELS = 0,
		ELEMENTS = FIGURES + LABELS, 
		
		PEN_WIDTH = 1,

		PLG_PNT_COUNT = 3,
		
		CONNECTIONS = 10
	};

	virtual int ElementCount() { return ELEMENTS;};
	virtual int FigureCount() { return FIGURES;};
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCClamp
//-------------------------------------------------------------------------------

class CSCClamp : public CSCBlock
{
public:
	CSCClamp(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, EBlockStyle eStyle=ORIGIN);

	virtual ~CSCClamp();

	void Create(EBlockStyle eStyle);
	enum EClampMetrics
	{

		FIGURES = 5,
		LABELS = 0,

		ELEMENTS = FIGURES + LABELS,
		
		PLG_BASE_HALF = 4,
		PLG_PNT_COUNT = 3,

		PEN_WIDTH = 1,

		LINE_LENGTH = FOOT,


		CONNECTIONS = 2,

	};

	virtual int FigureCount() {return FIGURES;};
	virtual int ElementCount() { return ELEMENTS;}; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);
};

//-------------------------------------------------------------------------------
//              CSCRectBlk
//-------------------------------------------------------------------------------

class CSCRectBlk : public CSCBlock
{
public:

	enum ERectBlkConnectType
	{
		NO_CONNECTION = 0,
		LEFT_CONNECTION,
		RIGHT_CONNECTION,
		TOP_CONNECTION,
		BOTTOM_CONNECTION
	};
	CSCRectBlk(wxCoord w, wxCoord h, wxCoord x, wxCoord y, EBaseLayout eBaseLayout, ERectBlkConnectType eConType=NO_CONNECTION, EBlockStyle eStyle=ORIGIN);
	virtual ~CSCRectBlk();

	void Create(wxCoord w, wxCoord h, EBlockStyle eStyle);

	enum ERectBlkMetrics
	{
		PEN_WIDTH = 1,
		LINE_LENGTH = FOOT,
	};

	virtual int FigureCount();
	virtual int ElementCount() { return FigureCount(); }; 
	
	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

private:
	ERectBlkConnectType m_eConnectionType;
};


//-------------------------------------------------------------------------------
//              CSCMultiMux
//-------------------------------------------------------------------------------

class CSCMultiMux : public CSCBlock
{
public:
	CSCMultiMux(wxCoord x, wxCoord y, EBaseLayout eBaseLayout, int iInCount = 4, int iValue = -1, EBlockStyle eStyle=ORIGIN, bool bMuxConnectedLeft = true);
	virtual ~CSCMultiMux();

	void Create(bool bMuxConnectedLeft, EBlockStyle eStyle=ORIGIN);
  
	enum EMuxFewInMetrics
	{
		LABELS = 1,

		PEN_WIDTH = 1,

		LINE_LENGTH = FOOT,

		CONNECT_OFF = 3,
		
		PLG_WIDTH = CONNECTION_STEP,

		PLG_PNT_COUNT = 4,
	};

	virtual int LabelCount() {return LABELS;};
	virtual int FigureCount() { return m_iInCount*3 + 3;};
	virtual int ElementCount() { return FigureCount() + LABELS;};

	virtual wxCoord ConnectX(int iConnectInd);
	virtual wxCoord ConnectY(int iConnectInd);

	virtual void Draw();

	void SetValue(int iValue);
	int GetValue() { return m_iValue; };

protected:
	void SetInCount(int iInCount);

private:
	int m_iValue;
	int m_iInCount;
};


#endif // !defined(AFX_BLOCK_H__6C2E26C1_16A4_4815_B82A_517D594C2D26__INCLUDED_)
