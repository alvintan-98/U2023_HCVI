/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

/*
 * Xrt3d.hxx - XRT/3d widget C++ header file
 */
#ifndef _Xrt3d_hxx
#define _Xrt3d_hxx

#include <Xm/Xrt3d.h>

#ifdef XRT3D_CXX
static char	sccsid_h[] = "@(#)Xrt3d.hxx	3.2	00/03/21	KL Group Inc.";
#endif

// Token pasting macro:
// NOTE: If you are using older CC compiler from Sun, then use
// -DTOKEN_PASTING_BROKEN in the Makefile

#ifdef TOKEN_PASTING_BROKEN
#	define XRT3D_NAME2(a,b) a/**/b
#else
#	define XRT3D_NAME2(a,b) a##b
#endif

// Set resource
#define XRT3D_SET_RESOURCE(NAME,TYPE) 	\
  void XRT3D_NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], XRT3D_NAME2(XtNxrt3d,NAME), val); \
	XtSetValues(widget, args, 1); \
  }

// Set resource
#define XRT3D_SET_DOUBLE_RESOURCE(NAME) 	\
  void XRT3D_NAME2(set,NAME) (double val) { \
    XtSetArg(args[0], XRT3D_NAME2(XtNxrt3d,NAME), Xrt3dDoubleToArgVal(val)); \
	XtSetValues(widget, args, 1); \
  }

