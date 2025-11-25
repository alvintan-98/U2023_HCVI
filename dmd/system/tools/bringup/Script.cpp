// Script.cpp: implementation of the CSCProject class.
//
//////////////////////////////////////////////////////////////////////
#include <wx/docview.h>
#include <wx/file.h>
#include <wx/log.h>

#if defined(__WXGTK__)
#include <unistd.h>
#include <sys/types.h>
#else
#include <io.h>
#endif

#include "Script.h"
#include "BringupView.h"
#include "Lexer.h"


//===============================================================================
//              CSCSrciptBase 
//===============================================================================

CSCSrciptBase::CSCSrciptBase()
{
};


CSCSrciptBase::~CSCSrciptBase()
{
}

//===============================================================================
//              CSCSrciptBreak 
//===============================================================================
CSCSrciptBreak::CSCSrciptBreak()
{
};


CSCSrciptBreak::~CSCSrciptBreak()
{
}


//=============================================================================
//          CSCScriptLoop
//=============================================================================
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCScriptLoop::CSCScriptLoop(unsigned int uiLoops, long iLoopBeginLine):
m_uiLoops(uiLoops),
m_uiCounter(1),
m_iLoopBeginLine(iLoopBeginLine), m_iLoopEndLine(-1), m_uiBegOff(0)
{

}

void
CSCScriptLoop::IncCounter()
{
    if (m_uiLoops)
        m_uiCounter++;
}


//===============================================================================
//              CSCSrciptEndLoop 
//===============================================================================
CSCSrciptEndLoop::CSCSrciptEndLoop()
{
};


CSCSrciptEndLoop::~CSCSrciptEndLoop()
{
}

//===============================================================================
//              CSCScriptInclude
//===============================================================================
CSCScriptInclude::CSCScriptInclude()
{
};


CSCScriptInclude::~CSCScriptInclude()
{
}

void
CSCScriptInclude::setFilePath(char *strFilePath)
{
    m_strFilePath = &(strFilePath[1]);
    m_strFilePath.RemoveLast();
};

//===============================================================================
//              CSCScriptFile
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCScriptFile::CSCScriptFile(CSCBringupView * pView):
m_pView(pView),
m_wxFileName(pView->GetDocument()->GetFilename()),
m_pFile(NULL),
m_pBuffer(NULL),
m_Length(0),
m_dwBufOffset(0),
m_lExecLine(0),
m_lStartLine(-1), m_lStopLine(-1), m_bActivate(false), m_pLx(NULL)
{
    m_strText = m_pView->GetTextEdit()->GetValue();

    m_Length = m_strText.Len();
    m_pBuffer = (char *) m_strText.c_str();

    m_pLx = new CSCLexer();
    m_pLx->Init(m_pBuffer, m_Length);

    LineOffsets();
    m_bSaveChangBM = false;
}

CSCScriptFile::CSCScriptFile():
m_pView(NULL),
m_pFile(NULL),
m_pBuffer(NULL),
m_Length(0),
m_dwBufOffset(0),
m_lExecLine(0),
m_lStartLine(-1), m_lStopLine(-1), m_bActivate(false), m_pLx(NULL)
{
  m_bSaveChangBM = false;
}

CSCScriptFile::CSCScriptFile(wxFileName & fileName):
m_pView(NULL),
m_wxFileName(fileName),
m_pFile(NULL),
m_pBuffer(NULL),
m_Length(0),
m_dwBufOffset(0),
m_lExecLine(0),
m_lStartLine(-1), m_lStopLine(-1), m_bActivate(false), m_pLx(NULL)
{
  m_bSaveChangBM = false;
    if (m_wxFileName.IsOk()) {
        m_pFile = new wxFile(m_wxFileName.GetFullPath());
        if (m_pFile->IsOpened()) {
            m_Length = m_pFile->Length();
            m_pBuffer = new char[m_Length + 1];

            if (m_pFile->Read((void *) m_pBuffer, m_Length) != m_Length) {
                delete m_pFile;

                m_pFile = NULL;
                delete[]m_pBuffer;
                m_pBuffer = NULL;
            } else {
                LineOffsets();
                m_pLx = new CSCLexer();
                m_pLx->Init(m_pBuffer, m_Length);
            }
        }
    }
}

CSCScriptFile::CSCScriptFile(wxFileName & fileName, bool bSaveChangBM):
m_pView(NULL),
m_wxFileName(fileName),
m_pFile(NULL),
m_pBuffer(NULL),
m_Length(0),
m_dwBufOffset(0),
m_lExecLine(0),
m_lStartLine(-1), m_lStopLine(-1), m_bActivate(false), m_pLx(NULL)

{
  m_bSaveChangBM = bSaveChangBM;
  
    if (m_wxFileName.IsOk()) {
        m_pFile = new wxFile(m_wxFileName.GetFullPath(), wxFile::read_write);
        if (m_pFile->IsOpened()) {
            m_Length = m_pFile->Length();
            m_pBuffer = new char[m_Length + 1];

            if (m_pFile->Read((void *) m_pBuffer, m_Length) != m_Length) {
                delete m_pFile;

                m_pFile = NULL;
                delete[]m_pBuffer;
                m_pBuffer = NULL;
            } else {              
                            
                LineOffsets();
                m_pLx = new CSCLexer();
                m_pLx->Init(m_pBuffer, m_Length);
            }
        }
    }
}

