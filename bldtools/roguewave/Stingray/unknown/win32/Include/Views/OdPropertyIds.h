/////////////////////////////////////////////////////////////////////////////
//@doc OdPropertyIds
//@module OdPropertyIds.h | Component property IDs.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: William Loeb
// <nl>Created: 02/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODPROPERTYIDS_H__
#define __ODPROPERTYIDS_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
//@topic Component Property Identifiers | These constants identify the
// properties contained by <c CODComponent> objects. The CODComponent
// class implements the <c IODPropertyContainer> interface, which provides
// methods for getting and setting property values. Properties are added
// to components using the <mf CODComponent::AddProperty> method.
//
// Some properties, such as OD_PROP_LINE, are property containers which
// contain other properties. Other properties specify an atomic value.
// All components have the OD_PROP_EDIT property, which is a
// <c CODEditProperties> object. Other properties vary depending on the
// type of component.
//
// The range hex 0 to 0xFFFF is reserved for properties defined by
// Objective Views. Identifiers for custom properties should be
// greater than or equal to the value hex 0x10000, which is defined
// by the constant OD_CUSTOM_PROPERTY_BASE.
//
//@flag OD_CUSTOM_PROPERTY_BASE | Defines the base offset for custom properties.
//
//@flag OD_PROP_ANCHOR_ENDPOINTS | <c CODBoolProperty> property that indicates
// whether the endpoints of a link component should remain anchored to the symbols
// they are connected to. If set to TRUE, the endpoints of the link are adjusted
// to stay with the connected symbols. If set to FALSE, the connected symbols are
// notified that the endpoints have moved.
//
//@flag OD_PROP_AUTOSIZE | <c CODBoolProperty> property that indicates whether
// a text component should be automatically resized when text is added.
//
//@flag OD_PROP_EDIT | <c CODEditProperties> property that contains boolean flags
// indicating the edit operations which are allowed for a component.
//
//@flag OD_PROP_EDIT_LABEL | <c CODBoolProperty> property that indicates whether
// labels in a given model can be selected and moved.
//
//@flag OD_PROP_ENABLED | <c CODBoolProperty> property that indicates whether a
// component is enabled or disabled.
//
//@flag OD_PROP_FILL | <c CODFillProperties> property that contains fill color
// and fill pattern values.
//
//@flag OD_PROP_FOLLOW_CONNECTION | <c CODBoolProperty> property that indicates
// whether a symbol follows the symbols it is connected to when they move.
//
//@flag OD_PROP_FONT | <c CODFontProperties> property that contains face name,
// point size, color, and other font information.
//
//@flag OD_PROP_HORZ_ALIGNMENT | <c CODIntProperty> property that indicates horizontal
// alignment for a text component. May contain the following values: DT_LEFT,
// DT_CENTER, DT_RIGHT.
//
//@flag OD_PROP_LINE | <c CODLineProperties> property that contains line width,
// line style, and line color values for a component.
//
//@flag OD_PROP_LINEORIENTATION | <c CODLineOrientation> property that describes
// the orientation of an object with respect to a line.
//
//@flag OD_PROP_LINEPAD_LEFT | <c CODIntProperty> property that indicates the minimum
// spacing required when routing lines to the left of a component.
//
//@flag OD_PROP_LINEPAD_TOP | <c CODIntProperty> property that indicates the minimum
// spacing required when routing lines above a component.
//
//@flag OD_PROP_LINEPAD_RIGHT | <c CODIntProperty> property that indicates the minimum
// spacing required when routing lines to the right of a component.
//
//@flag OD_PROP_LINEPAD_BOTTOM | <c CODIntProperty> property that indicates the minimum
// spacing required when routing lines below a component.
//
//@flag OD_PROP_LINK_AUTODESTRUCT | <c CODBoolProperty> property that indicates if a
// link component should be automatically destroyed when it is no longer connected to
// any other symbols.
//
//@flag OD_PROP_LOWER_DETAIL_THRESHOLD | <c CODIntProperty> property used to indicate
// a threshold value for the amount of detail that should be displayed. Used by the
// function <mf CODRulerComponent::OnDraw> to control the level of detail drawn by
// rulers.
//
//@flag OD_PROP_MULTILINE | <c CODBoolProperty> property that indicates whether a text
// component is single line or multiple lines.
//
//@flag OD_PROP_ORIENTATION | <c CODOrientationProperties> property that indicates how
// a component or label is oriented with respect to the bounding rectangle of another
// component.
//
//@flag OD_PROP_ORIENTATION_ENABLED | <c CODBoolProperty> property that indicates if
// a label is oriented with respect to its owner or not.
//
//@flag OD_PROP_ORTHOGONAL | <c CODBoolProperty> property that indicates if a line
// component enforces 90 degree angles at each vertex.
//
//@flag OD_PROP_RULER_ORIENTATION | <c CODIntProperty> property that indicates if a
// ruler is vertical or horizontal. Possible values are odg_nHorizontalRuler and
// odg_nVerticalRuler.
//
//@flag OD_PROP_TEXT | <c CODStringProperty> property that contains the text value
// for a component.
//
//@flag OD_PROP_TRANSPARENT | <c CODBoolProperty> property that indicates if an
// image component is transparent or not.
//
//@flag OD_PROP_TRANSPARENT_COLOR | <c CODDWordProperty> property that contains the
// transparent color for an image component.
//
//@flag OD_PROP_UPPER_DETAIL_THRESHOLD | <c CODIntProperty> property used to indicate
// a threshold value for the amount of detail that should be displayed. Used by the
// function <mf CODRulerComponent::OnDraw> to control the level of detail drawn by
// rulers.
//
//@flag OD_PROP_VERT_ALIGNMENT | <c CODIntProperty> property that indicates vertical
// alignment for a text component. May contain the following values: DT_TOP,
// DT_VCENTER, DT_BOTTOM.
//
//@flag OD_PROP_WORDBREAK | <c CODBoolProperty> property that indicates if text should
// wrap at word breaks when the end of a line is reached.
//
//@flag OD_PROP_LINK_SPACING | <c CODIntProperty> property that indicates the 
// spacing required when a link attached to a component.
//

