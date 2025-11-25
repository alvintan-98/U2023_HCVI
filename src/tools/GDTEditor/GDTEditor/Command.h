#pragma once

#include "GDTEditingEngine.h"

#include <map>

namespace GDTEditor
{

class WorkingAreaWindow;
class GDTEditingEngine;
class CommandEngine;
class Undoable;
class DataStructure;

class ActionData
{
public:
	typedef struct CoordsData_s
	{
		GDT_Edit_Point m_StartPoint;
		GDT_Edit_Point m_EndPoint;
	} CoordsData_t;

	typedef std::map<GDTEditableObject*, CoordsData_t> ObjectToCoordsCont_t;
	typedef ObjectToCoordsCont_t::iterator ObjectToCoordsContIter_t;
	typedef ObjectToCoordsCont_t::const_iterator ObjectToCoordsContConstIter_t;

public:
	// Default constructor.
	ActionData();

	// Destructor.
	~ActionData();

	// Functions to manipulate with action point.
	void setStartPoint( const GDT_Edit_Point &a_Point );
	const GDT_Edit_Point& getStartPoint() const;
	void setEndPoint( const GDT_Edit_Point &a_Point );
	const GDT_Edit_Point& getEndPoint() const;

	// Functions to manipulate with control width and height.
	void setControlWidth( GDT_EDIT_DOUBLE a_ControlWidth );
	GDT_EDIT_DOUBLE getControlWidth() const;

	// Functions to manipulate with control height.
	void setControlHeight( GDT_EDIT_DOUBLE a_ControlHeight );
	GDT_EDIT_DOUBLE getControlHeight() const;

	// Functions to manipulate with editable objects container.
	void setEditableObjectsContainer( const GDTEditableObjectsCont_t &a_EditingmObjectsCont );
	const GDTEditableObjectsCont_t& getEditableObjectsContainer() const;

	// Functions to manipulate with editing engine.
	void setEditingEngine( GDTEditingEngine *a_pEditingEngine );
	GDTEditingEngine* getEditingEngine() const;

	// Functions to manipulate with command engine.
	void setCommandEngine( CommandEngine *a_pCommandEngine );
	CommandEngine* getCommandEngine();

	// Functions to manipulate with data structure.
	void setDataStructure( DataStructure *a_pDataStructure );
	DataStructure* getDataStructure();

	// Functions to manipulate with working area.
	void setWorkingArea( WorkingAreaWindow *a_WorkingArea );
	WorkingAreaWindow* getWorkingArea() const;

	// Functions to manipulate with key accelerator.
	void setKeyAccelerator( GDT_EDIT_SHORT a_KeyAccelerator );
	GDT_EDIT_SHORT getKeyAccelerator() const;

	// Function to manipulate with properties calling checker.
	void setFromPropCallChecker( bool a_bCallFromPropChecker );
	bool getFromPropCallChecker() const;

	// Function to manipulate with global properties calling checker.
	void setFromGloablPropCallChecker( bool a_bCallFromGlobalPropChecker );
	bool getFromGlobalPropCallChecker() const;

protected:
	// Action points.
	GDT_Edit_Point m_StartPoint;
	GDT_Edit_Point m_EndPoint;

	// Control width.
	GDT_EDIT_DOUBLE m_ControlWidth;

	// Control height.
	GDT_EDIT_DOUBLE m_ControlHeight;

	// Editable objects container.
	GDTEditableObjectsCont_t m_EditingObjectsCont;

	// Editing engine.
	GDTEditingEngine *m_pEditingEngine;

	// Command engine.
	CommandEngine *m_pCommandEngine;

	// Data structure.
	DataStructure *m_pDataStructure;

	// Working area.
	WorkingAreaWindow *m_pWorkingArea;

	// Key accelerator.
	GDT_EDIT_SHORT m_KeyAccelerator;

	// From properties calling checker.
	/*
		If this parameter is true command should not
		call properties update function.
	*/
	bool m_bCallFromPropChecker;

	// From global properties calling checker.
	/*
		If this parameter is true command should not
		call global properties update function.
	*/
	bool m_bCallFromGlobalPropChecker;
};

class ActionDataAdd : public ActionData
{
public:
	// Default constructor.
	ActionDataAdd();

	// Destructor.
	~ActionDataAdd();

