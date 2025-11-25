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

#include <TagAttribute.hxx>
#include <map>

struct AttributeArray::AttributeContainer
{
    std::map<int, void*> dataMap;

    int GetDataLength() const
    {
        return dataMap.size();
    }

    void ClearIndex(int index, bool fromDestructor)
    {
        if (!fromDestructor)
        {
            if (dataMap.count(index))
                dataMap.erase(index);
        }
        else
        {
            if (dataMap.count(index))
                dataMap.at(index) = nullptr;
        }
    }

    void SetIndex(int index, void* pointer)
    {
        dataMap.emplace(std::pair<int, void*>(index, pointer));
    }

    void* GetIndex(int index)
    {
        try
        {
            if (dataMap.count(index) == 0)
                return nullptr;
            return dataMap.at(index);
        }
        catch(std::exception&) { }
        return nullptr;
    }

    const void* GetIndex(int index) const
    {
        try
        {
            if (dataMap.count(index) == 0)
                return nullptr;
            return dataMap.at(index);
        }
        catch(std::exception&) { }
        return nullptr;
    }
};


AttributeArray::AttributeArray() : data(new AttributeContainer)
{
}

AttributeArray::~AttributeArray()
{
    Zap();
}

void AttributeArray::Zap()
{
    for (auto && element : data->dataMap)
    {
        AData * data_ptr = DeallocAttr(element.first, true);
        if (data_ptr)
        {
            data_ptr->Zap();
            delete data_ptr;
            data_ptr = nullptr;        
        }
    }
}

AData * AttributeArray::DeallocAttr(int at, bool fromDestructor)
{
    TaggedAttr * attr = GetAttributeAt(at);
    AData * data_ptr = nullptr;
    if (attr)
    {
        data_ptr = attr->GetAttributeData();
        delete attr;
        data->ClearIndex(at, fromDestructor);
    }
    return data_ptr;
}

TaggedAttr* AttributeArray::GetAttribute(int id)
{
    return GetAttributeAt(id);
}

TaggedAttr* AttributeArray::GetAttributeAt(int at)
{
    if (at < 0)
        return nullptr;
    return (TaggedAttr*) data->GetIndex(at);
}

int AttributeArray::NumAttributes()
{
    return data->GetDataLength();
}

int AttributeArray::MatchAttribute(int id)
{
    TaggedAttr * attr = GetAttributeAt(id);
    if (attr)
        return id;
    return -1;
}    

AData * AttributeArray::SetAttribute(TaggedAttr* attribute, bool allowDuplicates)
{
    AData * data_ptr = nullptr;
    if (attribute) 
    {
        int matched = -1;
        if (!allowDuplicates)
            matched = MatchAttribute(attribute->GetAttributeId());

        if (matched > -1)
        {
            // if no duplicates allowed, zap currently set and re-insert new attribute
            data_ptr = ZapAttribute(matched);
            data->SetIndex(matched, (void*)attribute);
        }
        else
        {
            int id = attribute->GetAttributeId();
            data->SetIndex(id, (void*)attribute);
        }
    }

    return data_ptr;
}

AData * AttributeArray::ZapAttribute(int at)
{      
    return (AData*) DeallocAttr (at);
}

Boolean AttributeArray::GetStringAttribute(int id, const char ** str_attr)
{
    Boolean found = False;
    TaggedAttr * attr = GetAttribute(id);                   
    if (attr)
    {
        AData * blob = attr->GetAttributeData();
        if (blob && blob->GetType() == STRING_DATA && blob->GetBlob())
        {
            *str_attr = (char*)blob->GetBlob();
            found = True;
        }
    }
    return found;
}

Boolean  AttributeArray::GetIntAttribute(int id, int *i_attr)
{
    Boolean found = False;
    TaggedAttr * attr = GetAttribute(id);                   
    if (attr)
    {
        AData * blob = attr->GetAttributeData();
        if (blob && blob->GetType() == INT_DATA && blob->GetBlob())
        {
            *i_attr = *(int*)blob->GetBlob();
            found = True;
        }
    }
    return found;
}

Boolean  AttributeArray::GetInt64Attribute(int id, int64 *i_attr)
{
    Boolean found = False;
    TaggedAttr * attr = GetAttribute(id);                   
    if (attr)
    {
        AData * blob = attr->GetAttributeData();
        if (blob && blob->GetType() == INT64_DATA && blob->GetBlob())
        {
            *i_attr = *(int64*)blob->GetBlob();
            found = True;
        }
    }
    return found;
}

Boolean  AttributeArray::GetBoolAttribute(int id, Boolean *b_attr)
{
    Boolean found = False;
    TaggedAttr * attr = GetAttribute(id);                   
    if (attr)
    {
        AData * blob = attr->GetAttributeData();
        if (blob && blob->GetType() == BOOL_DATA && blob->GetBlob())
        {
            *b_attr = *(Boolean*)blob->GetBlob();
            found = True;
        }
    }
    return found;
}

Boolean  AttributeArray::GetPixelAttribute(int id, Pixel *pix_attr)
{
    Boolean found = False;
    TaggedAttr * attr = GetAttribute(id);                   
    if (attr)
    {
        AData * blob = attr->GetAttributeData();
        if (blob && blob->GetType() == PIXEL_DATA && blob->GetBlob())
        {
            *pix_attr = *(Pixel*)blob->GetBlob();
            found = True;
        }
    }
    return found;
}

