/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// MultiSite variables and MultiSiteArrays
//---------------------------------------------------------------------------

#ifndef MultiSite_H
#define MultiSite_H


typedef enum
{
	SITE1,SITE2,SITE3,SITE4,SITE5,SITE6,SITE7,SITE8,SITE9,SITE10,
	SITE11,SITE12,SITE13,SITE14,SITE15,SITE16,SITE17,SITE18,SITE19,SITE20,
	SITE21,SITE22,SITE23,SITE24,SITE25,SITE26,SITE27,SITE28,SITE29,SITE30,
	SITE31,SITE32,ALL_SITES = -1} SITES;

inline SITES &operator++(SITES &site) {return site = SITES(site+1);}

class DATACORE_API MultiSite
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    virtual double GetDLogValue (SITES site) const = 0;
    MultiSite ();
    virtual ~MultiSite ();
};

class DATACORE_API MultiSiteBool : public MultiSite
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double GetDLogValue (SITES site) const {return m_values[site];}	// Site is zero-based from Dlog
	BOOL GetValue (SITES site) const {return m_values[site];}		// Site is one-based from user
    void SetValue (SITES site, BOOL value) {m_values[site] = value;}// Site is one-based from user
    BOOL* GetValuePtr (SITES site) {return &m_values[site];}		// Site is one-based from user
    MultiSiteBool ();
    ~MultiSiteBool ();
    BOOL &operator[](SITES site);
	MultiSiteBool &MultiSiteBool::operator=(const MultiSiteBool &source);
	BOOL MultiSiteBool::operator==(const MultiSiteBool &source);
	BOOL MultiSiteBool::operator==(BOOL source);

	// Serialization support items
//	DECLARE_SERIAL(MultiSiteShort)
	void Serialize(CArchive& ar);
//private:
    BOOL m_values[MAX_TEST_SITES];
};
 
class DATACORE_API MultiSiteDouble : public MultiSite
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double GetDLogValue (SITES site) const {return m_values[site];}   
    double GetValue (SITES site) const {return m_values[site];}       
    void SetValue (SITES site, double value) {m_values[site] = value;}
    double* GetValuePtr (SITES site) {return &m_values[site];}        
    MultiSiteDouble ();
    ~MultiSiteDouble ();
    double &operator[](SITES index);
	MultiSiteDouble &MultiSiteDouble::operator=(const MultiSiteDouble &source);
	MultiSiteDouble &MultiSiteDouble::operator=(const double source);
	MultiSiteDouble MultiSiteDouble::operator+(const MultiSiteDouble &source);
	MultiSiteDouble MultiSiteDouble::operator+(const double source);
	MultiSiteDouble MultiSiteDouble::operator-(const MultiSiteDouble &source);
	MultiSiteDouble MultiSiteDouble::operator-(const double source);
	MultiSiteDouble MultiSiteDouble::operator*(const MultiSiteDouble &source);
	MultiSiteDouble MultiSiteDouble::operator*(const double source);
	MultiSiteDouble MultiSiteDouble::operator/(const MultiSiteDouble &source);
	MultiSiteDouble MultiSiteDouble::operator/(const double source);

	MultiSiteBool MultiSiteDouble::operator==(const MultiSiteDouble &source);
	MultiSiteBool MultiSiteDouble::operator==(const double source);
	MultiSiteBool MultiSiteDouble::operator<(const MultiSiteDouble &source);
	MultiSiteBool MultiSiteDouble::operator<(const double source);
	MultiSiteBool MultiSiteDouble::operator<=(const MultiSiteDouble &source);
	MultiSiteBool MultiSiteDouble::operator<=(const double source);
	MultiSiteBool MultiSiteDouble::operator>(const MultiSiteDouble &source);
	MultiSiteBool MultiSiteDouble::operator>(const double source);
	MultiSiteBool MultiSiteDouble::operator>=(const MultiSiteDouble &source);
	MultiSiteBool MultiSiteDouble::operator>=(const double source);

	// Serialization support items
//	DECLARE_SERIAL(MultiSiteDouble)
	void Serialize(CArchive& ar);
//private:
    double m_values[MAX_TEST_SITES];
};
 

