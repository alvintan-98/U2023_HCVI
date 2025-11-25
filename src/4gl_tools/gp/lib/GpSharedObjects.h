//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Authors: Vaghinak Saghatelyan and Vardan Kurkchiyan
// Module : Guided Programming module for TestTool
// Created: 07 28 2011
// Description:
//             
//
// History:
//            2011/07/28  vkurkchi Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <string>
#include <list>
#include <memory>
#include <iostream>
#include <fstream>

#ifndef GP_SHARED_OBJECTS
#define GP_SHARED_OBJECTS

enum GPElemType{
	LM_LOC_FUNC = 0,
	LM_GLB_FUNC,
	LM_MEMB_PUBLIC_FUNC,
	LM_MEMB_PRIVATE_FUNC,
	LM_MEMB_PROTECTED_FUNC,

	LM_CLASS = 10,
	LM_ENUM,
	LM_STRUCT,
	LM_MACROS,
	LM_TYPEDEF,
	LM_TEMPLATE,
	LM_NAMESPACE,

	LM_LOC_VAR = 20,
	LM_GLB_VAR,
	LM_MEMB_PUBLIC_VAR,
	LM_MEMB_PRIVATE_VAR,
	LM_MEMB_PROTECTED_VAR,
};

enum GPGuiListDirections{
	MOVE_SELECTION_UP = 0,
	MOVE_SELECTION_DOWN,
	MOVE_SELECTION_PUP,
	MOVE_SELECTION_PDOWN,
	MOVE_SELECTION_HOME,
	MOVE_SELECTION_END
};

class GPPoint{
public:
	GPPoint (const GPPoint &pt){
		x = pt.x;
		y = pt.y;
	}
	GPPoint (const int &arg1 = 0, const int &arg2 = 0){
		x = arg1;
		y = arg2;
	}
	int x;
	int y;
};
class GPListElem{
public:
	GPListElem(const GPListElem &lm)
	{
		*this = lm;
	}
	GPListElem(std::string nm = "", GPElemType tp = LM_LOC_FUNC)
	{
		elemName = nm;
		elemType = tp;
	}
	bool operator < (const GPListElem & lm) const 
    {
        return std::lexicographical_compare(elemName.begin(), elemName.end(),
                                            lm.elemName.begin(), lm.elemName.end());
	}
public:
	std::string		elemName;
    std::string		elemNameUpCs;
    std::string		elemToolTip;
	GPElemType		elemType;
};

enum IMG_TYPE{
	IMG_CLASS = 0,
	IMG_STRUCT,
	IMG_ENUM,
	IMG_MACROS,
	IMG_TEMPLATE,
	IMG_TYPEDEF,
	IMG_FUNCTION,
	IMG_VARIABLE,
	IMG_NAMESPACE,

	IMG_UNKNOWN,

	IMG_PUBLIC_FUNCTION,
	IMG_PRIVATE_FUNCTION,
	IMG_PROTECTED_FUNCTION,

	IMG_PUBLIC_VARIABLE,
	IMG_PRIVATE_VARIABLE,
	IMG_PROTECTED_VARIABLE
};

struct GPIcon{
	IMG_TYPE iconIndex;
	char *ico;
	/*std::string icoPath;*/
};

struct FuncDesc
{
	std::string retval;
	std::list<std::string> params;

    bool operator == (const FuncDesc & lm) const 
    {
        return params == lm.params;
    }
};

class GpOpenFileFactory {
public:
  GpOpenFileFactory(){};
  virtual std::unique_ptr<std::ostream> createOstream(const std::string &file) {
    return (std::unique_ptr<std::ostream>(new std::ofstream(file)));
  }
  virtual std::unique_ptr<std::istream> createIstream(const std::string &file) {
    return (std::unique_ptr<std::istream>(new std::ifstream(file)));
  }
};

#endif//GP_SHARED_OBJECTS