	// Functions to manipulate with container of object to coordinates.
	void setObjectToCoordsCont( const ObjectToCoordsCont_t &a_ObjectToCoordsCont );
	const ObjectToCoordsCont_t& getObjectToCoordsCont() const;

	// Functions to manipulate with custom data representation checker.
	void setCustomDataRepChecker( bool a_bCustomDataRepChecker );
	bool getCustomDataRepChecker() const;

	// Functions to manipulate with custom data representation.
	void setCustomDataRep( GDTEditingEngine::CustomDataRepresentation *a_pCustomDataRep );
	GDTEditingEngine::CustomDataRepresentation* getCustomDataRep() const;

private:
	// Container from object to coordinates.
	ObjectToCoordsCont_t m_ObjectToCoordsCont;

	// Check if custom data representation is exists.
	bool m_bCustomDataRepChecker;

	// Custom data representation.
	GDTEditingEngine::CustomDataRepresentation *m_pCustomDataRep;
};

class ActionDataMove : public ActionData
{
public:
	// Default constructor.
	ActionDataMove();

	// Functions to manipulate with moving distance.
	void setMovingDistance( GDT_Edit_Point a_MovingDistance );
	GDT_Edit_Point getMovingDistance() const;

private:
	// Moving distance.
	GDT_Edit_Point m_MovingDistance;
};

class ActionDataRename : public ActionData
{
public:
	// Default constructor.
	ActionDataRename();

	// Functions to manipulate with names.
	void setName( const std::string &a_strName );
	const std::string& getName() const;

private:
	// Name.
	std::string m_strName;
};

class ActionDataToolTip : public ActionData
{
public:
	// Default constructor.
	ActionDataToolTip();

	// Functions to manipulate with tool tip data.
	void setToolTipData( const std::string &a_strToolTipData );
	const std::string& getToolTipData() const;

protected:
	// Tool tip data.
	std::string m_strToolTipData;
};

class ActionDataCharsCount : public ActionData
{
public:
	// Default constructor.
	ActionDataCharsCount();

	// Functions to manipulate with chars count.
	void setCharsCount( GDT_EDIT_INT a_CharsCount );
	GDT_EDIT_INT getCharsCount() const;

protected:
	// Chars count.
	GDT_EDIT_INT m_CharsCount;
};

class ActionDataSelect : public ActionData
{
public:
	// Default constructor.
	ActionDataSelect();

	// Functions to manipulate with selection checker.
	void setByCoordsSelectionChecker( bool a_bSelectByCoordsChecker );
	bool getByCoordsSelectionChecker() const;

	// Functions to manipulate with intersected selection checker.
	void setSelectIntersectedChecker( bool a_bSelectIntersected );
	bool getSelectIntersectedChecker() const;

protected:
	// Checker to select by coordinates or by received editable objects.
	bool m_bSelectByCoordsChecker;

	// Check if selection should include intersected objects or not.
	bool m_bSelectIntersected;
};

class ActionDataSimulateEnums : public ActionData
{
public:
	// Default constructor.
	ActionDataSimulateEnums();

	// Functions to manipulate with simulates enums.
	void setSimulateEnums( const std::string &a_strSimulateEnums );
	const std::string& getSimulateEnums() const;

protected:
	// Simulates enums.
	std::string m_strSimulateEnums;
};

class ActionDataCustomState : public ActionData
{
public:
	// Default constructor.
	ActionDataCustomState();

	// Functions to manipulate with custom state checker.
	void setCustomState( int a_iCustomState );
	int getCustomState() const;

protected:
	// Custom state checker.
	int m_iCustomState;
};

class ActionDataVisibility : public ActionData
{
public:
	// Default constructor.
	ActionDataVisibility();

	// Functions to manipulate with visibility checker.
	void setVisiblityChecker( bool a_bIsVisible );
	bool getVisiblityChecker() const;

protected:
	// Visibility checker.
	bool m_bIsVisible;
};

class ActionDataColor : public ActionData
{
public:
	// Default constructor.
	ActionDataColor();

	// Functions to manipulate with color index.
	void setColorIndex( Color_Index a_ColorIndex );
	Color_Index getColorIndex() const;

protected:
	// Color index.
	Color_Index m_ColorIndex;
};

class ActionDataLineStyle : public ActionData
{
public:
	// Default constructor.
	ActionDataLineStyle();