class DATACORE_API MultiSiteFloat : public MultiSite
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double GetDLogValue (SITES site) const {return m_values[site];}	
    float GetValue (SITES site) const {return m_values[site];}		
    void SetValue (SITES site, float value) {m_values[site] = value;}
    float* GetValuePtr (SITES site) {return &m_values[site];}		
    MultiSiteFloat ();
    ~MultiSiteFloat ();
	float &operator[](SITES site);
	MultiSiteFloat &MultiSiteFloat::operator=(const MultiSiteFloat &source);
	MultiSiteFloat &MultiSiteFloat::operator=(const float source);
	MultiSiteFloat MultiSiteFloat::operator+(const MultiSiteFloat &source);
	MultiSiteFloat MultiSiteFloat::operator+(const float source);
	MultiSiteFloat MultiSiteFloat::operator-(const MultiSiteFloat &source);
	MultiSiteFloat MultiSiteFloat::operator-(const float source);
	MultiSiteFloat MultiSiteFloat::operator*(const MultiSiteFloat &source);
	MultiSiteFloat MultiSiteFloat::operator*(const float source);
	MultiSiteFloat MultiSiteFloat::operator/(const MultiSiteFloat &source);
	MultiSiteFloat MultiSiteFloat::operator/(const float source);

	MultiSiteBool MultiSiteFloat::operator==(const MultiSiteFloat &source);
	MultiSiteBool MultiSiteFloat::operator==(const float source);
	MultiSiteBool MultiSiteFloat::operator<(const MultiSiteFloat &source);
	MultiSiteBool MultiSiteFloat::operator<(const float source);
	MultiSiteBool MultiSiteFloat::operator<=(const MultiSiteFloat &source);
	MultiSiteBool MultiSiteFloat::operator<=(const float source);
	MultiSiteBool MultiSiteFloat::operator>(const MultiSiteFloat &source);
	MultiSiteBool MultiSiteFloat::operator>(const float source);
	MultiSiteBool MultiSiteFloat::operator>=(const MultiSiteFloat &source);
	MultiSiteBool MultiSiteFloat::operator>=(const float source);

	// Serialization support items
//	DECLARE_SERIAL(MultiSiteFloat)
	void Serialize(CArchive& ar);
//private:
    float m_values[MAX_TEST_SITES];
};
 
class DATACORE_API MultiSiteInt : public MultiSite
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double GetDLogValue (SITES site) const {return m_values[site];}	
	int GetValue (SITES site) const {return m_values[site];}		
    void SetValue (SITES site, int value) {m_values[site] = value;}	
    int* GetValuePtr (SITES site) {return &m_values[site];}			
    MultiSiteInt ();
    ~MultiSiteInt ();
  	int &operator[](SITES site);
	MultiSiteInt &MultiSiteInt::operator=(const MultiSiteInt &source);
	MultiSiteInt &MultiSiteInt::operator=(const int source);
	MultiSiteInt MultiSiteInt::operator+(const MultiSiteInt &source);
	MultiSiteInt MultiSiteInt::operator+(const int source);
	MultiSiteInt MultiSiteInt::operator-(const MultiSiteInt &source);
	MultiSiteInt MultiSiteInt::operator-(const int source);
	MultiSiteInt MultiSiteInt::operator*(const MultiSiteInt &source);
	MultiSiteInt MultiSiteInt::operator*(const int source);
	MultiSiteInt MultiSiteInt::operator/(const MultiSiteInt &source);
	MultiSiteInt MultiSiteInt::operator/(const int source);

	MultiSiteBool MultiSiteInt::operator==(const MultiSiteInt &source);
	MultiSiteBool MultiSiteInt::operator==(const int source);
	MultiSiteBool MultiSiteInt::operator<(const MultiSiteInt &source);
	MultiSiteBool MultiSiteInt::operator<(const int source);
	MultiSiteBool MultiSiteInt::operator<=(const MultiSiteInt &source);
	MultiSiteBool MultiSiteInt::operator<=(const int source);
	MultiSiteBool MultiSiteInt::operator>(const MultiSiteInt &source);
	MultiSiteBool MultiSiteInt::operator>(const int source);
	MultiSiteBool MultiSiteInt::operator>=(const MultiSiteInt &source);
	MultiSiteBool MultiSiteInt::operator>=(const int source);

	// Serialization support items
//	DECLARE_SERIAL(MultiSiteInt)
	void Serialize(CArchive& ar);
//private:
    int m_values[MAX_TEST_SITES];
};
 
