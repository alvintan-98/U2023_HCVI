#ifndef MSDPATTERNLOADER_H
#define MSDPATTERNLOADER_H

#include <FXPatternLoadData.h>
#include <FXCPM.h>
#include <FXDPM.h>

class e_loader: public base_msd_exception {
public:
    e_loader(const char* msg = NULL, const char* fileName = NULL, int line = 0) 
        : base_msd_exception(msg,fileName,line) {}
};

class e_loader_error : public e_loader{
public:
    e_loader_error(const char* msg = NULL, const char* fileName = NULL, int line = 0): e_loader(msg, fileName, line){ }
};

class MsdPatternLoader {
public:
    static const unsigned int MAX_AVAILABLE_CPM;

    MsdPatternLoader(const char *patternName = NULL, MSD_PATTERN_LOAD_MODE mode = MSD_LOAD_DEFAULT);
    MsdPatternLoader(FXPatternLoadData* patternFile);
    
    void SetPatternName(const char* patternName);

    void SetLoadMode(MSD_PATTERN_LOAD_MODE mode) {m_mode = mode;}
    MSD_PATTERN_LOAD_MODE LoadMode() const {return m_mode;}
	bool ReplicateAllPECs() const {return m_mode & MSD_LOAD_REPLICATE_ALL_PECS? true : false;}
    const char* PatternName() const {return m_patternName.c_str();}
    
    FXPatternList& GetPatternList() const;
    FXPatternLoadData& GetPatternFile();
    Pattern& GetPattern();
    PatternSequence& GetPatSequence();

    FXCPM* CPM() const {return &MsdCPM();}
    FXDPM* DPM() const {return &MsdDPM();}

    ~MsdPatternLoader();

    void SetVerbose(BOOL v) {m_verbose = v;}

private:
    string m_patternName;
    FXPatternLoadData* m_patternFile;
	//    EvMSD* m_MSD;

    unsigned int m_cpmVectorCount;
    unsigned int m_dpmVectorCount;

    int m_tsetMap[MSD_MAX_TSET_COUNT];

    BOOL m_verbose;
    MSD_PATTERN_LOAD_MODE m_mode;
    static string m_patternDir;
    
	bool IsValidPin(const EV_Pgid& pin);

};


inline FXPatternList& MsdPatternLoader::GetPatternList() const
{
    FXPatternList* pl = MSDPatternList();

    if (NULL == pl) 
        throw msd_internal_error("MSDPatternList() == NULL", __FILE__, __LINE__);
    return *pl;    
}

inline FXPatternLoadData& MsdPatternLoader::GetPatternFile()
{
    if (NULL == m_patternFile) 
        throw msd_internal_error("m_patternFile == NULL", __FILE__, __LINE__);
    
    return *m_patternFile;
}


inline Pattern& MsdPatternLoader::GetPattern()
{
    Pattern* p = GetPatternFile().GetPattern();
    if (NULL == p) 
        throw msd_internal_error("m_patternFile->GetPattern() == NULL", __FILE__, __LINE__);
    
    return *p;
}

inline PatternSequence& MsdPatternLoader::GetPatSequence()
{
    PatternSequence *ps = GetPatternFile().GetPatternSequence();
    if (NULL == ps) 
        throw msd_internal_error("m_patternFile->GetPatternSequence() == NULL", __FILE__, __LINE__);

    return *ps;
}

#endif //MSDPATTERNLOADER_H
