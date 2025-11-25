#include "stdafx.h"

#pragma warning (disable : 4786) // For Map/CStdString warnings

#include <vector>
#include <map>
#include "StdString.h"

#include <stdio.h>

#include "ecr.h"
#include "ecr_classes.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////


ecrMapData ecr;

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

ecrCounter::ecrCounter(BYTE *ecr, unsigned long ecrDimX, unsigned long ecrDimY, unsigned int bpc,
		unsigned long sX, unsigned long eX, unsigned long sY, unsigned long eY,
		bool switchCoord)
{
	ecrData = ecr;
	bytePerCoord = bpc;
	DimX = ecrDimX * bytePerCoord;
	DimY = ecrDimY;

	if (switchCoord) {
		fast = &Y;
		slow = &X;
	}
	else {
		fast = &X;
		slow = &Y;
	}


    X.min = sX;
    X.max = eX;

    Y.min = sY;
    Y.max = eY;

	X.pos = X.min;
	Y.pos = Y.min;

	curX = &(X.pos);
	curY = &(Y.pos);
}


BYTE *ecrCounter::inc(void)
{
	fast->pos++; 
	if (fast->pos >= fast->max) { // min/max same value, therefore must check for >=
		fast->pos = fast->min;
		slow->pos++;
	}
	return getEcr();
}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

unsigned long bimBlock::_minRow = (-1);
unsigned long bimBlock::_minCol = (-1);
unsigned long bimBlock::_maxRow = 0;
unsigned long bimBlock::_maxCol = 0;

//////////////////////////////////////////////////////////////////////////

bimBlock::bimBlock()
{
	_blk_minRow = 0;
	_blk_maxRow = 0;
	_blk_minCol = 0;
	_blk_maxCol = 0;
	_x = _y = 0;
	_fPos = 0;
	_bCount = 0;
}


bimBlock::~bimBlock()
{
	_testName.erase();
	_blockName.erase();
}