class DATACORE_API MultiSiteShort : public MultiSite
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double GetDLogValue (SITES site) const {return m_values[site];}	 
	short GetValue (SITES site) const {return m_values[site];}		 
    void SetValue (SITES site, short value) {m_values[site] = value;}
    short* GetValuePtr (SITES site) {return &m_values[site];}		 
    MultiSiteShort ();
    ~MultiSiteShort ();
  	short &operator[](SITES site);
	MultiSiteShort &MultiSiteShort::operator=(const MultiSiteShort &source);
	MultiSiteShort &MultiSiteShort::operator=(const short source);
	MultiSiteShort MultiSiteShort::operator+(const MultiSiteShort &source);
	MultiSiteShort MultiSiteShort::operator+(const short source);
	MultiSiteShort MultiSiteShort::operator-(const MultiSiteShort &source);
	MultiSiteShort MultiSiteShort::operator-(const short source);
	MultiSiteShort MultiSiteShort::operator*(const MultiSiteShort &source);
	MultiSiteShort MultiSiteShort::operator*(const short source);
	MultiSiteShort MultiSiteShort::operator/(const MultiSiteShort &source);
	MultiSiteShort MultiSiteShort::operator/(const short source);

	MultiSiteBool MultiSiteShort::operator==(const MultiSiteShort &source);
	MultiSiteBool MultiSiteShort::operator==(const short source);
	MultiSiteBool MultiSiteShort::operator<(const MultiSiteShort &source);
	MultiSiteBool MultiSiteShort::operator<(const short source);
	MultiSiteBool MultiSiteShort::operator<=(const MultiSiteShort &source);
	MultiSiteBool MultiSiteShort::operator<=(const short source);
	MultiSiteBool MultiSiteShort::operator>(const MultiSiteShort &source);
	MultiSiteBool MultiSiteShort::operator>(const short source);
	MultiSiteBool MultiSiteShort::operator>=(const MultiSiteShort &source);
	MultiSiteBool MultiSiteShort::operator>=(const short source);

	// Serialization support items
//	DECLARE_SERIAL(MultiSiteShort)
	void Serialize(CArchive& ar);
//private:
    short m_values[MAX_TEST_SITES];
};
 

#define MultiSiteArrayDouble    MultiSiteArray <double>
#define MultiSiteArrayFloat     MultiSiteArray <float>
#define MultiSiteArrayInt       MultiSiteArray <int>
#define MultiSiteArrayShort     MultiSiteArray <short>
#define MultiSiteArrayUShort    MultiSiteArray <unsigned short>
#define MultiSiteArrayULong     MultiSiteArray <unsigned long>

template <class TYPE> 
class MultiSiteArray
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    TYPE* GetValueArray (SITES site);
    void SetValueArray (SITES site,  TYPE* array);
    void SetArrayValue (SITES site, int index,  TYPE value);
    void SetSize (UINT size);
    UINT GetSize (void) const;
    MultiSiteArray ();
    MultiSiteArray (UINT size);
    MultiSiteArray (const MultiSiteArray&);
    MultiSiteArray& operator = (const MultiSiteArray&);
	MultiSiteArray& operator = (const TYPE* source);
    ~MultiSiteArray ();
    TYPE* operator[](SITES site);

	// Serialization support items
//	DECLARE_SERIAL(MultiSite)
	void Serialize(CArchive& ar);
//    private:
    TYPE* m_values[MAX_TEST_SITES];
    UINT m_size;
};

template <class TYPE> 
TYPE* MultiSiteArray<TYPE>::GetValueArray(SITES site)
{
    return m_values[site];
}

template <class TYPE> 
void MultiSiteArray<TYPE>::SetValueArray(SITES site, TYPE* array)
{
    for (UINT j = 0 ; j < m_size ; j++)
		m_values[site][j] = array[j];
	
}
template <class TYPE> 
void MultiSiteArray<TYPE>::SetArrayValue(SITES site, int index, TYPE value)
{
 		m_values[site][index] = value;
}

template <class TYPE> 
UINT MultiSiteArray<TYPE>::GetSize() const
{
    return m_size;
}

template <class TYPE> 
void MultiSiteArray<TYPE>::SetSize(UINT size)
{
    if (m_size != size)
    {
        if (m_size)
            for (int i = 0 ; i < MAX_TEST_SITES ; i++)
                delete [] m_values[i];
        m_size = size;
        if (m_size)
            for (int i = 0 ; i < MAX_TEST_SITES ; i++)
                m_values[i] = new TYPE[m_size];
    }
}

template <class TYPE> 
TYPE* MultiSiteArray<TYPE>::operator[](SITES site)
{
    return GetValueArray(site);
}
    
