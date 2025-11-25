////////////////////////////////////////////////////////////
// class for storage and manipulation of 3d faces
////////////////////////////////////////////////////////////
#define USE_COLOUR		0x0001
#define WRAP_BUMPMAP	0x0002
#define WRAP_IMAGE		0x0004
#define PATH_IS_POLYGON	0x0008
#define SEEN_ON_EDIT	0x0010
#define SEEN_ON_OUTPUT	0x0020
#define ADDS_TO_CSG		0x0040
#define POVMASK			0x0180
#define POV_UNION		0x0000
#define POV_INTERSECT	0x0080
#define POV_DIFFERENCE	0x0100
#define POV_MERGE		0x0180

#define SEC3D_NOTHING			0
#define SEC3D_BOX				1
#define SEC3D_SPHERE			2
#define SEC3D_CYLINDER			3
#define SEC3D_CONE				4
#define SEC3D_TORUS				5
#define SEC3D_PLANEX			6
#define SEC3D_PLANEY			7
#define SEC3D_PLANEZ			8
#define SEC3D_DISC				9
#define SEC3D_GROUP				10
#define SEC3D_CAMERA			11		
#define SEC3D_VIEWPOINT			12
#define SEC3D_POINTLIGHT		13		
#define SEC3D_CYLINDERNOCAPS	14
#define SEC3D_CONENOCAPS		15
#define SEC3D_ENDGROUP			16
#define SEC3D_ENDMOD			17
#define SEC3D_PATH				18
#define SEC3D_ENDPATH			19
#define SEC3D_ANIMATION			20
#define SEC3D_EXTRUSION			21
#define SEC3D_SWEEP				22
#define SEC3D_ENDSWEEP			23
#define SEC3D_BLOB				24
#define SEC3D_BLOBCOMPONENT		25
#define SEC3D_ENDBLOB			26
#define SEC3D_SPOTLIGHT			27
#define SEC3D_LINE				28


			   

#pragma warning(disable : 4270)

#include "stdafx.h"


#ifndef __VERTEX
#define __VERTEX

class SECVertex : public CObject
{

public:
	GLdouble x,y,z;


public:
	SECVertex(){};

	DECLARE_SERIAL(SECVertex)

	SECVertex(SECVertex& v){x=v.x; y=v.y; z=v.z;}
	SECVertex(GLdouble dX,GLdouble dY,GLdouble dZ);//{x=ix; y=iy; z=iz;}

	void RotateX(GLdouble angle);
	void RotateY(GLdouble angle);
	void RotateZ(GLdouble angle);
	SECVertex RotatedX(GLdouble angle);
	SECVertex RotatedY(GLdouble angle);
	SECVertex RotatedZ(GLdouble angle);
	void RotateXAbout(GLdouble angle, SECVertex place);
	void RotateXAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	void RotateYAbout(GLdouble angle, SECVertex place);
	void RotateYAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	void RotateZAbout(GLdouble angle, SECVertex place);
	void RotateZAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	SECVertex RotatedXAbout(GLdouble angle, SECVertex place);
	SECVertex RotatedXAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	SECVertex RotatedYAbout(GLdouble angle, SECVertex place);
	SECVertex RotatedYAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	SECVertex RotatedZAbout(GLdouble angle, SECVertex place);
	SECVertex RotatedZAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	void Shift(SECVertex v);
	void Shift(GLdouble x,GLdouble y,GLdouble z);
	SECVertex Shifted(SECVertex v);
	SECVertex Shifted(GLdouble x,GLdouble y,GLdouble z);
	void Scale(SECVertex v);
	void Scale(GLdouble x,GLdouble y,GLdouble z);
	SECVertex Scaled(SECVertex v);
	SECVertex Scaled(GLdouble x,GLdouble y,GLdouble z);
	void SetVertex(GLdouble nx,GLdouble ny,GLdouble nz){x=nx; y=ny; z=nz;}
	void Serialize(CArchive& ar);