int bimBlock::scan2ecr(const char *fname, BYTE *ed, unsigned long ecrXdim, unsigned long ecrYdim)
{

	unsigned long startC, endC, startR, endR, firstX, firstY;

	if (!_scanRow) { // Column Scan
		startC = _minMargin;
		endC   = _maxMargin + 1;

		startR = _blk_minCol;
		endR   = _blk_maxCol;

		firstX = _blk_minCol;
		firstY = _blk_minRow;
	}
	else {          // Row Scan
		startC = _blk_minRow;
		endC   = _blk_maxRow;

		startR = _minMargin;
		endR   = _maxMargin + 1;

		firstX = _blk_minRow;
		firstY = _blk_minCol;
	}

//return 0;
	ecrCounter ec(ed, ecrXdim, ecrYdim, (_nIO/8), startC, endC, startR, endR, _scanRow);

	BYTE *ecr = ec.setXY(firstX, firstY);


	BYTE *fImg = NULL;

	fImg = new BYTE [_bCount];
	if (!fImg) return -1;
	memset(fImg, 0, _bCount);

	unsigned int *f = (unsigned int *)fImg; 


	{ // Read the file
		FILE *fp;
		
		if (!(fp = fopen(fname, "rb"))) { 
			delete fImg;
			return -2;
		}
		
		fseek(fp, _fPos, SEEK_SET);
		
		int n = fread(fImg, 1, _bCount, fp);
		
		fclose(fp);

		if (n != _bCount) { // Read failed.
			delete fImg;
			return -3;
		}
	}


	// Starting position for reading map.
	unsigned int rotCnt = 0;

	unsigned int i = 0;
//	int fail = ((f & 0x80) == 0x80); // First fail.
	int fail = 0;


	union {
		unsigned int ui;
		BYTE         b[4];
		BYTE         bb;
	} cv;

	unsigned int j = 0;
	unsigned int r = 0;
	unsigned int fm, fr;

	cv.bb = *f;

	unsigned int bytePerWord = _nIO/8;

	int cc = 0;

	do {
		fail = ((*f = _rotl(*f, 1)) & 0x1); // Pop out the first bit.
		rotCnt++;
		if (rotCnt > 31) { i+= 4; f++; rotCnt %= 32; }


		if (fail) { // Scan into ecr
			// Rotate the data into the ecr.

			cv.ui = *f;

			fm = (-1) << rotCnt;

			cv.ui = (*f & fm);

			if ((r = (32 - rotCnt)) < _nIO) { // Must get next word.
				f++; i += 4;
				r = _nIO - r; // Get remainder.
				fr = *f >> (_nIO - r);
				cv.ui |= fr;
				*f = _rotl(*f, r);
				rotCnt = r;
			}
			else {
				*f = _rotl(*f, _nIO);
				rotCnt += _nIO;
		        if (rotCnt > 31) { i+= 4; f++; rotCnt %= 32; }
			}

			for (j = 0; j < bytePerWord; j++) {
				ec.setCur(cv.b[3-j], j);
			}
		}
		ec.inc();
		cc++;
	} while (i < _bCount);






	// finished with ecr & fImg so delete now.
	delete fImg;

	return 0;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bimFile::bimFile()
{
	_have_bim_file = false;
	_fileRev = 0;
	_filename = "";
}

bimFile::~bimFile()
{
	if (_have_bim_file) _clear_bim_file();
}

const char *bimFile::HeaderInfo(unsigned int i, const char *h, const char *s)
{
	if (!h || !s || (i >= _attrMap.size())) return NULL;
	
//	set the values here;
	Str2Str::iterator itor = _attrMap.begin();

	unsigned int n;

	for (n = 0; n < i; n++) itor++; // Jump to element and look.

	strcpy((char *)h, (itor->first.c_str()));
	strcpy((char *)s, (itor->second.c_str()));
	return s;
}

//////////////////////////////////////////////////////////////////////////

bool bimFile::_clear_bim_file(void)
{
// NEed something like this			vector_bim_blocks.erase(m_EquipInfo.m_arrPP.begin(), m_EquipInfo.m_arrPP.end());

	{
		V_BIM_BLOCK::iterator itor;
		
		for (itor = vector_bim_blocks.begin(); itor != vector_bim_blocks.end(); itor++) {
			delete (*itor);
		}
		vector_bim_blocks.clear();
	}
	
	{
		V_BIM_BIN::iterator itor;
		
		for (itor = vector_bim_bins.begin(); itor != vector_bim_bins.end(); itor++) {
			delete (*itor);
		}
		vector_bim_bins.clear();
	}

	_filename.erase();

	_have_bim_file = false;
	_eow = false;
	_endian = false;

    _attrMap.erase(_attrMap.begin(), _attrMap.end());
	_attrCount = 0;


	return true;
}


//////////////////////////////////////////////////////////////////////////

bool bimFile::scanFile(const char *fn)
{
	if (!fn) return false;
	// Check if file exists. // Will need USES_CONVERSION and A2W if UNICODE
	DWORD dwAttrib = GetFileAttributes(fn);

	// !exists?
	if (dwAttrib == 0xffffffff)	return false;

	// If we already have a file loaded, clear it first!

	if (_have_bim_file) if (!_clear_bim_file()) return false;

	_filename = fn;

	char *p = strrchr(fn, '\\');
	if (!p) p = strrchr(fn, '/');
	if (!p) p = (char *) fn;
	else p++;

	char timStr[32];
	int xLoc, yLoc, wafNum, xSize, ySize, uniqueNo;
	if (_strnicmp("FBM_", p, 4) == 0) { // This file has tokens.
		char cpyFile[2048];
		strcpy(cpyFile, p);

		char utoks[] = "_", dtoks[] = ".", *p2; 
		char *t = strtok(cpyFile, utoks);
		
		if (t) {
			t = strtok(NULL, utoks);
		}
		
		if (t) {  // Time Token
			strcpy(timStr, t);
			t = strtok(NULL, utoks);
		}
		
		if (t) {  // Wafer Wxx
			p2 = t; p2++;
			wafNum = atoi(p2);
			t = strtok(NULL, utoks);
		}
		
		if (t) { // Wafermap X location
			p2 = t; p2++;
			xLoc = atoi(p2);
			t = strtok(NULL, utoks);
		}
		
		if (t) { // Wafermap Y location
			p2 = t; p2++;
			yLoc = atoi(p2);
			t = strtok(NULL, utoks);
		}
		
		if (t) {  // Unique file number of flow
			p2 = t; p2++;
			uniqueNo = atoi(p2);
			t = strtok(NULL, utoks);
		}
		
		if (t) { // Number of X cols in device
			p2 = t; p2+= 2;
			xSize = atoi(p2);
			colSpan(1<<xSize);
			t = strtok(NULL, dtoks);
		}
		
		if (t) {// Number of Y rows in device, last filename token.
			p2 = t; p2+= 2;
			ySize = atoi(p2);
			rowSpan(1<<ySize);
		}
	}


	// Open and load em up.
	FILE *fp;
	if (!(fp = fopen(_filename, "rb"))) return false;

	UINT uiBuf[32];

// Scan the header.

	// uiBuf[0] == file version (4);
	// uiBuf[1] == Endian flag
	// uiBuf[2] == End of Wafer Flag
	// uiBuf[3] == attribute Count
	fread(uiBuf, 4, 4, fp);

	_endian = (!uiBuf[1] ? true : false);

	_fileRev = uiBuf[0];
	_eow    = (uiBuf[2]  ? true : false);

	_attrCount = uiBuf[3];

	if (_attrCount) {
		char cBuf[256], *attr, *desc;
		unsigned int i;

		for (i=0; i < _attrCount; i++) {
			fread(cBuf, 32, 1, fp);
			attr = cBuf;
			
			if (attr) {
				desc = strchr(attr, ':');
				if (desc) {
					*desc = '\0';
					desc++;
					_attrMap[attr] = desc;
				}
			}
		}
	}

// Finished scanning the header.

// Scan the blocks and bins.

	long byteSize, bs, skPos;

	char tName[64], bName[64];


	UINT *uib;

	bimBlock *bBlk;
	bimBin *bBin;


	do {
		if (fread(uiBuf, 4, 2, fp)) {
			
			byteSize = uiBuf[1];
			switch (uiBuf[0]) {
			case 521:
				bName[0] = bName[32] = '\0';
				fread(uiBuf, 4, 2, fp); // Get the XY
				uib = uiBuf; uib+=2;
				fread(bName, 32, 1, fp);
				fread(uib, 4, 3, fp); // Get the hard/soft bins & result
				bs = byteSize;
				byteSize -= (8 + 32 + 12);
				if (byteSize) fseek(fp, byteSize, SEEK_CUR);
				
				if (bBin = new bimBin) {
					bBin->binName(bName);
					bBin->x(uiBuf[0]);
					bBin->y(uiBuf[1]);
					bBin->hardBin(uiBuf[2]);
					bBin->hardBin(uiBuf[3]);
					bBin->testResult(uiBuf[4]);
					
					vector_bim_bins.push_back(bBin); // Store it now for later retrival
				}
				break;
			case 542:
				
				tName[0] = tName[32] = bName[0] = bName[32] = '\0';
				fread(tName, 32, 1, fp);
				fread(bName, 32, 1, fp);
				fread(uiBuf, 4, 10, fp);
				bs = byteSize;
				byteSize -= (32+32+40);
				skPos = ftell(fp);
				fseek(fp, byteSize, SEEK_CUR);
				
				// Put the data into the bimBlock now.
				bBlk = NULL; // Just to be sure.
				if (bBlk = new bimBlock) {
					bBlk->testName(tName);
					bBlk->blockName(bName);
					bBlk->filePosition(skPos);
					bBlk->len(byteSize);
					
					bBlk->x(uiBuf[0]);
					bBlk->y(uiBuf[1]);
					bBlk->numIO(uiBuf[2]);
					bBlk->minRow(uiBuf[3]);
					bBlk->minCol(uiBuf[4]);
					bBlk->maxRow(uiBuf[5]);
					bBlk->maxCol(uiBuf[6]);
					bBlk->minMargin(uiBuf[7]);
					bBlk->maxMargin(uiBuf[8]);
					bBlk->scanRow(!uiBuf[9]);
					
					vector_bim_blocks.push_back(bBlk); // Store it now for later retrival
				}
				break;
			}
		}
	} while(!feof(fp));

	fclose(fp);
	_have_bim_file = true;

	if (!vector_bim_blocks.size()) _isPass = true;
	return true;
}


bool bimFile::toEcr(int whichBlock, BYTE *ecrData, unsigned long ecrXdim, unsigned long ecrYdim)
{
	int failScan = 0;

	if (whichBlock < 0) { // All blocks.
		int i;
		int s = numBlks();

		for (i = 0; i < s; i++) failScan |= vector_bim_blocks[i]->scan2ecr(_filename, ecrData, ecrXdim, ecrYdim);
	}
	else failScan = vector_bim_blocks[whichBlock]->scan2ecr(_filename, ecrData, ecrXdim, ecrYdim);

	if (failScan) return false;

	return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

fbmFile::fbmFile()
{
	_have_fbm_file = false;
	_filename = "";
	_fileRev = 0;
	m_failDataPos = 0;
	_isPass = false;
	_dcFail = false;
	_compressedData = false;
	_bitSize = 0;
	_bytesPerWord = 0;
}

fbmFile::~fbmFile()
{
	if (_have_fbm_file) _clear_fbm_file();
}

bool fbmFile::_clear_fbm_file(void)
{

	_filename.erase();

	_have_fbm_file = false;

    _attrStrMap.erase(_attrStrMap.begin(), _attrStrMap.end());
    _attrUiMap.erase(_attrUiMap.begin(), _attrUiMap.end());
	_compressedRLE.erase(_compressedRLE.begin(), _compressedRLE.end());

	_fileRev = 0;
	m_failDataPos = 0;
	_isPass = false;
	_dcFail = false;
	_compressedData = false;
	_bitSize = 0;
	_bytesPerWord = 0;

	_attrStrMap["Data Expression"]         = " ";
	_attrStrMap["Main/ADM Classification"] = " ";
	_attrStrMap["Conversion Flag"]         = " ";
	_attrStrMap["Address Scramble Flag"]   = "1";
	_attrStrMap["Data Scramble Flag"]      = "0";
	_attrStrMap["Data Type"]               = "1";
	_attrStrMap["Head Number"]             = "01";

	_attrUiMap["Total Bit Number"]         = 0;
	_attrUiMap["Fail Bit Number1"]         = 0;
	_attrUiMap["Fail Bit Number2"]         = 0;
	_attrUiMap["Fail Bit Number3"]         = 0;


	return true;
}

const char *fbmFile::HeaderInfo(unsigned int i, const char *h, const char *s)
{
	if (!h || !s || (i >= _attrStrMap.size())) return NULL;
	
//	set the values here;
	Str2Str::iterator itor = _attrStrMap.begin();

	unsigned int n;

	for (n = 0; n < i; n++) itor++; // Jump to element and look.

	strcpy((char *)h, (itor->first.c_str()));
	strcpy((char *)s, (itor->second.c_str()));
	return s;
}

int fbmFile::HeaderInfo(unsigned int i, const char *h)
{
	if (!h || (i >= _attrUiMap.size())) return NULL;
	
//	set the values here;
	Str2UI::iterator itor = _attrUiMap.begin();

	unsigned int n;

	for (n = 0; n < i; n++) itor++; // Jump to element and look.

	strcpy((char *)h, (itor->first.c_str()));
	return itor->second;
}

unsigned int fbmFile::getRleData(unsigned int i, unsigned int *r, _int64 *b)
{
	if (!_have_fbm_file || (i > _compressedRLE.size()) || !r || !b) return 0;

	*r = _compressedRLE[i].first;
	*b = _compressedRLE[i].second;
	
	return _bitSize;
}


bool fbmFile::scanFile(const char *fn)
{
	if (!fn) return false;
	// Check if file exists. // Will need USES_CONVERSION and A2W if UNICODE
	DWORD dwAttrib = GetFileAttributes(fn);

	// !exists?
	if (dwAttrib == 0xffffffff)	return false;

	// If we already have a file loaded, clear it first!

	if (_have_fbm_file) if (!_clear_fbm_file()) return false;

	_filename = fn;

	// Open and load em up.
	FILE *fp;
	if (!(fp = fopen(_filename, "rb"))) return false;

	char buf[256];
	int n;
	unsigned int _ui;

	// Lets read the file.
	fseek(fp, 20, SEEK_SET); // Skip the filler.


	n = fread(buf, 1, 4, fp); buf[n] = '\0';  _attrStrMap["Equipment Number"] = buf;
	n = fread(buf, 1, 2, fp); buf[n] = '\0';  _attrStrMap["Head Number"] = buf;
	fseek(fp, 2, SEEK_CUR); // Skip the filler.
	n = fread(buf, 1, 14, fp); buf[n] = '\0'; _attrStrMap["Lot Number"] = buf;
	n = fread(buf, 1, 2, fp); buf[n] = '\0';  _attrUiMap["Wafer Number"] = atoi(buf);
	_ui = 0; n = fread(&_ui, 1, 2, fp);       _attrUiMap["X Address"] = _ui;
	_ui = 0; n = fread(&_ui, 1, 2, fp);       _attrUiMap["Y Address"] = _ui;
	n = fread(buf, 1, 25, fp); buf[n] = '\0'; _attrStrMap["Product Name"] = buf;
	n = fread(buf, 1, 14, fp); buf[n] = '\0'; _attrStrMap["Time and Date"] = buf;
	n = fread(buf, 1, 1, fp); buf[n] = '\0';  _attrStrMap["Address Scramble Flag"] = buf;
	n = fread(buf, 1, 1, fp); buf[n] = '\0';  _attrStrMap["Data Scramble Flag"] = buf;
	n = fread(buf, 1, 1, fp); buf[n] = '\0';  _attrStrMap["Data Type"] = buf;
	n = fread(buf, 1, 1, fp); buf[n] = '\0';  _attrStrMap["Data Expression"] = buf;
	fseek(fp, 3, SEEK_CUR); // Skip the filler.
	n = fread(buf, 1, 1, fp); buf[n] = '\0';  _attrStrMap["Department Code"] = buf;
	n = fread(buf, 1, 20, fp); buf[n] = '\0'; _attrStrMap["Test Condition"] = buf;
	fseek(fp, 10, SEEK_CUR); // Skip the filler.
	n = fread(buf, 1, 10, fp); buf[n] = '\0'; _attrStrMap["Test Program Name"] = buf;
	n = fread(buf, 1, 10, fp); buf[n] = '\0'; _attrStrMap["Fail Category Name"] = buf;
	_ui = 0; n = fread(&_ui, 1, 4, fp);       _attrUiMap["Total Bit Number"] = _ui;
	_ui = 0; n = fread(&_ui, 1, 4, fp);       _attrUiMap["Fail Bit Number1"] = _ui;
	_ui = 0; n = fread(&_ui, 1, 4, fp);       _attrUiMap["Fail Bit Number2"] = _ui;
	_ui = 0; n = fread(&_ui, 1, 4, fp);       _attrUiMap["Fail Bit Number3"] = _ui;
	fseek(fp, 8, SEEK_CUR); // Skip the filler.
	_ui = 0; n = fread(&_ui, 1, 2, fp);       _attrUiMap["Word Size"] = _ui; _bytesPerWord = _ui/8;
	_ui = 0; n = fread(&_ui, 1, 2, fp);       _attrUiMap["Bit Size"] = _ui; _bitSize = _ui;
	n = fread(buf, 1, 4, fp); buf[n] = '\0';  _attrStrMap["Process Code"] = buf;
	n = fread(buf, 1, 1, fp); buf[n] = '\0';  _attrStrMap["Main/ADM Classification"] = buf;
	n = fread(buf, 1, 5, fp); buf[n] = '\0';  _attrStrMap["Test Program Version"] = buf;
	n = fread(buf, 1, 10, fp); buf[n] = '\0'; _attrStrMap["Function Name"] = buf;
	n = fread(buf, 1, 1, fp); buf[n] = '\0'; _attrStrMap["Conversion Flag"] = buf;
	fseek(fp, 318, SEEK_CUR); // Skip the filler.

	_isPass = (strnicmp("PASS", _attrStrMap["Fail Category Name"], 4) == 0 ? true : false);

	if (!_isPass) {
		m_failDataPos = ftell(fp);
		if (strnicmp("C", _attrStrMap["Data Expression"], 1) == 0) {
			unsigned int rl; // Variable to hold run length value
			BYTE bV[8]; // Variable to hold bit value
			unsigned int wS = _attrUiMap["Word Size"];
			unsigned int fC = _attrUiMap["Total Bit Number"];
			unsigned int rC = 0;
			union { _int64 i64; BYTE b[8]; } bits;
			bits.i64 = 0;

			_WordCount = fC/wS; // Convert fC to words

			_compressedData = true;

			while (!feof(fp) && (rC != _WordCount)) {
				rl = 0;
				memset(bV, 0, 8);
				// Read the data into value.
				fread(bits.b, 1, _bytesPerWord, fp);
				// Read the run length into rl
				fread(&rl, 1, 2, fp);
				// Pair them up
				RLE_PAIR rp(rl, bits.i64);
				_compressedRLE.push_back(rp);
				rC += rl;
			}
			int iii = rC;
		}
		else _compressedData = false;
		if (_compressedRLE.size() == 0) {
			_isPass = false;
			_dcFail = true;
			_compressedData = false;
		}
	}
	else m_failDataPos = 0;

	fclose(fp);

	int s = _compressedRLE.size();

	_have_fbm_file = true;
	return true;
}


void fbmFile::dutSize(int xSize, int ySize, int nIO)
{
	unsigned int ws = 16, bs = 16;

	switch (nIO) {
	case 18: ws = 32; bs = 18; break;
	case 32: ws = 32; bs = 32; break;
	case 36: ws = 48; bs = 36; break;
	}

	_attrUiMap["Word Size"] = ws; _bytesPerWord = ws/8;
	_attrUiMap["Bit Size"] = bs; _bitSize = bs;
	_attrUiMap["Total Bit Number"] = ((0x01<<xSize) * (0x01<<ySize) * nIO);
}

bool fbmFile::writeFile(void)
{

	// Open and load em up.
	FILE *fp;
	if (!(fp = fopen(_filename, "wb+"))) return false;

	char buf[256];
	char filler[1024];
	memset(filler, ' ', 1024);

	unsigned int _ui;


	fwrite(filler, 1, 20, fp);

	fwrite(_attrStrMap["Equipment Number"], 1, 4, fp);
	fwrite(_attrStrMap["Head Number"], 1, 2, fp);

	fwrite(filler, 1, 2, fp);

	fwrite(_attrStrMap["Lot Number"], 1, 14, fp);
	sprintf(buf, "%02d", _attrUiMap["Wafer Number"]); fwrite(buf, 1, 2, fp);

	_ui = _attrUiMap["X Address"]; fwrite(&_ui, 1, 2, fp);
	_ui = _attrUiMap["Y Address"]; fwrite(&_ui, 1, 2, fp);


	fwrite(_attrStrMap["Product Name"], 1, 25, fp);
	fwrite(_attrStrMap["Time and Date"], 1, 14, fp);

	fwrite(_attrStrMap["Address Scramble Flag"], 1, 1, fp);
	fwrite(_attrStrMap["Data Scramble Flag"], 1, 1, fp);
	fwrite(_attrStrMap["Data Type"], 1, 1, fp);
	fwrite(_attrStrMap["Data Expression"], 1, 1, fp);

	fwrite(filler, 1, 3, fp);

	fwrite(_attrStrMap["Department Code"], 1, 1, fp);
	fwrite(_attrStrMap["Test Condition"], 1, 20, fp);

	fwrite(filler, 1, 10, fp);

	fwrite(_attrStrMap["Test Program Name"], 1, 10, fp);
	fwrite(_attrStrMap["Fail Category Name"], 1, 10, fp);


	_ui = _attrUiMap["Total Bit Number"]; fwrite(&_ui, 1, 4, fp);
	_ui = _attrUiMap["Fail Bit Number1"]; fwrite(&_ui, 1, 4, fp);
	_ui = _attrUiMap["Fail Bit Number2"]; fwrite(&_ui, 1, 4, fp);
	_ui = _attrUiMap["Fail Bit Number3"]; fwrite(&_ui, 1, 4, fp);

	fwrite(filler, 1, 8, fp);

	_ui = _attrUiMap["Word Size"]; fwrite(&_ui, 1, 2, fp);
	_ui = _attrUiMap["Bit Size"]; fwrite(&_ui, 1, 2, fp);

	fwrite(_attrStrMap["Process Code"], 1, 4, fp);
	fwrite(_attrStrMap["Main/ADM Classification"], 1, 1, fp);
	fwrite(_attrStrMap["Test Program Version"], 1, 5, fp);
	fwrite(_attrStrMap["Function Name"], 1, 10, fp);
	fwrite(_attrStrMap["Conversion Flag"], 1, 1, fp);

	fwrite(filler, 1, 318, fp);

	if ((!_isPass) && (!_dcFail)) {
		int rleSize = _compressedRLE.size();
		int rle;
		union { _int64 i64; BYTE b[8]; } bits;
		int i;
		for (i = 0; i < rleSize; i++) {
			rle = _compressedRLE[i].first;
			bits.i64 = _compressedRLE[i].second;
			fwrite(bits.b, 1, _bytesPerWord, fp);
			fwrite(&rle, 1, 2, fp);
		}
	}

	fclose(fp);


	return true;
}

bool fbmFile::scanEcr(unsigned int nIO, unsigned int ecrSize, BYTE *eData)
{
	_clear_fbm_file();

	_bitSize = nIO;

	_bytesPerWord = _bitSize/8;
	if (_bitSize%16) _bytesPerWord = ((_bytesPerWord & 0xFFFE) + 2);

	_WordCount = ecrSize/_bitSize*8;

	_attrUiMap["Total Bit Number"] = ecrSize * 8;
	_attrUiMap["Fail Bit Number2"] = 0;
	_attrUiMap["Fail Bit Number3"] = 0;

	_attrUiMap["X Address"] = 0;
	_attrUiMap["Y Address"] = 0;
	_attrUiMap["Word Size"] = (_bytesPerWord * 8);
	_attrUiMap["Bit Size"] = _bitSize;

	_attrStrMap["Head Number"] = "01";

	_attrStrMap["Data Type"] = "1";

    _attrStrMap["Address Scramble Flag"] = "1"; // In this conversion, set to logical
	_attrStrMap["Data Scramble Flag"] = "0";    //
	_attrStrMap["Conversion Flag"] = " ";       // Let other function reset if needed.

	_attrStrMap["Data Expression"] = "C"; // Doing compression, for pass it is not used.

	_attrStrMap["Main/ADM Classification"] = " "; // Not using at the mo.


	bool fastScan = (nIO%16 ? false : true);
	register union { _int64 i64; BYTE b[8]; } lastData, curData;
	lastData.i64 = 0;
	curData.i64 = 0;
	register unsigned int failBitCount = 0, lastFBC = 0;
	unsigned int rle, curAddr = 0;
	BYTE *bp = eData;
	_int64 m;
	unsigned int i;

	if (fastScan) {
		rle = 1;
		memcpy(curData.b, bp, _bytesPerWord); // Get the first value.
		for (i = 0, m=0x01; i < _bitSize; i++, m<<=1) if (m & curData.i64) lastFBC++;
		failBitCount += lastFBC;

		lastData.i64 = curData.i64;
		bp+= _bytesPerWord;
		curAddr++;

		do {
			memcpy(curData.b, bp, _bytesPerWord);
			if (curData.i64 == lastData.i64) {
				rle++;
				failBitCount += lastFBC;
			}
			else {
				lastFBC = 0; // Reset
				if (curData.i64) {
					for (i = 0, m=0x01; i < _bitSize; i++, m<<=1) if (m & curData.i64) lastFBC++;
					failBitCount += lastFBC;
				}

				RLE_PAIR rp(rle, lastData.i64);
				_compressedRLE.push_back(rp);
				rle = 1;
				lastData.i64 = curData.i64;
			}
			if (rle == 0xFFFF) {
				RLE_PAIR rp(rle, lastData.i64);
				_compressedRLE.push_back(rp);
				rle = 0;
			}
			bp+= _bytesPerWord;
			curAddr++;
		} while (curAddr < _WordCount);

		if (rle) { // Pushback the last set of values.
			RLE_PAIR rp(rle, lastData.i64);
			_compressedRLE.push_back(rp);
		}
	}
	else {
		return false;
	}

	_attrUiMap["Fail Bit Number1"] = failBitCount;
	
	if (!failBitCount) {
		_attrStrMap["Fail Category Name"] = "PASS";
		_isPass = true;
	}

	_have_fbm_file = true; // should really read _have_fbm_data....

	return true;
}

//			while ((curAddr < _WordCount) && (rle < 0x10000) && (curData == lastData)) {

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

ecrMapData::ecrMapData()
{
	_ecrData = NULL;
	_ecrDataIs = ECR_BMP;
	_ecrByteSize = 0;
	_nfa = _xs = _ys = 0;
}

ecrMapData::~ecrMapData()
{
	if (_ecrData != NULL) delete[] _ecrData;
}

void ecrMapData::clear_ecr(_ECR_MAP_ emap)
{
	if (_ecrDataIs == emap) {
		if (_ecrData != NULL) {
			delete[] _ecrData;
			_ecrData = NULL;
			_ecrDataIs = ECR_BMP;
			_ecrByteSize = 0;
			_nfa = _xs = _ys = 0;
		}
	}
}

void ecrMapData::clear_ecr(void)
{
	_ecrDataIs = ECR_UNKNOWN;
	if (_ecrData != NULL) {
		delete[] _ecrData;
		_ecrData = NULL;
		_ecrDataIs = ECR_BMP;
		_ecrByteSize = 0;
		_nfa = _xs = _ys = 0;
	}
}

bool ecrMapData::bim2ecr(int blk, unsigned int *w, unsigned int *h, unsigned int *bitsPerWord, unsigned int *stackedBits)
{
	if (!_bimFile.active(blk)) return false;

	if ((_ecrData) && (_ecrDataIs != ECR_BIM)) { 
		delete[] _ecrData;
		_ecrData = NULL;
		_ecrByteSize = 0;
		_nfa = _xs = _ys = 0;
		_ecrDataIs = ECR_BMP;
	}

	unsigned int bitPw = _bimFile.numIO(0);
	if (!_ecrData) {

		_xs = _bimFile.fullRow();
		_ys = _bimFile.fullCol();

		// _xs has to be on a 2^n boundary to be a valid ecr...

		int i;
		unsigned int m;
		int bc = 0;
		int mb = 0;
		for (i = 0, m = 0x01; i < 32; i++, m <<= 1)	if (m & _xs) { bc++;	mb = i;	}
		if (bc > 1) mb++;
		_xs = 1<<mb; // Now it is bounded.
		_nfa = mb;

		unsigned int bytePerWord = bitPw/8;
		_ecrByteSize = (_xs*_ys*bytePerWord);

		if ((_ecrData = new BYTE [_ecrByteSize]) == NULL) return false;

		memset(_ecrData, 0, _ecrByteSize);
	}

	*w = _xs;
	*h = _ys;
	*stackedBits = 1; // for the moment, maybe later will use 2 bits per color to show multi stacked die.

	bool ret = _bimFile.toEcr(blk, _ecrData, _xs, _ys);

	if (ret) _ecrDataIs = ECR_BIM;

	*bitsPerWord = bitPw;

#if 0
	FILE *fp;

	if (fp = fopen("c:\\tmp.ecr", "wb")) {
		fwrite(_ecrData, 1, _ecrByteSize, fp);
		fclose(fp);
	}
#endif

	return ret;
}




bool ecrMapData::fbm2ecr(unsigned int *w, unsigned int *h, unsigned int *bitsPerWord, unsigned int *stackedBits)
{
	if ((_ecrData) && (_ecrDataIs != ECR_FBM)) { 
		delete[] _ecrData;
		_ecrData = NULL;
		_ecrByteSize = 0;
		_nfa = _xs = _ys = 0;
		_ecrDataIs = ECR_BMP;
	}

	unsigned int ecrSize = _fbmFile.getIntV("Total Bit Number");

	_ecrByteSize = ecrSize/8; // Convert bits to bytes.

	*bitsPerWord = _fbmFile.numIO();

	if (*w == 0) { // guess at 8
		_int64 nw = ecrSize/(*bitsPerWord); // number of words.
		int bc = 0;
		int mb = 0;
		int i;
		_int64 m;
		for (i = 0, m = 0x01; i < 64; i++, m <<= 1)	if (m & nw) { bc++;	mb = i;	}
		if (bc > 1) mb++;
		int r = (mb%2);
		mb /= 2;
		_nfa = mb;
		*w = (1<<mb);
		*h = *w;
//		if (r) { *w <<= 1; _nfa++; }
		if (r) { *h <<= 1; } // Lets add the extra to the y axis...
	}
	else {
		*h = (_ecrByteSize/((*w) * (*bitsPerWord)));
	}

	_xs = *w; _ys = *h;

	if ((_ecrData = new BYTE [_ecrByteSize]) == NULL) return false;
	memset(_ecrData, 0, _ecrByteSize);

	bool fastCopy = (*bitsPerWord%8 ? false : true); // True if the boundary is bytewise

	register union { _int64 i64; BYTE b[8]; } bits;
	bits.i64 = 0;
	unsigned int runLength = 0;
	unsigned int nAttr = _fbmFile.getRleCount();
	BYTE *pEcr = _ecrData;

	unsigned int i, j;

	if (fastCopy) {
		unsigned int cpySize = *bitsPerWord/8;

		for (i = 0; i < nAttr; i++) {
			if (ecr_get_RlePair(i, &runLength, bits.b)) {
				if (!bits.i64) pEcr += (cpySize * runLength);
				else {
					for (j = 0; j < runLength; j++) {
						memcpy(pEcr, bits.b, cpySize);
						pEcr += cpySize;
					}
				}
			}
		}
	}
	else { // must rotate the data into ecr.
		int nB = *bitsPerWord, k;
		int ePos = 0;
		unsigned int eMask = 0x01;
		unsigned int eCnt = 0;
		_int64 m;
		for (i = 0; i < nAttr; i++) {
			if (ecr_get_RlePair(i, &runLength, bits.b)) {
				for (j = 0; j < runLength; j++) {
					for (k = 0, m = 1<<nB; k < nB; k++, m>>=1) {
						if (bits.i64 & m) *pEcr &= eMask;
						eMask <<= 1;
						if (eMask & 0x0100) {
							eMask = 0x01;
							pEcr++;
						}
					}
				}
			}
		}
	}

	_ecrDataIs = ECR_FBM;


	*stackedBits = 1; // for the moment, maybe later will use 2 bits per color to show multi stacked die.

	return true;
}

bool ecrMapData::setFastAddr(unsigned int nAddr, unsigned int *sx, unsigned int *sy)
{
	if (_ecrData == NULL) return false;

	if (!nAddr || !sx || !sy) return false;

	if (nAddr == _nfa) return true;

	unsigned ecrXYsize = _xs * _ys;
	unsigned int nxs = 1<< nAddr;

	if ((ecrXYsize/nxs) < 1.0) return false; // spanning addresses do not work.

	_nfa = nAddr;
	*sx = _xs = 1<<_nfa;

	*sy = _ys = (ecrXYsize/_xs);


	return true;
}

bool ecrMapData::BimToFbm(const char *outDir, bool outDirIsFile, char *process)
{
	if (_ecrData == NULL) return false;

	if (!_fbmFile.scanEcr(_bimFile.numIO(0), _ecrByteSize, _ecrData)) return false;

	_fbmFile.setXY(_bimFile.x(0), _bimFile.y(0));

	_fbmFile.setLotName(_bimFile.getAttribute("LOT"));
	_fbmFile.setProgName(_bimFile.getAttribute("PRO"));
	_fbmFile.setTestName(_bimFile.testName(0));

	_fbmFile.setProductName(_bimFile.getAttribute("DEV"));
	_fbmFile.setEquipName(_bimFile.getAttribute("TID"));

	_fbmFile.setWaferNum(_bimFile.getAttribute("WAF"));
	if (process != NULL) _fbmFile.setProcessCode(process);
	else _fbmFile.setProcessCode("   ");

	char tdStr[32], *tp;


	strcpy(tdStr, _bimFile.getAttribute("DAT"));
	tp = tdStr;

	CStdStringA timeStr;

	char *m, *d, *y, *hr, *min, *s, ms[4];

	m   = tp;	tp = strchr(tp, '/'); *tp = '\0'; tp++;
	d   = tp;	tp = strchr(tp, '/'); *tp = '\0'; tp++;
	y   = tp;	tp = strchr(tp, ' '); *tp = '\0'; tp++;
	hr  = tp;	tp = strchr(tp, ':'); *tp = '\0'; tp++;
	min = tp;	tp = strchr(tp, ':'); *tp = '\0'; tp++;
	s   = tp;


	timeStr  = y;
	timeStr += m;
	timeStr += d;
	timeStr += hr;
	timeStr += min;
	timeStr += s;

	bool fileExists = true;

	char outFile[4096], *p;
	int msi = 0;
	DWORD dwAttrib;

	do {
		if (outDirIsFile) p = (char *)outDir;
		else {
		    sprintf(outFile, "%s\\FB%s%03d.%s-%s", outDir, timeStr.c_str(), msi, _fbmFile.getStrV("Equipment Number"), _fbmFile.getStrV("Head Number"));
			p = outFile;
		}
		dwAttrib = GetFileAttributes(p);
		if (dwAttrib == 0xffffffff)	{
			fileExists = false;
		}
		else {
			if (msi > 998) fileExists = false; // Just go with it, that would mean a 1000 files in one sec.
		    else msi++;
		}
	} while (fileExists);


	sprintf(ms, "%03d", msi);

	timeStr += ms;

	// !exists?

	// If we already have a file loaded, clear it first!

	_fbmFile.setTimeInfo(timeStr.c_str());
	_fbmFile.setFileName(p);


	return _fbmFile.writeFile();
}




//////////////////////////////////////////////////////////////////////////
////////////// User Callable public functions               //////////////
//////////////////////////////////////////////////////////////////////////

_ECR_MAP_ ecr_scan_file(const char *filename)
{
	// Need switch to check file type to scan based on extension,
	// for the mo, just using bim

	if (!filename) return ECR_UNKNOWN;

	char *p = strrchr(filename, '.');
	char *fn = strrchr(filename, '\\');

	if (!fn) fn = strrchr(filename, '/'); // Check other direction.

	if (!fn) fn = (char*)filename;
	else fn++;

	if (!p) return ECR_UNKNOWN;

	p++;

	_ECR_MAP_ ret = ECR_UNKNOWN;

	if (_strnicmp("BIM", p, 3) == 0) {
		if (ecr.scan_bim_file(filename)) ret = ECR_BIM;
	}
	else if (_strnicmp("FB", fn, 2) == 0) {
		if (ecr.scan_fbm_file(filename)) ret = ECR_FBM;
	}

	return ret;
}

unsigned int ecr_get_fileRevision(_ECR_MAP_ emap)
{
	switch (emap) {
	case ECR_BIM :
		return ecr.bimFileRev();
		break;
	case ECR_FBM :
		return ecr.fbmfileRev();
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}


bool ecr_bigEndian(_ECR_MAP_ emap)
{
	switch (emap) {
	case ECR_BIM :
		return ecr.bimBigEndian();
		break;
	case ECR_FBM :
		return ecr.fbmBigEndian();
		break;
	case ECR_BMP :
		return false;
		break;
	}

	return false;
}

bool ecr_eow(_ECR_MAP_ emap)
{
	if (emap == ECR_BIM) return ecr.bimEow();

	return false; // Only the bim file has this flag.
}

unsigned int ecr_get_StrInfoCount(_ECR_MAP_ emap)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.nAttr();
		break;
	case ECR_FBM :
		return ecr._fbmFile.nAttr();
		break;
	case ECR_BMP :
		return 0;
		break;
	}

	return 0;
}

unsigned int ecr_get_IntInfoCount(_ECR_MAP_ emap)
{
	switch (emap) {
	case ECR_BIM :
		return 0;
		break;
	case ECR_FBM :
		return ecr._fbmFile.nIAttr();
		break;
	case ECR_BMP :
		return 0;
		break;
	}

	return 0;
}

unsigned int ecr_get_RleCount(void) // Only FBM uses this.
{
	return ecr._fbmFile.getRleCount();
}

unsigned int ecr_get_RlePair(unsigned int i, unsigned int *r, BYTE b[8]) // Only FBM uses this.
{
	return ecr._fbmFile.getRleData(i, r, (_int64 *) b);
}


const char *ecr_getHdrInfo(_ECR_MAP_ emap, unsigned int infoRef, char *attr, char *value)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.HeaderInfo(infoRef, attr, value);
		break;
	case ECR_FBM :
		return ecr._fbmFile.HeaderInfo(infoRef, attr, value);
		break;
	case ECR_BMP :
		return NULL;
		break;
	}
	return NULL;
}

