#ifndef _ECR_CLASSES_H_INCLUDED_


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

typedef std::map<CStdStringA, CStdStringA >	Str2Str;
typedef std::map<CStdStringA, unsigned int >	Str2UI;
//typedef std::pair<unsigned int, unsigned int[2]>	RLE_PAIR;
typedef std::pair<unsigned int, unsigned _int64>	RLE_PAIR;
typedef std::vector<RLE_PAIR> RLE_VECTOR;

typedef struct  {
	unsigned long pos;
	unsigned long min;
	unsigned long max;
} axis;

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////


class ecrCounter {
private:
	axis X;
	axis Y;
	axis *fast;
	axis *slow;
	unsigned long DimX;
	unsigned long DimY;

	unsigned long *curX;
	unsigned long *curY;

	BYTE *ecrData;
	BYTE *curLoc;
	unsigned int bytePerCoord;

	inline BYTE *getEcr(void) { return (curLoc = &(ecrData[((*curY * DimX) + (*curX *bytePerCoord))])); }

public:
	ecrCounter(BYTE *ecr, unsigned long ecrDimX, unsigned long ecrDimY, unsigned int bpc,
		unsigned long sX, unsigned long eX, unsigned long sY, unsigned long eY,
		bool switchCoord);

	inline BYTE *setXY(unsigned long x, unsigned long y) { *curX = x; *curY = y; return getEcr(); }

	inline BYTE *setCur(BYTE b, unsigned int offset) { curLoc[offset] = b; return curLoc; }