Boolean  AttributeArray::GetRectAttribute(int id, int** rect_attr)
{
    Boolean found = False;
    TaggedAttr * attr = GetAttribute(id);                   
    if (attr)
    {
        AData * blob = attr->GetAttributeData();
        if (blob && blob->GetType() == RECT_DATA && blob->GetBlob())
        {
            *rect_attr = (int*)blob->GetBlob();
            found = True;
        }
    }
    return found;
}

Boolean AttributeArray::GetColorAttribute(int id, int *i_attr)
{
    Boolean found = False;
    TaggedAttr * attr = GetAttribute(id);                   
    if (attr)
    {
        AData * blob = attr->GetAttributeData();
        if (blob && blob->GetType() == COLOR_DATA && blob->GetBlob())
        {
            *i_attr = *(int*)blob->GetBlob();
            found = True;
        }
    }

    return found;
}



PixelAData::PixelAData(Pixel data)
{
    m_data_type = PIXEL_DATA;
    Pixel * pdata = new Pixel;
    *pdata = data;
    m_blob = pdata;
}
void PixelAData::Zap()
{
    Pixel* ad = (Pixel*)m_blob;
    if (ad) delete ad;
    m_blob = NULL;
}
BoolAData::BoolAData(Boolean data)
{
    m_data_type = BOOL_DATA;
    Boolean * pdata = new Boolean;
    *pdata = data;
    m_blob = pdata;
}
void BoolAData::Zap()
{
    Boolean* ad = (Boolean*)m_blob;
    if (ad) delete ad;
    m_blob = NULL;
}
IntAData::IntAData(int data)
{
    m_data_type = INT_DATA;
    int * pdata = new int;
    *pdata = data;
    m_blob = pdata;
}
void IntAData::Zap()
{
    int* ad = (int*)m_blob;
    if (ad) delete ad;
    m_blob = NULL;
}
void RectAData::Zap()
{
    int * ad = (int*)m_blob;
    if (ad) delete [] ad;
    m_blob = NULL;
}
void StringAData::Zap()
{
    char * ad = (char*)m_blob;
    if (ad) delete [] ad;
    m_blob = NULL;
}

Int64AData::Int64AData(int64 data)
{
    m_data_type = INT64_DATA;
    int64 * pdata = new int64;
    *pdata = data;
    m_blob = pdata;
}
void Int64AData::Zap()
{
    int64* ad = (int64*)m_blob;
    if (ad) delete ad;
    m_blob = NULL;
}

ColorAData::ColorAData (int data)
{
  m_data_type = COLOR_DATA;
  int * pdata = new int;
  *pdata = data;
  m_blob = pdata;
}

void ColorAData::Zap()
{
  int* ad = (int*)m_blob;
  if (ad) delete ad;
  m_blob = NULL;
}

Builder::Builder() : m_attributes(NULL)
{
    m_attributes = new AttributeArray();
}

Builder::~Builder()
{
     if (m_attributes)
     {
        delete m_attributes;
        m_attributes = NULL;
     }
}
void Builder::DebugDump()
{
    fprintf( stderr, "Builder::DebugDump - \n");
    fprintf( stderr, "\tNumAttributes = %d\n", m_attributes?m_attributes->NumAttributes():0);
}

TaggedAttr* Builder::GetAttribute( int id ) // get the attribute matching the given id
{
     if (m_attributes)
     {
        return m_attributes->GetAttribute(id);
     }
     return NULL;
}
TaggedAttr* Builder::GetAttributeAt( int at ) // get the attribute at the given index
{
     if (m_attributes && at > -1)
     {
        return m_attributes->GetAttributeAt(at);
     }
     return NULL;
}

int Builder::MatchAttribute( int id )            // get the index of the attribute that 
{                                                         // matches the given id returns -1 if !found
     if (m_attributes && id > -1)  
     {
        return m_attributes->MatchAttribute(id);
     }
     return -1;  
}
Boolean  Builder::GetBoolAttribute(int id, Boolean *b_attr)
{                 
    if ( m_attributes && id > -1)
    {
        return m_attributes->GetBoolAttribute(id, b_attr);
    }
    return False;
}
Boolean Builder::GetStringAttribute(int id, const char ** str_attr)
{
    if ( m_attributes && id > -1)
    {
        return m_attributes->GetStringAttribute(id, str_attr);
    }
    return False;
}    
Boolean  Builder::GetIntAttribute(int id, int *i_attr)
{                 
    if ( m_attributes && id > -1)
    {
        return m_attributes->GetIntAttribute(id, i_attr);
    }
    return False;
}
Boolean  Builder::GetPixelAttribute(int id, Pixel *pix_attr)
{
    if ( m_attributes && id > -1)
    {
        return m_attributes->GetPixelAttribute(id, pix_attr);
    }
    return False;
}                     
Boolean  Builder::GetRectAttribute(int id, int** rect_attr)  
{
    if ( m_attributes && id > -1)
    {
        return m_attributes->GetRectAttribute(id, rect_attr);
    }
    return False;
}    

AData* Builder::DeleteAData(AData* attrData)
{
    if (attrData)
    {
        attrData->Zap();
        delete attrData;
        attrData = NULL;        
    }
    return NULL;
}
AData* Builder::SetAttribute( int id, AData* attribute)
{
    if(m_attributes)
    {
        AData *attrData = m_attributes->SetAttribute(new TaggedAttr( id, attribute));
        // if this is a simple type, then delete it here
        attrData = DeleteAData(attrData);
        return attrData;
    }
    return NULL;
}
