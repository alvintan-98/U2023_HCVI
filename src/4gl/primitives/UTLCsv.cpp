////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <fstream>
#include <sstream>
#include "VarInternals.h"

using namespace std;
using namespace UTL;

namespace 
{
inline bool IsSpace( int c) {return isspace(c);}

// /vobs/vars/common/BasicVar.cpp -> const char * utl_TypeName(SV_TYPE type)
const char* svTypeName(SV_TYPE type)
{
	switch (type)
	{
	case SV_TYPE_NONE :	return "TYPE_NONE";
	case SV_INT       :	return "Int";
	case SV_UINT      : return "Unsigned";
	case SV_FLOAT     :	return "Float";
	case SV_BOOL      :	return "Bool";
	case SV_STRING    :	return "String";
	case SV_PIN       :	return "Pin";
	case SV_OBJECT    :	return "Object";
	case SV_ARRAY_OF  :	return "ARRAY_OF";
	case SV_MAX_TYPE  :	return "MAX_TYPE";
	}
	return "";
}

//------------------------------------------------------------------------------
template<typename DT, typename BT>
void writeSite(const char *fileName, const char *workspaceName, const char *plotName,
			   const char *xUnit, const char *yUnit, const char *zUnit,
			   const char *variableName, const DT& data, const BT& baseDataType, SITE site = NO_SITES )
{
	SV_TYPE      bv_type = data.GetType();
	SV_CONFIG    bv_config = data.GetConfig();

	switch (bv_type)
	{
	case SV_BOOL:
	case SV_FLOAT:
	case SV_INT:
	case SV_UINT:
		break;
	default: 
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "CSV output is supported only for Boolean, Float, Integer and Unsigned types.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	switch (bv_config)
	{
	case SV_ARRAY_S1D:
	case SV_ARRAY_S2D:
		break;
	default: 
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "CSV output is supported only for 1D and 2D arrays.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	ofstream fout;
	fout.exceptions(ios::eofbit | ios::badbit | ios::failbit);

	try
	{
		fout.open(fileName, ios::out);
		fout <<  "#,start_header" << endl;
		fout <<  "#,version,1.0" << endl;

		time_t t;
		time(&t);
		struct tm *ti = localtime(&t);
		char buf[12];
		strftime(buf, 12, "%m/%d/%Y", ti);
		fout <<  "#,date," << buf << endl;
		strftime(buf, 12, "%H:%M:%S", ti);
		fout << "#,time," << buf << endl;
		fout << "#,x_units," <<  xUnit << endl;
		fout << "#,y_units," <<  yUnit << endl;
		if (bv_config == SV_ARRAY_S2D)
			fout << "#,z_units," <<  zUnit << endl;
		fout << "#,workspace_name," << workspaceName << endl;
		fout << "#,plot_name,"  << plotName << endl;
		fout << "#,variable_name," << variableName << endl;
		fout << "#,variable_type," << svTypeName(bv_type) << utl_ConfigSuffix(bv_config) << endl;

		int elements = data.GetSize();
		int rows = 0;
		int columns = 0;
		switch (bv_config)
		{
		case SV_ARRAY_S1D:
			columns = 1;
			rows = elements;
			break;
		case SV_ARRAY_S2D:
			rows = data.GetSize(1);
			columns = data.GetSize(2);
			break;
		}

		fout << "#,rows," << rows << endl;
		fout << "#,columns," << columns << endl;

		if (site != NO_SITES)
			fout << "#,site," << site << endl;
		
		fout << "#,end_header" << endl;
		fout << endl;

		fout << "# 0";
		for (int c = 1; c < columns; c++)
			fout << "," << c;

		fout << endl;

		const BT *dataFrom;
		const BT *dataTo;
		UTL_SV_Helpers::GetPointers(data, dataFrom, dataTo);

		if ((dataTo - dataFrom) != elements) 
			UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Points vs Data size mismatch",
														NO_SITES, UTL_VOID, __FILE__, __LINE__);
		else
		{
			BT *ptr = const_cast<BT *>(dataFrom);
			int col = 0;
			for (int row = 0; row < rows; row++)
			{
				for (int col = 0; col < columns; col++)
				{
					if (col > 0) 
						fout << ",";

					BT dt = (BT) * (ptr + (col * rows) + row);
					fout << dt;
				}
				fout << endl;
			}
		}
	}
	catch (ios::failure &f)
	{
		UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, f.what(),
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
	catch (...)
	{
		stringstream msg;
		msg << "An attempt to write " << fileName << " file has failed!";
		UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(),
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}

	fout.close();
}

//------------------------------------------------------------------------------
void writeMultiSite(const char *fileName, const vector<UTL::SITE> &plotSites, 
					const char *workspaceName, const char *plotName,
					const char * xUnit, const char * yUnit, const char *zUnit,
					const char *variableName, const BasicVar &data)
{
	SV_TYPE      bv_type = data.GetType();
	SV_CONFIG    bv_config = data.GetConfig();

	switch (bv_config)
	{
	case SV_ARRAY_M1D:
	case SV_ARRAY_M2D:
		break;
	default: // Error - Illegal type
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "CSV output is supported only for 1D and 2D arrays.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// get file and extension
	string file, ext;
	if (fileName)
		file = fileName;
	size_t dot = file.rfind(".csv");
	if (dot != string::npos)
		file.erase(dot);

	size_t sitepos = file.rfind("_site");
	if (sitepos != string::npos)
	{
		string siteNum(file.substr(sitepos+strlen("_site")));
		if (strtol(siteNum.c_str(), NULL, 10))
			file.erase(sitepos);
	}
	
	for (vector<UTL::SITE>::const_iterator it = plotSites.begin(); it != plotSites.end(); it++)
	{
		SITE site = *it;
		stringstream sitefile;
		sitefile << file << "_site" << site << "." << "csv";
		string sfullfile(sitefile.str());

		sfullfile.erase(remove_if(sfullfile.begin(), sfullfile.end(), IsSpace), sfullfile.end());

		const char * fullfile = sfullfile.c_str();

		switch (bv_type)
		{
		case SV_BOOL:
			{
				bool baseType;
				switch (bv_config)
				{
				case SV_ARRAY_M1D:
					writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName,  data.GetBoolM1D()[site], baseType, site);
					break;
				case SV_ARRAY_M2D:
					writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName,  data.GetBoolM2D()[site], baseType, site);
					break;
				}
			}
			break;
		case SV_FLOAT:
			{
				double baseType;
				switch (bv_config)
				{
				case SV_ARRAY_M1D:
					writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName,  data.GetFloatM1D()[site], baseType, site);
					break;
				case SV_ARRAY_M2D:
					writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName,  data.GetFloatM2D()[site], baseType, site);
					break;
				}
			}
			break;
		case SV_INT:
			{
				int baseType;
				switch (bv_config)
				{
				case SV_ARRAY_M1D:
					writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName,  data.GetIntM1D()[site], baseType, site);
					break;
				case SV_ARRAY_M2D:
					writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName,  data.GetIntM2D()[site], baseType, site);
					break;
				}
			}
			break;
		case SV_UINT:
			{
				unsigned baseType;
				switch (bv_config)
				{
				case SV_ARRAY_M1D:
					writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName,  data.GetUnsignedM1D()[site], baseType, site);
					break;
				case SV_ARRAY_M2D:
					writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName,  data.GetUnsignedM2D()[site], baseType, site);
					break;
				}
			}
			break;
		default: // Error - Illegal type
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported variable type for Data",
							NO_SITES, UTL_VOID, __FILE__, __LINE__);
			return;
		}
	}
}

} // namespace 


