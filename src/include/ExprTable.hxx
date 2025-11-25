#ifndef EXPR_TABLE_HXX
#define EXPR_TABLE_HXX

/**************************************************************************************************
 * The purpose of this abstraction is to capture, in a generic manner, expression naming, such that
 * each expression can find out its own name easily. Not all expressions need to be named, but only
 * those that are named can be accessed by the user (via other expressions). All named expressions
 * live in an enVision object (one derived from BaseSymbol). The name of the expression is in a
 * symbol table on the BaseSymbol. This symbol table is the ev_ExprTable class.
 *
 * Generally, the format of the names for expressions is:
 *      <object_name>.<field_name>.<user_tag>
 * where <user_tag> is some sort of a field specifier defined by the user. Some expressions only
 * have 1 field (such as when referencing a parameter or a test option). Some expressions only
 * have 2 fields (the object_name and the field name). It may be possible that there will be
 * expressions with more than 3 fields.
 *
 * Any of the fields above can be left out. When this is done, the expression into which the
 * reference is being made substitutes its own field specifiers in that position to complete
 * the name for lookup. For example, consider the following two levels objects (shown in a very
 * crude "graphical" form).
 *      Levels: l1                                      Levels: l2
 *              t1                                              t1      t2
 *      -----------------                               -----------------
 *      Vih  |  1V                                      Vih     l1..    l1..t1
 *      Vil  |  .Vih.                                   Vil     l1..    ..t1
 * (l1 and l2 are object names. t1 and t2 are titles within the objects. Vih and Vil are fields
 * the levels object, stuff to their right are expressions that are in those cells.)
 * Now, the name substition is as follows:
 *      1. the expression at l1.Vil.t1 (.Vih.) = l1.Vih.t1
 *      2. the expression at l2.Vih.t1 (l1..)  = l1.Vih.t1
 *      3. the expression at l2.Vil.t1 (l1..)  = l1.Vil.t1
 *      4. the expression at l2.Vih.t2 (l1..t1)= l1.Vih.t1
 *      5. the expression at l2.Vil.t2 (..t1)  = l2.Vil.t1
 *
 * The ev_ExprTable works as follows:
 *
 * The ExprId class acts as an index into the ev_ExprTable. Each expression has a unique pair which
 * is (object,ExprId). That is, each expression can exist in only one object, and in that object
 * it has a unique ExprId.
 *
 * Each entry in the table consists of 3 things: an array of shared strings (see SharedString.hxx),
 * an array of expressions, and a status word.
 *
 * The array of shared strings represents the name of the expression. Each member of the array is one
 * component of the name of the expression. For instance, in the example above, the expression named
 * Vil.t1 would have two components (the name of the object is not a separate component, as that would
 * be redundent since this class lives in a BaseSymbol - which knows its object name): Vil, and t1,
 * which would occupy slots 0 and 1 respectively.
 *
 * The status word currently has two status bits:
 * -	whether or not this entry in the table represents a resolved, or and unresolved expression.
 *	If the entry is resolved, then the expression array can only contain a reference to
 *	one expression, the expression to which the entry resolves. If the status is unresolved, then
 *	the array contains a list of all the expressions in the system that reference an expression with
 *	the corresponding name. In that case, when the expression becomes resolved, all of these are
 *	notified to reparse so that the reference will become resolved.
 * -	whether this is a single expression or an ev_ArrayOfExpr.
 *
 **************************************************************************************************/

#include <primitives.h>
#include <tr_typedefs.h>
#include <expr.hxx>
#include <BaseSharedObject.hxx>
#include <SharedString.hxx>
#include <array_typedefs.hxx>

class ev_ExprTableData;
class ev_ExprTableDataPtrArray;

/**************************************************************************************************
				class ExprNameStatus
 **************************************************************************************************/

class ExprNameStatus
{
public:
    enum ExprNameStatusEnum {
	Resolved	= 0x01,		/* Indicates whether or not the expression described by this
				          is resolved, or unresolved. */
	IsArray		= 0x02,		/* Indicates whether are not this entry is a single expression
						or an ev_ArrayOfExpr. */
        IsDuplicateName = 0x04,
        DuplicateErrorIssued = 0x08
    };

