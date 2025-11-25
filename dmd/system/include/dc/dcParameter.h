#ifndef __DC__PARAMETERS__H__
#define __DC__PARAMETERS__H__

#define SIMPLIFIED_PARAMS

class CParameter
{
protected:
    wxString                m_strName;

public:
    enum teParamType
    {
        keParType_Simple = 1,
        keParType_InRange = 3,
        keParType_Iterator = 7
    }                       m_typePar;

    enum teValType
    {
        keValType_Auto = 0,
        keValType_Int,
        keValType_Int_Hex,
        keValType_Real,
        keValType_String,
        keValType_Total
    }                       m_typeVal;


    bool                    m_bAllowEditting;
    wxString                m_strUnits;
    wxString                m_strDescription;
    int                     m_fltPtrPrecision;

    CParameter();
    CParameter(CParameter* pParam);
    virtual ~CParameter() {}

    // Get methods
    const char* GetName()   {  return m_strName.c_str(); }

    teValType SetValType(teValType newValType);  

#ifdef WIN32
    #pragma warning(disable : 4100)
#endif

    virtual bool GetValue(int* piVal, int nmbLoop = -1, int nmbRepeat = -1)     { *piVal = 0; return false; }
    virtual bool GetValue(double* pfVal, int nmbLoop = -1, int nmbRepeat = -1)  { *pfVal = 0.0; return false; }
    virtual bool GetValue(const char** pszVal, int nmbLoop = -1, int nmbRepeat = -1)  { *pszVal = NULL; return false; }
    virtual wxString GetValueInText(int nmbLoop = -1, int nmbRepeat = -1)       { return "";    }
    virtual bool GetValRange(int* piMin, int* piMax)                            { *piMin = *piMax = 0; return false; }
    virtual bool GetValRange(double* pdMin, double* pdMax)                      { *pdMin = *pdMax = 0.0; return false; }
    virtual void ClearValue() = 0;
    virtual CParameter* Clone() = 0;

    virtual CParameter& operator=(const CParameter& pSrcParam);
    virtual bool operator==(const CParameter& pSrcParam);

    virtual bool SetForModifications() { return false; }
    virtual bool SaveModifications()   { return false; } 
    virtual bool IsModified()          { return false; }
    virtual bool ResetModifications(bool bRestoreOldValue = false)  { return false; }
    virtual bool UpdateXmlNode(wxXmlNode* pXmlNode) { return false; }

#ifdef WIN32
    #pragma warning(default : 4100)
#endif

    // Set methods
    virtual void Reset();

    static teValType AutoDecideByText(const char* szValue);

    static CParameter* LoadParameter(wxXmlNode* pXmlNode, wxString* pStrErr); 
    virtual bool Init(wxXmlNode* pXmlNode, wxString* pStrErr); 
};


class CSimpleParam  :  public CParameter
{
protected:
    USMCVariant         m_value;
    wxString            m_strGeneric;
    USMCVariant*        m_pOldValue;
public:

    CSimpleParam() : CParameter() { m_value.d = 0.0; m_typePar = keParType_Simple; m_pOldValue = NULL; }
    CSimpleParam(CSimpleParam* pParam);
    virtual ~CSimpleParam() {   ClearValue();  }

    virtual bool GetValue(int* piVal, int nmbLoop = -1, int nmbRepeat = -1);
    virtual bool GetValue(double* pfVal, int nmbLoop = -1, int nmbRepeat = -1);
    virtual bool GetValue(const char** pszVal, int nmbLoop = -1, int nmbRepeat = -1);
    virtual wxString GetValueInText(int nmbLoop = -1, int nmbRepeat = -1);
    wxString GenerateTextValue();  // generates reversable text of pure value of int and real parameters

    virtual void ClearValue(); // {   m_value.d = 0.0;   }
//    virtual void Reset()    {   CParameter::Reset();  ClearValue(); }

    virtual bool SetValue(int iVal);
    virtual bool SetValue(double iVal);
    // If m_typeVal is keValType_Auto then value type would be decided from 'szValue' string and set to m_typeVal.
    virtual bool SetValue(const char* szValue);
    virtual CParameter* Clone();

    virtual bool Init(wxXmlNode* pXmlNode, wxString* pStrErr); 

    virtual CParameter& operator=(const CParameter& pSrcParam);
//    virtual CParameter& operator=(const CParameter* pSrcParam);

    virtual bool operator==(const CParameter& pSrcParam);

    virtual bool SetForModifications();
    virtual bool SaveModifications();
    virtual bool IsModified();
    virtual bool ResetModifications(bool bRestoreOldValue = false);
    virtual bool UpdateXmlNode(wxXmlNode* pXmlNode);
};


class CLimitedValue  :  public CSimpleParam
{
protected:
    USMCVariant         m_min;
    USMCVariant         m_max;
public:

    CLimitedValue() : CSimpleParam() {  m_typePar = keParType_InRange;   }
    CLimitedValue(CLimitedValue* pParam);
    virtual ~CLimitedValue()    {}

    virtual CParameter* Clone();
    virtual CParameter& operator=(const CParameter& srcParam);

//    virtual wxString GetValueInText(int nmbLoop = -1, int nmbRepeat = -1);
    virtual bool GetValRange(int* piMin, int* piMax);
    virtual bool GetValRange(double* pdMin, double* pdMax);

    virtual void ClearValue() {  CSimpleParam::ClearValue(); m_min.d = 0.0;  m_max.d = 0.0;   }
//    virtual void Reset()    { CSimpleParam::Reset();  m_min.d = 0.0;  m_max.d = 0.0; }

    virtual bool Init(wxXmlNode* pXmlNode, wxString* pStrErr); 

    bool SetValRange(int iMin, int iMax);
    bool SetValRange(double dMin, double dMax);

    virtual bool operator==(const CParameter& pSrcParam);
};


class CIteratedValue  :  public CLimitedValue
{
    USMCVariant         m_step;
public:

    CIteratedValue()  : CLimitedValue()  {   m_typePar = keParType_Iterator;   }
    CIteratedValue(CIteratedValue* pParam);
    virtual ~CIteratedValue() {}

    virtual CParameter* Clone();
    virtual CParameter& operator=(const CParameter& pSrcParam);

    virtual bool GetValue(int* piVal, int nmbLoop = -1, int nmbRepeat = -1);
    virtual bool GetValue(double* pfVal, int nmbLoop = -1, int nmbRepeat = -1);
    virtual bool GetValue(const char** pszVal, int nmbLoop = -1, int nmbRepeat = -1);
    virtual wxString GetValueInText(int nmbLoop = -1, int nmbRepeat = -1);
//    virtual bool GetValRange(int* piMin, int* piMax);
//    virtual bool GetValRange(double* pdMin, double* pdMax);

    virtual void ClearValue() {  CLimitedValue::ClearValue(); m_step.d = 0.0;   }
//    virtual void Reset()    {   CLimitedValue::Reset();  m_step.d = 0.0;  }

    virtual bool Init(wxXmlNode* pXmlNode, wxString* pStrErr); 

    bool SetValStep(int iStep);
    bool SetValStep(double dStep);
    bool GetValStep(int* piStep);
    bool GetValStep(double* pdStep);

    virtual bool operator==(const CParameter& pSrcParam);
};


#endif  //  __DC__PARAMETERS__H__