namespace UTLCsv
{
// Boolean 
  void Write(const char *fullfile, const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::BoolS1D &data)
  {
    bool baseType;
    writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data, baseType);
  }

  void Write(const char *fullfile, const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::BoolS2D &data)
  {
	bool baseType;
	writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data, baseType);
  }

  void Write(const char *fullfile, const vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::BoolM1D &data)
  {
	writeMultiSite(fullfile, plotSites, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data);
  }

  void Write(const char *fullfile, const vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::BoolM2D &data)
  {
	writeMultiSite(fullfile, plotSites, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data);
  }

// Float 
  void Write(const char *fullfile, const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::FloatS1D &data)
  {
    double baseType;
    writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data, baseType);
  }

  void Write(const char *fullfile, const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::FloatS2D &data)
  {
	double baseType;
	writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data, baseType);
  }

  void Write(const char *fullfile, const vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::FloatM1D &data)
  {
	writeMultiSite(fullfile, plotSites, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data);
  }

  void Write(const char *fullfile, const vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::FloatM2D &data)
  {
	writeMultiSite(fullfile, plotSites, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data);
  }

// Integer
  void Write(const char *fullfile, const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::IntS1D &data)
  {
    int baseType;
    writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data, baseType);
  }

  void Write(const char *fullfile, const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::IntS2D &data)
  {
	int baseType;
	writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data, baseType);
  }

  void Write(const char *fullfile, const vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::IntM1D &data)
  {
    writeMultiSite(fullfile, plotSites, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data);
  }

  void Write(const char *fullfile, const vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::IntM2D &data)
  {
	writeMultiSite(fullfile, plotSites, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data);
  }

// Unsigned
  void Write(const char *fullfile, const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::UnsignedS1D &data)
  {
    unsigned baseType;
    writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data, baseType);
  }

  void Write(const char *fullfile, const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::UnsignedS2D &data)
  {
	unsigned baseType;
	writeSite(fullfile, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data, baseType);
  }

  void Write(const char *fullfile, const vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::UnsignedM1D &data)
  {
    writeMultiSite(fullfile, plotSites, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data);
  }

  void Write(const char *fullfile, const vector<UTL::SITE> &plotSites, 
			 const char *workspaceName, const char *plotName, 
			 const char * xUnit, const char * yUnit, const char *zUnit,
			 const char *variableName, const UTL::UnsignedM2D &data)
  {
	writeMultiSite(fullfile, plotSites, workspaceName, plotName, xUnit, yUnit, zUnit, variableName, data);
  }
}
