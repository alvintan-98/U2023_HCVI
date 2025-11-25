#ifndef _XY_MAP_H_INCLUDED // Picket fence for once only include.

//
// The value of MAX_ABS_XY_COORD should never be set to the
// max value of an INT as (MAX_ABS_XY_COORD+1) is used to set
// x, y co-ord data out of range of wafermap.
//

#ifndef _dllMethod_
#ifndef __XY_MAP_MASTER__
#define _dllMethod_ __declspec(dllimport)
#else // __XY_MAP_MASTER__ this is the only lib that should declare as export
#define _dllMethod_ __declspec(dllexport) 
#endif
#else // _dllMethod_ is declared, this means by another dll, therefore this is
      // library is being imported by other dll
#undef  _dllMethod_
#define _dllMethod_ __declspec(dllimport)
#endif



struct xy_mapping {
    bool         validLocation;
    int          site;
    void         *user_data;
};

typedef struct xy_mapping xy_node;


class _dllMethod_ xy_Map {
private:
	int			min_x;
	int			min_y;
	int			max_x;
	int			max_y;

    int         x_Span;
    int         y_Span;
    int         x_Start;
    int         y_Start;

    xy_node     ***xyMap;
    bool        newMap;

    int         numSites;
    int         *cur_x;
    int         *cur_y;
    xy_node     **siteNodes;

    bool        useData;

    xy_node *get_xy_node(int x, int y);

public:

    xy_Map();
    ~xy_Map();


    int get_min_x(void) { if (x_Span == 0) return 0; return min_x; }
    int get_max_x(void) { if (x_Span == 0) return 0; return max_x; }
    int get_min_y(void) { if (y_Span == 0) return 0; return min_y; }
    int get_max_y(void) { if (y_Span == 0) return 0; return max_y; }

    bool setSiteCount(int site);
    bool setXY(int x, int y, int site = 0);
    bool update_xy_map(int x, int y, int site = 0);
    void *getXYdata(int x, int y);
    bool get_xy_site(int x, int y, int *site);

    bool getCurXY(int *x, int *y, int site = 0);

    bool clear_xy_Map(void);
    bool destroy_xy_Map(void);


//
// If you are using the user data feature of the waferMap, you
// must decare funtions to create,  clear and destroy any user data you
// create. These functions will be called by the internal
// create, clear and destroy functions.
//

    virtual bool createUserData(void **userData);
    virtual bool onMapSizeChange(void);
    // If this function is overloaded, when the setXY has completed and is
    // at a new xy location it will pass the pointer to the userData back 
    // to the calling program for fast lookups.
    virtual bool XYUserData(int x, int y, int site, void **userData);
    virtual bool updateUserData(int x, int y, int site, void *userData);
    virtual bool clearUserData(void *userData);
    virtual bool deleteUserData(void **userData);


};

_dllMethod_ int get_xyMap_invalCoord(void);

#define _XY_MAP_H_INCLUDED
#endif // _XY_MAP_H_INCLUDED
