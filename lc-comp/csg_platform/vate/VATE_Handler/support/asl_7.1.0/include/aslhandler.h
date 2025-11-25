// aslhandler.h: interface for the aslhandler class.
//
//////////////////////////////////////////////////////////////////////
#if !defined(AFX_ASLHANDLER_H__617EA375_2598_11D2_B6AC_00104B3372B6__INCLUDED_)
#define AFX_ASLHANDLER_H__617EA375_2598_11D2_B6AC_00104B3372B6__INCLUDED_

// undef handler_class first, 
#ifdef HANDLER_CLASS
#undef HANDLER_CLASS
#endif

#pragma warning( disable : 4996 )

#ifdef HANDLER_MGR_EXE 
	#define HANDLER_CLASS   __declspec(dllexport)
#elif defined ASL_EXE
	#define HANDLER_CLASS
#elif defined HANDLER_BLDR_EXE
	#define HANDLER_CLASS
#elif defined HANDLER_DLL
	#define HANDLER_CLASS	__declspec(dllexport)
#elif defined HANDLER_EXPORTS
	#define HANDLER_CLASS	__declspec(dllexport)
#elif defined CONTROL_DSP
	#define HANDLER_CLASS	__declspec(dllexport)
#else
	#define HANDLER_CLASS	__declspec(dllimport)
#endif
///////////////////////////////////////////////////////////////////////////////
// Class AslArchive
///////////////////////////////////////////////////////////////////////////////
class AslArchive
{	
public:
	enum Mode { store = 0, load = 1};

	AslArchive(HANDLE fileHandle, UINT nMode)
	{
//		ASSERT(m_pFile!=NULL); 
		m_nMode = (BOOL) nMode; 
		m_pFile = fileHandle;
		m_nObjectSchema = 0;
	};

	~AslArchive(){};

// Attributes
	BOOL IsLoading() const;
	BOOL IsStoring() const;

	UINT GetObjectSchema(); // versioning
	void SetObjectSchema(UINT nSchema);

// Operations
	UINT Read(void* lpBuf, UINT nMax);
	void Write(const void* lpBuf, UINT nMax);

	DWORD GetArchiveSize();		//ERT 138042

public:

	// insertion operations
	AslArchive& operator<<(BYTE by);
	AslArchive& operator<<(WORD w);
	AslArchive& operator<<(LONG l);
	AslArchive& operator<<(DWORD dw);
	AslArchive& operator<<(float f);
	AslArchive& operator<<(double d);

	AslArchive& operator<<(int i);
	AslArchive& operator<<(short w);
	AslArchive& operator<<(char ch);
	AslArchive& operator<<(unsigned u);

	// extraction operations
	AslArchive& operator>>(BYTE& by);
	AslArchive& operator>>(WORD& w);
	AslArchive& operator>>(DWORD& dw);
	AslArchive& operator>>(LONG& l);
	AslArchive& operator>>(float& f);
	AslArchive& operator>>(double& d);

	AslArchive& operator>>(int& i);
	AslArchive& operator>>(short& w);
	AslArchive& operator>>(char& ch);
	AslArchive& operator>>(unsigned& u);

// Implementation
public:
	// public for advanced use
	UINT m_nObjectSchema;

protected:
	// archive objects cannot be copied or assigned
	AslArchive(const AslArchive& arSrc);
	void operator=(const AslArchive& arSrc);

	/* later provide disk optimization
	BYTE *m_lpBufStart;
	BYTE *m_lpBufMax;
	BYTE *m_lpBufCur;
	int m_nBufSize;
	*/

	BOOL m_nMode;
//	FILE * m_pFile;		// can't use stream, since CFile is not compatible with stream
	HANDLE m_pFile;		// operating system file handle
};


inline BOOL AslArchive::IsLoading() const
{ return m_nMode;}
inline BOOL AslArchive::IsStoring() const
{ return !m_nMode;}

inline UINT AslArchive::Read(void* lpBuf, UINT nMax)
{	DWORD bytesRead; 
	::ReadFile(m_pFile, lpBuf, nMax, &bytesRead, NULL); 
	return UINT(bytesRead);
}

inline void AslArchive::Write(const void* lpBuf, UINT nMax)
{	DWORD bytesWriten;
	::WriteFile(m_pFile, lpBuf, nMax, &bytesWriten, NULL);
}

//ERT 138042
inline DWORD AslArchive::GetArchiveSize()
{
	DWORD FileSizeHigh = 0;
	return ::GetFileSize(m_pFile, &FileSizeHigh);
}

inline UINT AslArchive::GetObjectSchema()
{ return m_nObjectSchema;}
inline void AslArchive::SetObjectSchema(UINT nSchema)
{ m_nObjectSchema = nSchema;}