int ecr_getIntHdrInfo(_ECR_MAP_ emap, unsigned int infoRef, char *attr)
{
	switch (emap) {
	case ECR_BIM :
		return 0;
		break;
	case ECR_FBM :
		return ecr._fbmFile.HeaderInfo(infoRef, attr);
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}


unsigned int ecr_get_numBlocks(_ECR_MAP_ emap)
{
	switch (emap) {
	case ECR_BIM :
		return ecr.bimGetNumBlks();
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

unsigned int ecr_get_minRow(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.minRow(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

unsigned int ecr_get_maxRow(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.maxRow(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

unsigned int ecr_get_minCol(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.minCol(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

unsigned int ecr_get_maxCol(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.maxCol(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

const char * ecr_get_testName(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.testName(blk);
		break;
	case ECR_FBM :
		return "";
		break;
	case ECR_BMP :
		return "";
		break;
	}
	return "";
}

const char * ecr_get_blockName(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.blockName(blk);
		break;
	case ECR_FBM :
		return "";
		break;
	case ECR_BMP :
		return "";
		break;
	}
	return "";
}


unsigned long ecr_get_x(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.x(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

unsigned long ecr_get_y(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.y(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}


unsigned long ecr_get_numIO(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.numIO(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}


unsigned long ecr_get_minMargin(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.minMargin(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

unsigned long ecr_get_maxMargin(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.maxMargin(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}


const char * ecr_get_scanDir(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.scanDir(blk);
		break;
	case ECR_FBM :
		return "";
		break;
	case ECR_BMP :
		return "";
		break;
	}
	return "";
}

unsigned int ecr_get_numBinBlocks(_ECR_MAP_ emap)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.numBinBlks();
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}



unsigned long ecr_get_binX(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.binX(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

unsigned long ecr_get_binY(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.binY(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

const char * ecr_get_binName(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.binName(blk);
		break;
	case ECR_FBM :
		return "";
		break;
	case ECR_BMP :
		return "";
		break;
	}
	return "";
}

unsigned long ecr_get_hardBin(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.hardBin(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

unsigned long ecr_get_softBin(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.softBin(blk);
		break;
	case ECR_FBM :
		return 0;
		break;
	case ECR_BMP :
		return 0;
		break;
	}
	return 0;
}

const char * ecr_get_testResultStr(_ECR_MAP_ emap, int blk)
{
	switch (emap) {
	case ECR_BIM :
		return ecr._bimFile.testResultStr(blk);
		break;
	case ECR_FBM :
		return "";
		break;
	case ECR_BMP :
		return "";
		break;
	}
	return "";
}

bool ecr_get_bmp_settings(_ECR_MAP_ emap, int blk, unsigned int *width, unsigned int *height, unsigned int *bitRatio, unsigned int *bc)
{
	switch (emap) {
	case ECR_BIM :
		return ecr.bim2ecr(blk, width, height, bitRatio, bc);
		break;
	case ECR_FBM :
		return ecr.fbm2ecr(width, height, bitRatio, bc);
		break;
	case ECR_BMP :
		if (ecr._ecrData != NULL) return true;
		return false;
		break;
	}
	return false;
}


const void *ecr_get_bmp(void)
{
	return ecr._ecrData;
}

bool ecrSetFastAddrSize(unsigned int fastAddrLines, unsigned int *nXspan, unsigned int *nYspan)
{
	return ecr.setFastAddr(fastAddrLines, nXspan, nYspan);
}

unsigned int ecrGetFastAddrSize(void)
{
	return ecr.getFastAddr();
}

bool ecrBimToFbm(const char *outDir, bool outDirIsFile, char *processCode)
{
	if (!outDir) return false;

	unsigned int w = 0, h = 0, br = 0, bc = 0;

	if (outDirIsFile) { // Then convert aswell now
		bool ret = ecr.bim2ecr(-1, &w, &h, &br, &bc);
		if (!ret) return ret;
	}
	return ecr.BimToFbm(outDir, outDirIsFile, processCode);
}

bool clearAllEcr(void)
{
	ecr.clear_ecr();
	return true;
}


bool newFBMmap(bool isPass, const char *fName)
{
	ecr.clear_all(); // Clear this first.

	ecr._fbmFile.isPass(isPass);
	ecr._fbmFile.dcFail(!isPass);

	if (fName != NULL) {
		ecr._fbmFile.setFileName(fName);
		char *p;
		p = strrchr((char *) fName, '.');
		if (p) {
			p++;
			ecr._fbmFile.setEquipName(p);
		}
	}

	if (isPass) ecr._fbmFile.setCatName("PASS");
	else ecr._fbmFile.setCatName("DCFAIL");

	return true;
}

bool setFBMdata(char *productName, char *programName, char *tName, char *lotID, char *dateStr, char *process, int x, int y, int xSize, int ySize, int nIO, int wafer)
{
	ecr._fbmFile.setLotName(lotID);
	ecr._fbmFile.setProgName(programName);
	ecr._fbmFile.setTestName(tName);
	ecr._fbmFile.setProductName(productName);
	ecr._fbmFile.setTimeInfo(dateStr);
	ecr._fbmFile.setProcessCode(process);
	ecr._fbmFile.setWaferNum(wafer);
	ecr._fbmFile.setXY(x, y);
	ecr._fbmFile.dutSize(xSize, ySize, nIO);


	return true;
}


bool writeFBMdata(void)
{

	return ecr._fbmFile.writeFile();
}