     ExprNameStatus ();
     ExprNameStatus (const ExprNameStatus & status);
     ExprNameStatus (ExprNameStatusEnum status);
     ExprNameStatus (unsigned32 status);
    ~ExprNameStatus ();

    void SetBit (const ExprNameStatus & status);
    void ResetBit (const ExprNameStatus & status);
    boolean IsBitSet (const ExprNameStatus & status) const;

    const char *Print () const;
private:
    unsigned int StatusBits;
};

/**************************************************************************************************
				class ev_ExprTableData
 **************************************************************************************************/
#include <expr.hxx>

class ev_ExprTableData : public BaseSharedObject
{
public:
    ev_ExprTableData ();
    ~ev_ExprTableData ();		       /* This object is destructed when the name that it
				          represents is no longer valid. That is, it is currently
				          resolved, and the expression that it is resolved to is in
				          the process of destructing. */

    boolean AddUnresolvedReference (const Expr*);
    boolean IsResolved () const;       /* Returns whether or not the expression this object
				          represents a resolved expression */
    boolean ResolveTo (const Expr*);		/* This operation is only valid when unresolved. It changes
				          the state of this object from unresolved to resolved, and
				          tells all of the unresolved references to reparse
				          themselves. */
    boolean ResolveTo (const ev_ArrayOfExpr*);/* This operation is only valid when unresolved. It changes
				          the state of this object from unresolved to resolved, and
				          tells all of the unresolved references to reparse
				          themselves. */

    boolean	IsArray() const;

    boolean IsDuplicateName() const;
    void SetIsDuplicateName(boolean value=TRUE);
    boolean DuplicateErrorIssued() const;
    void SetDuplicateErrorIssued(boolean value=TRUE);
  
    boolean	HasAlias() const;	/* There is another ExprId which refers to the same expression
						as this one. */
    const ExprId&NextExprId() const;
    void	SetNextExprId(const ExprId&);

    void SetName (const SharedString & field1);
    void SetName (const SharedString & field1,
		   const SharedString & field2);
    void SetName (const SharedString & field1,
		   const SharedString & field2,
		   const SharedString & field3);
    void SetName (const SharedString & field1,
		   const SharedString & field2,
		   const SharedString & field3,
		   const SharedString & field4);
    void SetName (const SharedString & field1,
		   const SharedString & field2,
		   const SharedString & field3,
		   const SharedString & field4,
		   const SharedString & field5);

    boolean Matches(const ev_ExprTableData &other);

    boolean Matches (const SharedString & field1,
		      const SharedString & field2,
		      const SharedString & field3,
		      const SharedString & field4,
		      const SharedString & field5);
    /* True iff field1 == Name[0], field2 == Name[1] and field3 == Name[2], etc Where equality means
       that either the handles are identical, or that the string that the handles point to are
       equivalent */
    Expr *GetExpr (int which = 0) const;/* Which is the index into the ExprRef array. */
    ev_ArrayOfExpr *GetExprArray () const;
    const char* GetName() const;	/* Returns the individual field names concatenated with "."
					   in between. Intended for debug and informational puposes. */

#if UPDATE_ANCESTORS_EXPRS
    void PutName(char *buff);
#endif
    const char* GetNameFast() const;	/* Like above - but faster and more dangerous - writes the output
					   string into a static buffer (which is reused in subsequent
					   calls). */

    TransCounter64 GetMaxContainedTransactionCount() const; /* Returns the most recent (largest value) transaction count
						of any of the contained SharedStrings. */

    void DebugDump(FILE *fout=stderr, int indent=0) const;

private:
    ExprNameStatus StatusFlags;
    SharedStringArray NameArray;       /* Given a name for an expressions of the form A.B.C.D: A =
				          object name, B = field name, C = user name, D = user
				          name. Then, B, C, and D will be installed in that order
				          in the above SharedStringArray NameArray. Note that this array
				          is not necessarily full, there may be empty spots,
				          although that doesn't really make much sense in terms of
				          naming an expression. */
    int nameArrayTop;			// cache it's largest defined