	void operator +=(const SECVertex& v){x+=v.x; y+=v.y; z+=v.z;}
	void operator -=(const SECVertex& v){x-=v.x; y-=v.y; z-=v.z;}
	void operator *=(const SECVertex& v){x*=v.x; y*=v.y; z*=v.z;}
	void operator /=(const SECVertex& v){x/=v.x; y/=v.y; z/=v.z;}
	SECVertex operator +(const SECVertex& v){return SECVertex(x+v.x, y+v.y, z+v.z);}
	SECVertex operator -(const SECVertex& v){return SECVertex(x-v.x, y-v.y, z-v.z);}
	SECVertex operator *(const SECVertex& v){return SECVertex(x*v.x, y*v.y, z*v.z);}
	SECVertex operator /(const SECVertex& v){return SECVertex(x/v.x, y/v.y, z/v.z);}
	void operator =(const SECVertex& src){x=src.x,y=src.y,z=src.z;}
	BOOL operator ==(const SECVertex& src){return ((x==src.x) && (y==src.y) && (z==src.z));}
	BOOL operator !=(const SECVertex& src){return ((x!=src.x) || (y!=src.y) || (z!=src.z));}

#ifdef _DEBUG
	void Dump(CDumpContext &dc);//{dc << "X=" << x <<" Y="<< y << " Z="<< z << "\n";}
#endif 
};

#endif

#ifndef __3DFACE
#define __3DFACE





class SECThreeDFace : public CObject
{
public:
	enum {
		 FOUR_SIDED=0x0001,
		 BUILT_HERE=0x0002,
		 MODIFIED=0x0004
		 };
		
		

public:
	SECVertex v[4]; // the points for a 3 or four sided face
	WORD FaceStyle;	// styles are ThreeSidedFace or FourSidedFace
	WORD selected;

public:
	SECThreeDFace(){FaceStyle=selected=0;} // default constructor
	DECLARE_SERIAL( SECThreeDFace, )

	SECThreeDFace(SECThreeDFace& src){};

	void RotateX(GLdouble angle);
	void RotateY(GLdouble angle);
	void RotateZ(GLdouble angle);
//	SECThreeDFace RotatedX(GLdouble angle);
//	SECThreeDFace RotatedY(GLdouble angle);
//	SECThreeDFace RotatedZ(GLdouble angle);
	void RotateXAbout(GLdouble angle, SECVertex place);
	void RotateXAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	void RotateYAbout(GLdouble angle, SECVertex place);
	void RotateYAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	void RotateZAbout(GLdouble angle, SECVertex place);
	void RotateZAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
//	SECThreeDFace RotatedXAbout(GLdouble angle, SECVertex place);
//	SECThreeDFace RotatedXAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
//	SECThreeDFace RotatedYAbout(GLdouble angle, SECVertex place);
//	SECThreeDFace RotatedYAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
//	SECThreeDFace RotatedZAbout(GLdouble angle, SECVertex place);
//	SECThreeDFace RotatedZAbout(GLdouble angle, GLdouble x,GLdouble y,GLdouble z);
	void Shift(SECVertex v);
	void Shift(GLdouble x,GLdouble y,GLdouble z);
//	SECThreeDFace Shifted(SECVertex v);
//	SECThreeDFace Shifted(GLdouble x,GLdouble y,GLdouble z);
	void Scale(SECVertex v);
	void Scale(GLdouble x,GLdouble y,GLdouble z);
//	SECThreeDFace Scaled(SECVertex v);
//	SECThreeDFace Scaled(GLdouble x,GLdouble y,GLdouble z);


	void Serialize(CArchive& archive);
	void SetVertex(GLdouble vx,GLdouble vy,GLdouble vz,int vertex);

#ifdef _DEBUG
	void Dump(CDumpContext &dc);
#endif


};

#endif

#ifndef __FACELIST
#define __FACELIST

class SECFaceList : public CObList
{
	DECLARE_SERIAL(SECFaceList)
	
	~SECFaceList();
#ifdef _DEBUG
	void Dump(CDumpContext&);
#endif
	//virtual void Serialize(CArchive &ar);
};

#endif


#ifndef __PRIMITIVE
#define __PRIMITIVE

enum {
		VERTEX_SCHEMA=100,
		FACE_SCHEMA,
		FACELIST_SCHEMA,
		PRIMITIVE_SCHEMA
		};

