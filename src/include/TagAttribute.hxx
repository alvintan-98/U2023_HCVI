////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef TAG_ATTRIBUTE_HXX
#define TAG_ATTRIBUTE_HXX

#include "pointer_base.hxx"
#include <memory>

#include <X11/Intrinsic.h>

#ifndef __WXGTK__
// these are technologies that dont exist when using wxWidgets in UTL
// to get int64
#include <spreadsheet.hxx>
#endif

#ifndef DO_SAUILIB
// put anything here that won't let this compile in the 
// stand alone UI library and consider putting stubs in SaUi_Utility
#include <expr.hxx>
#else
#endif

#define PTR_BASE_GROW 5

enum ADATA_TYPE
{
    INT_DATA  =   1,
    INT64_DATA,
    LONG_DATA,
    PIXEL_DATA,
    BOOL_DATA, 
    RECT_DATA,   
    STRING_DATA,
    COLOR_DATA   // UTL
};


// list of common attribute type id's 
// custom attribute id s/b > ATTR_BEGIN_CUSTOM+1
enum ATTR_USES {
    ATTR_BUILDER_ID = 1,    // what builder to use

/**********************************************************************/
// EDITOR pre-defined attributes
/**********************************************************************/

    ATTR_EDITOR,            // what type of editor to create
    ATTR_DISPLAY_MODE,      // text, graphics, mixed

/**********************************************************************/
// SPREADSHEET pre-defined attributes
/**********************************************************************/
    ATTR_CACHE_CELL,        // what type of cache cell to create
    
    // generic attributes which most cells have
    ATTR_DISPLAY_STRING,    
    ATTR_CMD_STRING,

    // Added for Unison
    ATTR_SPARE_STRING_1,
    ATTR_SPARE_STRING_2,

  // generic int attributes that can be useed by the applications
    ATTR_SPARE_1,
    ATTR_SPARE_2,
    ATTR_SPARE_3,
	  ATTR_SPARE_4,

    // cell style information
    ATTR_BASE_STYLE,
    ATTR_DSIPLAY_MODE,
    ATTR_BG_COLOR,
    ATTR_FG_COLOR,
    ATTR_STYLE_FLAGS,
    ATTR_TEXT_LOCATION,
    ATTR_ALIGNMENT,
    ATTR_JUSTIFYCATION,
    ATTR_MARKER_CORNER,
    ATTR_MARKER_1_COLOR,
    ATTR_MARKER_2_COLOR,
    ATTR_MARKER_3_COLOR,
    ATTR_MARKER2_DRAW,
    ATTR_MARKER3_DRAW,
    ATTR_CONTROL_COLOR,
    ATTR_BORDER_MARK_COLOR,
    ATTR_TOP_SHADOW_COLOR,
    ATTR_BOTTOM_SHADOW_COLOR,

    // envision object attributes
    ATTR_OBJ_EXISTS,
    ATTR_EV_OBJ_TYPE,
    
    // expr attributes
    ATTR_EXPR_EXISTS,
    ATTR_EXPR_TC,
    ATTR_EXPR_FUND,
    ATTR_EXPR_ATT_SET,
    ATTR_VALUE_STRING,
    ATTR_ENUM_INDEX,
    ATTR_IS_PARAM,
    ATTR_EXPR_ATTR, // 147308 so expression's are associated with matrix attributes

/**********************************************************************/
// Begin custon numbers here
/**********************************************************************/
    ATTR_BEGIN_CUSTOM
};

class AData {
    protected:
        int m_data_type;
        void * m_blob;
        
    public:
        AData(int dt = 0, void* data = NULL) { m_data_type = dt; m_blob = data;}
        virtual ~AData() {}
        virtual void Zap() = 0;
               
        int GetType() {return m_data_type;}
        void * GetBlob() { return m_blob;}
};
class RectAData : public AData
{
    protected:

    public:
        RectAData(void* data) : AData(RECT_DATA, data) {};
        ~RectAData() {};
        void Zap();
};
class PixelAData : public AData
{
    protected:

    public:
        PixelAData(Pixel data);
        ~PixelAData() {};
        void Zap();
};
class IntAData : public AData
{
    protected:

