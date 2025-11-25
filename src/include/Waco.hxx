#ifndef WACO_HXX_
#define WACO_HXX_
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

        Module: Waco.hxx - Logic Waveform's WAveform COmpiler

        Created: Don Organ, December 16, 1990

 ***************************************************************************/
#include <stdio.h>

#ifndef SYMTAB_HXX
#endif

#ifndef TR_TYPEDEFS
#endif

#ifndef SPEC_HXX
#endif

#ifndef PINGROUPEXPR_HXX
#endif

#ifndef EXPR_HXX
#endif

#ifndef WFDESCRIPTION_HXX
#endif

#define EVW_WACO_NULL_EDGE TR_NO_FLOAT
#define EVW_NO_HANDLE -1
#define EVW_NO_EDGE -1
#define EVW_NO_CYCLE -1
#define EVW_NO_ROW -1
#define EVW_PERIOD_NO_TS -1
#define EVw_MAX_PID_TYPES       2


/***************************************************************************
                        EVW_Direction
 ***************************************************************************/
/*
 * Used in labeling parameters. Arrows are used in labelling, there is a "from edge" and a
 * "distance". This enumeration tells which direction to go from the "from edge".
 */
enum EVW_Direction {
    EVW_NO_DIRECTION = 1100,    /* uninitialized */
    EVW_LEFT,
    EVW_RIGHT,
    EVW_LINKED,
    EVW_LAST_DIRECTION
};
char *EVW_DirectionName (EVW_Direction);
EVW_Direction EVW_NameToDirection (char *);

/***************************************************************************
                        EVW_TransitionGroup
 ***************************************************************************/
enum EVW_TransitionGroup {
        EVW_NO_GROUP = 1200,
        EVW_DRIVE,
        EVW_COMPARE,
        EVW_EXPECT,
	EVW_RESPONSE,
        EVW_PERIOD,
        EVW_LAST_GROUP
};
char *EVW_GroupName( EVW_TransitionGroup );
EVW_TransitionGroup EVW_NameToGroup( char * );
char EVW_GroupChar( EVW_TransitionGroup );
EVW_TransitionGroup EVW_CharToGroup( char );

/***************************************************************************
                        EVW_TransitionLevel
 ***************************************************************************/
enum EVW_TransitionLevel {
        EVW_NO_LEVEL = 1300,
        EVW_FIRST_LEVEL,
        EVW_MIDDLE_LEVEL,
        EVW_LAST_LEVEL,
};
char *EVW_XLevelName( EVW_TransitionLevel );


/***************************************************************************
                        EVW_CF_Type
 ***************************************************************************/

enum EVW_CF_Type {
	EVW_FIRST_TYPE = 1400,
	EVW_RESPONSE_LOG,
	EVW_EDITABLE,
	EVW_LAST_TYPE
};

/***************************************************************************
                        EVW_DvrSource_Type
 ***************************************************************************/

enum EVW_DvrSource_Type {
        EVW_NORMAL_PIN,
        EVW_SYNC_PRIMARY,
        EVW_SYNC_ALTERNATE
};

/***************************************************************************
                        EVW_PeriodExprsTypes
 ***************************************************************************/

enum EVW_PeriodExprsTypes {
        EVW_PERIOD_EXPR = 0,
        EVW_SYNC_PER_EXPR = 1,
        EVW_SYNC_WID_EXPR = 2,
        EVW_SYNC_DEL_EXPR = 3
};

#endif