class SECPrimitiveParams
{
public:
	void clean();
	SECPrimitiveParams();
	/* Sets the value of  m_bUseSpecular */
	void SetUseSpecular(bool data){ m_bUseSpecular=data;}
	/* Gets the value of  m_bUseSpecular */
	bool GetUseSpecular(){return  m_bUseSpecular;}

	/* Sets the value of  m_dSpecularLevel */
	void SetSpecularLevel(GLdouble data){ m_dSpecularLevel=data;}
	/* Gets the value of  m_dSpecularLevel */
	GLdouble GetSpecularLevel(){return  m_dSpecularLevel;}

	/* Sets the value of  m_Specular */
	void SetSpecular(COLORREF data){ m_Specular=data;}
	/* Gets the value of  m_Specular */
	COLORREF GetSpecular(){return  m_Specular;}

	/* Sets the value of  m_dUseDiffuse */
	void SetUseDiffuse(bool data){ m_bUseDiffuse=data;}
	/* Gets the value of  m_dUseDiffuse */
	bool GetUseDiffuse(){return  m_bUseDiffuse;}

	/* Sets the value of  m_dDiffuseLevel */
	void SetDiffuseLevel(GLdouble data){ m_dDiffuseLevel=data;}
	/* Gets the value of  m_dDiffuseLevel */
	GLdouble GetDiffuseLevel(){return  m_dDiffuseLevel;}

	/* Sets the value of  m_Diffuse */
	void SetDiffuse(COLORREF data){ m_Diffuse=data;}
	/* Gets the value of  m_Diffuse */
	COLORREF GetDiffuse(){return  m_Diffuse;}

	/* Sets the value of  m_bUseAmbient */
	void SetUseAmbient(bool data){ m_bUseAmbient=data;}
	/* Gets the value of  m_bUseAmbient */
	bool GetUseAmbient(){return  m_bUseAmbient;}

	/* Sets the value of  m_dAmbientLevel */
	void SetAmbientLevel(GLdouble data){ m_dAmbientLevel=data;}
	/* Gets the value of  m_dAmbientLevel */
	GLdouble GetAmbientLevel(){return  m_dAmbientLevel;}

	/* Sets the value of  m_Ambient */
	void SetAmbient(COLORREF data){ m_Ambient=data;}
	/* Gets the value of  m_Ambient */
	COLORREF GetAmbient(){return  m_Ambient;}

	/* Sets the value of  m_Colour */
	void SetColour(COLORREF data){ m_Colour=data;}
	/* Gets the value of  m_Colour */
	COLORREF GetColour(){return  m_Colour;}

	/* Sets the value of  m_nSurface */
	void SetSurface(WORD data){ m_nSurface=data;}
	/* Gets the value of  m_nSurface */
	WORD GetSurface(){return  m_nSurface;}

	void operator =(const SECPrimitiveParams &pr);

protected:
	WORD m_nSurface;
	COLORREF m_Colour;
	COLORREF m_Ambient;
	GLdouble m_dAmbientLevel;
	bool m_bUseAmbient;
	COLORREF m_Diffuse;
	GLdouble m_dDiffuseLevel;
	bool m_bUseDiffuse;
	COLORREF m_Specular;
	GLdouble m_dSpecularLevel;
	bool m_bUseSpecular;
};

class SECPrimitive : public CObject
{

public:
	void SetDegrees(double d);
	void SetHeight(double d);
	void SetRadius(double d);
	virtual void DrawObject();
	void SetColour(COLORREF r);
	void SetDisplacement(SECVertex v);
	void SetRotation(SECVertex v);
	void SetScale(SECVertex v);
	virtual void Draw();

	SECPrimitive();
	DECLARE_SERIAL(SECPrimitive, )

	
	WORD m_nType;
	
	bool m_bModified,m_bCleaned;

	WORD m_nSelected;

	WORD m_nFlags;

	GLdouble m_dScalex,m_dScaley,m_dScalez;
	GLdouble m_dRotx,m_dRoty,m_dRotz;
	GLdouble m_dDispx,m_dDispy,m_dDispz;
	GLdouble m_dRadius,m_dDegrees,m_dRadius2,m_dRadius3;

	SECPrimitiveParams cp;

	virtual void Serialize(CArchive &ar);
	void clean(void);
	~SECPrimitive();

	void operator=(const SECPrimitive& src);

#ifdef _DEBUG
	void Dump(CDumpContext &dc);
#endif

};

