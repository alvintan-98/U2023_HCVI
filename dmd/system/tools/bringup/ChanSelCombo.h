//  ChanSelCombo.h
//

#ifndef INCLUDED_CHANSELCOMBO
#define INCLUDED_CHANSELCOMBO

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

#include <list>

#include <wx/combobox.h>

class ChanRange
{
  public:
    ChanRange(int iFrom, int iTo):m_iFrom(iFrom), m_iTo(iTo)
    {
    }

    bool operator==(const ChanRange & p) const
    {
        return m_iFrom == p.m_iFrom && m_iTo == p.m_iTo;
    }
    bool operator!=(const ChanRange & p) const
    {
        return !(*this == p);
    }

    int m_iFrom;
    int m_iTo;
};

typedef
    std::list <
    ChanRange >
    ChanRangeList;


class
    CSCChanSelCombo:
    public
    wxComboBox
{
  public:

    CSCChanSelCombo(wxWindow * pParent, wxWindowID id = -1,
                    const wxString & value =
                    wxEmptyString, const wxPoint & pos =
                    wxDefaultPosition, const wxSize & size =
                    wxDefaultSize, int n = 0, const wxString choices[] =
                    (const wxString *) NULL, long style = 0);

     ~
    CSCChanSelCombo();

//event handlers  
    void
    OnTextEnter(wxCommandEvent & event);

    //bool InsertIntoCombo(int iChannels);
    bool
    InsertIntoCombo(int iFrom, int iTo);

  private:
    void
    Init();

    bool
    GetChannels(ChanRangeList & lsChannels);
    void
    FillChannels(ChanRangeList & lsChannels, int &iFrom, int &iTo);

    bool
    ParseChannels(ChanRangeList & lsChannels);
    bool
    GetExpr(int &iInd, int &iFrom, int &iTo);
    bool
    GetRange(int &iInd, int &iFrom, int &iTo);
    bool
    GetSegment(int &iInd, int &iFrom, int &iTo);
    bool
    GetNum(int &iInd, int &iNum);
    bool
    SkipSpaces(int &iInd);

    int
    SuchChanRegList(ChanRangeList & lsChannels);
    void
    AddToTop(wxString str, ChanRangeList * plsChannels);
    void
    Replace(int iChanList, wxString str);


  private:
    bool
        m_bSegment;
    wxString
        m_sChannels;
    const char *
        m_pChannels;
    int
        m_iLen;

    //unsigned char m_uiRegSecChnl;
    unsigned int
        m_uiFrom;
    unsigned int
        m_uiTo;

    bool
        m_bStrCorrect;
    wxString
        m_sLog;

    DECLARE_EVENT_TABLE()

};


#endif //INCLUDED_CHANSELCOMBO