#define OD_PROPERTY_BASE                  0x0000

#define OD_PROP_LINE                      OD_PROPERTY_BASE + 10

#define OD_PROP_FILL                      OD_PROPERTY_BASE + 20

#define OD_PROP_FONT                      OD_PROPERTY_BASE + 30

#define OD_PROP_EDIT                      OD_PROPERTY_BASE + 40

#define OD_PROP_EDIT_LABEL                OD_PROPERTY_BASE + 50

#define OD_PROP_ORIENTATION               OD_PROPERTY_BASE + 60

#define OD_PROP_FOLLOW_CONNECTION         OD_PROPERTY_BASE + 70

#define OD_PROP_ENABLED                   OD_PROPERTY_BASE + 80

#define OD_PROP_LINK_AUTODESTRUCT         OD_PROPERTY_BASE + 90

#define OD_PROP_ANCHOR_ENDPOINTS          OD_PROPERTY_BASE + 100

#define OD_PROP_TEXT                      OD_PROPERTY_BASE + 200

#define OD_PROP_HORZ_ALIGNMENT            OD_PROPERTY_BASE + 210

#define OD_PROP_VERT_ALIGNMENT            OD_PROPERTY_BASE + 220

#define OD_PROP_WORDBREAK                 OD_PROPERTY_BASE + 230

#define OD_PROP_MULTILINE                 OD_PROPERTY_BASE + 240

#define OD_PROP_AUTOSIZE                  OD_PROPERTY_BASE + 250

#define OD_PROP_LINEORIENTATION           OD_PROPERTY_BASE + 260

#define OD_PROP_ORIENTATION_ENABLED       OD_PROPERTY_BASE + 270

#define OD_PROP_ORTHOGONAL                OD_PROPERTY_BASE + 280

#define OD_PROP_RULER_ORIENTATION         OD_PROPERTY_BASE + 290

#define OD_PROP_UPPER_DETAIL_THRESHOLD    OD_PROPERTY_BASE + 300

#define OD_PROP_LOWER_DETAIL_THRESHOLD    OD_PROPERTY_BASE + 301

#define OD_PROP_TRANSPARENT               OD_PROPERTY_BASE + 310

#define OD_PROP_TRANSPARENT_COLOR         OD_PROPERTY_BASE + 320

#define OD_PROP_LINEPAD_LEFT              OD_PROPERTY_BASE + 330

#define OD_PROP_LINEPAD_TOP               OD_PROPERTY_BASE + 331

#define OD_PROP_LINEPAD_RIGHT             OD_PROPERTY_BASE + 332

#define OD_PROP_LINEPAD_BOTTOM            OD_PROPERTY_BASE + 333

#define OD_PROP_TYPE                      OD_PROPERTY_BASE + 340

#define OD_PROP_NAME                      OD_PROPERTY_BASE + 350

#define OD_PROP_DESIGN_MODE               OD_PROPERTY_BASE + 360

#define OD_PROP_BKCOLOR                   OD_PROPERTY_BASE + 370

#define OD_PROP_VISIBLE                   OD_PROPERTY_BASE + 380

#define OD_PROP_TABSTOP                   OD_PROPERTY_BASE + 390

#define OD_PROP_TABINDEX                  OD_PROPERTY_BASE + 400

#define OD_PROP_HIDDEN                    OD_PROPERTY_BASE + 410

#define OD_PROP_LINK_SPACING              OD_PROPERTY_BASE + 420

#define OD_CUSTOM_PROPERTY_BASE           0x10000

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPROPERTYIDS_H__

/////////////////////////////////////////////////////////////////////////////