CSCScriptFile::~CSCScriptFile()
{
    ClearScriptLoopStack();

    m_pLx->RecoverBuffer();

    if (m_strText.c_str() != m_pBuffer)
        delete[]m_pBuffer;

    delete m_pLx;

    m_lstLinePos.clear();

    delete m_pFile;

    if(m_bSaveChangBM)
      delete[] m_pBM_Buffer;

}

void
CSCScriptFile::setView(CSCBringupView * pView)
{
    m_pView = pView;
}

CSCBringupView *
CSCScriptFile::getView()
{
    return m_pView;
}

void
CSCScriptFile::AddReplaceData(CSCBuCommon::EDataRadix iRadix,
                              CSCBuCommon::EEqualSign eEqualSign,
                              CSCBuCommon::EExpect eExpect, long lLine,
                              long lFrom, long lTo, unsigned int uiRdData)
{
    CSCBuCommon::ReplaceDataList::iterator i;
    for (i = m_lstReplaceData.begin(); i != m_lstReplaceData.end(); ++i) {
        if (i->m_lPosFrom == lFrom && i->m_lPosTo == lTo) {
            i->m_uiRegData = uiRdData;
            i->m_eExpect = eExpect;
            return;
        }
    }
    m_lstReplaceData.
        push_back(CSCBuCommon::
                  ReplaceData(iRadix, eEqualSign, eExpect, lLine, lFrom, lTo,
                              uiRdData));
}

wxString
CSCScriptFile::GetFullPath() const
{
    if (m_pView)
        return m_pView->GetDocument()->GetFilename();
    else
        return m_wxFileName.GetFullPath();
};

#if 0
/*
long CSCScriptFile::MoveToStratLinePos(long iStartLine)
{
   long lStartLinePos=0;

   assert(m_dwBufOffset == 0);
   
   if(!iStartLine)
      return lStartLinePos;

   long i = 0; 

   for(m_dwBufOffset = 0; m_dwBufOffset < m_Length && i < iStartLine; m_dwBufOffset++)
   {
      if(m_pBuffer[m_dwBufOffset] =='\n')
      {
         lStartLinePos = m_dwBufOffset+1;
         m_lstLinePos.push_back(lStartLinePos);
         i++;
      }
   }
   return lStartLinePos;
}
*/
#endif

void
CSCScriptFile::LineOffsets()
{
    m_lstLinePos.push_back(0);

    for (off_t i = 0; i < m_Length; i++) {
        if (m_pBuffer[i] == '\n') {
            m_lstLinePos.push_back(i + 1);
            //wxLogDebug("m_lstLinePos[%i]=%#x", m_lstLinePos.size()-1, m_lstLinePos.back());
        }
    }
}

long
CSCScriptFile::GetLineOff(unsigned int uiLine)
{
    assert(uiLine < m_lstLinePos.size());

    std::list < long >::iterator it;

    for (it = m_lstLinePos.begin(); it != m_lstLinePos.end() && uiLine;
         ++it, --uiLine);
    return *it;
}

void
CSCScriptFile::ResetLexer()
{
    m_dwBufOffset = 0;
    m_pLx->SetCharPos(0);
};


void
CSCScriptFile::ClearScriptLoopStack()
{
    while (m_ScriptLoopStack.size()) {
        delete m_ScriptLoopStack.top();

        m_ScriptLoopStack.pop();
    }
}

//Removes the text starting at the first given position up to (but not including) the character 
//at the last position.

void
CSCScriptFile::Remove(long lPosFrom, long lPosTo)
{ 
  int nLen = lPosTo - lPosFrom;

  char* pStart = m_pBM_Buffer + lPosTo;  
  memcpy(m_pBM_Buffer + lPosFrom, pStart, (m_BM_Length - lPosTo)*sizeof(char));

  m_BM_Length = m_BM_Length - nLen;

}

void
CSCScriptFile::WriteText(long lPos, wxString sRdData)
{ 

  int nLen = sRdData.Len();
  assert(m_BM_Length + nLen<=m_BMBuffSize);
          
  int i;
  for( i = m_BM_Length-1; i>= lPos; --i)
    m_pBM_Buffer[i+nLen] = m_pBM_Buffer[i];

  strncpy(m_pBM_Buffer + lPos, sRdData.c_str(), nLen);
       
  m_BM_Length += nLen;

}

void
CSCScriptFile::SaveBMChanges()
{
   m_pFile->Seek(0);
   m_pFile->Write(m_pBM_Buffer,m_BM_Length-1);

  if(m_Length > m_BM_Length-1)
#if defined(__WXGTK__)
    ftruncate(m_pFile->fd(),m_BM_Length-1);
#else
    _chsize(m_pFile->fd(),m_BM_Length-1);
#endif
}

void
CSCScriptFile::CalcBMBuffSize(int iBuffOffset)
{  
  if(m_bSaveChangBM)
  {    
    m_BM_Length = m_Length + 1;
    m_BMBuffSize = m_Length + iBuffOffset + 1;
        
    m_pBM_Buffer = new char[m_BMBuffSize];   
    
    m_pFile->Seek(0);
    m_pFile->Read((void *) m_pBM_Buffer, m_Length);
    
    m_pBM_Buffer[m_Length] = 0;
  }
}
