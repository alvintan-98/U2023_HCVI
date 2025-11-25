//--------------------------------------------------------------------------
// Edit Buffer
//
//--------------------------------------------------------------------------
 
#ifndef StiEditBuffer_H
#define StiEditBuffer_H

class StiEditBuffer : public CObject 
{
    public:
    const CString& GetFileName (void) const {return m_fileName;}
    void SetFileName (const char* in) {m_fileName = in;}
    UINT GetExtensionSize (void) const {return m_extensionSize;}
    void SetExtensionSize (UINT in) {m_extensionSize = in;}
    UINT GetLength (void) const {return m_fileSize;}
    const char* GetBufferAddr (void) const {return (const char*) m_bufferMMFView;}

    StiEditBuffer ();
    virtual ~StiEditBuffer ();
    StiEditBuffer (const StiEditBuffer&);
    StiEditBuffer& operator = (const StiEditBuffer&);

    BOOL ReadFile   (const char* fileName, UINT extensionSize = 0);
    BOOL WriteFile  (const char* fileName);
    BOOL Allocate   (UINT size);
    BOOL DeAllocate (void);
    
    BOOL InsertAt   (UINT position, const char* string);
    BOOL InsertAt   (UINT position, int length);
    BOOL ReplaceAt  (UINT position, const char* string);
    BOOL RemoveAt   (UINT position, int length);
    
    int  Find                   (const char  letter, int startingPoint = 0);
    int  ReverseFind            (const char  letter, int startingPoint = 0);
    int  FindString             (const char* string, int startingPoint = 0);
    int  FindStringNoCase       (const char* string, int startingPoint = 0);
    int  ReverseFindString      (const char* string, int startingPoint = 0);
    int  ReverseFindStringNoCase(const char* string, int startingPoint = 0);
    BOOL RemoveLineContaining   (const CString& uniqueString, int startingPoint = 0, int endingPoint = -1);
	CString GetLine(int * pos);
	BOOL ReplaceLineAt (CString line,int * pos);
	BOOL RemoveLineAt (int * pos);

    
    private:
    CString m_fileName;
    UINT    m_extensionSize;
    UINT    m_allocationSize;
    UINT    m_fileSize;
    HANDLE  m_bufferFileMap;
    void*   m_bufferMMFView;
};
#endif