// Get resource
#define XRT3D_GET_RESOURCE(NAME,TYPE) 	\
  TYPE XRT3D_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; 	\
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRT3D_NAME2(XtNxrt3d,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

#define XRT3D_SG_RESOURCE(NAME, TYPE) \
	XRT3D_SET_RESOURCE(NAME, TYPE) \
	XRT3D_GET_RESOURCE(NAME, TYPE)

#define XRT3D_SG_DOUBLE_RESOURCE(NAME) \
	XRT3D_SET_DOUBLE_RESOURCE(NAME) \
	XRT3D_GET_RESOURCE(NAME, double)

#define XRT3D_G_RESOURCE(NAME, TYPE) XRT3D_GET_RESOURCE(NAME, TYPE)

/*-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
 *
 *  Class Xrt3d
 *
 *-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
*/

class Xrt3d {
public:

	// Constructor
	Xrt3d(Widget parent, char *name, Arg *arglist, int nargs)
	{
		widget = XtCreateXrt3d(parent, name, arglist, nargs);
	}

	// Destructor
	~Xrt3d() { XtDestroyWidget(widget); }

	Widget getWidget() { return (widget); }

	// SETTABLE RESOURCES (non-double)
	XRT3D_SG_RESOURCE(AxisStrokeFont, Xrt3dStrokeFont);
	XRT3D_SG_RESOURCE(AxisStrokeSize, Dimension);
	XRT3D_SG_RESOURCE(AxisTitleStrokeFont, Xrt3dStrokeFont);
	XRT3D_SG_RESOURCE(AxisTitleStrokeSize, Dimension);
	XRT3D_SG_RESOURCE(BackgroundColor, char *);
	XRT3D_SG_RESOURCE(ContourStyles, Xrt3dContourStyle *);
	XRT3D_SG_RESOURCE(DataAreaBackgroundColor, char *);
	XRT3D_SG_RESOURCE(Debug, Boolean);
	XRT3D_SG_RESOURCE(DistnMethod, Xrt3dDistnMethod);
	XRT3D_SG_RESOURCE(DistnTable, Xrt3dDistnTable *);
	XRT3D_SG_RESOURCE(DoubleBuffer, Boolean);
	XRT3D_SG_RESOURCE(DrawContours, Boolean);
	XRT3D_SG_RESOURCE(DrawHiddenLines, Boolean);
	XRT3D_SG_RESOURCE(DrawMesh, Boolean);
	XRT3D_SG_RESOURCE(DrawShaded, Boolean);
	XRT3D_SG_RESOURCE(DrawZones, Boolean);
	XRT3D_SG_RESOURCE(ExposeCallback, XtCallbackList);
	XRT3D_SG_RESOURCE(FooterAdjust, Xrt3dAdjust);
	XRT3D_SG_RESOURCE(FooterBackgroundColor, char *);
	XRT3D_SG_RESOURCE(FooterBorder, Xrt3dBorder);
	XRT3D_SG_RESOURCE(FooterBorderWidth, Dimension);
	XRT3D_SG_RESOURCE(FooterFont, XmFontList);
	XRT3D_SG_RESOURCE(FooterForegroundColor, char *);
	XRT3D_SG_RESOURCE(FooterStrings, char **);
	XRT3D_SG_RESOURCE(FooterX, Position);
	XRT3D_SG_RESOURCE(FooterXUseDefault, Boolean);
	XRT3D_SG_RESOURCE(FooterY, Position);
	XRT3D_SG_RESOURCE(FooterYUseDefault, Boolean);
	XRT3D_SG_RESOURCE(ForegroundColor, char *);
	XRT3D_SG_RESOURCE(GraphBackgroundColor, char *);
	XRT3D_SG_RESOURCE(GraphBorder, Xrt3dBorder);
	XRT3D_SG_RESOURCE(GraphBorderWidth, Dimension);
	XRT3D_SG_RESOURCE(GraphForegroundColor, char *);
	XRT3D_SG_RESOURCE(GraphHeight, Dimension);
	XRT3D_SG_RESOURCE(GraphHeightUseDefault, Boolean);
	XRT3D_SG_RESOURCE(GraphWidth, Dimension);
	XRT3D_SG_RESOURCE(GraphWidthUseDefault, Boolean);
	XRT3D_SG_RESOURCE(GraphX, Position);
	XRT3D_SG_RESOURCE(GraphXUseDefault, Boolean);
	XRT3D_SG_RESOURCE(GraphY, Position);
	XRT3D_SG_RESOURCE(GraphYUseDefault, Boolean);
	XRT3D_SG_RESOURCE(HeaderAdjust, Xrt3dAdjust);
	XRT3D_SG_RESOURCE(HeaderBackgroundColor, char *);
	XRT3D_SG_RESOURCE(HeaderBorder, Xrt3dBorder);
	XRT3D_SG_RESOURCE(HeaderBorderWidth, Dimension);
	XRT3D_SG_RESOURCE(HeaderFont, XmFontList);
	XRT3D_SG_RESOURCE(HeaderForegroundColor, char *);
	XRT3D_SG_RESOURCE(HeaderStrings, char **);
	XRT3D_SG_RESOURCE(HeaderX, Position);
	XRT3D_SG_RESOURCE(HeaderXUseDefault, Boolean);
	XRT3D_SG_RESOURCE(HeaderY, Position);
	XRT3D_SG_RESOURCE(HeaderYUseDefault, Boolean);
	XRT3D_SG_RESOURCE(LegendAnchor, Xrt3dAnchor);
	XRT3D_SG_RESOURCE(LegendBackgroundColor, char *);
	XRT3D_SG_RESOURCE(LegendBorder, Xrt3dBorder);
	XRT3D_SG_RESOURCE(LegendBorderWidth, Dimension);
	XRT3D_SG_RESOURCE(LegendFont, XmFontList);
	XRT3D_SG_RESOURCE(LegendForegroundColor, char *);
	XRT3D_SG_RESOURCE(LegendOrientation, Xrt3dAlign);
	XRT3D_SG_RESOURCE(LegendShow, Boolean);
	XRT3D_SG_RESOURCE(LegendStrings, char **);
	XRT3D_SG_RESOURCE(LegendStyle, Xrt3dLegendStyle);
	XRT3D_SG_RESOURCE(LegendX, Position);
	XRT3D_SG_RESOURCE(LegendXUseDefault, Boolean);
	XRT3D_SG_RESOURCE(LegendY, Position);
	XRT3D_SG_RESOURCE(LegendYUseDefault, Boolean);
	XRT3D_SG_RESOURCE(MapCallback, XtCallbackList);
	XRT3D_SG_RESOURCE(MeshBottomColor, char *);
	XRT3D_SG_RESOURCE(MeshTopColor, char *);
	XRT3D_SG_RESOURCE(ModifyCallback, XtCallbackList);
	XRT3D_SG_RESOURCE(NumDistnLevels, int);
	XRT3D_SG_RESOURCE(PickCallback, XtCallbackList);
	XRT3D_SG_RESOURCE(ProjectZMax, int);
	XRT3D_SG_RESOURCE(ProjectZMin, int);
	XRT3D_SG_RESOURCE(Repaint, Boolean);
	XRT3D_SG_RESOURCE(ResizeCallback, XtCallbackList);
	XRT3D_SG_RESOURCE(RotateCallback, XtCallbackList);
	XRT3D_SG_RESOURCE(SolidSurface, Boolean);
	XRT3D_SG_RESOURCE(SurfaceBottomColor, String);
	XRT3D_SG_RESOURCE(SurfaceData, Xrt3dData *);
	XRT3D_SG_RESOURCE(SurfaceTopColor, String);
	XRT3D_SG_RESOURCE(TextList, WidgetList);
	XRT3D_SG_RESOURCE(TransformCallback, XtCallbackList);
	XRT3D_SG_RESOURCE(Type, Xrt3dType);
	XRT3D_SG_RESOURCE(ViewNormalized, Boolean);
	XRT3D_SG_RESOURCE(XAnnoMethod, Xrt3dAnnoMethod);
	XRT3D_SG_RESOURCE(XAxisShow, Boolean);
	XRT3D_SG_RESOURCE(XAxisTitle, String);
	XRT3D_SG_RESOURCE(XBarFormat, Xrt3dBarFormat);
	XRT3D_SG_RESOURCE(XDataLabels, char **);
	XRT3D_SG_RESOURCE(XGridLines, int);
	XRT3D_SG_RESOURCE(XMaxUseDefault, Boolean);
	XRT3D_SG_RESOURCE(XMeshFilter, int);
	XRT3D_SG_RESOURCE(XMeshShow, Boolean);
	XRT3D_SG_RESOURCE(XMinUseDefault, Boolean);
	XRT3D_SG_RESOURCE(XValueLabels, Xrt3dValueLabel **);
	XRT3D_SG_RESOURCE(XYColors, Xrt3dXYColor **);
	XRT3D_SG_RESOURCE(YAnnoMethod, Xrt3dAnnoMethod);
	XRT3D_SG_RESOURCE(YAxisShow, Boolean);
	XRT3D_SG_RESOURCE(YAxisTitle, String);
	XRT3D_SG_RESOURCE(YBarFormat, Xrt3dBarFormat);
	XRT3D_SG_RESOURCE(YDataLabels, char **);
	XRT3D_SG_RESOURCE(YGridLines, int);
	XRT3D_SG_RESOURCE(YMaxUseDefault, Boolean);
	XRT3D_SG_RESOURCE(YMeshFilter, int);
	XRT3D_SG_RESOURCE(YMeshShow, Boolean);
	XRT3D_SG_RESOURCE(YMinUseDefault, Boolean);
	XRT3D_SG_RESOURCE(YValueLabels, Xrt3dValueLabel **);
	XRT3D_SG_RESOURCE(ZAnnoMethod, Xrt3dAnnoMethod);
	XRT3D_SG_RESOURCE(ZAxisShow, Boolean);
	XRT3D_SG_RESOURCE(ZAxisTitle, String);
	XRT3D_SG_RESOURCE(ZGridLines, int);
	XRT3D_SG_RESOURCE(ZMaxUseDefault, Boolean);
	XRT3D_SG_RESOURCE(ZMinUseDefault, Boolean);
	XRT3D_SG_RESOURCE(ZValueLabels, Xrt3dValueLabel **);
	XRT3D_SG_RESOURCE(ZoneData, Xrt3dData *);
	XRT3D_SG_RESOURCE(ZoneMethod, int);
	XRT3D_SG_RESOURCE(DataStyles, Xrt3dDataStyle **);
	XRT3D_SG_RESOURCE(DataStylesUseDefault, Boolean);
	XRT3D_SG_RESOURCE(DrawDropLines, Boolean);
	XRT3D_SG_RESOURCE(FooterImage, Xrt3dImage);
	XRT3D_SG_RESOURCE(FooterImageLayout, Xrt3dImageLayout);
	XRT3D_SG_RESOURCE(FooterImageMinimumSize, Boolean);
	XRT3D_SG_RESOURCE(GraphImage, Xrt3dImage);
	XRT3D_SG_RESOURCE(GraphImageLayout, Xrt3dImageLayout);
	XRT3D_SG_RESOURCE(HeaderImage, Xrt3dImage);
	XRT3D_SG_RESOURCE(HeaderImageLayout, Xrt3dImageLayout);
	XRT3D_SG_RESOURCE(HeaderImageMinimumSize, Boolean);
	XRT3D_SG_RESOURCE(Image, Xrt3dImage);
	XRT3D_SG_RESOURCE(ImageLayout, Xrt3dImageLayout);
	XRT3D_SG_RESOURCE(LegendDistnRange, Xrt3dDistnRange);
	XRT3D_SG_RESOURCE(LegendImage, Xrt3dImage);
	XRT3D_SG_RESOURCE(LegendImageLayout, Xrt3dImageLayout);
	XRT3D_SG_RESOURCE(LegendLabelFilter, int);
	XRT3D_SG_RESOURCE(LegendTitle, char *);
	XRT3D_SG_RESOURCE(XGridLineStyle, Xrt3dLineStyle *);
	XRT3D_SG_RESOURCE(XGridLineStyleUseDefault, Boolean);
	XRT3D_SG_RESOURCE(YGridLineStyle, Xrt3dLineStyle *);
	XRT3D_SG_RESOURCE(YGridLineStyleUseDefault, Boolean);
	XRT3D_SG_RESOURCE(ZGridLineStyle, Xrt3dLineStyle *);
	XRT3D_SG_RESOURCE(ZGridLineStyleUseDefault, Boolean);

	// SETTABLE RESOURCES (double)
	XRT3D_SG_DOUBLE_RESOURCE(PerspectiveDepth);
	XRT3D_SG_DOUBLE_RESOURCE(ViewScale);
	XRT3D_SG_DOUBLE_RESOURCE(ViewXTranslate);
	XRT3D_SG_DOUBLE_RESOURCE(ViewYTranslate);
	XRT3D_SG_DOUBLE_RESOURCE(XBarSpacing);
	XRT3D_SG_DOUBLE_RESOURCE(XMax);
	XRT3D_SG_DOUBLE_RESOURCE(XMin);
	XRT3D_SG_DOUBLE_RESOURCE(XRotation);
	XRT3D_SG_DOUBLE_RESOURCE(XScale);
	XRT3D_SG_DOUBLE_RESOURCE(YBarSpacing);
	XRT3D_SG_DOUBLE_RESOURCE(YMax);
	XRT3D_SG_DOUBLE_RESOURCE(YMin);
	XRT3D_SG_DOUBLE_RESOURCE(YRotation);
	XRT3D_SG_DOUBLE_RESOURCE(YScale);
	XRT3D_SG_DOUBLE_RESOURCE(ZMax);
	XRT3D_SG_DOUBLE_RESOURCE(ZMin);
	XRT3D_SG_DOUBLE_RESOURCE(ZOrigin);
	XRT3D_SG_DOUBLE_RESOURCE(ZRotation);
	XRT3D_SG_DOUBLE_RESOURCE(ZScale);

	// GETTABLE RESOURCES
	XRT3D_G_RESOURCE(FooterWidth, Dimension);
	XRT3D_G_RESOURCE(HeaderWidth, Dimension);
	XRT3D_G_RESOURCE(LegendWidth, Dimension);
	XRT3D_G_RESOURCE(FooterHeight, Dimension);
	XRT3D_G_RESOURCE(HeaderHeight, Dimension);
	XRT3D_G_RESOURCE(LegendHeight, Dimension);

	// widget routines
	void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
	{
		XtAddCallback(widget, name, callback, client_data);
	}

	void destroy(void)			{ XtDestroyWidget(widget); }
	Display * getDisplay(void) 	{ return XtDisplay(widget); }
	String getName(void)		{ return XtName(widget); }
	Widget getParent(void)		{ return XtParent(widget); }
	Boolean isManaged(void)		{ return XtIsManaged(widget); }
	Boolean isRealized(void)	{ return XtIsRealized(widget); }
	void manageChild(void)		{ XtManageChild(widget); }

	// Procedures

	double computeZValue(int x, int y, int px, int py) {
		return Xrt3dComputeZValue(widget, x, y, px, py);
	}
	double ZInterpolate(double x, double y) {
		return Xrt3dZInterpolate(widget, x, y);
	}
	Xrt3dRegion map(int x, int y, Xrt3dMapResult *map)	{
		return Xrt3dMap(widget, x, y, map);
	}
	Xrt3dRegion pick(int x, int y, Xrt3dPickResult *pick)	{
		return Xrt3dPick(widget, x, y, pick);
	}
	void unpick(int x, int y, Xrt3dPickResult *pick)	{
		Xrt3dUnpick(widget, x, y, pick);
	}
	void unmap(double x, double y, double z, Xrt3dMapResult *map)	{
		Xrt3dUnmap(widget, x, y, z, map);
	}
	int outputPS(FILE *fp, Boolean color, char *msg)	{
		return Xrt3dOutputPS(widget, fp, color, msg);
	}
	int outputXwd(FILE *fp, char *msg)	{
		return Xrt3dOutputXwd(widget, fp, msg);
	}
	int drawPS(FILE *fp, char *msg, int inches,
		double pwidth, double pheight, double margin, int lscape,
		double xoff, double yoff, double width, double height,
		char *hfont,
		char *ffont,
		char *lfont,
		int fbg, int smono, int spage)
	{
		return Xrt3dDrawPS(widget, fp, msg, inches,
			pwidth, pheight, margin, lscape,
			xoff, yoff, width, height,
			hfont,
			ffont,
			lfont,
			fbg, smono, spage);
	}
	int drawCGM(FILE *fp, char *msg, double metric,
		Xrt3dStrokeFont header_font,
		Xrt3dStrokeFont footer_font,
		Xrt3dStrokeFont legend_font)
	{
		return Xrt3dDrawCGM(widget, fp, msg, metric,
					header_font, footer_font, legend_font);
	}
	Xrt3dDistnTable *getDistnTable()
	{
		return Xrt3dGetDistnTable(widget);
	}
	XImage * getImage()
	{
		return Xrt3dGetImage(widget);
	}
	Xrt3dContourStyle *getNthContourStyle(int index, int used)	
	{
		return Xrt3dGetNthContourStyle(widget, index, used);
	}
	void setNthContourStyle(int index, Xrt3dContourStyle *cs, int used)	
	{
		Xrt3dSetNthContourStyle(widget, index, cs, used);
	}
	char *getNthDataLabel(Xrt3dAxis axis, int index)	
	{
		return Xrt3dGetNthDataLabel(widget, axis, index);
	}
	void setNthDataLabel(Xrt3dAxis axis, int index, char *label)	
	{
		Xrt3dSetNthDataLabel(widget, axis, index, label);
	}
	Xrt3dValueLabel *getValueLabel(Xrt3dAxis axis, Xrt3dValueLabel *vlabel)
	{
		return Xrt3dGetValueLabel(widget, axis, vlabel);
	}
	void setValueLabel(Xrt3dAxis axis, Xrt3dValueLabel *vlabel)
	{
		Xrt3dSetValueLabel(widget, axis, vlabel);
	}
	void setXYColor(int x, int y, char *color)
	{
		Xrt3dSetXYColor(widget, x, y, color);
	}

	Xrt3dContourStyle ** resetContourStyles() {
		return Xrt3dResetContourStyles(widget);
	}
	static Xrt3dData * makePointData(int nseries,int npoints,double noval,Boolean all) {
		return Xrt3dMakePointData(nseries, npoints, noval, all);
	}
	static Xrt3dDataStyle ** dupDataStyles(Xrt3dDataStyle **dstyles) {
		return Xrt3dDupDataStyles(dstyles);
	}
	static void freeDataStyles(Xrt3dDataStyle **dstyles) {
		Xrt3dFreeDataStyles(dstyles);
	}
	Xrt3dDataStyle * getNthDataStyle(int i) {
		return Xrt3dGetNthDataStyle(widget, i);
	}
	int insertNthDataStyle(int i, Xrt3dDataStyle *dstyle) {
		return Xrt3dInsertNthDataStyle(widget, i, dstyle);
	}
	int removeNthDataStyle(int i) {
		return Xrt3dRemoveNthDataStyle(widget, i);
	}
	void setNthDataStyle(int i, Xrt3dDataStyle *dstyle) {
		Xrt3dSetNthDataStyle(widget, i, dstyle);
	}
	Boolean textGetPropString(Xrt3dProperty p, char ** s) {
		return Xrt3dTextGetPropString(widget, p, s);
	}
	Boolean textSetPropString(Xrt3dProperty p, char *s) {
		return Xrt3dTextSetPropString(widget, p, s);
	}

	private:
		Widget widget;
		Arg args[1]; 	// Needed for inline methods SG_RESOURCE and G_RESOURCE
};

/*-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
 *
 *  Class XrtTextArea
 *
 *-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
*/

class Xrt3dText	{
public:

	// Constructor
	Xrt3dText(Widget parent, char *name, Arg *arglist, int nargs)
	{
		widget = XtCreateXrt3dText(parent, name, arglist, nargs);
	}

	// Destructor
	~Xrt3dText() { XtDestroyWidget(widget); }

	Widget getWidget() { return (widget); }

	// SETTABLE RESOURCES (non-double)
	XRT3D_SG_RESOURCE(TextAdjust, Xrt3dAdjust);
	XRT3D_SG_RESOURCE(TextAttachIndexX, int);
	XRT3D_SG_RESOURCE(TextAttachIndexY, int);
	XRT3D_SG_RESOURCE(TextAttachMethod, Xrt3dTextAttachMethod);
	XRT3D_SG_RESOURCE(TextAttachPixelX, Position);
	XRT3D_SG_RESOURCE(TextAttachPixelY, Position);
	XRT3D_SG_RESOURCE(TextBackgroundColor, char *);
	XRT3D_SG_RESOURCE(TextBorder, Xrt3dBorder);
	XRT3D_SG_RESOURCE(TextBorderWidth, Dimension);
	XRT3D_SG_RESOURCE(TextFont, XmFontList);
	XRT3D_SG_RESOURCE(TextForegroundColor, char *);
	XRT3D_SG_RESOURCE(TextLineShow, Boolean);
	XRT3D_SG_RESOURCE(TextOffsetX, Position);
	XRT3D_SG_RESOURCE(TextOffsetY, Position);
	XRT3D_SG_RESOURCE(TextPrintFont, char *);
	XRT3D_SG_RESOURCE(TextPlane, int);
	XRT3D_SG_RESOURCE(TextStrings, char **);
	XRT3D_SG_RESOURCE(TextStrokeFont, Xrt3dStrokeFont);
	XRT3D_SG_RESOURCE(TextStrokeSize, Dimension);

	XRT3D_SG_RESOURCE(TextAttachIndexPoint, int);
	XRT3D_SG_RESOURCE(TextAttachIndexSeries, int);
	XRT3D_SG_RESOURCE(TextImage, Xrt3dImage);
	XRT3D_SG_RESOURCE(TextImageLayout, Xrt3dImageLayout);
	XRT3D_SG_RESOURCE(TextImageMinimumSize, Boolean);

	// SETTABLE RESOURCES (double)
	XRT3D_SG_DOUBLE_RESOURCE(TextAttachPointX);
	XRT3D_SG_DOUBLE_RESOURCE(TextAttachPointY);
	XRT3D_SG_DOUBLE_RESOURCE(TextAttachPointZ);

	// GETTABLE RESOURCES

	// widget routines
	void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
	{
		XtAddCallback(widget, name, callback, client_data);
	}

	void destroy(void)			{ XtDestroyWidget(widget); }
	Display * getDisplay(void) 	{ return XtDisplay(widget); }
	String getName(void)		{ return XtName(widget); }
	Widget getParent(void)		{ return XtParent(widget); }
	Boolean isRealized(void)	{ return XtIsRealized(widget); }

	// Procedures

	private:
		Widget widget;
		Arg args[1]; 	// Needed for inline methods SG_RESOURCE and G_RESOURCE
};

/*-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
 *
 *  Class Xrt3dData
 *
 *-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
*/

typedef Xrt3dData * Xrt3dDataP;

class Xrt3dDataC {
public:
	// Constructors
	Xrt3dDataC(int numx, int numy, double noval, double xstep, double ystep,
			double xorig, double yorig)
	{
		// Regular grid
		data = Xrt3dMakeGridData(numx, numy, noval, xstep, ystep,
					xorig, yorig, True);
	}
	int		saveToFile(char *fname)
	{
		return Xrt3dSaveDataToFile(data, fname, NULL);
	}
	Xrt3dDataC(int numx, int numy, double noval)
	{
		// Irregular grid
		data = Xrt3dMakeIrGridData(numx, numy, noval, True);
	}
	Xrt3dDataC(char *fname)
	{
		data = Xrt3dMakeDataFromFile(fname, NULL);
	}
	Xrt3dDataC(Xrt3dDataC& d)
	{
		data = Xrt3dDataCopy(d.data);
	}

	// Destructor
	~Xrt3dDataC() { Xrt3dDestroyData(data, True); }

	// conversion to Xrt3dData *
	operator Xrt3dDataP() { return(data); }
	void operator=(Xrt3dDataC& d)
	{
		if (this != &d)	{
			Xrt3dDestroyData(data, True);
			data = Xrt3dDataCopy(d.data);
		}
	}

	// Access to members
	Xrt3dData *		getData() { return (data); }
	Xrt3dDataType	getType() { return(data->g.type); }
	int				getNumx() { return(data->g.numx); }
	int				getNumy() { return(data->g.numy); }
	double			getNoval() { return(data->g.noval); }
	double			getXStep()
	{
			return( data->g.type == XRT3D_DATA_GRID
					? data->g.xstep : 0.0 );
	}
	double			getYStep()
	{
			return( data->g.type == XRT3D_DATA_GRID
					? data->g.ystep : 0.0 );
	}
	double			getXOrig()
	{
			return( data->g.type == XRT3D_DATA_GRID
					? data->g.xorig : data->ig.xgrid[0] );
	}
	double			getYOrig()
	{
			return( data->g.type == XRT3D_DATA_GRID
					? data->g.yorig : data->ig.ygrid[0] );
	}
	double			getValue(int i, int j)
	{
			return((i >= 0 && i < data->g.numx && j >=0 && j < data->g.numy)
					? (data->g.type == XRT3D_DATA_GRID
						? data->g.values[i][j] : data->ig.values[i][j])
					: data->g.noval);
	}
	void			setValue(int i, int j, double value)
	{
			if (i >= 0 && i < data->g.numx && j >=0 && j < data->g.numy)
			{
				if (data->g.type == XRT3D_DATA_GRID)	{
					data->g.values[i][j] = value;
				}
				else	{
					data->ig.values[i][j] = value;
				}
			}
	}
	private:
		Xrt3dData		*data;
};

#undef XRT3D_NAME2
#undef XRT3D_SET_RESOURCE
#undef XRT3D_SET_DOUBLE_RESOURCE
#undef XRT3D_GET_RESOURCE
#undef XRT3D_SG_RESOURCE
#undef XRT3D_SG_DOUBLE_RESOURCE
#undef XRT3D_G_RESOURCE

#endif // _Xrt3d_hxx
