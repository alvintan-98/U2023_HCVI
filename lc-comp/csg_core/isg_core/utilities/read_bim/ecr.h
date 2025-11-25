#ifndef _ECR_H_INCLUDED_


enum _ECR_MAP_ {
	ECR_UNKNOWN,
	ECR_BIM,
	ECR_FBM,
	ECR_BMP
};


_ECR_MAP_ ecr_scan_file(const char *filename);

unsigned int ecr_get_fileRevision(_ECR_MAP_ emap);
bool ecr_bigEndian(_ECR_MAP_ emap);
bool ecr_eow(_ECR_MAP_ emap);

unsigned int ecr_get_StrInfoCount(_ECR_MAP_ emap);
const char *ecr_getHdrInfo(_ECR_MAP_ emap, unsigned int infoRef, char *attr, char *value);

unsigned int ecr_get_IntInfoCount(_ECR_MAP_ emap);
int ecr_getIntHdrInfo(_ECR_MAP_ emap, unsigned int infoRef, char *attr);

unsigned int ecr_get_RleCount(void);
unsigned int ecr_get_RlePair(unsigned int i, unsigned int *r, BYTE b[8]);


unsigned int ecr_get_numBlocks(_ECR_MAP_ emap);

unsigned int ecr_get_minRow(_ECR_MAP_ emap, int blk);
unsigned int ecr_get_maxRow(_ECR_MAP_ emap, int blk);
unsigned int ecr_get_minCol(_ECR_MAP_ emap, int blk);
unsigned int ecr_get_maxCol(_ECR_MAP_ emap, int blk);

const char * ecr_get_testName(_ECR_MAP_ emap, int blk);
const char * ecr_get_blockName(_ECR_MAP_ emap, int blk);

unsigned long ecr_get_x(_ECR_MAP_ emap, int blk);
unsigned long ecr_get_y(_ECR_MAP_ emap, int blk);

unsigned long ecr_get_numIO(_ECR_MAP_ emap, int blk);

unsigned long ecr_get_minMargin(_ECR_MAP_ emap, int blk);
unsigned long ecr_get_maxMargin(_ECR_MAP_ emap, int blk);

const char * ecr_get_scanDir(_ECR_MAP_ emap, int blk);

unsigned int ecr_get_numBinBlocks(_ECR_MAP_ emap);

unsigned long ecr_get_binX(_ECR_MAP_ emap, int blk);
unsigned long ecr_get_binY(_ECR_MAP_ emap, int blk);
const char * ecr_get_binName(_ECR_MAP_ emap, int blk);
unsigned long ecr_get_hardBin(_ECR_MAP_ emap, int blk);
unsigned long ecr_get_softBin(_ECR_MAP_ emap, int blk);
const char * ecr_get_testResultStr(_ECR_MAP_ emap, int blk);

bool ecr_get_bmp_settings(_ECR_MAP_ emap, int blk, unsigned int *width, unsigned int *height, unsigned int *bitRatio, unsigned int *bc);
const void *ecr_get_bmp(void);

bool ecrSetFastAddrSize(unsigned int fastAddrLines, unsigned int *nXspan, unsigned int *nYspan);
unsigned int ecrGetFastAddrSize(void);

bool ecrBimToFbm(const char *outDir, bool outDirIsFile = false, char *processCode = NULL);

bool clearAllEcr(void);

bool newFBMmap(bool isPass = true, const char *fName = NULL);

bool setFBMdata(char *productName, char *programName, char *tName, char *lotID, char *dateStr, char *process, int x, int y, int xSize, int ySize, int nIO, int wafer);

bool writeFBMdata(void);

#define _ECR_H_INCLUDED_
#endif // _ECR_H_INCLUDED_
