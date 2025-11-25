
#ifndef CSVersionInfo_H
#define CSVersionInfo_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2004, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFAPILibrary.h"

#include "CSMeasurement.h"
#include "RFTools/CSList.h"
#include "RFTools/CSString.h"
#include "RFTools/CSTypes.h"

class CSMeasurement;
class MeasurementGroup;

/*======================================================================*
    Signature of a measurement builder function
 *======================================================================*/
typedef CSMeasurement* (*CSMeasBuilder)
(
    const CSChar* keyword,          // [in] keyword used - some measurement might need this
    const CSChar* instanceName,     // [in] name of the instance
    MGPtr& mgPtr                    // [in] parent MG
);



/*======================================================================*
    MVNA measurement object
 *======================================================================*/
class RFAPI_LINKSPEC CSVersionInfo 
  : public CSLinkT<CSVersionInfo>
{

public:

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CSVersionInfo();

/*======================================================================*
    Find the registration for the specified type
 *======================================================================*/
    static CSVersionInfo* Find
    (
        const CSChar* typeName,     // [in] name of the type
        CSBoolean throwIfNotFound = true
    );

/*======================================================================*
    Get the author (company) as a string
 *======================================================================*/
    const CSChar* GetAuthor() const;

/*======================================================================*
    Get the BuildInfo as a string
 *======================================================================*/
    const CSChar* GetBuildInfo() const;

/*======================================================================*
    Get the description as a string
 *======================================================================*/
    const CSChar* GetDescription() const;

/*======================================================================*
    Get the first CSMeasurement
 *======================================================================*/
    static CSVersionInfo* GetFirst();

/*======================================================================*
    Get the keyword as a string
 *======================================================================*/
    const CSChar* GetKeyword() const;

/*======================================================================*
    Get the number of this type active (still existing)
 *======================================================================*/
    CSUInt32 GetNActive() const;

/*======================================================================*
    Get the number of this type created
 *======================================================================*/
    CSUInt32 GetNCreated() const;

/*======================================================================*
    Get the number of this type destroyed
 *======================================================================*/
    CSUInt32 GetNDestroyed() const;

/*======================================================================*
    Get the number of measurements registered
 *======================================================================*/
    static CSUInt32 GetNRegistrations();

/*======================================================================*
    Get the version as a float
 *======================================================================*/
    CSFloat32 GetVersion() const;

/*======================================================================*
    Register to handle a measurement keyword
 *======================================================================*/
    static CSVersionInfo* Register
    (
        const CSChar* keyword,          // [in] keyword that this responds to
        CSMeasBuilder pBuilder,         // [in] pointer to creator function
        const CSChar* description,      // [in] a description
        const CSChar* author,           // [in] company name
        const CSChar* buildInfo,        // [in] build information
        CSFloat32     implementationVersion // the highest impementation number is always used
    );

/*======================================================================*
    create the specified measurement
 *======================================================================*/
    static CSMeasurement* Create
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr,                   // [in] parent MG
        CSBoolean throwIfNotFound=true  // [in] throw an exception if a creator is not found
    );

private:

    CSString        m_keyword;          // keyword that this responds to
    CSMeasBuilder   m_pBuilder;         // pointer to creator function
    CSString        m_description;      // a description
    CSString        m_author;           // company name
    CSString        m_buildInfo;        // build information (use CS_BUILD_INFO macro)
    CSFloat32       m_implementationVersion; // the highest impementation number is always used
    CSUInt32        m_nextNameNumber;
    CSUInt32        m_nCreated;
    CSUInt32        m_nDestroyed;
    CSUInt32        m_debug;

/*======================================================================*
    Constructor
 *======================================================================*/
    CSVersionInfo
    (
       const CSChar* keyword
    );

    friend class CSMeasurement;
};

#endif 

