#include "MSVSDefs.h"

typedef enum 
{
	STITAG_NO_ERROR=0,
	STITAG_TAG_NOT_FOUND,
	STITAG_END_TAG_FOUND,
	STITAG_EOF,
	STITAG_TAGS_SKIPPED
} STITAG_ERROR_STATE;

class StiArchive: public CArchive
{
public:
	StiArchive(CFile* pFile=NULL, UINT nMode=0, int nBufSize = 4096, void* lpBuf = NULL); //to ensure UNIX compatibility
	bool GetErrorState() {return errorFlag;};
protected:
	bool endTagFlag, errorFlag;
};

void StiWriteTag(CArchive& ar, const char * tag);
int StiFindTag(CArchive& ar, const char* tag);