#endif


#ifndef __VERTEXPOINTER
#define __VERTEXPOINTER

class SECVertexPointer	: public CObject
{
public:
	SECPrimitive *m_pPrimitive;
	SECVertex *m_pVertex,m_vTemp;
	SECThreeDFace *m_pFace;
	bool m_bTaken;
	bool m_bSelected;

	SECVertexPointer(){m_bTaken=false; m_bSelected=false; m_pVertex=NULL; m_pFace=NULL;}
	SECVertexPointer(SECThreeDFace *fp,SECVertex *vp){m_pFace=fp,m_pVertex=vp; m_bTaken=false; m_bSelected=false;}

	BOOL Ism_bTaken(void){return m_bTaken;}
	BOOL Ism_bSelected(void){return m_bSelected;}
	void select(void){m_bSelected=true;}
	void release(void){m_bSelected=false;}
	void Take(void){m_bTaken=true;}
	void Drop(void){m_bTaken=false;}
	SECVertex *GetVertex(void){return m_pVertex;}
	void SetVertex(SECVertex *vp){m_pVertex=vp;}
};

#endif

#ifndef __FACEPOINTER
#define __FACEPOINTER


class SECFacePointer
{
public:
	SECPrimitive *m_pPrimitive;
	SECThreeDFace *m_pFace;
	SECVertex m_Vertex,m_Normal;
	BOOL m_bTaken;
	BOOL m_bSelected;

	void CalcFace(void);
	
	SECFacePointer(){m_bTaken=false; m_bSelected=false; m_pFace=NULL; m_pPrimitive=NULL;}
	SECFacePointer(SECThreeDFace *ip){m_pFace=ip; m_bTaken=false; m_bSelected=false; CalcFace();}
	SECFacePointer(SECThreeDFace *ip,SECPrimitive *pp){m_pPrimitive=pp; m_pFace=ip; m_bTaken=false; m_bSelected=false; CalcFace();}

	BOOL IsTaken(void){return m_bTaken;}
	BOOL IsSelected(void){return m_bSelected;}
	void select(void){m_bSelected=true;}
	void release(void){m_bSelected=false;}
	void Take(void){m_bTaken=true;}
	void Drop(void){m_bTaken=false;}
	SECThreeDFace *GetFace(void){return m_pFace;}
	void SetFace(SECThreeDFace *vp){m_pFace=vp;}
	
};

class SECPrimitiveSphere : public SECPrimitive
{
public:
	SECPrimitiveSphere();
	virtual ~SECPrimitiveSphere();

	virtual void DrawObject();
};

class SECPrimitiveCube : public SECPrimitive
{
public:
	SECPrimitiveCube();
	virtual ~SECPrimitiveCube();

	virtual void DrawObject();
};

class SECPrimitiveCylinder : public SECPrimitive
{
public:
	SECPrimitiveCylinder();
	virtual ~SECPrimitiveCylinder();

	virtual void DrawObject();
};

class SECPrimitiveCone : public SECPrimitive
{
public:
	SECPrimitiveCone();
	virtual ~SECPrimitiveCone();

	virtual void DrawObject();
};

class SECPrimitivePlaneX : public SECPrimitive
{
public:
	SECPrimitivePlaneX();
	virtual ~SECPrimitivePlaneX();

	virtual void DrawObject();
};

class SECPrimitivePlaneY : public SECPrimitive
{
public:
	SECPrimitivePlaneY();
	virtual ~SECPrimitivePlaneY();

	virtual void DrawObject();
};

class SECPrimitivePlaneZ : public SECPrimitive
{
public:
	SECPrimitivePlaneZ();
	virtual ~SECPrimitivePlaneZ();

	virtual void DrawObject();
};

class SECPrimitiveLine : public SECPrimitive
{
public:
	SECVertex m_vStart;
	SECVertex m_vEnd;

	SECPrimitiveLine()
	{
		m_nType=SEC3D_LINE;
		m_vStart.SetVertex(0,0,0); 
		m_vEnd.SetVertex(0,0,0); 
		m_dRadius=2.0;
	}

	virtual ~SECPrimitiveLine(){};

	virtual void DrawObject();
};

#endif