	inline BYTE *inc(void);

};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class bimBlock {
public:
	static unsigned long _minRow, _maxRow, _minCol, _maxCol;
private:
	unsigned long _blk_minRow, _blk_maxRow, _blk_minCol, _blk_maxCol;

	CStdStringA _testName;
	CStdStringA _blockName;

	unsigned long _fPos;
	unsigned long _bCount;
	unsigned long _x, _y;
	unsigned long _nIO;
	unsigned long _minMargin, _maxMargin;
	bool _scanRow;

public:
	bimBlock();
	~bimBlock();

	inline unsigned long minRow(void) { return _blk_minRow; }
	inline unsigned long minRow(unsigned long l) { _blk_minRow = l; if (l<_minRow) _minRow = l; return _blk_minRow; }

	inline unsigned long maxRow(void) { return _blk_maxRow; }
	inline unsigned long maxRow(unsigned long l) { _blk_maxRow = l; if (l>_maxRow) _maxRow = l; return _blk_maxRow; }

	inline unsigned long minCol(void) { return _blk_minCol; }
	inline unsigned long minCol(unsigned long l) { _blk_minCol = l; if (l<_minCol) _minCol = l; return _blk_minCol; }

	inline unsigned long maxCol(void) { return _blk_maxCol; }
	inline unsigned long maxCol(unsigned long l) { _blk_maxCol = l; if (l>_maxCol) _maxCol = l; return _blk_maxCol; }

	inline unsigned long minEcrRow(void) { return _minRow; }
	inline unsigned long maxEcrRow(void) { return _minCol; }

	inline unsigned long minEcrCol(void) { return _maxRow; }
	inline unsigned long maxEcrCol(void) { return _maxCol; }

//	inline unsigned long fullCol(void) { return ((_maxCol + 1) * (_nIO / 8)); }
//	inline unsigned long fullColSpan(void) { return ((_maxCol - _minCol + 1) * (_nIO / 8)); }
//	inline unsigned long fullRow(void) { return (_maxRow + 1); }
//	inline unsigned long fullRowSpan(void) { return (_maxRow - _minRow + 1); }

	inline unsigned long fullCol(void) { return (_maxCol + 1); }
	inline unsigned long fullColSpan(void) { return (_maxCol - _minCol + 1); }
	inline unsigned long fullRow(void) { return (_maxRow + 1); }
	inline unsigned long fullRowSpan(void) { return (_maxRow - _minRow + 1); }

	int scan2ecr(const char *fname, BYTE *ed, unsigned long ecrXdim, unsigned long ecrYdim);

	inline const char * testName(void) { return _testName.c_str(); }
	inline const char * testName(const char *tn) { _testName = tn; return _testName.c_str(); }

	inline const char * blockName(void) { return _blockName.c_str(); }
	inline const char * blockName(const char *tn) { _blockName = tn; return _blockName.c_str(); }

	inline unsigned long x(void) { return _x; }
	inline unsigned long x(unsigned long ul) { _x = ul; return _x; }

	inline unsigned long y(void) { return _y; }
	inline unsigned long y(unsigned long ul) { _y = ul; return _y; }

	inline unsigned long numIO(void) { return _nIO; }
	inline unsigned long numIO(unsigned long ul) { _nIO = ul; return _nIO; }

	inline unsigned long filePosition(void) { return _fPos; }
	inline unsigned long filePosition(unsigned long ul) { _fPos = ul; return _fPos; }

	inline unsigned long len(void) { return _bCount; }
	inline unsigned long len(unsigned long ul) { _bCount = ul; return _bCount; }

	inline unsigned long minMargin(void) { return _minMargin; }
	inline unsigned long minMargin(unsigned long ul) { _minMargin = ul; return _minMargin; }

	inline unsigned long maxMargin(void) { return _maxMargin; }
	inline unsigned long maxMargin(unsigned long ul) { _maxMargin = ul; return _maxMargin; }

	inline bool scanRow(void) { return _scanRow; }
	inline bool scanRow(unsigned long ul) { _scanRow = (ul ? true : false); return _scanRow; }

	inline bool scanCol(void) { return !_scanRow; }

	inline const char *scanDir(void) { return (_scanRow ? "Row" : "Col"); }
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#define BIM_BIN_ERROR_MASK (((unsigned long)-1) << 1)  // Set all bits to 1 except for the lsb

class bimBin {
private:
	CStdStringA _binName;

	unsigned long _x, _y;
	unsigned long _hBin, _sBin;
	unsigned long _testRes;

public:
	bimBin() {	_x = _y = _hBin = _sBin = _testRes = 0; }
	~bimBin() { _binName.erase(); }

	inline const char * binName(void) { return _binName.c_str(); }
	inline const char * binName(const char *bn) { if (bn) _binName = bn ; return _binName.c_str(); }

	inline unsigned long x(void) { return _x; }
	inline unsigned long x(unsigned long ul) { _x = ul; return _x; }

	inline unsigned long y(void) { return _y; }
	inline unsigned long y(unsigned long ul) { _y = ul; return _y; }

	inline unsigned long hardBin(void) { return _hBin; }
	inline unsigned long hardBin(unsigned long ul) { _hBin = ul; return _hBin; }

	inline unsigned long softBin(void) { return _sBin; }
	inline unsigned long softBin(unsigned long ul) { _sBin = ul; return _sBin; }

	inline unsigned long testResult(void) { return _testRes; }
	inline unsigned long testResult(unsigned long ul) { _testRes = ul; return _testRes; }

	inline const char * testResultStr(void) { if (!_testRes) return "PASS"; return (_testRes == 1 ? "FAIL" : "ERROR"); }

	inline bool isPass(void) { return (_testRes == 0 ? true : false); }
	inline bool isError(void) { return (_testRes & BIM_BIN_ERROR_MASK ? true : false); }
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
typedef std::vector<bimBlock*> V_BIM_BLOCK;
typedef std::vector<bimBin*> V_BIM_BIN;
//////////////////////////////////////////////////////////////////////////

class bimFile {
private:
	bool _have_bim_file;
	CStdStringA _filename; // Using forced char. Will work the same even in UNICODE compiles
	bool _eow;
	bool _endian;
	bool _isPass;
	unsigned int _attrCount;
	Str2Str _attrMap;

	unsigned int _fileRev;

	V_BIM_BLOCK vector_bim_blocks;
	V_BIM_BIN vector_bim_bins;

	inline unsigned long colSpan(unsigned long l) { l--; if (l>bimBlock::_maxCol) bimBlock::_maxCol = l; bimBlock::_minCol = 0; return bimBlock::_maxCol; }
	inline unsigned long rowSpan(unsigned long l) { l--; if (l>bimBlock::_maxRow) bimBlock::_maxRow = l; bimBlock::_minRow = 0; return bimBlock::_maxRow; }

	bool _clear_bim_file(void);
public:
	bimFile();
	~bimFile();

	bool clear(void) { return _clear_bim_file(); }

	bool scanFile(const char *fn);
	inline unsigned int FileRev(void) { return _fileRev; }

	inline bool active(int b) { if (!_have_bim_file) return false; if ((int)(numBlks()) < b) return false; return true; } // neg number is used to scan all blocks.
	bool  toEcr(int whichBlock, BYTE *ecrData, unsigned long ecrXdim, unsigned long ecrYdim);


	inline bool         eow(void)    { return _eow; }
	inline bool         endian(void) { return _endian; }
	inline unsigned int nAttr(void)  { return _attrCount; }

	const char * HeaderInfo(unsigned int i, const char *h, const char *s);

	inline unsigned int numBlks(void)   { if(_isPass) return 0; return vector_bim_blocks.size(); }

	inline unsigned int minRow(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->minRow(); }
	inline unsigned int maxRow(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->maxRow(); }
	inline unsigned int minCol(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->minCol(); }
	inline unsigned int maxCol(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->maxCol(); }

	inline unsigned int fullCol()       { if(_isPass) return 0; return vector_bim_blocks[0]->fullCol(); }
	inline unsigned int fullColSpan()   { if(_isPass) return 0; return vector_bim_blocks[0]->fullColSpan(); }
	inline unsigned int fullRow()       { if(_isPass) return 0; return vector_bim_blocks[0]->fullRow(); }
	inline unsigned int fullRowSpan()   { if(_isPass) return 0; return vector_bim_blocks[0]->fullRowSpan(); }


	inline const char * testName(int blk)  { if(_isPass) return ""; return vector_bim_blocks[blk]->testName(); }
	inline const char * blockName(int blk) { if(_isPass) return ""; return vector_bim_blocks[blk]->blockName(); }

	inline unsigned long x(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->x(); }
	inline unsigned long y(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->y(); }

	inline unsigned long numIO(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->numIO(); }

	inline unsigned long minMargin(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->minMargin(); }
	inline unsigned long maxMargin(int blk) { if(_isPass) return 0; return vector_bim_blocks[blk]->maxMargin(); }

	inline const char *  scanDir(int blk) { if(_isPass) return ""; return vector_bim_blocks[blk]->scanDir(); }


	inline unsigned int numBinBlks(void) { return vector_bim_bins.size(); }

	inline unsigned long binX(int blk) { if(_isPass) return 0; return vector_bim_bins[blk]->x(); }
	inline unsigned long binY(int blk) { if(_isPass) return 0; return vector_bim_bins[blk]->y(); }
	inline const char *  binName(int blk) { if(_isPass) return ""; return vector_bim_bins[blk]->binName(); }
	inline unsigned long hardBin(int blk) { if(_isPass) return 0; return vector_bim_bins[blk]->hardBin(); }
	inline unsigned long softBin(int blk) { if(_isPass) return 0; return vector_bim_bins[blk]->softBin(); }
	inline const char *  testResultStr(int blk) { if(_isPass) return ""; return vector_bim_bins[blk]->testResultStr(); }
	inline const char *  getAttribute(const char *whichAttr) { return _attrMap[whichAttr]; }
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class fbmFile {
private:
	bool _have_fbm_file;
	CStdStringA _filename; // Using forced char. Will work the same even in UNICODE compiles
	Str2Str _attrStrMap;
	Str2UI _attrUiMap;
	unsigned int _bitSize;
	unsigned int _bytesPerWord;
	unsigned int _WordCount;
	bool _isPass;
	bool _dcFail;
	bool _compressedData;

	RLE_VECTOR _compressedRLE;

	unsigned int _fileRev;
	unsigned long m_failDataPos;

	bool _clear_fbm_file(void);
public:
	fbmFile();
	~fbmFile();

	bool scanFile(const char *fn);
	bool writeFile(void);

	inline bool clear(void) { return _clear_fbm_file(); }
	inline bool isPass(bool b) { _isPass = b; return _isPass; }
	inline bool dcFail(bool b) { _dcFail = b; return _dcFail; }

    bool scanEcr(unsigned int nIO, unsigned int ecrSize, BYTE *eData);
	inline unsigned int nAttr(void)  { return _attrStrMap.size(); }
	inline unsigned int nIAttr(void)  { return _attrUiMap.size(); }
	const char * HeaderInfo(unsigned int i, const char *h, const char *s);
	int HeaderInfo(unsigned int i, const char *h);
	inline unsigned int getRleCount(void) { return _compressedRLE.size(); }
	unsigned int getRleData(unsigned int i, unsigned int *r, _int64 *b);
	inline unsigned int numIO(void) { return _bitSize; }

	inline const char *getStrV(const char *lookup) { return _attrStrMap[lookup]; }
	inline unsigned int getIntV(const char *lookup) { return _attrUiMap[lookup]; }

	inline void setXY(int x, int y) { _attrUiMap["X Address"] = x;	_attrUiMap["Y Address"] = y; }
	void dutSize(int xSize, int ySize, int nIO);

	inline void setLotName(const char *ln) { _attrStrMap["Lot Number"] = ln; char dc[2]; dc[0] = ln[0]; dc[1] = '\0'; _attrStrMap["Department Code"] = dc; }
	inline void setProgName(const char *ln) { _attrStrMap["Test Program Name"] = ln; char dc[2]; dc[0] = ln[7]; dc[1] = '\0'; _attrStrMap["Test Program Version"] = dc; }
	inline void setTestName(const char *ln) { _attrStrMap["Test Condition"] = ln; _attrStrMap["Function Name"] = ln; if (!_isPass) _attrStrMap["Fail Category Name"] = ln; }
	inline void setProductName(const char *ln) { _attrStrMap["Product Name"] = ln; }
	inline void setEquipName(const char *ln) { char eq[8]; strncpy(eq, ln, 4); eq[4] = '\0'; _attrStrMap["Equipment Number"] = eq; }
	inline void setCatName(const char *ln) { _attrStrMap["Fail Category Name"] = ln; }


	inline void setTimeInfo(const char *ln) {  _attrStrMap["Time and Date"] = ln; }

	inline void setProcessCode(const char *ln) {  _attrStrMap["Process Code"] = ln; }

	inline void setWaferNum(const char *ln) { _attrUiMap["Wafer Number"] = atoi(ln); }
	inline void setWaferNum(unsigned int wn) { _attrUiMap["Wafer Number"] = wn; }

	inline void setFileName(const char *fn) { _filename = fn; }


};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class ecrMapData {
public:
	bimFile _bimFile;
	fbmFile _fbmFile;

	BYTE *_ecrData;

	int _ecrDataIs;

	unsigned long _nfa;
	unsigned long _xs;
	unsigned long _ys;
	unsigned long _ecrByteSize;

public:
	ecrMapData();
	~ecrMapData();
	void clear_ecr(_ECR_MAP_ emap);
	void clear_ecr(void);
	void clear_all(void) { clear_ecr(); _bimFile.clear(); _fbmFile.clear(); }


	inline bool scan_bim_file(const char *f) { clear_ecr(ECR_BIM); return _bimFile.scanFile(f); }
	inline bool scan_fbm_file(const char *f) { clear_ecr(ECR_FBM); return _fbmFile.scanFile(f); }
	inline unsigned int bimFileRev(void) { return _bimFile.FileRev(); }
	inline int fbmfileRev(void) { return 0; } // for now

	inline bool bimBigEndian(void) { return _bimFile.endian(); }
	inline bool fbmBigEndian(void) { return false; }

	inline bool bimEow(void) { return _bimFile.eow(); }

	inline unsigned int bimGetNumBlks(void) { return _bimFile.numBlks(); }

	bool bim2ecr(int blk, unsigned int *w, unsigned int *h, unsigned int *bitsPerWord, unsigned int *stackedBits);
	bool fbm2ecr(unsigned int *w, unsigned int *h, unsigned int *bitsPerWord, unsigned int *stackedBits);

	bool setFastAddr(unsigned int nAddr, unsigned int *sx, unsigned int *sy);
	inline unsigned int getFastAddr(void) {return _nfa; }

	bool BimToFbm(const char *outDir, bool outDirIsFile, char *process);


};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#define _ECR_CLASSES_H_INCLUDED_
#endif // _ECR_CLASSES_H_INCLUDED_