    public:
        IntAData(int data);
        ~IntAData() {};
        void Zap();
};
class Int64AData : public AData
{
    protected:

    public:
        Int64AData(int64 data);
        ~Int64AData() {};
        void Zap();
};
class BoolAData : public AData
{
    protected:

    public:
        BoolAData(Boolean data);
        ~BoolAData() {};
        void Zap();
};
class StringAData : public AData
{
    protected:

    public:
        StringAData(char* data) : AData(STRING_DATA, (void*)data) {};
        ~StringAData() {};
        void Zap();
};

class ColorAData : public AData  // UTL doesnt use Pixels for colors
{
 protected:

 public:
  ColorAData (int data);
  ~ColorAData() {}
  void Zap();
};

// this is a very dumb holder for your data. TaggedAttr never owns your
// void* so it can't delete it.
class TaggedAttr {    
    
    protected:
        int    m_id;      // identifies the use of the data
        AData * m_data;   // holds the attribute data
    
        virtual void ZapAttribute() {};
        virtual void InitAttribute(int id, AData*data) { m_id = id; m_data = data;}
    
    public:
        TaggedAttr( int id, AData* data) { InitAttribute(id, data); }
        ~TaggedAttr() { ZapAttribute(); }
        
        virtual int GetAttributeId() { return m_id; }
        virtual AData * GetAttributeData() { return m_data;}
        
        virtual void SetAttributeId(int id) { m_id = id; }
        virtual void SetAttributeData(AData* data) { m_data = data;}
};

// data container is is a map but maintain class name for legacy code reasons
class AttributeArray
{
    protected:
        AData* DeallocAttr(int index, bool fromDestructor = false);
        
    public:
        AttributeArray();
        ~AttributeArray();
        
        int NumAttributes();
        TaggedAttr* GetAttribute(int id);     // get the attribute matching the given id
        TaggedAttr* GetAttributeAt(int at);   // get the attribute at the given index
        int MatchAttribute(int id);           // get the index of the attribute that 
                                                        // matches the given id returns -1 if !found
        
        AData* SetAttribute(TaggedAttr* attribute, bool allowDuplicates = false); // replaces any matching attribute
                                                      // otherwise, appends to the end of the
                                                      // array. AttributeArray now owns the 
                                                      // memory
        
        AData* ZapAttribute(int index);   // deletes the memory occupied by the index
                                                    // the data * is not deleted. 
                                                  
        void Zap(); // delete everything from the attribute array    
        
        Boolean GetIntAttribute(int id, int *i_attr);
        Boolean GetInt64Attribute(int id, int64 *i_attr);

        Boolean GetBoolAttribute(int id, Boolean *b_attr);    
        Boolean GetStringAttribute(int id, const char ** str_attr);    
        Boolean GetPixelAttribute(int id, Pixel *pix_attr);       
        Boolean GetRectAttribute(int id, int** rect_attr);
	    Boolean GetColorAttribute(int id, int *i_attr);

private:
    struct AttributeContainer;
    std::unique_ptr<AttributeContainer> data;
};


class Builder {

  protected:
      AttributeArray * m_attributes;
 
  public:
    Builder();
    ~Builder();
        
    virtual AData* SetAttribute( int id, AData* attribute);
    virtual AData* DeleteAData(AData* attrData);    // delete what blobs we know how to
    virtual TaggedAttr* GetAttribute( int id );     // get the attribute matching the given id
    virtual TaggedAttr* GetAttributeAt( int at );   // get the attribute at the given index
    virtual int MatchAttribute( int id );           // get the index of the attribute that 
                                                    // matches the given id returns -1 if !found
    
    virtual Boolean GetIntAttribute(int id, int *i_attr);
    virtual Boolean GetBoolAttribute(int id, Boolean *b_attr);
    virtual Boolean GetStringAttribute(int id, const char ** str_attr);
    virtual Boolean GetPixelAttribute(int id, Pixel *pix_attr);  
    virtual Boolean GetRectAttribute(int id, int** rect_attr);
    
    virtual void DebugDump();
};    
                                                 
#endif // TAG_ATTRIBUTE_HXX