    ExprArray ExprRef;			/* A list of expressions associated with this name. Is used
					   in three different modes (its contents means three different
					   things depending on when used). Mode 1: (this is the most common),
					   the list has exactly one expression, and it is the expression
					   named by the strings in NameArray. This is how it is after an
					   object Install()s an expression. Mode 2: the list has one
					   pointer that is to be cast to an ev_ArrayOfExpr. Similar to
					   Mode 1, but in this case the name refers to an expression
					   array rather than a single expression. In both Mode 1 and 2,
					   the IsResolved flag is set. In Mode 2, the IsArray flag is
					   also set. Mode 3: used for unresolved expressions. In this case
					   the expressions have not yet been Install()ed, but there have
					   been references to the expressions. All expressions that reference
					   the not-yet-existant named expression are listed in this array.
					   This way they can be notified when the expression is Install()ed. */
    ExprId	NextExpr;		/* Used only if there are more than one name for this expression.
					   if this IsValid(), then this leads to another name. When there are
					   aliases, the NextExpr will lead around in a complete loop (watch
					   out while traversing - infinite loops aren't fun). */




};					/* class ev_ExprTableData */


/**************************************************************************************************
				class ev_ExprTable
 **************************************************************************************************/
/* This data structure is intended to be used in the BaseSymbol. This operates as a symbol table
 * for named expressions in a particular object. It serves several puposes:
 *	1	The symbol table allows references to an object to find a particular expression.
 *		(typically when one expression is referenced by another).
 *	2	The symbol table allows an expression to determine its own name (which has proven
 *		to be a useful concept).
 *	3	This symbol table works in a modified mode when forward references are encountered.
 *		In this case it keeps a list of expressions that reference another (not yet defined)
 *		expression.
 *
 * This table is basically a list of ev_ExprTableData objects. Each of those objects contains the
 * name of an expression and the pointer to the expression as well as some status information.
 * The index into this list is ExprId which is known by the expression.
 */

class ev_ExprTable:public BaseSharedObject
{
public:
    ev_ExprTable (BaseSymbol * parent);
    ~ev_ExprTable ();

#if UPDATE_ANCESTORS_EXPRS
    const char *GetExprName(int n);
    void PutExprName(int n, char *buff);
#endif
    
    /* Installs an expression as resolved with the given name. If the given name is already in the
       table, and resolved, no action is taken, and ExprId(-1) is returned. If the given name is
       not in the table, or it is in the table, and is unresolved, the expression is put in the
       table with the given name, and the unresolved references (if any) are notified to reparse,
       and the index where this is stored is returned. */
    ExprId Install (const Expr *,
		const SharedString *s1=NULL,
		const SharedString *s2=NULL,
		const SharedString *s3=NULL,
		const SharedString *s4=NULL,
		const SharedString *s5=NULL);
    ExprId Install (const Expr *,
		const ExprId&,
		const SharedString *s1=NULL,
		const SharedString *s2=NULL,
		const SharedString *s3=NULL,
		const SharedString *s4=NULL,
		const SharedString *s5=NULL);		/* Makes an alias */
    ExprId Install (const ev_ArrayOfExpr *,
		const SharedString *s1=NULL,
		const SharedString *s2=NULL,
		const SharedString *s3=NULL,
		const SharedString *s4=NULL,
		const SharedString *s5=NULL);
    ExprId Uninstall (ExprId &, boolean all=(boolean)TRUE);   /* Take the given expr id out of the table. This will
				          usually be done in the destructor of an expression
				          (since each expression knows its parent object and its
				          ExprId within that object.
					  The all parameter removes all ExprIds in the chain with this one
					  (if true). If false - only the indicated ExprId is deleted - the
					  circular chain is shortened and the ExprId
                                          of the previous alias is returned. */

