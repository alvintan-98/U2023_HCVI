/////////////////////////////////////////////////////////////////////////////
// Name:        qt_plot_colors.cpp
// Purpose:     Returns trace colors to display multiple traces on the same plot
// Author:      Rick Mancuso
// Copyright:   (c) LTXC 2013
/////////////////////////////////////////////////////////////////////////////

#include "qt_plot_colors.h"
#include <QColor>

QTraceColor::QTraceColor() :
    m_alpha(255)
{
    createColors();
}

QTraceColor::~QTraceColor()
{
}

// Create the dark & light color lists
void QTraceColor::createColors()
{
    // LIGHT BGND colors
    m_lBgColorList.push_back(QColor(255,   0,   0, m_alpha));   //  0  Red
    m_lBgColorList.push_back(QColor(  0, 255,   0, m_alpha));   //  1  Green
    m_lBgColorList.push_back(QColor(  0,   0, 255, m_alpha));   //  2  Blue
    m_lBgColorList.push_back(QColor(  0,   0,   0, m_alpha));   //  3  Black
    m_lBgColorList.push_back(QColor(216,   0, 255, m_alpha));   //  4  Magenta
    m_lBgColorList.push_back(QColor(  0, 249, 237, m_alpha));   //  5  Dark cyan
    m_lBgColorList.push_back(QColor(191, 203,   0, m_alpha));   //  6  Dark yellow
    m_lBgColorList.push_back(QColor(204,   0,   0, m_alpha));   //  7  Dark orange
    m_lBgColorList.push_back(QColor( 78,  93, 231, m_alpha));   //  8  Royal blue
    m_lBgColorList.push_back(QColor(  0, 135,  56, m_alpha));   //  9  Dark spring green
    m_lBgColorList.push_back(QColor(168,   0, 219, m_alpha));   // 10  Dark violet
    m_lBgColorList.push_back(QColor(150,  70,  64, m_alpha));   // 11  Dark plum
    m_lBgColorList.push_back(QColor(255, 104,  57, m_alpha));   // 12  Sienna
    m_lBgColorList.push_back(QColor( 38,   0, 131, m_alpha));   // 13  Navy
    m_lBgColorList.push_back(QColor(185, 186,  97, m_alpha));   // 14  Dark khaki
    m_lBgColorList.push_back(QColor( 54,  54,  54, m_alpha));   // 15  gray20
    m_lBgColorList.push_back(QColor(128,   0,   0, m_alpha));   // 16  Maroon
    m_lBgColorList.push_back(QColor( 34, 139,  34, m_alpha));   // 17  Forest green
    m_lBgColorList.push_back(QColor(  0,   0, 205, m_alpha));   // 18  Medium blue
    m_lBgColorList.push_back(QColor( 47,  79,  79, m_alpha));   // 19  Dark slate gray
    m_lBgColorList.push_back(QColor(186,  85, 211, m_alpha));   // 20  Medium orchid
    m_lBgColorList.push_back(QColor(  0, 128, 128, m_alpha));   // 21  Teal
    m_lBgColorList.push_back(QColor(255, 215,   0, m_alpha));   // 22  Gold
    m_lBgColorList.push_back(QColor(255,  99,  71, m_alpha));   // 23  Tomato
    m_lBgColorList.push_back(QColor( 25,  25, 112, m_alpha));   // 24  Midnight blue
    m_lBgColorList.push_back(QColor(  0, 100,   0, m_alpha));   // 25  Dark green
    m_lBgColorList.push_back(QColor(153,  50, 204, m_alpha));   // 26  Dark orchid
    m_lBgColorList.push_back(QColor( 85, 107,  47, m_alpha));   // 27  Dark olive green
    m_lBgColorList.push_back(QColor(220,  20,  60, m_alpha));   // 28  Crimson
    m_lBgColorList.push_back(QColor( 70, 138, 180, m_alpha));   // 29  Steel blue
    m_lBgColorList.push_back(QColor(128, 128,   0, m_alpha));   // 30  Olive
    m_lBgColorList.push_back(QColor(112, 128, 144, m_alpha));   // 31  Slate gray

    m_lBgColorNameList.push_back("Red");
    m_lBgColorNameList.push_back("Green");
    m_lBgColorNameList.push_back("Blue");
    m_lBgColorNameList.push_back("Black");
    m_lBgColorNameList.push_back("Magenta");
    m_lBgColorNameList.push_back("Dark cyan");
    m_lBgColorNameList.push_back("Dark yellow");
    m_lBgColorNameList.push_back("Dark orange");
    m_lBgColorNameList.push_back("Royal blue");
    m_lBgColorNameList.push_back("Dark spring green");
    m_lBgColorNameList.push_back("Dark violet");
    m_lBgColorNameList.push_back("Dark plum");
    m_lBgColorNameList.push_back("Sienna");
    m_lBgColorNameList.push_back("Navy");
    m_lBgColorNameList.push_back("Dark khaki");
    m_lBgColorNameList.push_back("gray20");
    m_lBgColorNameList.push_back("Maroon");
    m_lBgColorNameList.push_back("Forest green");
    m_lBgColorNameList.push_back("Medium blue");
    m_lBgColorNameList.push_back("Dark slate gray");
    m_lBgColorNameList.push_back("Medium orchid");
    m_lBgColorNameList.push_back("Teal");
    m_lBgColorNameList.push_back("Gold");
    m_lBgColorNameList.push_back("Tomato");
    m_lBgColorNameList.push_back("Midnight blue");
    m_lBgColorNameList.push_back("Dark green");
    m_lBgColorNameList.push_back("Dark orchid");
    m_lBgColorNameList.push_back("Dark olive green");
    m_lBgColorNameList.push_back("Crimson");
    m_lBgColorNameList.push_back("Steel blue");
    m_lBgColorNameList.push_back("Olive");
    m_lBgColorNameList.push_back("Slate gray");


    // DARK BGND colors
    m_dBgColorList.push_back(QColor(247, 255,   0, m_alpha));   //  0  Yellow
    m_dBgColorList.push_back(QColor(235, 255, 238, m_alpha));   //  1  Honeydew
    m_dBgColorList.push_back(QColor(118, 210, 237, m_alpha));   //  2  Sky blue
    m_dBgColorList.push_back(QColor(255, 103, 114, m_alpha));   //  3  Salmon
    m_dBgColorList.push_back(QColor(  0, 255, 105, m_alpha));   //  4  Spring green
    m_dBgColorList.push_back(QColor(243, 246, 217, m_alpha));   //  5  Beige
    m_dBgColorList.push_back(QColor(255,   0, 248, m_alpha));   //  6  Light magenta
    m_dBgColorList.push_back(QColor(255, 149,  46, m_alpha));   //  7  Tan1
    m_dBgColorList.push_back(QColor(171, 255, 186, m_alpha));   //  8  Seagreen
    m_dBgColorList.push_back(QColor(251, 255, 182, m_alpha));   //  9  Lemonchiffon
    m_dBgColorList.push_back(QColor(  0, 255, 255, m_alpha));   // 10  Cyan
    m_dBgColorList.push_back(QColor(255, 105, 126, m_alpha));   // 11  Light coral
    m_dBgColorList.push_back(QColor(111, 255,   0, m_alpha));   // 12  Greenyellow
    m_dBgColorList.push_back(QColor(204, 189, 173, m_alpha));   // 13  Antiquewhite
    m_dBgColorList.push_back(QColor(157, 180, 205, m_alpha));   // 14  Slategrey
    m_dBgColorList.push_back(QColor(234, 146, 226, m_alpha));   // 15  Plum
    m_dBgColorList.push_back(QColor(255, 255, 240, m_alpha));   // 16  LightYellow
    m_dBgColorList.push_back(QColor( 64, 224, 208, m_alpha));   // 17  Turquoise
    m_dBgColorList.push_back(QColor(  0, 191, 255, m_alpha));   // 18  Deep Sky Blue
    m_dBgColorList.push_back(QColor(220,  20,  60, m_alpha));   // 19  Crimson
    m_dBgColorList.push_back(QColor(124, 252,   0, m_alpha));   // 20  Lawn Green
    m_dBgColorList.push_back(QColor(255, 245, 238, m_alpha));   // 21  Seashell
    m_dBgColorList.push_back(QColor(216, 191, 216, m_alpha));   // 22  Thistle
    m_dBgColorList.push_back(QColor(245, 222, 179, m_alpha));   // 23  Wheat
    m_dBgColorList.push_back(QColor(144, 238, 144, m_alpha));   // 24  Light Green
    m_dBgColorList.push_back(QColor(250, 250, 210, m_alpha));   // 25  Light Goldenrod Yellow
    m_dBgColorList.push_back(QColor(176, 224, 230, m_alpha));   // 26  Powder Blue
    m_dBgColorList.push_back(QColor(255,  99,  71, m_alpha));   // 27  Tomato
    m_dBgColorList.push_back(QColor(127, 255,   0, m_alpha));   // 28  Chartreuse
    m_dBgColorList.push_back(QColor(250, 240, 230, m_alpha));   // 29  Linen
    m_dBgColorList.push_back(QColor(240, 255, 255, m_alpha));   // 30  Azure
    m_dBgColorList.push_back(QColor(230, 230, 250, m_alpha));   // 31  Lavender

    m_dBgColorNameList.push_back("Yellow");
    m_dBgColorNameList.push_back("Honeydew");
    m_dBgColorNameList.push_back("Sky blue");
    m_dBgColorNameList.push_back("Salmon");
    m_dBgColorNameList.push_back("Spring green");
    m_dBgColorNameList.push_back("Beige");
    m_dBgColorNameList.push_back("Light magenta");
    m_dBgColorNameList.push_back("Tan1");
    m_dBgColorNameList.push_back("Seagreen");
    m_dBgColorNameList.push_back("Lemonchiffon");
    m_dBgColorNameList.push_back("Cyan");
    m_dBgColorNameList.push_back("Light coral");
    m_dBgColorNameList.push_back("Greenyellow");
    m_dBgColorNameList.push_back("Antiquewhite");
    m_dBgColorNameList.push_back("Slategrey");
    m_dBgColorNameList.push_back("Plum");
    m_dBgColorNameList.push_back("Light Yellow");
    m_dBgColorNameList.push_back("Light Green");
    m_dBgColorNameList.push_back("Deep Sky Blue");
    m_dBgColorNameList.push_back("Crimson");
    m_dBgColorNameList.push_back("Lawn Green");
    m_dBgColorNameList.push_back("Seashell");
    m_dBgColorNameList.push_back("Thistle");
    m_dBgColorNameList.push_back("Wheat");
    m_dBgColorNameList.push_back("Light Goldenrod Yellow");
    m_dBgColorNameList.push_back("Powder Blue");
    m_dBgColorNameList.push_back("Tomato");
    m_dBgColorNameList.push_back("Chartreuse");
    m_dBgColorNameList.push_back("Linen");
    m_dBgColorNameList.push_back("Azure");
    m_dBgColorNameList.push_back("Lavender");
}


