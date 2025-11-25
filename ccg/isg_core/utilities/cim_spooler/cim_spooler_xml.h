#ifndef __CIM_XMP_PARSER_H_INCLUDED__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000



typedef std::map<CStdString, CStdString>	Str2Str;
typedef std::map<CStdString, Str2Str>	languageMap;

typedef std::map<int, CStdString>	int2str;


class cim_parse_xml {
private:
	CStdStringA  _curLang;
	Str2Str     _currentLanguage;

	struct __istr__ {
		CStdString		ipAddr;
		CStdString		remoteBaseDir;
		CStdString		remoteDlogBaseDir;
		CStdString		localBaseDir;
		CStdString		user;
		CStdString		pw;
	} _ftp;

	languageMap  _languageTable;
	int2str _ll;
	int2str _llc;
	int _Error;
public:

	cim_parse_xml(void);
	bool scan(const char * docHeader, const char * cFile, const char * defDir);

	CStdString getLocalStr(const char *str);

	bool languageIs(const char * lang);
	CStdStringA language(void) { return _curLang; }

	int getError(void) { return _Error; }

	const TCHAR * getFtpAddr(void) { return _ftp.ipAddr.c_str(); }
	const TCHAR * getFtpProgramBaseDir(void) { return _ftp.remoteBaseDir.c_str(); }
	const TCHAR * getFtpDatalogBaseDir(void) { return _ftp.remoteDlogBaseDir.c_str(); }
	const TCHAR * getFtpUser(void) { return _ftp.user.c_str(); }
	const TCHAR * getFtpPassword(void) { return _ftp.pw.c_str(); }

	const TCHAR * getLocalProgramBaseDir(void) { return _ftp.localBaseDir.c_str(); }
};




#define __CIM_XMP_PARSER_H_INCLUDED__
#endif // __CIM_XMP_PARSER_H_INCLUDED__
