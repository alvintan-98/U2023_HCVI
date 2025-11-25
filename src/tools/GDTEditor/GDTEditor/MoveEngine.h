#pragma once

#include "EditingEngine.h"
#include "DataFileManager.h"

#include <map>

//#define DRAW_COPY_CONTOURS

namespace GDTEditor
{

class MoveEngine : public EditingEngine
#ifndef DRAW_COPY_CONTOURS
	, public DataFileManager
#endif
{
	typedef struct ObjectCoords_s
	{
		GDT_Edit_Point m_StartPoint;
		GDT_Edit_Point m_EndPoint;
		bool m_bRectangular;
		bool m_bConstantSize;
		bool m_bCentered;
		GDT_EDIT_DOUBLE m_Width;
		GDT_EDIT_DOUBLE m_Height;
		GDT_Edit_Point m_ShiftPoint;
	}
	ObjectCoords_t;

	typedef std::map<GDTEditableObject*, ObjectCoords_t*> ObjectsCoordsCont_t;
	typedef ObjectsCoordsCont_t::iterator ObjectsCoordsContIter_t;
	typedef ObjectsCoordsCont_t::const_iterator ObjectsCoordsContConstIter_t;

	// Static function to move objects.
	static void moveObject( GDTEditableObject *&a_pObject,
							const ObjectsCoordsCont_t &a_ObjectstoCoordsCont,
							const GDT_Edit_Point &a_ShiftPoint );

	// Static function to destroy saved coordinates from container.
	static void destroySavedCoords( std::pair<GDTEditableObject*, ObjectCoords_t*> a_ObjectCoords )
	{
		delete a_ObjectCoords.second;
		a_ObjectCoords.second = GDT_NULL;
	}

#ifndef DRAW_COPY_CONTOURS
	// Static function to destroy copyable objects.
	static void destroyCopyableObject( GDTEditableObject *a_pObject )
	{
		delete a_pObject;
		a_pObject = GDT_NULL;
	}
#endif

	// Functor to increase moving steps for shapes.
	class MoveShapesByStep
	{
	public:
		MoveShapesByStep( const GDT_Edit_Point &a_Step,
						  const ObjectsCoordsCont_t &a_ObjectstoCoordsCont )
			: m_Step( a_Step )
		{
			m_ObjectstoCoordsCont = a_ObjectstoCoordsCont;
		}

		void operator()( GDTEditableObject *&a_pObject ) const
		{
			if( !a_pObject )
				return;

			// Move object.
			moveObject( a_pObject, m_ObjectstoCoordsCont, m_Step );
		}

	private:
		GDT_Edit_Point m_Step;
		ObjectsCoordsCont_t m_ObjectstoCoordsCont;
	};

public:
	// Default constructor.
	MoveEngine();

	// Copy constructor.
	MoveEngine( const MoveEngine &a_Obj );

	// Destructor.
	virtual ~MoveEngine();

	// Assignment operator.
	MoveEngine& operator=( const MoveEngine &a_Obj );

	// Start working.
	virtual void start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// Continue working.
	virtual void process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// End working.
	virtual void end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// Will work when some key accelerator is changed.
	virtual void acceleratorIsChanged( GDT_EDIT_SHORT a_AccelData, bool a_bPressed = true );

	// Draw action during process.
	virtual void draw( wxDC &a_DrawingDC ) const;

	// Interrupt working.
	virtual void interrupt();

private:
	// Initialize objects coordinates based on received editing objects.
	void initializeObjectsCoords();

	// Function to move shapes.
	void moveShapes( const GDT_Edit_Point &a_ShiftPoint );

	// Function to restore shapes.
	void restoreObjectsCoordinates();

	// Function to destroy shapes.
	void destroyObjectsCoordinates();

	// Calculates and returns clipping rect for all types of shapes.
	wxRect getAllShapesClippingRect( GDT_EDIT_DOUBLE a_InflateSize = UPDATE_OFFSET, bool a_bInflate = true ) const;

	// Calculates and returns clipping rect for shapes original coordinates.
	wxRect getOriginalCoordsClippingRect( GDT_EDIT_DOUBLE a_InflateSize = UPDATE_OFFSET, bool a_bInflate = true ) const;

	// Calculate and return rectangle based on shape original coordinates.
	wxRect getRectByOriginalCoords( ObjectCoords_t *a_pShapeCoords, bool a_bInflate = true ) const;

#ifndef DRAW_COPY_CONTOURS
	// Functions to manipulate with copyable objects.
	void createCopyableObjects();
	void destroyAllCopyableObjects();
	void createOrDestroyControlObjects( bool a_bCreate = false );
#endif

private:
	// Containers for moving shapes.
	ObjectsCoordsCont_t m_ObjectstoCoordsCont;

	// Sets in true if we need to draw copying objects.
	bool m_bDrawCopying;

#ifndef DRAW_COPY_CONTOURS
	// Copy objects container.
	GDTEditableObjectsCont_t m_CopyableObjectsCont;

	// Control objects.
	GDTEditableObjectsCont_t m_ControlObjectsCont;
#endif
};

} // namespace GDTEditor
