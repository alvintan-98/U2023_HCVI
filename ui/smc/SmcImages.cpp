
// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
	#include "wx/wx.h"
#endif

#include <wx/image.h>

#include "SmcImages.h"
#include "wx/imagjpeg.h"
#include "wx/imagpcx.h"
#include "wx/imagtga.h"
#include "wx/imagxpm.h"
#include "wx/imagpng.h"
#include "wx/imaggif.h"
#include "wx/object.h"
#include <wx/imaglist.h>
#include "wx/imagtiff.h"
#include "wx/hashmap.h"
#include "string.h"
#include "wx/imagbmp.h"
#include "wx/variant.h"
#include "wx/defs.h"
#include "wx/stream.h"
#include "wx/imagpnm.h"
#include "wx/imagiff.h"
#include "SmcGuiIDs.h"


wxBitmap GetTreeImage( unsigned int index )
{
    const char** img_dat = NULL;
    switch(index)
    {
         case IMGID_NONE:               {
//                                            #include "xpm/icnTreeNone.xpm"


static const char *xpm_data[] = {
"22 16 1 1",
"  c None",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      "
};

                                            img_dat = xpm_data;
                                        }
                                        break;

//         case IMGID_VACANT3:
         case IMGID_NRUN_BKPT:
         case IMGID_CHK:                {
//                                            #include "xpm/icnTreeChk.xpm"

static const char *xpm_data[] = {
"22 16 2 1",
"  c None",
"a c Black",
"                      ",
"          a           ",
"         a            ",
"        a             ",
"       aa             ",
"      aa              ",
"a     aa              ",
" aa  aa               ",
"  aaaaa               ",
"   aaa                ",
"   aaa                ",
"    a                 ",
"    a                 ",
"                      ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

//         case IMGID_VACANT1:
//         case IMGID_VACANT2:
         case IMGID_CHK_SOME:           {
//                                            #include "xpm/icnTreeChk0.xpm"

static const char *xpm_data[] = {
"22 16 2 1",
"  c None",
"a c Grey",
"                      ",
"          a           ",
"         a            ",
"        a             ",
"       aa             ",
"      aa              ",
"a     aa              ",
" aa  aa               ",
"  aaaaa               ",
"   aaa                ",
"   aaa                ",
"    a                 ",
"    a                 ",
"                      ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;
/*
         case IMGID_NOT_RUN:            {
//                                            #include "xpm/icnTreeNotRun.xpm"

static const char *xpm_data[] = {
"22 16 3 1",
"  c None",
"a c #FFFFFF",
"b c #0000FF",
"                      ",
"                      ",
"              bbbbbb  ",
"             baaaaabb ",
"             baaaaaab ",
"             baabbaab ",
"             bbbbbaab ",
"                baabb ",
"               baabb  ",
"               baab   ",
"               bbbb   ",
"               baab   ",
"               baab   ",
"               bbbb   ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;
*/
         case IMGID_EXPCAL:             {
//                                            #include "xpm/icnTreeExpCal.xpm"

static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #FF0000",
"                      ",
"                      ",
"                      ",
"                c     ",
"                c     ",
"               cbc    ",
"               cbc    ",
"              cbbbc   ",
"              cbabc   ",
"             cbbabbc  ",
"             cbbabbc  ",
"            cbbbbbbbc ",
"            cbbbabbbc ",
"           cbbbbbbbbbc",
"           ccccccccccc",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXPCAL_CHK:         {
//                                            #include "xpm/icnTreeExpCalChk.xpm"

static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #FF0000",
"                      ",
"          a           ",
"         a            ",
"        a       c     ",
"       aa       c     ",
"      aa       cbc    ",
"a     aa       cbc    ",
" aa  aa       cbbbc   ",
"  aaaaa       cbabc   ",
"   aaa       cbbabbc  ",
"   aaa       cbbabbc  ",
"    a       cbbbbbbbc ",
"    a       cbbbabbbc ",
"           cbbbbbbbbbc",
"           ccccccccccc",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXPCAL_CHK_SOME:    {
//                                            #include "xpm/icnTreeExpCalChk0.xpm"

static const char *xpm_data[] = {
"22 16 5 1",
"  c None",
"a c Grey",
"b c #FFFF00",
"c c #FF0000",
"d c Black",
"                      ",
"          a           ",
"         a            ",
"        a       c     ",
"       aa       c     ",
"      aa       cbc    ",
"a     aa       cbc    ",
" aa  aa       cbbbc   ",
"  aaaaa       cbdbc   ",
"   aaa       cbbdbbc  ",
"   aaa       cbbdbbc  ",
"    a       cbbbbbbbc ",
"    a       cbbbdbbbc ",
"           cbbbbbbbbbc",
"           ccccccccccc",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_NOW_RUNNING:        {
//                                            #include "xpm/icnTreeNowRunning.xpm"

static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c #008000",
"b c #0000FF",
"d c #00FF00",
"                      ",
"                      ",
"                      ",
"               b      ",
"               bb     ",
"               bbb    ",
"     bbbbbbbbbbbabb   ",
"     baaaaaaaaaaaabb  ",
"     baddddddddddaabb ",
"     baaaaaaaaaaaabb  ",
"     bbbbbbbbbbbabb   ",
"               bbb    ",
"               bb     ",
"               b      ",
"                      ",
"                      "
};

                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_FAILED:             {
//                                            #include "xpm/icnTreeFailed.xpm"

static const char *xpm_data[] = {
"22 16 2 1",
"  c None",
"a c #FF0000",
"                      ",
"                a     ",
"               aaa    ",
"               aaa    ",
"               aaa    ",
"               aaa    ",
"                a     ",
"                a     ",
"                a     ",
"                      ",
"                      ",
"                a     ",
"               aaa    ",
"                a     ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_FAILED_CHK:         {
//                                            #include "xpm/icnTreeFailedChk.xpm"

static const char *xpm_data[] = {
"22 16 3 1",
"  c None",
"a c Black",
"b c #FF0000",
"                      ",
"          a     b     ",
"         a     bbb    ",
"        a      bbb    ",
"       aa      bbb    ",
"      aa       bbb    ",
"a     aa        b     ",
" aa  aa         b     ",
"  aaaaa         b     ",
"   aaa                ",
"   aaa                ",
"    a           b     ",
"    a          bbb    ",
"                b     ",
"                      ",
"                      "
};

                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_FAILED_CHK_SOME:    {
//                                            #include "xpm/icnTreeFailedChk0.xpm"

static const char *xpm_data[] = {
"22 16 3 1",
"  c None",
"a c Grey",
"b c #FF0000",
"                      ",
"          a     b     ",
"         a     bbb    ",
"        a      bbb    ",
"       aa      bbb    ",
"      aa       bbb    ",
"a     aa        b     ",
" aa  aa         b     ",
"  aaaaa         b     ",
"   aaa                ",
"   aaa                ",
"    a           b     ",
"    a          bbb    ",
"                b     ",
"                      ",
"                      "
};

                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_FAIL:           {
//                                            #include "xpm/icnTreeExpFailed.xpm"

static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #FF0000",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"          cc     c    ",
"         cccc    c    ",
"         cccc   cbc   ",
"         cccc   cbc   ",
"          cc   cbabc  ",
"          cc   cbabc  ",
"          cc  cbbabbc ",
"              cbbbbbc ",
"          cc cbbbabbbc",
"          cc ccccccccc"
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_FAIL_CHK:       {
//                                            #include "xpm/icnTreeExpFailedChk.xpm"

static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #FF0000",
"                      ",
"          a           ",
"         a            ",
"        a             ",
"       aa             ",
"      aa              ",
"a     aa  cc     c    ",
" aa  aa  cccc    c    ",
"  aaaaa  cccc   cbc   ",
"   aaa   cccc   cbc   ",
"   aaa    cc   cbabc  ",
"    a     cc   cbabc  ",
"    a     cc  cbbabbc ",
"              cbbbbbc ",
"          cc cbbbabbbc",
"          cc ccccccccc"
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_FAIL_CHK_SOME:  {
//                                            #include "xpm/icnTreeExpFailedChk0.xpm"

static const char *xpm_data[] = {
"22 16 5 1",
"  c None",
"a c Grey",
"b c #FFFF00",
"c c #FF0000",
"d c Black",
"                      ",
"          a           ",
"         a            ",
"        a             ",
"       aa             ",
"      aa              ",
"a     aa  cc     c    ",
" aa  aa  cccc    c    ",
"  aaaaa  cccc   cbc   ",
"   aaa   cccc   cbc   ",
"   aaa    cc   cbdbc  ",
"    a     cc   cbdbc  ",
"    a     cc  cbbdbbc ",
"              cbbbbbc ",
"          cc cbbbdbbbc",
"          cc ccccccccc"
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_ABORT:              {
//                                            #include "xpm/icnTreeAborted.xpm"

static const char *xpm_data[] = {
"22 16 2 1",
"  c None",
"a c #CC3232",
"                      ",
"                      ",
"                      ",
"                      ",
"           aa     aa  ",
"            aa   aa   ",
"             aa aa    ",
"              aaa     ",
"              aaa     ",
"             aa aa    ",
"            aa   aa   ",
"           aa     aa  ",
"                      ",
"                      ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_ABORT_CHK:          {
//                                            #include "xpm/icnTreeAbortedChk.xpm"

static const char *xpm_data[] = {
"22 16 3 1",
"  c None",
"a c Black",
"b c #CC3232",
"                      ",
"          a           ",
"         a            ",
"        a             ",
"       aa  bb     bb  ",
"      aa    bb   bb   ",
"a     aa     bb bb    ",
" aa  aa       bbb     ",
"  aaaaa       bbb     ",
"   aaa       bb bb    ",
"   aaa      bb   bb   ",
"    a      bb     bb  ",
"    a                 ",
"                      ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_ABORT_CHK_SOME:     {
//                                            #include "xpm/icnTreeAbortedChk0.xpm"

static const char *xpm_data[] = {
"22 16 3 1",
"  c None",
"a c Grey",
"b c #CC3232",
"                      ",
"          a           ",
"         a            ",
"        a             ",
"       aa  bb     bb  ",
"      aa    bb   bb   ",
"a     aa     bb bb    ",
" aa  aa       bbb     ",
"  aaaaa       bbb     ",
"   aaa       bb bb    ",
"   aaa      bb   bb   ",
"    a      bb     bb  ",
"    a                 ",
"                      ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_ABORT:          {
//                                            #include "xpm/icnTreeExpAborted.xpm"

static const char *xpm_data[] = {
"22 16 5 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #FF0000",
"e c #A52A2A",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      ",
"                 c    ",
"        ee   ee  c    ",
"         ee ee  cbc   ",
"          eee   cbc   ",
"          eee  cbabc  ",
"         ee ee cbabc  ",
"        ee   ecbbabbc ",
"              cbbbbbc ",
"             cbbbabbbc",
"             ccccccccc"
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_ABORT_CHK:      {
//                                            #include "xpm/icnTreeExpAbortedChk.xpm"

static const char *xpm_data[] = {
"22 16 5 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #FF0000",
"e c #A52A2A",
"                      ",
"          a           ",
"         a            ",
"        a             ",
"       aa             ",
"      aa              ",
"a     aa         c    ",
" aa  aa ee   ee  c    ",
"  aaaaa  ee ee  cbc   ",
"   aaa    eee   cbc   ",
"   aaa    eee  cbabc  ",
"    a    ee ee cbabc  ",
"    a   ee   ecbbabbc ",
"              cbbbbbc ",
"             cbbbabbbc",
"             ccccccccc"
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_ABORT_CHK_SOME: {
//                                            #include "xpm/icnTreeExpAbortedChk0.xpm"

static const char *xpm_data[] = {
"22 16 6 1",
"  c None",
"a c Grey",
"b c #FFFF00",
"c c #FF0000",
"e c #A52A2A",
"d c Black",
"                      ",
"          a           ",
"         a            ",
"        a             ",
"       aa             ",
"      aa              ",
"a     aa         c    ",
" aa  aa ee   ee  c    ",
"  aaaaa  ee ee  cbc   ",
"   aaa    eee   cbc   ",
"   aaa    eee  cbdbc  ",
"    a    ee ee cbdbc  ",
"    a   ee   ecbbdbbc ",
"              cbbbbbc ",
"             cbbbdbbbc",
"             ccccccccc"
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         default:                       ;
static const char *xpm_data[] = {
"22 16 2 1",
"  c None",
"a c Black",
" a  aaa aaa aaa aa aaa",
"a a a   a   a   a a a ",
"a a a   a   a   a a a ",
"a a aaa aaa aa  aa  a ",
"aaa   a   a a   a a a ",
"a a   a   a a   a a a ",
"a a aaa aaa aaa a a a ",
"                      ",
"                      ",
"a a  a a a  a a a  aa ",
"a a  a a a  a a a a  a",
"a aa a a a  a aaa a   ",
"a a aa a a  a a a a aa",
"a a  a a a  a a a a  a",
"a a  a  a   a a a  aa ",
"                      "
};
img_dat = xpm_data;
///                                        wxASSERT(FALSE);
    }    // switch(...

    if(img_dat)
    {
        wxBitmap bitmap(img_dat);
        return bitmap;
    }

    return wxNullBitmap;
}



wxBitmap GetImg16x16( unsigned int index )
{
    const char** img_dat = NULL;
    switch(index)
    {

        case IMG16_FAILED:          {
//                                        #include "xpm/icn16Failed.xpm"

static const char *xpm_data[] = {
"16 16 2 1",
"  c None",
"a c #FF0000",
"                ",
"       aa       ",
"      aaaa      ",
"      aaaa      ",
"      aaaa      ",
"       aa       ",
"       aa       ",
"       aa       ",
"       aa       ",
"                ",
"                ",
"       aa       ",
"      aaaa      ",
"       aa       ",
"                ",
"                "
};
                                        img_dat = xpm_data;
                                    }
                                    break;

        case IMG16_ABORTED:         {
//                                        #include "xpm/icn16Aborted.xpm"

static const char *xpm_data[] = {
"16 16 2 1",
"  c None",
"a c #CC3232",
"                ",
"                ",
"                ",
"   aaa     aaa  ",
"    aaa   aaa   ",
"     aaa aaa    ",
"      aaaaa     ",
"       aaa      ",
"      aaaaa     ",
"     aaa aaa    ",
"    aaa   aaa   ",
"   aaa     aaa  ",
"                ",
"                ",
"                ",
"                "
};
                                        img_dat = xpm_data;
                                    }
                                    break;

        case IMG16_CHECK:           {
//                                        #include "xpm/icn16Aborted.xpm"
static const char *xpm_data[] = {
"16 16 2 1",
"  c None",
"a c Black",
"                ",
"          a     ",
"         a      ",
"        a       ",
"       aa       ",
"      aa        ",
"a     aa        ",
" aa  aa         ",
"  aaaaa         ",
"   aaa          ",
"   aaa          ",
"    a           ",
"    a           ",
"                ",
"                ",
"                "
};
                                        img_dat = xpm_data;
                                    }
                                    break;

        case IMG16_MIXCHK:         {
//                                        #include "xpm/icn16Aborted.xpm"
static const char *xpm_data[] = {
"16 16 2 1",
"  c None",
"a c Grey",
"                ",
"          a     ",
"         a      ",
"        a       ",
"       aa       ",
"      aa        ",
"a     aa        ",
" aa  aa         ",
"  aaaaa         ",
"   aaa          ",
"   aaa          ",
"    a           ",
"    a           ",
"                ",
"                ",
"                "
};
                                        img_dat = xpm_data;
                                    }
                                    break;

        case IMG16_NONE:
        default:                    {
//                                        #include "xpm/icn16None.xpm"

static const char *xpm_data[] = {
"16 16 1 1",
"  c None",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                "
};
                                        img_dat = xpm_data;
                                    }
                                    break;

    }    // switch(...

    if(img_dat)
    {
        wxBitmap bitmap(img_dat);
        return bitmap;
    }

    return wxNullBitmap;
}


wxBitmap GetTreeImageWBox( unsigned int index )
{
    const char** img_dat = NULL;
    switch(index)
    {
         case IMGID_NONE:               {
//                                            #include "xpm/icnTreeNone.xpm"
                                             static const char *xpm_data[] = {
                                             /* columns rows colors chars-per-pixel */
                                             "26 16 2 1",
                                             "  c None",
                                             "a c Black",
                                             /* pixels */
                                             "                          ",
                                             "aaaaaaaaaaaaaa            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "aaaaaaaaaaaaaa            "
                                             };

                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_VACANT3:
         case IMGID_NRUN_BKPT:
         case IMGID_CHK:                {
//                                            #include "xpm/icnTreeChk.xpm"
                                             static const char *xpm_data[] = {
                                             /* columns rows colors chars-per-pixel */
                                             "26 16 2 1",
                                             "  c None",
                                             "a c Black",
                                             /* pixels */
                                             "                          ",
                                             "aaaaaaaaaaaaaa            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a          a a            ",
                                             "a         a  a            ",
                                             "a        a   a            ",
                                             "a       aa   a            ",
                                             "a      aa    a            ",
                                             "a a    aa    a            ",
                                             "a  aa aa     a            ",
                                             "a   aaaa     a            ",
                                             "a    aa      a            ",
                                             "a     a      a            ",
                                             "a            a            ",
                                             "aaaaaaaaaaaaaa            "
                                             };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_VACANT1:
         case IMGID_VACANT2:
         case IMGID_CHK_SOME:           {
//                                            #include "xpm/icnTreeChk0.xpm"

                                             static const char *xpm_data[] = {
                                             /* columns rows colors chars-per-pixel */
                                             "26 16 3 1",
                                             "  c None",
                                             "a c Black",
                                             "b c Grey",
                                             /* pixels */
                                             "                          ",
                                             "aaaaaaaaaaaaaa            ",
                                             "a            a            ",
                                             "a            a            ",
                                             "a          b a            ",
                                             "a         b  a            ",
                                             "a        b   a            ",
                                             "a       bb   a            ",
                                             "a      bb    a            ",
                                             "a b    bb    a            ",
                                             "a  bb bb     a            ",
                                             "a   bbbb     a            ",
                                             "a    bb      a            ",
                                             "a     b      a            ",
                                             "a            a            ",
                                             "aaaaaaaaaaaaaa            "
                                             };
                                            img_dat = xpm_data;
                                        }
                                        break;
/*
         case IMGID_NOT_RUN:            {
//                                            #include "xpm/icnTreeNotRun.xpm"

                                            static const char *xpm_data[] = {
                                            "26 16 3 1",
                                            "  c None",
                                            "a c #FFFFFF",
                                            "b c #0000FF",
                                            "                          ",
                                            "                          ",
                                            "                 bbbbbb   ",
                                            "                bbaaaabb  ",
                                            "                baaaaaab  ",
                                            "                baabbaab  ",
                                            "                bbbbbaab  ",
                                            "                   baabb  ",
                                            "                  baabb   ",
                                            "                  baab    ",
                                            "                  bbbb    ",
                                            "                  baab    ",
                                            "                  baab    ",
                                            "                  bbbb    ",
                                            "                          ",
                                            "                          "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;
*/
         case IMGID_EXPCAL:             {
//                                            #include "xpm/icnTreeExpCal.xpm"
                                             static const char *xpm_data[] = {
                                             /* columns rows colors chars-per-pixel */
                                             "26 16 4 1",
                                             "  c None",
                                             "a c Black",
                                             "b c #FFFF00",
                                             "c c #FF0000",
                                             /* pixels */
                                             "                          ",
                                             "aaaaaaaaaaaaaa            ",
                                             "a            a            ",
                                             "a            a      c     ",
                                             "a            a      c     ",
                                             "a            a     cbc    ",
                                             "a            a     cbc    ",
                                             "a            a    cbbbc   ",
                                             "a            a    cbabc   ",
                                             "a            a   cbbabbc  ",
                                             "a            a   cbbabbc  ",
                                             "a            a  cbbbbbbbc ",
                                             "a            a  cbbbabbbc ",
                                             "a            a cbbbbbbbbbc",
                                             "a            a ccccccccccc",
                                             "aaaaaaaaaaaaaa            "
                                             };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXPCAL_CHK:         {
//                                            #include "xpm/icnTreeExpCalChk.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 4 1",
                                            "  c None",
                                            "a c Black",
                                            "b c #FFFF00",
                                            "c c #FF0000",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa            ",
                                            "a            a            ",
                                            "a            a      c     ",
                                            "a          a a      c     ",
                                            "a         a  a     cbc    ",
                                            "a        a   a     cbc    ",
                                            "a       aa   a    cbbbc   ",
                                            "a      aa    a    cbabc   ",
                                            "a a    aa    a   cbbabbc  ",
                                            "a  aa aa     a   cbbabbc  ",
                                            "a   aaaa     a  cbbbbbbbc ",
                                            "a    aa      a  cbbbabbbc ",
                                            "a     a      a cbbbbbbbbbc",
                                            "a            a ccccccccccc",
                                            "aaaaaaaaaaaaaa            "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXPCAL_CHK_SOME:    {
//                                            #include "xpm/icnTreeExpCalChk0.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 5 1",
                                            "  c None",
                                            "a c Black",
                                            "b c Grey",
                                            "c c #FFFF00",
                                            "d c #FF0000",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa            ",
                                            "a            a            ",
                                            "a            a      d     ",
                                            "a          b a      d     ",
                                            "a         b  a     dcd    ",
                                            "a        b   a     dcd    ",
                                            "a       bb   a    dcccd   ",
                                            "a      bb    a    dcacd   ",
                                            "a b    bb    a   dccaccd  ",
                                            "a  bb bb     a   dccaccd  ",
                                            "a   bbbb     a  dcccccccd ",
                                            "a    bb      a  dcccacccd ",
                                            "a     b      a dcccccccccd",
                                            "a            a ddddddddddd",
                                            "aaaaaaaaaaaaaa            "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_NOW_RUNNING:        {
//                                            #include "xpm/icnTreeNowRunning.xpm"
                                            static const char *xpm_data[] = {
                                            "26 16 4 1",
                                            "  c None",
                                            "a c #008000",
                                            "b c #0000FF",
                                            "d c #00FF00",
                                            "                          ",
                                            "                          ",
                                            "                          ",
                                            "                 b        ",
                                            "                 bb       ",
                                            "                 bbb      ",
                                            "       bbbbbbbbbbbabb     ",
                                            "       baaaaaaaaaaaabb    ",
                                            "       baddddddddddaabb   ",
                                            "       baaaaaaaaaaaabb    ",
                                            "       bbbbbbbbbbbabb     ",
                                            "                 bbb      ",
                                            "                 bb       ",
                                            "                 b        ",
                                            "                          ",
                                            "                          "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_FAILED:             {
//                                            #include "xpm/icnTreeFailed.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 3 1",
                                            "  c None",
                                            "a c Black",
                                            "b c #FF0000",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa      b     ",
                                            "a            a     bbb    ",
                                            "a            a     bbb    ",
                                            "a            a     bbb    ",
                                            "a            a     bbb    ",
                                            "a            a      b     ",
                                            "a            a      b     ",
                                            "a            a      b     ",
                                            "a            a            ",
                                            "a            a            ",
                                            "a            a      b     ",
                                            "a            a     bbb    ",
                                            "a            a      b     ",
                                            "a            a            ",
                                            "aaaaaaaaaaaaaa            "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_FAILED_CHK:         {
//                                            #include "xpm/icnTreeFailedChk.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 3 1",
                                            "  c None",
                                            "a c Black",
                                            "b c #FF0000",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa      b     ",
                                            "a            a     bbb    ",
                                            "a            a     bbb    ",
                                            "a          a a     bbb    ",
                                            "a         a  a     bbb    ",
                                            "a        a   a      b     ",
                                            "a       aa   a      b     ",
                                            "a      aa    a      b     ",
                                            "a a    aa    a            ",
                                            "a  aa aa     a            ",
                                            "a   aaaa     a      b     ",
                                            "a    aa      a     bbb    ",
                                            "a     a      a      b     ",
                                            "a            a            ",
                                            "aaaaaaaaaaaaaa            "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_FAILED_CHK_SOME:    {
//                                            #include "xpm/icnTreeFailedChk0.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 4 1",
                                            "  c None",
                                            "a c Black",
                                            "b c Grey",
                                            "c c #FF0000",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa      c     ",
                                            "a            a     ccc    ",
                                            "a            a     ccc    ",
                                            "a          b a     ccc    ",
                                            "a         b  a     ccc    ",
                                            "a        b   a      c     ",
                                            "a       bb   a      c     ",
                                            "a      bb    a      c     ",
                                            "a b    bb    a            ",
                                            "a  bb bb     a            ",
                                            "a   bbbb     a      c     ",
                                            "a    bb      a     ccc    ",
                                            "a     b      a      c     ",
                                            "a            a            ",
                                            "aaaaaaaaaaaaaa            "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_FAIL:           {
//                                            #include "xpm/icnTreeExpFailed.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 4 1",
                                            "  c None",
                                            "a c Black",
                                            "b c #FFFF00",
                                            "c c #FF0000",
                                            /* pixels */
                                            "                 cc       ",
                                            "aaaaaaaaaaaaaa  cccc      ",
                                            "a            a  cccc      ",
                                            "a            a  cccc      ",
                                            "a            a   cc       ",
                                            "a            a   cc       ",
                                            "a            a   cc  c    ",
                                            "a            a       c    ",
                                            "a            a   cc cbc   ",
                                            "a            a   cc cbc   ",
                                            "a            a     cbabc  ",
                                            "a            a     cbabc  ",
                                            "a            a    cbbabbc ",
                                            "a            a    cbbbbbc ",
                                            "a            a   cbbbabbbc",
                                            "aaaaaaaaaaaaaa   ccccccccc"
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_FAIL_CHK:       {
//                                            #include "xpm/icnTreeExpFailedChk.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 4 1",
                                            "  c None",
                                            "a c Black",
                                            "b c #FFFF00",
                                            "c c #FF0000",
                                            /* pixels */
                                            "                 cc       ",
                                            "aaaaaaaaaaaaaa  cccc      ",
                                            "a            a  cccc      ",
                                            "a            a  cccc      ",
                                            "a          a a   cc       ",
                                            "a         a  a   cc       ",
                                            "a        a   a   cc  c    ",
                                            "a       aa   a       c    ",
                                            "a      aa    a   cc cbc   ",
                                            "a a    aa    a   cc cbc   ",
                                            "a  aa aa     a     cbabc  ",
                                            "a   aaaa     a     cbabc  ",
                                            "a    aa      a    cbbabbc ",
                                            "a     a      a    cbbbbbc ",
                                            "a            a   cbbbabbbc",
                                            "aaaaaaaaaaaaaa   ccccccccc"
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_FAIL_CHK_SOME:  {
//                                            #include "xpm/icnTreeExpFailedChk0.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 5 1",
                                            "  c None",
                                            "a c Black",
                                            "b c Grey",
                                            "c c #FFFF00",
                                            "d c #FF0000",
                                            /* pixels */
                                            "                 dd       ",
                                            "aaaaaaaaaaaaaa  dddd      ",
                                            "a            a  dddd      ",
                                            "a            a  dddd      ",
                                            "a          b a   dd       ",
                                            "a         b  a   dd       ",
                                            "a        b   a   dd  d    ",
                                            "a       bb   a       d    ",
                                            "a      bb    a   dd dcd   ",
                                            "a b    bb    a   dd dcd   ",
                                            "a  bb bb     a     dcacd  ",
                                            "a   bbbb     a     dcacd  ",
                                            "a    bb      a    dccaccd ",
                                            "a     b      a    dcccccd ",
                                            "a            a   dcccacccd",
                                            "aaaaaaaaaaaaaa   ddddddddd"
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_ABORT:              {
//                                            #include "xpm/icnTreeAborted.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 3 1",
                                            "  c None",
                                            "a c Black",
                                            "c c #A52A2A",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa            ",
                                            "a            a            ",
                                            "a            a            ",
                                            "a            a            ",
                                            "a            a  cc     cc ",
                                            "a            a   cc   cc  ",
                                            "a            a    cc cc   ",
                                            "a            a     ccc    ",
                                            "a            a     ccc    ",
                                            "a            a    cc cc   ",
                                            "a            a   cc   cc  ",
                                            "a            a  cc     cc ",
                                            "a            a            ",
                                            "a            a            ",
                                            "aaaaaaaaaaaaaa            "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_ABORT_CHK:          {
//                                            #include "xpm/icnTreeAbortedChk.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 3 1",
                                            "  c None",
                                            "a c Black",
                                            "c c #A52A2A",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa            ",
                                            "a            a            ",
                                            "a            a            ",
                                            "a          a a            ",
                                            "a         a  a  cc     cc ",
                                            "a        a   a   cc   cc  ",
                                            "a       aa   a    cc cc   ",
                                            "a      aa    a     ccc    ",
                                            "a a    aa    a     ccc    ",
                                            "a  aa aa     a    cc cc   ",
                                            "a   aaaa     a   cc   cc  ",
                                            "a    aa      a  cc     cc ",
                                            "a     a      a            ",
                                            "a            a            ",
                                            "aaaaaaaaaaaaaa            "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_ABORT_CHK_SOME:     {
//                                            #include "xpm/icnTreeAbortedChk0.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 4 1",
                                            "  c None",
                                            "a c Black",
                                            "b c Grey",
                                            "d c #A52A2A",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa            ",
                                            "a            a            ",
                                            "a            a            ",
                                            "a          b a            ",
                                            "a         b  a  dd     dd ",
                                            "a        b   a   dd   dd  ",
                                            "a       bb   a    dd dd   ",
                                            "a      bb    a     ddd    ",
                                            "a b    bb    a     ddd    ",
                                            "a  bb bb     a    dd dd   ",
                                            "a   bbbb     a   dd   dd  ",
                                            "a    bb      a  dd     dd ",
                                            "a     b      a            ",
                                            "a            a            ",
                                            "aaaaaaaaaaaaaa            "
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_ABORT:          {
//                                            #include "xpm/icnTreeExpAborted.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 5 1",
                                            "  c None",
                                            "a c Black",
                                            "b c #FFFF00",
                                            "c c #FF0000",
                                            "e c #A52A2A",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa            ",
                                            "a            a ee   ee    ",
                                            "a            a  ee ee     ",
                                            "a            a   eee      ",
                                            "a            a   eee      ",
                                            "a            a  ee eec    ",
                                            "a            a ee   ec    ",
                                            "a            a      cbc   ",
                                            "a            a      cbc   ",
                                            "a            a     cbabc  ",
                                            "a            a     cbabc  ",
                                            "a            a    cbbabbc ",
                                            "a            a    cbbbbbc ",
                                            "a            a   cbbbabbbc",
                                            "aaaaaaaaaaaaaa   ccccccccc"
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_ABORT_CHK:      {
//                                            #include "xpm/icnTreeExpAbortedChk.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 5 1",
                                            "  c None",
                                            "a c Black",
                                            "b c #FFFF00",
                                            "c c #FF0000",
                                            "e c #A52A2A",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa            ",
                                            "a            a ee   ee    ",
                                            "a            a  ee ee     ",
                                            "a          a a   eee      ",
                                            "a         a  a   eee      ",
                                            "a        a   a  ee eec    ",
                                            "a       aa   a ee   ec    ",
                                            "a      aa    a      cbc   ",
                                            "a a    aa    a      cbc   ",
                                            "a  aa aa     a     cbabc  ",
                                            "a   aaaa     a     cbabc  ",
                                            "a    aa      a    cbbabbc ",
                                            "a     a      a    cbbbbbc ",
                                            "a            a   cbbbabbbc",
                                            "aaaaaaaaaaaaaa   ccccccccc"
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_ABORT_CHK_SOME: {
//                                            #include "xpm/icnTreeExpAbortedChk0.xpm"
                                            static const char *xpm_data[] = {
                                            /* columns rows colors chars-per-pixel */
                                            "26 16 6 1",
                                            "  c None",
                                            "a c Black",
                                            "b c Grey",
                                            "c c #FFFF00",
                                            "d c #FF0000",
                                            "f c #A52A2A",
                                            /* pixels */
                                            "                          ",
                                            "aaaaaaaaaaaaaa            ",
                                            "a            a ff   ff    ",
                                            "a            a  ff ff     ",
                                            "a          b a   fff      ",
                                            "a         b  a   fff      ",
                                            "a        b   a  ff ffd    ",
                                            "a       bb   a ff   fd    ",
                                            "a      bb    a      dcd   ",
                                            "a b    bb    a      dcd   ",
                                            "a  bb bb     a     dcacd  ",
                                            "a   bbbb     a     dcacd  ",
                                            "a    bb      a    dccaccd ",
                                            "a     b      a    dcccccd ",
                                            "a            a   dcccacccd",
                                            "aaaaaaaaaaaaaa   ddddddddd"
                                            };
                                            img_dat = xpm_data;
                                        }
                                        break;

        default:                       ;
/*
                                        static const char *xpm_data[] = {
                                        "26 16 1 1",
                                        "  c None",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          ",
                                        "                          "
                                        };
                                        img_dat = xpm_data;
///                                        wxASSERT(FALSE);
*/
    }    // switch(...

    if(img_dat)
    {
        wxBitmap bitmap(img_dat);
        return bitmap;
    }

    return wxNullBitmap;
}



// Returns the same as GetTreeImage() except that all XXX_CHK items return an image 
// with the break point icon instead of check mark.
// Used in session tree control which doesn't use any check mark.
wxBitmap GetSessionTreeImage( unsigned int index )
{
    const char** img_dat = NULL;
    switch(index)
    {
        case IMGID_CHK_SOME:            {

static const char *xpm_data[] = {
"22 16 3 1",
"  c None",
"a c #FFFFFF",
"b c #0000FF",
"                      ",
"                      ",
"  bbbbbb              ",
" bbaaaabb             ",
" baaaaaab             ",
" baabbaab             ",
" bbbbbaab             ",
"    baabb             ",
"   baabb              ",
"   baab               ",
"   bbbb               ",
"   baab               ",
"   baab               ",
"   bbbb               ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

        case IMGID_EXPCAL_CHK_SOME:    {

static const char *xpm_data[] = {
"22 16 6 1",
"  c None",
"a c Black",
"b c #FFFFFF",
"c c #FFFF00",
"d c #FF0000",
"e c #0000FF",
"                      ",
"                      ",
"  eeeeee              ",
" eebbbbee       d     ",
" ebbbbbbe       d     ",
" ebbeebbe      dcd    ",
" eeeeebbe      dcd    ",
"    ebbee     dcccd   ",
"   ebbee      dcacd   ",
"   ebbe      dccaccd  ",
"   eeee      dccaccd  ",
"   ebbe     dcccccccd ",
"   ebbe     dcccacccd ",
"   eeee    dcccccccccd",
"           ddddddddddd",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

        case IMGID_FAILED_CHK_SOME:    {

static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c #FFFFFF",
"b c #FF0000",
"c c #0000FF",
"                      ",
"                b     ",
"  cccccc       bbb    ",
" ccaaaacc      bbb    ",
" caaaaaac      bbb    ",
" caaccaac      bbb    ",
" cccccaac       b     ",
"    caacc       b     ",
"   caacc        b     ",
"   caac               ",
"   cccc               ",
"   caac         b     ",
"   caac        bbb    ",
"   cccc         b     ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

        case IMGID_EXP_FAIL_CHK_SOME:  {

static const char *xpm_data[] = {
"22 16 6 1",
"  c None",
"a c Black",
"b c #FFFFFF",
"c c #FFFF00",
"d c #FF0000",
"e c #0000FF",
"                      ",
"                      ",
" eeeeee               ",
"eebbbbee  dd     d    ",
"ebbbbbbe dddd    d    ",
"ebbeebbe dddd   dcd   ",
"eeeeebbe dddd   dcd   ",
"   ebbee  dd   dcacd  ",
"  ebbee   dd   dcacd  ",
"  ebbe    dd  dccaccd ",
"  eeee        dcccccd ",
"  ebbe    dd dcccacccd",
"  ebbe    dd ddddddddd",
"  eeee                ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;
        case IMGID_ABORT_CHK_SOME:     {

static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c #FFFFFF",
"b c #CC3232",
"c c #0000FF",
"                      ",
"                      ",
"  cccccc              ",
" ccaaaacc             ",
" caaaaaac   bb     bb ",
" caaccaac    bb   bb  ",
" cccccaac     bb bb   ",
"    caacc      bbb    ",
"   caacc       bbb    ",
"   caac       bb bb   ",
"   cccc      bb   bb  ",
"   caac     bb     bb ",
"   caac               ",
"   cccc               ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

        case IMGID_EXP_ABORT_CHK_SOME:  {

static const char *xpm_data[] = {
"22 16 7 1",
"  c None",
"a c Black",
"b c #FFFFFF",
"c c #FFFF00",
"d c #CC3232",
"e c #FF0000",
"f c #0000FF",
"                      ",
"                      ",
" ffffff               ",
"ffbbbbff              ",
"fbbbbbbf              ",
"fbbffbbf              ",
"fffffbbf         e    ",
"   fbbffdd   dd  e    ",
"  fbbff  dd dd  ece   ",
"  fbbf    ddd   ece   ",
"  ffff    ddd  ecace  ",
"  fbbf   dd dd ecace  ",
"  fbbf  dd   deccacce ",
"  ffff        eccccce ",
"             ecccaccce",
"             eeeeeeeee"
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_CHK:                {
//                                            #include "xpm/icnTreeChk.xpm"

static const char *xpm_data[] = {
"22 16 2 1",
"  c None",
"b c #A52A2A",
"                      ",
"                      ",
"                      ",
"                      ",
"bbb  b                ",
"b  b b                ",
"b  b b  b             ",
"bbb  b b              ",
"b  b bb               ",
"b  b b b              ",
"bbb  b  b             ",
"                      ",
"                      ",
"                      ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXPCAL_CHK:         {
//                                            #include "xpm/icnTreeExpCalChk.xpm"

static const char *xpm_data[] = {
"22 16 5 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #FF0000",
"e c #A52A2A",
"                      ",
"                      ",
"                      ",
"                c     ",
"eee  e          c     ",
"e  e e         cbc    ",
"e  e e  e      cbc    ",
"eee  e e      cbbbc   ",
"e  e ee       cbabc   ",
"e  e e e     cbbabbc  ",
"eee  e  e    cbbabbc  ",
"            cbbbbbbbc ",
"            cbbbabbbc ",
"           cbbbbbbbbbc",
"           ccccccccccc",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_FAILED_CHK:         {
//                                            #include "xpm/icnTreeFailedChk.xpm"

static const char *xpm_data[] = {
"22 16 3 1",
"  c None",
"a c #FF0000",
"c c #A52A2A",
/* pixels */
"                      ",
"                a     ",
"               aaa    ",
"               aaa    ",
"ccc  c         aaa    ",
"c  c c         aaa    ",
"c  c c  c       a     ",
"ccc  c c        a     ",
"c  c cc         a     ",
"c  c c c              ",
"ccc  c  c             ",
"                a     ",
"               aaa    ",
"                a     ",
"                      ",
"                      "
};

                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_FAIL_CHK:       {
//                                            #include "xpm/icnTreeExpFailedChk.xpm"

static const char *xpm_data[] = {
"22 16 5 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #FF0000",
"e c #A52A2A",
"                      ",
"                      ",
"                      ",
"          cc     c    ",
"         cccc    c    ",
"eee  e   cccc   cbc   ",
"e  e e   cccc   cbc   ",
"e  e e  e cc   cbabc  ",
"eee  e e  cc   cbabc  ",
"e  e ee   cc  cbbabbc ",
"e  e e e      cbbbbbc ",
"eee  e  e cc cbbbabbbc",
"          cc ccccccccc",
"                      ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_ABORT_CHK:          {
//                                            #include "xpm/icnTreeAbortedChk.xpm"

static const char *xpm_data[] = {
"22 16 3 1",
"  c None",
"a c #CC3232",
"c c #A52A2A",
"                      ",
"                      ",
"                      ",
"                      ",
"ccc  c      aa     aa ",
"c  c c       aa   aa  ",
"c  c c  c     aa aa   ",
"ccc  c c       aaa    ",
"c  c cc        aaa    ",
"c  c c c      aa aa   ",
"ccc  c  c    aa   aa  ",
"            aa     aa ",
"                      ",
"                      ",
"                      ",
"                      "
};
                                            img_dat = xpm_data;
                                        }
                                        break;

         case IMGID_EXP_ABORT_CHK:      {
//                                            #include "xpm/icnTreeExpAbortedChk.xpm"

static const char *xpm_data[] = {
"22 16 6 1",
"  c None",
"a c Black",
"b c #FFFF00",
"c c #CC3232",
"d c #FF0000",
"f c #A52A2A",
"                      ",
"                      ",
"                      ",
"fff  f                ",
"f  f f                ",
"f  f f  f             ",
"fff  f f         d    ",
"f  f ff cc   cc  d    ",
"f  f f f cc cc  dbd   ",
"fff  f  f ccc   dbd   ",
"          ccc  dbabd  ",
"         cc cc dbabd  ",
"        cc   cdbbabbd ",
"              dbbbbbd ",
"             dbbbabbbd",
"             ddddddddd"
};
                                            img_dat = xpm_data;
                                        }
                                        break;


        case IMGID_NRUN_BKPT:           {
//                                            #include "xpm/icnTreeExpAbortedChk.xpm"
#if 0
static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c #FFFFFF",
"b c #0000FF",
"d c #A52A2A",
"                      ",
"                      ",
"              bbbbbb  ",
"             baaaaabb ",
"ddd  d       baaaaaab ",
"d  d d       baabbaab ",
"d  d d  d    bbbbbaab ",
"ddd  d d        baabb ",
"d  d dd        baabb  ",
"d  d d d       baab   ",
"ddd  d  d      bbbb   ",
"               baab   ",
"               baab   ",
"               bbbb   ",
"                      ",
"                      "
};
#endif

static const char *xpm_data[] = {
"22 16 4 1",
"  c None",
"a c #FFFFFF",
"b c #0000FF",
"d c #A52A2A",
"                      ",
"                      ",
"  bbbbbb              ",
" bbaaaabb             ",
" baaaaaab  ddd  d     ",
" baabbaab  d  d d     ",
" bbbbbaab  d  d d  d  ",
"    baabb  ddd  d d   ",
"   baabb   d  d dd    ",
"   baab    d  d d d   ",
"   bbbb    ddd  d  d  ",
"   baab               ",
"   baab               ",
"   bbbb               ",
"                      ",
"                      "
};

                                            img_dat = xpm_data;
                                       }
                                       break;

        case IMGID_NRUN_BKPT_EXPCAL:   {

static const char *xpm_data[] = {
"22 16 7 1",
"  c None",
"a c Black",
"b c #FFFFFF",
"c c #FFFF00",
"d c #FF0000",
"e c #0000FF",
"g c #A52A2A",
"         ggg  g  g    ",
"         g  g g g     ",
" eeeeee  ggg  gg      ",
"eebbbbee g  g g g     ",
"ebbbbbbe ggg  g  g    ",
"ebbeebbe        d     ",
"eeeeebbe        d     ",
"   ebbee       dcd    ",
"  ebbee        dcd    ",
"  ebbe        dcacd   ",
"  eeee        dcacd   ",
"  ebbe       dccaccd  ",
"  ebbe       dcccccd  ",
"  eeee      dcccacccd ",
"            dcccccccd ",
"           ddddddddddd"
};
                                           img_dat = xpm_data;
                                       }
                                       break;

        case IMGID_NRUN_BKPT_FAILED:  {

static const char *xpm_data[] = {
"22 16 5 1",
"  c None",
"a c #FFFFFF",
"b c #FF0000",
"c c #0000FF",
"e c #A52A2A",
"            eee  e  e ",
"            e  e e e  ",
"  cccccc    eee  ee   ",
" ccaaaacc   e  e e e  ",
" caaaaaac   eee  e  e ",
" caaccaac             ",
" cccccaac      bb     ",
"    caacc     bbbb    ",
"   caacc      bbbb    ",
"   caac       bbbb    ",
"   cccc        bb     ",
"   caac        bb     ",
"   caac        bb     ",
"   cccc               ",
"               bb     ",
"               bb     "
};
                                           img_dat = xpm_data;
                                       }
                                       break;

        case IMGID_NRUN_BKPT_EXP_FAIL: {

static const char *xpm_data[] = {
"22 16 7 1",
"  c None",
"a c Black",
"b c #FFFFFF",
"c c #FFFF00",
"d c #FF0000",
"e c #0000FF",
"g c #A52A2A",
/* pixels */
"           ggg  g  g  ",
"           g  g g g   ",
" eeeeee    ggg  gg    ",
"eebbbbee   g  g g g   ",
"ebbbbbbe   ggg  g  g  ",
"ebbeebbe  dd     d    ",
"eeeeebbe dddd    d    ",
"   ebbee dddd   dcd   ",
"  ebbee  dddd   dcd   ",
"  ebbe    dd   dcacd  ",
"  eeee    dd   dcacd  ",
"  ebbe    dd  dccaccd ",
"  ebbe        dcccccd ",
"  eeee    dd dcccacccd",
"          dd dcccccccd",
"             ddddddddd"
};
                                           img_dat = xpm_data;
                                       }
                                       break;

        case IMGID_NRUN_BKPT_ABORT:    {

static const char *xpm_data[] = {
"22 16 5 1",
"  c None",
"a c #FFFFFF",
"b c #CC3232",
"c c #0000FF",
"e c #A52A2A",
"            eee  e  e ",
"            e  e e e  ",
"  cccccc    eee  ee   ",
" ccaaaacc   e  e e e  ",
" caaaaaac   eee  e  e ",
" caaccaac             ",
" cccccaac             ",
"    caacc   bb     bb ",
"   caacc     bb   bb  ",
"   caac       bb bb   ",
"   cccc        bbb    ",
"   caac        bbb    ",
"   caac       bb bb   ",
"   cccc      bb   bb  ",
"            bb     bb ",
"                      "
};
                                           img_dat = xpm_data;
                                       }
                                       break;

        case IMGID_NRUN_BKPT_EXP_ABORT:{

static const char *xpm_data[] = {
"22 16 8 1",
"  c None",
"a c Black",
"b c #FFFFFF",
"c c #FFFF00",
"d c #CC3232",
"e c #FF0000",
"f c #0000FF",
"h c #A52A2A",
"         hhh  h  h    ",
"         h  h h h     ",
" ffffff  hhh  hh      ",
"ffbbbbff h  h h h     ",
"fbbbbbbf hhh  h  h    ",
"fbbffbbf              ",
"fffffbbf         e    ",
"   fbbffdd   dd  e    ",
"  fbbff  dd dd  ece   ",
"  fbbf    ddd   ece   ",
"  ffff    ddd  ecace  ",
"  fbbf   dd dd ecace  ",
"  fbbf  dd   deccacce ",
"  ffff        eccccce ",
"             ecccaccce",
"             eeeeeeeee"
};
                                           img_dat = xpm_data;
                                       }
                                       break;

         default:                       return GetTreeImage(index);
    }    // switch(...

    if(img_dat)
    {
        wxBitmap bitmap(img_dat);
        return bitmap;
    }

    return wxNullBitmap;
}




wxBitmap GetTBDicon()
{
    /* XPM */
    static const char *xpm_data[] = {
    /* columns rows colors chars-per-pixel */
    "22 16 3 1",
    "  c None",
    "a c Black",
    "c c #A52A2A",
    /* pixels */
    "cccc              cccc",
    "cccc a  a  aa     cccc",
    "cc   aa a a  a      cc",
    "cc   a aa a  a      cc",
    "cc   a  a  aa       cc",
    "cc                  cc",
    "cc a  aa  aa  a  a  cc",
    "cc a a   a  a aa a  cc",
    "cc a a   a  a a aa  cc",
    "cc a  aa  aa  a  a  cc",
    "cc                  cc",
    "cc  a   a aaa aaa   cc",
    "cc   a a  a    a    cc",
    "cc    a   aa   a    cc",
    "cccc  a   a    a  cccc",
    "cccc  a   aaa  a  cccc"
    };
    wxBitmap bitmap( xpm_data );
    return bitmap;
}



wxBitmap GetToolbarImg( unsigned int index )
{
    const char** img_dat = NULL;
    switch(index)
    {
        case SMC::mnuFile_SelectTasks:      {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 7 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #008000",
                                                "c c #009400",
                                                "e c #00B900",
                                                "f c #151515",
                                                "g c #00AA00",
                                                /* pixels */
                                                "      bbbb      ",
                                                "    bbbbbbbb    ",
                                                "   bbccccbbbb   ",
                                                "  bbaaaaaaaabb  ",
                                                " bbcfaaaaaaabbb ",
                                                " bcgeeeaagcbbbb ",
                                                "bbcgeeeaagccbbbb",
                                                "bbcggeeafgccbbbb",
                                                "bbccgggffgccbbbb",
                                                "bbbccggffccbbbbb",
                                                " bbccccffccbbbb ",
                                                " bbbbccaacbbbbb ",
                                                "  bbbbbbbbbbbb  ",
                                                "   bbbbbbbbbb   ",
                                                "    bbbbbbbb    ",
                                                "      bbbb      "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuFile_SelectUtilities:  {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 6 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #8080AA",
                                                "c c #9494AA",
                                                "e c #B9B9AA",
                                                "f c #AAAAAA",
                                                /* pixels */
                                                "      bbbb      ",
                                                "    bbbbbbbb    ",
                                                "   bbccccbbbb   ",
                                                "  bbaaffccaabb  ",
                                                " bbcaaeffcaabbb ",
                                                " bcfaaeeffaabbb ",
                                                "bbcfaaeeffaabbbb",
                                                "bbcfaaefffaabbbb",
                                                "bbccaafffcaabbbb",
                                                "bbbcaaafcaaabbbb",
                                                " bbccaaaaaabbbb ",
                                                " bbbbcaaaabbbbb ",
                                                "  bbbbbbbbbbbb  ",
                                                "   bbbbbbbbbb   ",
                                                "    bbbbbbbb    ",
                                                "      bbbb      "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuEdit_RestoreDefaults:  {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 3 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #008000",
                                                /* pixels */
                                                "  a  aa  aa  a  ",
                                                "  a  aa  aa  a  ",
                                                "  a  aa  aa  a  ",
                                                "  a  aa  aa  a  ",
                                                "  a  aa  aa  a  ",
                                                "  a  aa  aa  a  ",
                                                "bbbbbbbbbbbbbbbb",
                                                " bbbbbbbbbbbbbb ",
                                                "   bbbbbbbbbba  ",
                                                "  aa bbbbbb  aa ",
                                                " aa   abb aa  aa",
                                                "aa   aa   aa   a",
                                                " aa aa   aa    a",
                                                "  a    a aa    a",
                                                " aa   aa  aa  aa",
                                                " a   aa   aa aa "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuRun_Start:             {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 6 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #008080",
                                                "c c #009494",
                                                "e c #00B9B9",
                                                "f c #00AAAA",
                                                /* pixels */
                                                "      bbbb      ",
                                                "    bbbbbbbb    ",
                                                "   bbccccbbbb   ",
                                                "  bbcffaccbbbb  ",
                                                " bbcfeeaaccbbbb ",
                                                " bcfeeeaaacbbbb ",
                                                "bbcfeeeaaaacbbbb",
                                                "bbcffeeaaaaabbbb",
                                                "bbccfffaaaacbbbb",
                                                "bbbccffaaacbbbbb",
                                                " bbccccaaccbbbb ",
                                                " bbbbccaccbbbbb ",
                                                "  bbbbbbbbbbbb  ",
                                                "   bbbbbbbbbb   ",
                                                "    bbbbbbbb    ",
                                                "      bbbb      "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuRun_Stop:              {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 7 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #008080",
                                                "c c #009494",
                                                "e c #00B9B9",
                                                "f c #151515",
                                                "g c #00AAAA",
                                                /* pixels */
                                                "      bbbb      ",
                                                "    bbbbbbbb    ",
                                                "   bbccccbbbb   ",
                                                "  bbcgggccbbbb  ",
                                                " bbcgeeggccbbbb ",
                                                " bcgeafffffbbbb ",
                                                "bbcgeafffffcbbbb",
                                                "bbcggafffffcbbbb",
                                                "bbccgafffffcbbbb",
                                                "bbbccafffffbbbbb",
                                                " bbccaaaaaabbbb ",
                                                " bbbbcccccbbbbb ",
                                                "  bbbbbbbbbbbb  ",
                                                "   bbbbbbbbbb   ",
                                                "    bbbbbbbb    ",
                                                "      bbbb      "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuRun_Resume:            {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 6 1",
                                                "  c None",
                                                "a c #008080",
                                                "b c #009494",
                                                "d c #00B9B9",
                                                "e c Black",
                                                "f c #00AAAA",
                                                /* pixels */
                                                "      aaaa      ",
                                                "    aaaaaaaa    ",
                                                "   aabbbbaaaa   ",
                                                "  aabfffbbaaaa  ",
                                                " aabfeefebbaaaa ",
                                                " abfdeedeebaaaa ",
                                                "aabfdeedeeebaaaa",
                                                "aabffeefeeeeaaaa",
                                                "aabbfeefeeebaaaa",
                                                "aaabbeefeebaaaaa",
                                                " aabbeebebbaaaa ",
                                                " aaaabbbbbaaaaa ",
                                                "  aaaaaaaaaaaa  ",
                                                "   aaaaaaaaaa   ",
                                                "    aaaaaaaa    ",
                                                "      aaaa      "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuRun_Pause:             {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 6 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #008080",
                                                "c c #009494",
                                                "e c #00B9B9",
                                                "f c #00AAAA",
                                                /* pixels */
                                                "      bbbb      ",
                                                "    bbbbbbbb    ",
                                                "   bbccccbbbb   ",
                                                "  bbcfffccbbbb  ",
                                                " bbcfeeffccbbbb ",
                                                " bcfeaaefaabbbb ",
                                                "bbcfeaaefaacbbbb",
                                                "bbcffaaffaacbbbb",
                                                "bbccfaaffaacbbbb",
                                                "bbbccaafcaabbbbb",
                                                " bbccaaccaabbbb ",
                                                " bbbbcccccbbbbb ",
                                                "  bbbbbbbbbbbb  ",
                                                "   bbbbbbbbbb   ",
                                                "    bbbbbbbb    ",
                                                "      bbbb      "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuRun_Reset:             {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 9 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #FFFFFF",
                                                "c c #D3D3D3",
                                                "d c #BF0000",
                                                "e c #DDDDDD",
                                                "f c #E5E5E5",
                                                "h c #D70000",
                                                "i c #FF1A1A",
                                                /* pixels */
                                                "      aaaa      ",
                                                "    aaccccaa    ",
                                                "   aceeeeccca   ",
                                                "  acefffeeccca  ",
                                                " acefbaaaaeccca ",
                                                " aefbaihhhaccca ",
                                                "acefaiiihhdaccca",
                                                "accfaiiihhdaccca",
                                                "acceahihhhdaccca",
                                                "acceahhhhddaccca",
                                                " aceeaddddaccca ",
                                                " accceaaaacccca ",
                                                "  acccccccccca  ",
                                                "   acccccccca   ",
                                                "    aaccccaa    ",
                                                "      aaaa      "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuView_Detailed:         {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 5 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #80FFFF",
                                                "c c #FF8080",
                                                "e c #804040",
                                                /* pixels */
                                                "  bcbcbcbcbcbcbc",
                                                "  cbcbcbcbcbcbcb",
                                                "  bcbcbcbcbcbcbc",
                                                "  cbcbcbcbcbcbcb",
                                                "  bcbcaaaabcbcbc",
                                                "  cbcabbccabcbcb",
                                                "  bcabbbcccabcbc",
                                                "  cabcccbbbcabcb",
                                                "  babcccbbbcacbc",
                                                "  cabcccbbbcabcb",
                                                "  bacbbbcccbacbc",
                                                "  cbabbbcccacbcb",
                                                "  baeabbccacbcbc",
                                                "  aeabaaaacbcbcb",
                                                " aea            ",
                                                " aa             "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuView_ShowPdbData:         {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                    "16 16 4 1",
                                                    "  c None",
                                                    "a c Black",
                                                    "b c #FFFFFF",
                                                    "c c #008000",
                                                    /* pixels */
                                                    "        a       ",
                                                    "       aca      ",
                                                    "      accca     ",
                                                    "     accccca    ",
                                                    "    aaacccaaa   ",
                                                    "      accca     ",
                                                    "      aaaaa     ",
                                                    "                ",
                                                    "    aaaaaaaa    ",
                                                    "  aabbbbbbbbaa  ",
                                                    " abbbbbbbbbbbba ",
                                                    "abbbbbaaaabbbbba",
                                                    "abbbbbaaaabbbbba",
                                                    " abbbbbbbbbbbba ",
                                                    "  aabbbbbbbbaa  ",
                                                    "    aaaaaaaa    "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuView_PopupDlgProperties:  {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "16 16 3 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #96CBCB",
                                                /* pixels */
                                                "                ",
                                                "                ",
                                                " aaaaaaaaaaaaaa ",
                                                "abbbbbbbbbbbbbba",
                                                "abaaabbaaaaaaaba",
                                                "abbbbbbbbbbbbbba",
                                                "abaabbbaabaaaaba",
                                                "abbbbbbbbbbbbbba",
                                                "abaaabbaaaaaaaba",
                                                "abbbbbbbbbbbbbba",
                                                "abaabbbaaaaababa",
                                                "abbbbbbbbbbbbbba",
                                                "abaaabbaaaaaaaba",
                                                "abbbbbbbbbbbbbba",
                                                " aaaaaaaaaaaaaa ",
                                                "                "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        case SMC::mnuView_Filter:           {
                                                static const char *xpm_data[] = {
                                                /* columns rows colors chars-per-pixel */
                                                "23 16 4 1",
                                                "  c None",
                                                "a c Black",
                                                "b c #00AE00",
                                                "c c #0000FF",
                                                /* pixels */
                                                " ccc   bbb   ccc   bbb ",
                                                " ccc   bbb   ccc   bbb ",
                                                " ccc   bbb   ccc   bbb ",
                                                "ccccc bbbbb ccccc bbbbb",
                                                " ccc   bbb   ccc   bbb ",
                                                "  c     b     c     b  ",
                                                "aaaaaaaaaaaaaaaaaaaaaaa",
                                                "abbbbbbbbbbbbbbbbbbbbba",
                                                "aaaaaaaaaaaaaaaaaaaaaaa",
                                                "       bbb         bbb ",
                                                "       bbb         bbb ",
                                                "       bbb         bbb ",
                                                "       bbb         bbb ",
                                                "      bbbbb       bbbbb",
                                                "       bbb         bbb ",
                                                "        b           b  "
                                                };
                                                img_dat = xpm_data;
                                            }
                                            break;

        default:                       return GetTBDicon();
    }    // switch(...

    if(img_dat)
    {
        wxBitmap bitmap(img_dat);
        return bitmap;
    }

    return wxNullBitmap;
}




