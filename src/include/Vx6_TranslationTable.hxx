#ifndef Vx6_TRANSLATIODNTABLE_HXX
#define Vx6_TRANSLATIODNTABLE_HXX

/***************************************************************************
        Copyright (C) LTX Corporation 2000. All rights reserved.

        Module: Vx6_TranslationTable.hxx 

        Created: Ravi Kant Cherukupalli

	Date: 01/06/2004

 ***************************************************************************/

#include <WFDescription.hxx>

#define EVt_LSSignatureSizeVx6          1
class EVt_Vx6_MarkerOrder; 

/* ***************************************************************************** */

class Vx6_Attr;

/*
 * Each TranslationEntry object on the TS side contains a list of major/minor id pairs. The minor ids represents
 * the marker permutations. For example, say we have a waveform with TG1 assigned DriveOn, and TG2 assigned DriveLow,
 * then we have three marker permutations. We can have TG1 followed by TG2 and vice versa. In additon, we can have
 * TG1 and TG2 occuring at the same time. As a result, for this particular major, there are 3 minors. The number of
 * minors is a result of the number of markers that are assigned events other than NoAction. The minors are taken
 * from the array of structures evT_DriveOrders in file Vx6_MarkerOrders.cxx. In the previous example, the 3 minors will
 * correspond to the 3 entries in the evT_DriveM03 array.
 * On the TI side, it groups all majors and minors into TI_Entries using sequence of transitions as key. 
 * For example, minor id 0 of a particular major with {TG1<-DriveOn, TG2<-DriveLow} and 
 * minor id 1 of major with {TG3<-DriveLow, TG4<-DriveOn} will be grouped together. Note that minor id 1 of
 * major {TG3<-DriveLow, TG4<-DriveOn} will have the event sequence of {DriveOn, DriveLow} which is the same as
 * minor id 0 of {TG1<-DriveOn, TG2<-DriveLow} having the same event sequence of {DriveOn, DriveLow} also.
 */
class Vx6_TranslationTable : public TranslationTable {
    private:
	Vx6_TranslationTable (Vx6_TranslationTable&);
	Vx6_TranslationTable& operator=(Vx6_TranslationTable&);

    public:
	enum SyncTypes {
	    D1_DT12_SingleSync,	// Data 1, single sync using TG1/TG2.
	    D1_DT34_SingleSync,	// Data 1, single sync using TG3/TG4.
	    D0_DT12_SingleSync,	// Data 0, single sync using TG1/TG2.
	    D0_DT34_SingleSync,	// Data 0, single sync using TG3/TG4.
	    D1_DualSync,	// Data 1, dual sync.
	    D0_DualSync,	// Data 0, dual sync.
	    NonSync
	};
    Vx6_TranslationTable(TranslationTable::TTableType tbl):TranslationTable(tbl, EVP_ExecuteNormal) {};
    ~Vx6_TranslationTable(void);
};
	
#endif
