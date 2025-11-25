/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/** @file
    @brief QModelIndex conversion helpers.
    @ingroup GUI */

#include <string>
#include <QItemSelection>
#include <QAbstractItemModel>

namespace LTXC { namespace QT {

/// Traverse the hierarchy and return an absolute index in string form.
/** For example: 1,1-2,2 where 1,1 is the parent index and 2,2 is the child's.
    The pairs consist of row and column numbers.*/
std::string GetStringFromIndex (const QModelIndex& index);

/// Traverse the hierarchy and return a list of absolute indices in string form.
/** For example: "1,1-2,2;0,0-3,1" where 1,1 is the parent index and 2,2 is 
    the child's of the first selected item. The pairs consist of row and column 
    numbers. The selected items are semicolon separated.
    If false, clear_string allows to accumulate output in the same string. */
void GetStringFromIndexSelection (const QItemSelection& selection, 
								  std::string& abs_index_str,
                         		  bool clear_string = true);

/// Traverse the hierarchy and return an index from a string.
/** The string format is as in GetStringFromIndex. */
QModelIndex GetIndexFromString (const std::string& abs_index_str, 
							    const QAbstractItemModel* model);

/// Traverse the hierarchy and return a selection of indices from a string.
/** The string format is as in GetStringFromIndexSelection. */
void GetIndexSelectionFromString (const std::string& abs_index_str,
								  const QAbstractItemModel* model, 
								  QItemSelection& selection);

}}