	// Functions to manipulate with line style.
	void setLineStyle( Line_Style a_LineStyle );
	Line_Style getLineStyle() const;

protected:
	// Line style.
	Line_Style m_LineStyle;
};

class ActionDataLineWidth : public ActionData
{
public:
	// Default constructor.
	ActionDataLineWidth();

	// Functions to manipulate with line width.
	void setLineWidth( int a_iLineWidth );
	int getLineWidth() const;

protected:
	// Line width.
	int m_iLineWidth;
};

class ActionDataFilling : public ActionData
{
public:
	// Default constructor.
	ActionDataFilling();

	// Functions to manipulate with filling checker.
	void setFillingChecker( bool a_bFill );
	bool getFillingChecker() const;

protected:
	// Filling checker.
	bool m_bFill;
};

class ActionDataTextPoints : public ActionData
{
public:
	// Default constructor.
	ActionDataTextPoints();

	// Functions to manipulate with points.
	void setPoints( int a_iPoints );
	int getPoints() const;

protected:
	// Points.
	int m_iPoints;
};

class ActionDataTextString : public ActionData
{
public:
	// Default constructor.
	ActionDataTextString();

	// Functions to manipulate with text string.
	void setTextString( const std::string &a_strTextString );
	const std::string& getTextString() const;

protected:
	// Text string.
	std::string m_strTextString;
};

class ActionDataTextFont : public ActionData
{
public:
	// Default constructor.
	ActionDataTextFont();

	// Functions to manipulate with text font.
	void setTextFont( Font_Family a_FontFam );
	Font_Family getTextFont() const;

protected:
	// Text font.
	Font_Family m_FontFam;
};

class ActionDataTagData : public ActionData
{
public:
	// Default constructor.
	ActionDataTagData();

	// Functions to manipulate with tag data.
	void setTagData( const std::string &a_strTagData );
	const std::string& getTagData() const;

protected:
	// Tag data.
	std::string m_strTagData;
};

class ActionDataLoadSave : public ActionData
{
public:
	// Default constructor.
	ActionDataLoadSave();

	// Functions to manipulate with file path.
	void setFilePath( const std::string &a_strFilePath );
	const std::string& getFilePath() const;

protected:
	// File path for load or save.
	std::string m_strFilePath;
};

class ActionDataCopyCutPaste : public ActionData
{
public:
	// Default constructor.
	ActionDataCopyCutPaste();

	// Functions to manipulate with file path.
	void setClipboard( const std::string &a_strClipboard );
	const std::string& getClipboard() const;

	// Functions to manipulate with shift points.
	void setCopyCutShiftPoint( const GDT_Edit_Point &a_ShiftPoint );
	const GDT_Edit_Point& getCopyCutShiftPoint() const;
	void setPasteShiftPoint( const GDT_Edit_Point &a_ShiftPoint );
	const GDT_Edit_Point& getPasteShiftPoint() const;

protected:
	// Clipboard data for copy, cut and paste.
	std::string m_strClipboard;

	// Copy and cut shift point.
	GDT_Edit_Point m_CopyCutShiftPoint;
	// Paste shift point.
	GDT_Edit_Point m_PasteShiftPoint;
};

class Command
{
public:
	// Constructor with command unique name.
	Command( const std::string &a_strCommandName );

	// Destructor.
	virtual ~Command();

	// Command working.
	virtual void work( ActionData *a_pActionData );

	// Get undoable object.
	virtual Undoable* getUndoable();

	// Functions to sets and get data structure.
	void setDataStructure( DataStructure *a_pDataStructure );
protected:
	// Normalize object coordinates.
	void normalizeObjectCoordinates( GDTEditableObject *&a_pObject,
									 GDT_EDIT_DOUBLE a_Measure,
									 bool a_bChangeEnd = true,
									 bool a_bByX = true );

private:
	// Copy constructor.
	Command( const Command &/*a_Obj*/ )
	{
	}

	// Assignment operator.
	Command& operator=( const Command &/*a_Obj*/ )
	{
		return *this;
	}

protected:
	// COmmand name.
	std::string m_strCommandName;

	// Data structure.
	DataStructure *m_pDataStructure;

	// Undoable checker.
	bool m_bIsUndoable;
};

} // namespace GDTEditor
