
#ifndef GENERIC_LOADER_HXX
#define GENERIC_LOADER_HXX

#ifndef PATTERNLOAD_HXX
#include <PSeq_loader.hxx>
#endif
#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif

#define EV_PSEQ_RESOLVE_REF 1
#define EV_PSEQ_LOAD_REF 2
#define EV_PSEQ_RESOLVE_AND_LOAD 3

class EVO_Thread;
class EVO_TIPattern;

class EVO_GenericLoader {
    public:
	EVO_GenericLoader (BaseSymbol *parent);
	~EVO_GenericLoader ();

	boolean	Ready (EVP_ExecutionMode mode);

	// diana, the argument loader was a BaseSharedObject, but it is always 
	// called with a EVP_PSeqLoader* and it is assigned to a EVP_PSeqLoaderPtr.
	// This was causing an ambiguity in gcc so I updated it.
	void AddLoader (EVP_ExecutionMode mode, EVP_PSeqLoader *loader);
	void RemoveLoader (EVP_ExecutionMode mode);

	BaseSymbol *GetParent ();

	void AddPattern (PatternLV *pat, int flags); 	         /* broadcast */
	void AddPattern (PatternLV *pat, int vsegid, int flags); /* broadcast */
	PatternLV *GetPattern (int which);

	EVS_loader_status_t GetStatus ();               
	void SetStatus (EVS_loader_status_t bits, EVP_ExecutionMode force_exec_mode = EVP_END_EXECUTE_MODE); 	/* broadcast */
	void ResetStatus (EVS_loader_status_t bits);    
	void ForcePatternLoad (EVS_loader_status_t); 	/* broadcast */

	void Zap ();					/* broadcast */
	int GetNumPats ();		

	PatternLV *FindPattern (int pid, int *position = NULL, ev_SiteNumber site = ev_AllSites);	

        boolean LoadAllPatternParts();

	boolean Evaluate (); 				
	boolean Allocate (); 				
	void ClearContigPatterns (); 			

	void ResyncToPatterns (); 			
							
        void PreSize (int);
	boolean HasLC_MicroInstr () const;		/* Returns TRUE if any pattern has LCn  micro-instruction on any of it's vector */
	boolean HasLCR_MicroInstr () const;		/* Returns TRUE if any pattern has LCRn micro-instruction on any of it's vector */
	void SetHasLC_MicroInstr (boolean flag);	/* Method to Set/Reset the LC_MicroInstrFlag */
	void SetHasLCR_MicroInstr (boolean flag);	/* Method to Set/Reset the LCR_MicroInstrFlag */

        //DPRO 3GL+ support
	// void GenDproDataForAllPatterns();
	void LoadDproData(boolean preload);
	boolean ValidateDproData();
	void SetDproDataDirty(boolean);
            //get dpro capture data defined in this thread
	// const EVD_DproCaptureDataArray &GetDproCaptureDataList() const;

        //DSP Send 3GL+ support
	// void GenDspSendDataForAllPatterns();
	void LoadDspSendStrobes(boolean preload);
	boolean LoadDspSendLLA( void );
	boolean ValidateDspSendData();
	void SetDspSendDataDirty(boolean);
	evLicenseState ValidateLicense();
    

	void DebugDump (FILE *fout = stderr, int indent = 0);
	
    private:
	BaseSymbolPtr		Parent;
	EVP_PSeqLoaderPtr	Ldr[EVP_END_EXECUTE_MODE];                    

	EVP_PSeqLoader *GetLoader (EVP_ExecutionMode exec_mode) const;
};

#endif
