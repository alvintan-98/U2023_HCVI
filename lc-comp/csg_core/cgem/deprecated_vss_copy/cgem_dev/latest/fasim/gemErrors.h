//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      8 $
//  $Date:          30.09.03 17:02 $
//  $Author:        Armen Margaryan $
//
//*****************************************************************************
//
//  $Workfile:      gemErrors.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           05/05/03
//
//  Author:         Armen Margaryan
//
//  Description:    CGEM error classes declaration.
//
//-----------------------------------------------------------------------------

#if !defined(AFX_GEMERRORS_H__C373528C_CC9D_4633_8C41_6CBAA864C5DD__INCLUDED_)
#define AFX_GEMERRORS_H__C373528C_CC9D_4633_8C41_6CBAA864C5DD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

namespace GemConfError
{
    class conf_error{};
    class parse_error:public conf_error{};
    class empty_document:public conf_error{};
    class wrong_document:public conf_error{};
    class ec_def_error:public conf_error{};
    class sv_def_error:public conf_error{};
    class dv_def_error:public conf_error{};
    class nvm_error:public conf_error{};
};

/*
namespace GemDBError
{
    class db_error{};
    class unknown_data_type:public db_error{};;
    class unknown_access_type:public db_error{};
    class unknown_built_type:public db_error{};
    class varname_already_defined:public db_error{};
    class varid_already_defined:public db_error{};
    class min_max_error:public db_error{};
    class default_value_out_of_range:public db_error{};
    class variable_not_defined:public db_error{};
    class varmaterialize_already_defined:public db_error{};
    
};

*/

/*
namespace GemError
{
    using namespace GemConfError;
    using namespace GemDBError;
    class hsmsdriver_error{};
    class gemobjectpointer_error{};
    class remequipment_error{};
    
};
*/

#endif // !defined(AFX_GEMERRORS_H__C373528C_CC9D_4633_8C41_6CBAA864C5DD__INCLUDED_)
