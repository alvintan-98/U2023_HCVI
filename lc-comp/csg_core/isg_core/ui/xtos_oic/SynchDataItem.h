#pragma once
#include <iostream>
#include <string.h>
#include "stdafx.h"

class CSynchDataItem
{
private:
	std::string string_value;
	bool	refresh;
	int		m_index;
	bool	isInt;
	int		intValue;   // I MAY USE A UNION KEEP IT IN MIND -- I may create a set type function and one
	//					single get and set funtions given the type of value store in the variable !!/?
	bool	isLong;
	int		longValue;
	bool	isDouble;
	double	doubleValue;
	bool	isString;
	bool	boolValue;
	bool	isBool;
public:
	CSynchDataItem(void);
	~CSynchDataItem(void);

	inline std::string setStrVal(CString str) { isString= true; string_value = str; refresh=true; return string_value;}
	inline std::string setStrVal(std::string str) { isString= true; string_value = str; refresh=true; return string_value;}
	inline std::string setStrVal(char* str) { isString= true; string_value = str; refresh=true; return string_value;}
	inline std::string getStrVal(void) { return string_value;}
	inline bool			setBoolVal(bool boolVal) { isBool=true; boolValue=boolVal; return boolValue;}
	inline bool			getBoolVal(void) { return boolValue; }
	inline int			setIntVal(int intVal) { isInt=true; intValue=intVal; return intValue;}
	inline int			getIntVal(void) { return intValue; }
	inline long			setLongVal(long longVal) { isLong=true; longValue=longVal; return longValue;}
	inline long			getLongVal(void) { return longValue; }
	inline double		setDoubleVal(double lcalVal) { isDouble=true; doubleValue=lcalVal; return doubleValue;}
	inline double		getDoubleVal(void) { return doubleValue; }
	inline bool set_refresh(bool do_refresh){ refresh= do_refresh;return refresh;}
	inline int set_m_index(int i_value){ m_index = i_value;return m_index;}
	inline int get_m_index(void){ return m_index;}

};