template <class TYPE> 
MultiSiteArray<TYPE>::MultiSiteArray()
{
    m_size = 0;
}

template <class TYPE> 
MultiSiteArray<TYPE>::MultiSiteArray(UINT size)
{
    m_size = size;
    if (size)
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            m_values[i] = new TYPE[size];
}

template <class TYPE> 
MultiSiteArray<TYPE>& MultiSiteArray<TYPE>::operator = (const MultiSiteArray& source)
{
    if (m_size != source.m_size)
    {
        if (m_size)
            for (int i = 0 ; i < MAX_TEST_SITES ; i++)
                delete [] m_values[i];
        m_size = source.m_size;
        if (source.m_size)
            for (int i = 0 ; i < MAX_TEST_SITES ; i++)
                m_values[i] = new TYPE[m_size];
    }
    for (int i = 0 ; i < MAX_TEST_SITES ; i++)
        for (UINT j = 0 ; j < m_size ; j++)
            m_values[i][j] = source.m_values[i][j];
    return *this;
}

template <class TYPE> 
MultiSiteArray<TYPE>& MultiSiteArray<TYPE>::operator = (const TYPE* source)
{
    for (int i = 0 ; i < MAX_TEST_SITES ; i++)
        for (UINT j = 0 ; j < m_size ; j++)
            m_values[i][j] = source[j];
    return *this;
}

template <class TYPE> 
MultiSiteArray<TYPE>::MultiSiteArray(const MultiSiteArray& source)
{
    if (source.GetSize())
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            m_values[i] = new TYPE[source.GetSize()];
    m_size = source.GetSize();
    *this = source;
}


template <class TYPE> 
MultiSiteArray<TYPE>::~MultiSiteArray()
{
    if (m_size)
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            delete [] m_values[i];
}

template <class TYPE> 
void MultiSiteArray<TYPE>::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
//        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
//            ar << m_values[i];
	}
	else
	{	// loading
//        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
//            ar >> m_values[i];
	}
}

#define MULTISITE_LOOP_OLD(FUNC)                    \
    StiPinMapList& pinMapList = GetPinMapList();    \
    int numberOfSites = pinMapList.GetNumberOfSites(); \
    for (int i = 0; i < numberOfSites; i++)			\
	{												\
		SITES site = (SITES)i;						\
        if (pinMapList.DoSite(site))	            \
		{											\
		    FUNC;									\
		}											\
	}	

#define MULTISITE_LOOP_NOGROUP(FUNC)                \
    StiPinMapList& pinMapList = GetPinMapList();    \
 	const StiPinMap& pinMap = pinMapList.GetPinMap(name); \
    int numberOfSites = pinMapList.GetNumberOfSites(); \
    for (int i = 0; i < numberOfSites; i++)			\
	{												\
		SITES site = (SITES)i;						\
        if (pinMapList.DoSite(site))	            \
		{											\
		    FUNC;									\
		}											\
	}	

#define MULTISITE_LOOP(FUNC)                                \
    StiPinMapList& pinMapList = GetPinMapList();            \
    int numberOfSites = pinMapList.GetNumberOfSites();      \
 	StiPinGroup& pinGroup = pinMapList.GetPinMapGroup(name); \
    POSITION pos = pinGroup.GetPinMapPosHeadPos();          \
    while (pos)                                             \
    {                                                       \
        StiPinMap& pinMap = pinMapList.GetPinMap(pinGroup.GetNextPinMapPos(pos)); \
        for (int i = 0; i < numberOfSites; i++)			    \
    	{												    \
    		SITES site = (SITES)i;						    \
            if (pinMapList.DoSite(site))	                \
    		{											    \
    		    FUNC;									    \
    		}											    \
    	}	                                                \
    }                                                       \
 	pinMapList.ClearDynamicPinGroup();                      \

#define MULTISITE_LOOP_2PIN(FUNC)                           \
    StiPinMapList& pinMapList = GetPinMapList();            \
 	const StiPinMap& pinMap1 = pinMapList.GetPinMap(name1); \
 	const StiPinMap& pinMap2 = pinMapList.GetPinMap(name2); \
    int numberOfSites = pinMapList.GetNumberOfSites();      \
    for (int i = 0; i < numberOfSites; i++)			        \
	{												        \
		SITES site = (SITES)i;						        \
        if (pinMapList.DoSite(site))                        \
		{											        \
		    FUNC;									        \
		}											        \
	}	
#endif