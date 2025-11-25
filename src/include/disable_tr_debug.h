// hack to turn off TR_DEBUGs for the places where it's OK
// include this file after all other includes,
// and your TR_DEBUGS will be optimized out for non-debuggable builds

#ifdef NDEBUG // turn off if no -g
#undef TR_DEBUG
#undef TR_DEBUG0
#undef TR_DEBUG1
#undef TR_DEBUG2
#undef TR_DEBUG3
#undef TR_DEBUG4
#undef TR_DEBUG5
#undef TR_DEBUG6
#undef TR_DEBUG7
#undef TR_DEBUG8
#undef TR_DEBUG9
#undef TR_DEBUG10
#undef TR_DEBUG11
#undef TR_DEBUG12

#define TR_DEBUG(stmnt_id,bit_switch,suspend) (0)
#define TR_DEBUG0(stmnt_id,bit_switch,suspend,fmt) (0)
#define TR_DEBUG1(stmnt_id,bit_switch,suspend,fmt,p1) (0)
#define TR_DEBUG2(stmnt_id,bit_switch,suspend,fmt,p1,p2) (0)
#define TR_DEBUG3(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3) (0)
#define TR_DEBUG4(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4) (0)
#define TR_DEBUG5(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5) (0)
#define TR_DEBUG6(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6) (0)
#define TR_DEBUG7(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7) (0)
#define TR_DEBUG8(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8) (0)
#define TR_DEBUG9(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9) (0)
#define TR_DEBUG10(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10) (0)
#define TR_DEBUG11(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11) (0)
#define TR_DEBUG12(stmnt_id,bit_switch,suspend,fmt,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12) (0)
#endif