inline AslArchive& AslArchive::operator<<(BYTE by)
{Write(&by, sizeof(BYTE)); return *this;}
inline AslArchive& AslArchive::operator<<(WORD w)
{Write(&w, sizeof(WORD)); return *this;}
inline AslArchive& AslArchive::operator<<(LONG l)
{Write(&l, sizeof(LONG)); return *this;}
inline AslArchive& AslArchive::operator<<(DWORD dw)
{Write(&dw, sizeof(DWORD)); return *this;}
inline AslArchive& AslArchive::operator<<(float f)
{Write(&f, sizeof(float)); return *this;}
inline AslArchive& AslArchive::operator<<(double d)
{Write(&d, sizeof(double)); return *this;}

inline AslArchive& AslArchive::operator<<(int i)
{ return AslArchive::operator<<((LONG)i); }
inline AslArchive& AslArchive::operator<<(unsigned u)
{ return AslArchive::operator<<((LONG)u); }
inline AslArchive& AslArchive::operator<<(short w)
{ return AslArchive::operator<<((WORD)w); }
inline AslArchive& AslArchive::operator<<(char ch)
{ return AslArchive::operator<<((BYTE)ch); }

inline AslArchive& AslArchive::operator>>(BYTE &by)
{Read(&by, sizeof(BYTE)); return *this;}
inline AslArchive& AslArchive::operator>>(WORD &w)
{Read(&w, sizeof(WORD)); return *this;}
inline AslArchive& AslArchive::operator>>(LONG &l)
{Read(&l, sizeof(LONG)); return *this;}
inline AslArchive& AslArchive::operator>>(DWORD &dw)
{Read(&dw, sizeof(DWORD)); return *this;}
inline AslArchive& AslArchive::operator>>(float &f)
{Read(&f, sizeof(float)); return *this;}
inline AslArchive& AslArchive::operator>>(double &d)
{Read(&d, sizeof(double)); return *this;}

inline AslArchive& AslArchive::operator>>(int& i)
{ return AslArchive::operator>>((LONG&)i); }
inline AslArchive& AslArchive::operator>>(unsigned& u)
{ return AslArchive::operator>>((LONG&)u); }
inline AslArchive& AslArchive::operator>>(short& w)
{ return AslArchive::operator>>((WORD&)w); }
inline AslArchive& AslArchive::operator>>(char& ch)
{ return AslArchive::operator>>((BYTE&)ch); }


///////////////////////////////////////////////////////////////////////////////
// Class CAslHandler
///////////////////////////////////////////////////////////////////////////////


#define MAX_SITE_IN_TTL_ASLHANDLER 4
#define MAX_SITE_IN_ASLHANDLER	128 //255
#define MAX_SITES_FOR_DATALOG	128 //255

#define CURRENT_VERSION			13
//version history:
//	ver 12: added configurable latch reset
//	ver 13: added robot m_set_lotID variable in VATE 7.0.1

#include "handdefs.h"	// Added by ClassView

//These #defines are used:
//	1. determine which signal edge to reset the latch on (in parallel.cpp)
//	2. which bitmap to display in the Timing dialog box in HandlerManager.exe
#define LBIN 0 //leading  BIN
#define LEOT 1 //leading  EOT
#define TEOT 2 //trailing EOT
#define TBIN 3 //trailing BIN

class HANDLER_CLASS CAslHandler 
{
	// attributes:
public:

	// embedded class/structure definition
	class HANDLER_CLASS CPinDef
	{
	public:
		BYTE	logic;			// positive or negative
		BYTE	latched;		
		BYTE	pinNo;			// registerNo actually
		CPinDef()
		{ 
			logic = POSITIVE_LOGIC; 
			latched = FALSE; 
			pinNo = 0xFF; 
		}
		CPinDef(BYTE param_logic, BYTE param_latched, BYTE param_pin)
		{
			logic = param_logic; 
			latched = param_latched; 
			pinNo = param_pin; 
		};
	};

	class HANDLER_CLASS CBinningDef
	{
	public:
		BYTE	type;			// BCD, PARALLEL, HEX
		BYTE	pinNo[8];		// different type has different pin def
								// improve it later
		CBinningDef(){type = BCD_BINNING;}
	};

	class HANDLER_CLASS CHandlerSitedef
	{
	public:
		CPinDef		sot;
		CPinDef		eot;
		CPinDef		eow;
		CPinDef		bin;		// only logic POSITIVE/NEGATIVE, and latched is important to us
		CPinDef		retest;
		CBinningDef binningDef;
	};
	
// class attributes 
private:
	char m_handlerName[MAX_PATH];	// the same as the file name this structure
									// serialize to/from, 
	unsigned int	m_j_conn[MAX_SITE_IN_TTL_ASLHANDLER];
	unsigned int	m_pin_ver;
	unsigned int	m_numSites;
	unsigned int	m_wait_active_sites;
	BOOL m_wafer;
	BOOL m_set_lotID;
	BOOL m_ping_pong;
	BOOL m_sync_sot;

	CHandlerSitedef m_sitePins[MAX_SITE_IN_TTL_ASLHANDLER];
	CPinDef			m_syncPin;

	int	T1;	// delay before sending Bin signal
	int T2;	// Bin signal duration
	int T3;	// delay before sending Eot signal
	int T4;	// Eot signal duration
	int T5;	// delay after stop BIN