// Returns a color for a given index and background color
QColor QTraceColor::getColor(const BGND_COLOR &bgnd, const unsigned &colorIdx)
{
    unsigned colorWrap;  // If the index is higher than the number of colors, take modulo
    QColor   returnColor;

    colorWrap = colorIdx;

    if (bgnd == DARK_BGND)
    {
        // Check for index higher than number of colors
        if (colorWrap >= m_dBgColorList.size())
            colorWrap = colorIdx % (m_dBgColorList.size());

        returnColor = m_dBgColorList[colorWrap];
        if (m_alpha != 255)
            returnColor.setAlpha(m_alpha);

        return (returnColor);
    }
    else  // LIGHT_BGND
    {
        // Check for index higher than number of colors
        if (colorWrap >= m_lBgColorList.size())
            colorWrap = colorIdx % (m_lBgColorList.size());

        returnColor = m_lBgColorList[colorWrap];
        if (m_alpha != 255)
            returnColor.setAlpha(m_alpha);

        return (returnColor);
    }
}


// Returns a color name for a given index and background color
QString QTraceColor::getColorName(const BGND_COLOR &bgnd, const unsigned &colorIdx)
{
    unsigned colorWrap;  // If the index is higher than the number of colors, take modulo

    colorWrap = colorIdx;

    if (bgnd == DARK_BGND)
    {
        // Check for index higher than number of colors
        if (colorWrap >= m_dBgColorNameList.size())
            colorWrap = colorIdx % (m_dBgColorNameList.size());

        return (m_dBgColorNameList[colorWrap]);
    }
    else  // LIGHT_BGND
    {
        // Check for index higher than number of colors
        if (colorWrap >= m_lBgColorNameList.size())
            colorWrap = colorIdx % (m_lBgColorNameList.size());

        return (m_lBgColorNameList[colorWrap]);
    }
}


// Set the color transparency (applies to all color indexes)
// 0   - transparent
// 255 - opaque
void QTraceColor::setAlpha(const int &alpha)
{
    if (alpha >= 0 || alpha <= 255)
        m_alpha = alpha;
}