    // add flag to issue error if the expression name is ambiguous, i.e. if there are
    // duplicate expressions with the same name -- the default is false because we only
    // want to do this if the expression is being referenced and so only expression
    // parse needs to do this
    Expr *Lookup (const Expr *,
		    const char * field1,
		    const char * field2 = NULL,
		    const char * field3 = NULL,
		    const char * field4 = NULL,
		    const char * field5 = NULL,
		    bool issueAmbiguousError = false);
    /* Lookup takes two parameters: the expression DOING THE LOOKUP, and the name of the expression
       desired for the lookup. If the name is in the table, and is resolved, then the corresponding
       expression is returned. If, however, the name is not in the table, or is in the table, but
       is unresolved, the expression passed in is setup in the ev_ExprTableData as an unresolved
       reference and NULL is returned */

    ev_ArrayOfExpr *ArrayLookup(const Expr *,
			const SharedString &s1,
			const SharedString &s2,
			const SharedString &s3,
			const SharedString &s4,
			const SharedString &s5);
    ev_ArrayOfExpr *ArrayLookup(const Expr*,
			const char* field1,
			const char* field2 = NULL,
			const char* field3 = NULL,
			const char* field4 = NULL,
			const char* field5 = NULL);


    int MaxIndex() const;
    int NumAliases(int index=0) const; /* Index is into the DataTable (i.e. it is an ExprId). */
    const char* GetString(int index=0, int alias_index=0) const; /* Index is into the DataTable (i.e. it is an ExprId). */
    /* Index is into the DataTable (i.e. it is an ExprId).
       Return the last name for this expression (if more than one,
       it returns last alias added, else same as GetString ()). */
    const char* GetLastAliasString(int index = 0) const;
    boolean IsArray(int index) const;

    BaseSymbol*	GetBaseSymbol() const;
    void DebugDump(FILE *fout=stderr, int indent=0) const;
    const char*Id() const;

    Expr* GetExpr(const ExprId&) const;

    TransCounter64 GetMaxContainedTransactionCount() const; /* Returns the most recent (largest value) transaction count
						of any of the contained SharedStrings. */
    TransCounter64 GetSortedTransactionCount() const;  /* Returns when this ExprTable was last sorted. */

    void PreSizeNumExprs(int num_exprs) { (void) DataTable[num_exprs -1]; }

    int NumDataTableEntries() const;
    const ev_ExprTableData* GetTableData(int which) const;

private:
    ExprId InstallInternal (const Expr*, const ev_ArrayOfExpr*, const ExprId&, const SharedString*, const SharedString*, const SharedString*, const SharedString*, const SharedString*);
    BaseSymbolPtr Parent;		       /* The BaseSymbol in which this object resides. */
    ev_ExprTableDataArray DataTable;   /* List of expressions and their names that live inside a
				          given BaseSymbol object. */
    int dataTableSize;			// DataTable.LargestDefined() cache
    IntArray RecycleIndices;    // array of table indices that aren't currently in use
    int RecycleIndexMax;        // largest valid member of RecycleIndices (-1 if the array is empty)
    IntArray ForwardReferences;		/* Contents of this list are ExprIds (indices into DataTable[]). This is a list
					   DataTable[] elements that contain unresolved forward references - when Installing
					   a new expression name need to check this list to see if the new expression
					   resolves any unresolved forward references. */
    int MaxForwardReferenceIndex;	/* Into the above array. Is redundent with ForwardReferences.LargestDefined(), but
					   this serves as an optimization. */
    IntArray SortIndices;		/* The contents of this array are indices into DataTable. This array contains
						these indices in sorted order. This sort is guarenteed valid (up-to-date)
						only if the SortedTransactionCount is >= EV_CURTP->SharedStringTransactionCount */
    TransCounter64 SortedTransactionCount;/* Indicates when this table was last sorted. If any SharedStrings (contained in this
						table) have been changed more recently, then the sorting is invalid.
						Set to 0 when data is inserted or removed (indicating that the sort is invalid). */

    boolean SortValid() const;		/* True indicates the sorting is valid. False indicates the table
						must be resorted. */
    int GetNextTableIndex();         // get the next usable index, check the recycle cash first
    void FreeTableIndex(int index);  // save an index that's no longer in use so we can recycle it
    void Sort();
    ev_ExprTableData *GetAlias(int index=0, int alias_index=0) const;
};

#endif