	int ResetEdge;

	// setup line	???

// Constructors
public:

	CAslHandler();
	
	CAslHandler( const CAslHandler &s )  // copy ctor
	{ 
		strcpy(m_handlerName, s.m_handlerName);
		m_numSites = s.m_numSites; 
		m_wafer = s.m_wafer;
		m_set_lotID = s.m_set_lotID;
		m_ping_pong = s.m_ping_pong;
		m_sync_sot = s.m_sync_sot;
		m_wait_active_sites = s.m_wait_active_sites;
		for(int i=0; i <MAX_SITE_IN_TTL_ASLHANDLER; i++)
		{
			m_sitePins[i] = s.m_sitePins[i];
		}
		m_syncPin = s.m_syncPin;
		T1 = s.T1;
		T2 = s.T2;
		T3 = s.T3;
		T4 = s.T4;
		T5 = s.T5;
		ResetEdge = s.ResetEdge;
	}
	CAslHandler& operator=( const CAslHandler &s )  // assignment operator
	{
		strcpy(m_handlerName, s.m_handlerName);	
		m_numSites = s.m_numSites; 
		m_wafer = s.m_wafer;
		m_set_lotID = s.m_set_lotID;
		m_ping_pong = s.m_ping_pong;
		m_sync_sot = s.m_sync_sot;
		m_wait_active_sites = s.m_wait_active_sites;
		for(int i=0; i <MAX_SITE_IN_TTL_ASLHANDLER; i++)
		{
			m_sitePins[i] = s.m_sitePins[i];
		}
		m_syncPin = s.m_syncPin;
		T1 = s.T1;
		T2 = s.T2;
		T3 = s.T3;
		T4 = s.T4;
		T5 = s.T5;
		ResetEdge = s.ResetEdge;
		return *this; 
	}

// Operations


	bool SetNumSites(unsigned int param_numSites);
	unsigned int GetNumSites(){return m_numSites;};

	void SetWafer(BOOL param_wafer){ m_wafer = param_wafer;};
	BOOL IsWafer(){return m_wafer;};

	void SetEqupSetLotID(BOOL param_set_lotID){ m_set_lotID = param_set_lotID;};
	BOOL IsEqupSetLotID(){return m_set_lotID;};

	void SetPingPong(BOOL param_ping_pong){ m_ping_pong = param_ping_pong;};
	BOOL IsPingPong(){return m_ping_pong;};
	
	void SetSyncMode(BOOL mode){m_sync_sot = mode;};
	BOOL GetSyncMode(){return m_sync_sot;};
	
	void SetSOTTiming(int t1){m_wait_active_sites = t1;};
	unsigned int GetSOTTiming(){return m_wait_active_sites;};

	int GetT1(){return T1;};
	int GetT2(){return T2;};
	int GetT3(){return T3;};
	int GetT4(){return T4;};
	int GetT5(){return T5;};
	int GetResetEdge()
	{
		if(ResetEdge < LBIN || ResetEdge > TBIN)
			ResetEdge = LEOT;
		return ResetEdge;
	};
	void SetT1(int param_t1){T1 = param_t1;};
	void SetT2(int param_t2){T2 = param_t2;};
	void SetT3(int param_t3){T3 = param_t3;};
	void SetT4(int param_t4){T4 = param_t4;};
	void SetT5(int param_t5){T5 = param_t5;};
	void SetResetEdge(int param_reset){ResetEdge = param_reset;};

	bool GetSotPin(unsigned int  param_site, CPinDef & param_pin);
	bool GetSyncSotPin(CPinDef & param_pin);
	bool GetEotPin(unsigned int  param_site, CPinDef & param_pin);
	bool GetEowPin(unsigned int  param_site, CPinDef & param_pin);
	bool GetRetestPin(unsigned int  param_site, CPinDef & param_pin);
	bool GetBinPin(unsigned int  param_site, CPinDef & param_pin);
	bool GetBinningDef(unsigned int  param_site, CBinningDef & param_binningDef);

	int GetJConnector(unsigned int param_site){return m_j_conn[param_site];};
	void SetJConnector(unsigned int param_site, int param_j){m_j_conn[param_site] = param_j;}; 	

	bool SetSotPin(unsigned int  param_site, CPinDef param_pin);
	bool SetSyncSotPin(CPinDef param_pin);
	bool SetEotPin(unsigned int  param_site, CPinDef param_pin);
	bool SetEowPin(unsigned int  param_site, CPinDef param_pin);
	bool SetBinPin(unsigned int  param_site, CPinDef param_pin);
	bool SetRetestPin(unsigned int  param_site, CPinDef param_pin);
	bool SetBinningDef(unsigned int  param_site, CBinningDef param_binningDef);
 
// Implementation
public:
	void SetHandlerName(char *p_handlerName);
	char * GetHandlerName();
	virtual void Serialize(AslArchive& ar);
	virtual ~CAslHandler();
};

#endif // !defined(AFX_ASLHANDLER_H__617EA375_2598_11D2_B6AC_00104B3372B6__INCLUDED_)
