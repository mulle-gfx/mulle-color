#ifndef cg_color_constants_h__
#define cg_color_constants_h__

#include "CGColor.h"

//
// fuchsia/magenta and aqua/cyan have the same values, there rest are
// unique
//
// static initializers can't deal with inline calls yet (need constexpr) for that
// so define some helpfule macros
#define CGColorDataWithHexColor( hex)          \
{                                              \
   (((uint32_t) (hex) >> 24) & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 16) & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 8)  & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 0)  & 0xFF) / 255.0f  \
}

#define CGColorDataWithRGBA( red, green, blue, alpha)       \
   (CGColor) { .r = red, .g = green, .b = blue, .a = alpha }

#define CGColorDataWithRGBAComponents( rgba)   \
   (CGColor) { .r = (rgba)[ 0],                \
               .g = (rgba)[ 1],                \
               .b = (rgba)[ 2],                \
               .a = (rgba)[ 3]                 \
             }


#define CGHexColorAliceBlue             0xf0f8ffff
#define CGHexColorAntiqueWhite          0xfaebd7ff
#define CGHexColorAqua                  0x00ffffff
#define CGHexColorAquamarine            0x7fffd4ff
#define CGHexColorAzure                 0xf0ffffff
#define CGHexColorBeige                 0xf5f5dcff
#define CGHexColorBisque                0xffe4c4ff
#define CGHexColorBlack                 0x000000ff
#define CGHexColorBlanchedAlmond        0xffebcdff
#define CGHexColorBlue                  0x0000ffff
#define CGHexColorBlueViolet            0x8a2be2ff
#define CGHexColorBrown                 0xa52a2aff
#define CGHexColorBurlyWood             0xdeb887ff
#define CGHexColorCadetBlue             0x5f9ea0ff
#define CGHexColorChartreuse            0x7fff00ff
#define CGHexColorChocolate             0xd2691eff
#define CGHexColorCoral                 0xff7f50ff
#define CGHexColorCornflowerBlue        0x6495edff
#define CGHexColorCornsilk              0xfff8dcff
#define CGHexColorCrimson               0xdc143cff
#define CGHexColorCyan                  0x00ffffff
#define CGHexColorDarkBlue              0x00008bff
#define CGHexColorDarkCyan              0x008b8bff
#define CGHexColorDarkGoldenrod         0xb8860bff
#define CGHexColorDarkGray              0xa9a9a9ff
#define CGHexColorDarkGreen             0x006400ff
#define CGHexColorDarkKhaki             0xbdb76bff
#define CGHexColorDarkMagenta           0x8b008bff
#define CGHexColorDarkOliveGreen        0x556b2fff
#define CGHexColorDarkOrange            0xff8c00ff
#define CGHexColorDarkOrchid            0x9932ccff
#define CGHexColorDarkRed               0x8b0000ff
#define CGHexColorDarkSalmon            0xe9967aff
#define CGHexColorDarkSeaGreen          0x8fbc8fff
#define CGHexColorDarkSlateBlue         0x483d8bff
#define CGHexColorDarkSlateGray         0x2f4f4fff
#define CGHexColorDarkTurquoise         0x00ced1ff
#define CGHexColorDarkViolet            0x9400d3ff
#define CGHexColorDeepPink              0xff1493ff
#define CGHexColorDeepSkyBlue           0x00bfffff
#define CGHexColorDimGray               0x696969ff
#define CGHexColorDodgerBlue            0x1e90ffff
#define CGHexColorFirebrick             0xb22222ff
#define CGHexColorFloralWhite           0xfffaf0ff
#define CGHexColorForestGreen           0x228b22ff
#define CGHexColorFuchsia               0xff00ffff
#define CGHexColorGainsboro             0xdcdcdcff
#define CGHexColorGhostWhite            0xf8f8ffff
#define CGHexColorGold                  0xffd700ff
#define CGHexColorGoldenrod             0xdaa520ff
#define CGHexColorGray                  0x808080ff
#define CGHexColorGreen                 0x008000ff
#define CGHexColorGreenYellow           0xadff2fff
#define CGHexColorHoneydew              0xf0fff0ff
#define CGHexColorHotPink               0xff69b4ff
#define CGHexColorIndianRed             0xcd5c5cff
#define CGHexColorIndigo                0x4b0082ff
#define CGHexColorIvory                 0xfffff0ff
#define CGHexColorKhaki                 0xf0e68cff
#define CGHexColorLavender              0xe6e6faff
#define CGHexColorLavenderBlush         0xfff0f5ff
#define CGHexColorLawnGreen             0x7cfc00ff
#define CGHexColorLemonChiffon          0xfffacdff
#define CGHexColorLightBlue             0xadd8e6ff
#define CGHexColorLightCoral            0xf08080ff
#define CGHexColorLightCyan             0xe0ffffff
#define CGHexColorLightGoldenrodYellow  0xfafad2ff
#define CGHexColorLightGray             0xd3d3d3ff
#define CGHexColorLightGrey             0xd3d3d3ff  // just different spelling
#define CGHexColorLightGreen            0x90ee90ff
#define CGHexColorLightPink             0xffb6c1ff
#define CGHexColorLightSalmon           0xffa07aff
#define CGHexColorLightSeaGreen         0x20b2aaff
#define CGHexColorLightSkyBlue          0x87cefaff
#define CGHexColorLightSlateGray        0x778899ff
#define CGHexColorLightSteelBlue        0xb0c4deff
#define CGHexColorLightYellow           0xffffe0ff
#define CGHexColorLime                  0x00ff00ff
#define CGHexColorLimeGreen             0x32cd32ff
#define CGHexColorLinen                 0xfaf0e6ff
#define CGHexColorMagenta               0xff00ffff
#define CGHexColorMaroon                0x800000ff
#define CGHexColorMediumAquamarine      0x66cdaaff
#define CGHexColorMediumBlue            0x0000cdff
#define CGHexColorMediumOrchid          0xba55d3ff
#define CGHexColorMediumPurple          0x9370d8ff
#define CGHexColorMediumSeaGreen        0x3cb371ff
#define CGHexColorMediumSlateBlue       0x7b68eeff
#define CGHexColorMediumSpringGreen     0x00fa9aff
#define CGHexColorMediumTurquoise       0x48d1ccff
#define CGHexColorMediumVioletRed       0xc71585ff
#define CGHexColorMidnightBlue          0x191970ff
#define CGHexColorMintCream             0xf5fffaff
#define CGHexColorMistyRose             0xffe4e1ff
#define CGHexColorMoccasin              0xffe4b5ff
#define CGHexColorNavajoWhite           0xffdeadff
#define CGHexColorNavy                  0x000080ff
#define CGHexColorOldLace               0xfdf5e6ff
#define CGHexColorOlive                 0x808000ff
#define CGHexColorOliveDrab             0x6b8e23ff
#define CGHexColorOrange                0xffa500ff
#define CGHexColorOrangeRed             0xff4500ff
#define CGHexColorOrchid                0xda70d6ff
#define CGHexColorPaleGoldenrod         0xeee8aaff
#define CGHexColorPaleGreen             0x98fb98ff
#define CGHexColorPaleTurquoise         0xafeeeeff
#define CGHexColorPaleVioletRed         0xd87093ff
#define CGHexColorPapayaWhip            0xffefd5ff
#define CGHexColorPeachPuff             0xffdab9ff
#define CGHexColorPeru                  0xcd853fff
#define CGHexColorPink                  0xffc0cbff
#define CGHexColorPlum                  0xdda0ddff
#define CGHexColorPowderBlue            0xb0e0e6ff
#define CGHexColorPurple                0x800080ff
#define CGHexColorRebeccaPurple         0x663399ff
#define CGHexColorRed                   0xff0000ff
#define CGHexColorRosyBrown             0xbc8f8fff
#define CGHexColorRoyalBlue             0x4169e1ff
#define CGHexColorSaddleBrown           0x8b4513ff
#define CGHexColorSalmon                0xfa8072ff
#define CGHexColorSandyBrown            0xf4a460ff
#define CGHexColorSeaGreen              0x2e8b57ff
#define CGHexColorSeashell              0xfff5eeff
#define CGHexColorSienna                0xa0522dff
#define CGHexColorSilver                0xc0c0c0ff
#define CGHexColorSkyBlue               0x87ceebff
#define CGHexColorSlateBlue             0x6a5acdff
#define CGHexColorSlateGray             0x708090ff
#define CGHexColorSnow                  0xfffafaff
#define CGHexColorSpringGreen           0x00ff7fff
#define CGHexColorSteelBlue             0x4682b4ff
#define CGHexColorTan                   0xd2b48cff
#define CGHexColorTeal                  0x008080ff
#define CGHexColorThistle               0xd8bfd8ff
#define CGHexColorTomato                0xff6347ff
#define CGHexColorTurquoise             0x40e0d0ff
#define CGHexColorViolet                0xee82eeff
#define CGHexColorWheat                 0xf5deb3ff
#define CGHexColorWhite                 0xffffffff
#define CGHexColorWhiteSmoke            0xf5f5f5ff
#define CGHexColorYellow                0xffff00ff
#define CGHexColorYellowGreen           0x9acd32ff



#define CGColorDataAliceBlue            CGColorDataWithHexColor( CGHexColorAliceBlue)
#define CGColorDataAntiqueWhite         CGColorDataWithHexColor( CGHexColorAntiqueWhite)
#define CGColorDataAqua                 CGColorDataWithHexColor( CGHexColorAqua)
#define CGColorDataAquamarine           CGColorDataWithHexColor( CGHexColorAquamarine)
#define CGColorDataAzure                CGColorDataWithHexColor( CGHexColorAzure)
#define CGColorDataBeige                CGColorDataWithHexColor( CGHexColorBeige)
#define CGColorDataBisque               CGColorDataWithHexColor( CGHexColorBisque)
#define CGColorDataBlack                CGColorDataWithHexColor( CGHexColorBlack)
#define CGColorDataBlanchedAlmond       CGColorDataWithHexColor( CGHexColorBlanchedAlmond)
#define CGColorDataBlue                 CGColorDataWithHexColor( CGHexColorBlue)
#define CGColorDataBlueViolet           CGColorDataWithHexColor( CGHexColorBlueViolet)
#define CGColorDataBrown                CGColorDataWithHexColor( CGHexColorBrown)
#define CGColorDataBurlyWood            CGColorDataWithHexColor( CGHexColorBurlyWood)
#define CGColorDataCadetBlue            CGColorDataWithHexColor( CGHexColorCadetBlue)
#define CGColorDataChartreuse           CGColorDataWithHexColor( CGHexColorChartreuse)
#define CGColorDataChocolate            CGColorDataWithHexColor( CGHexColorChocolate)
#define CGColorDataCoral                CGColorDataWithHexColor( CGHexColorCoral)
#define CGColorDataCornflowerBlue       CGColorDataWithHexColor( CGHexColorCornflowerBlue)
#define CGColorDataCornsilk             CGColorDataWithHexColor( CGHexColorCornsilk)
#define CGColorDataCrimson              CGColorDataWithHexColor( CGHexColorCrimson)
#define CGColorDataCyan                 CGColorDataWithHexColor( CGHexColorCyan)
#define CGColorDataDarkBlue             CGColorDataWithHexColor( CGHexColorDarkBlue)
#define CGColorDataDarkCyan             CGColorDataWithHexColor( CGHexColorDarkCyan)
#define CGColorDataDarkGoldenrod        CGColorDataWithHexColor( CGHexColorDarkGoldenrod)
#define CGColorDataDarkGray             CGColorDataWithHexColor( CGHexColorDarkGray)
#define CGColorDataDarkGreen            CGColorDataWithHexColor( CGHexColorDarkGreen)
#define CGColorDataDarkKhaki            CGColorDataWithHexColor( CGHexColorDarkKhaki)
#define CGColorDataDarkMagenta          CGColorDataWithHexColor( CGHexColorDarkMagenta)
#define CGColorDataDarkOliveGreen       CGColorDataWithHexColor( CGHexColorDarkOliveGreen)
#define CGColorDataDarkOrange           CGColorDataWithHexColor( CGHexColorDarkOrange)
#define CGColorDataDarkOrchid           CGColorDataWithHexColor( CGHexColorDarkOrchid)
#define CGColorDataDarkRed              CGColorDataWithHexColor( CGHexColorDarkRed)
#define CGColorDataDarkSalmon           CGColorDataWithHexColor( CGHexColorDarkSalmon)
#define CGColorDataDarkSeaGreen         CGColorDataWithHexColor( CGHexColorDarkSeaGreen)
#define CGColorDataDarkSlateBlue        CGColorDataWithHexColor( CGHexColorDarkSlateBlue)
#define CGColorDataDarkSlateGray        CGColorDataWithHexColor( CGHexColorDarkSlateGray)
#define CGColorDataDarkTurquoise        CGColorDataWithHexColor( CGHexColorDarkTurquoise)
#define CGColorDataDarkViolet           CGColorDataWithHexColor( CGHexColorDarkViolet)
#define CGColorDataDeepPink             CGColorDataWithHexColor( CGHexColorDeepPink)
#define CGColorDataDeepSkyBlue          CGColorDataWithHexColor( CGHexColorDeepSkyBlue)
#define CGColorDataDimGray              CGColorDataWithHexColor( CGHexColorDimGray)
#define CGColorDataDodgerBlue           CGColorDataWithHexColor( CGHexColorDodgerBlue)
#define CGColorDataFirebrick            CGColorDataWithHexColor( CGHexColorFirebrick)
#define CGColorDataFloralWhite          CGColorDataWithHexColor( CGHexColorFloralWhite)
#define CGColorDataForestGreen          CGColorDataWithHexColor( CGHexColorForestGreen)
#define CGColorDataFuchsia              CGColorDataWithHexColor( CGHexColorFuchsia)
#define CGColorDataGainsboro            CGColorDataWithHexColor( CGHexColorGainsboro)
#define CGColorDataGhostWhite           CGColorDataWithHexColor( CGHexColorGhostWhite)
#define CGColorDataGold                 CGColorDataWithHexColor( CGHexColorGold)
#define CGColorDataGoldenrod            CGColorDataWithHexColor( CGHexColorGoldenrod)
#define CGColorDataGray                 CGColorDataWithHexColor( CGHexColorGray)
#define CGColorDataGreen                CGColorDataWithHexColor( CGHexColorGreen)
#define CGColorDataGreenYellow          CGColorDataWithHexColor( CGHexColorGreenYellow)
#define CGColorDataHoneydew             CGColorDataWithHexColor( CGHexColorHoneydew)
#define CGColorDataHotPink              CGColorDataWithHexColor( CGHexColorHotPink)
#define CGColorDataIndianRed            CGColorDataWithHexColor( CGHexColorIndianRed)
#define CGColorDataIndigo               CGColorDataWithHexColor( CGHexColorIndigo)
#define CGColorDataIvory                CGColorDataWithHexColor( CGHexColorIvory)
#define CGColorDataKhaki                CGColorDataWithHexColor( CGHexColorKhaki)
#define CGColorDataLavender             CGColorDataWithHexColor( CGHexColorLavender)
#define CGColorDataLavenderBlush        CGColorDataWithHexColor( CGHexColorLavenderBlush)
#define CGColorDataLawnGreen            CGColorDataWithHexColor( CGHexColorLawnGreen)
#define CGColorDataLemonChiffon         CGColorDataWithHexColor( CGHexColorLemonChiffon)
#define CGColorDataLightBlue            CGColorDataWithHexColor( CGHexColorLightBlue)
#define CGColorDataLightCoral           CGColorDataWithHexColor( CGHexColorLightCoral)
#define CGColorDataLightCyan            CGColorDataWithHexColor( CGHexColorLightCyan)
#define CGColorDataLightGoldenrodYellow CGColorDataWithHexColor( CGHexColorLightGoldenrodYellow)
#define CGColorDataLightGray            CGColorDataWithHexColor( CGHexColorLightGray)
#define CGColorDataLightGreen           CGColorDataWithHexColor( CGHexColorLightGreen)
#define CGColorDataLightPink            CGColorDataWithHexColor( CGHexColorLightPink)
#define CGColorDataLightSalmon          CGColorDataWithHexColor( CGHexColorLightSalmon)
#define CGColorDataLightSeaGreen        CGColorDataWithHexColor( CGHexColorLightSeaGreen)
#define CGColorDataLightSkyBlue         CGColorDataWithHexColor( CGHexColorLightSkyBlue)
#define CGColorDataLightSlateGray       CGColorDataWithHexColor( CGHexColorLightSlateGray)
#define CGColorDataLightSteelBlue       CGColorDataWithHexColor( CGHexColorLightSteelBlue)
#define CGColorDataLightYellow          CGColorDataWithHexColor( CGHexColorLightYellow)
#define CGColorDataLime                 CGColorDataWithHexColor( CGHexColorLime)
#define CGColorDataLimeGreen            CGColorDataWithHexColor( CGHexColorLimeGreen)
#define CGColorDataLinen                CGColorDataWithHexColor( CGHexColorLinen)
#define CGColorDataMagenta              CGColorDataWithHexColor( CGHexColorMagenta)
#define CGColorDataMaroon               CGColorDataWithHexColor( CGHexColorMaroon)
#define CGColorDataMediumAquamarine     CGColorDataWithHexColor( CGHexColorMediumAquamarine)
#define CGColorDataMediumBlue           CGColorDataWithHexColor( CGHexColorMediumBlue)
#define CGColorDataMediumOrchid         CGColorDataWithHexColor( CGHexColorMediumOrchid)
#define CGColorDataMediumPurple         CGColorDataWithHexColor( CGHexColorMediumPurple)
#define CGColorDataMediumSeaGreen       CGColorDataWithHexColor( CGHexColorMediumSeaGreen)
#define CGColorDataMediumSlateBlue      CGColorDataWithHexColor( CGHexColorMediumSlateBlue)
#define CGColorDataMediumSpringGreen    CGColorDataWithHexColor( CGHexColorMediumSpringGreen)
#define CGColorDataMediumTurquoise      CGColorDataWithHexColor( CGHexColorMediumTurquoise)
#define CGColorDataMediumVioletred      CGColorDataWithHexColor( CGHexColorMediumVioletRed)
#define CGColorDataMidnightBlue         CGColorDataWithHexColor( CGHexColorMidnightBlue)
#define CGColorDataMintCream            CGColorDataWithHexColor( CGHexColorMintCream)
#define CGColorDataMistyRose            CGColorDataWithHexColor( CGHexColorMistyRose)
#define CGColorDataMoccasin             CGColorDataWithHexColor( CGHexColorMoccasin)
#define CGColorDataNavajoWhite          CGColorDataWithHexColor( CGHexColorNavajoWhite)
#define CGColorDataNavy                 CGColorDataWithHexColor( CGHexColorNavy)
#define CGColorDataOldLace              CGColorDataWithHexColor( CGHexColorOldLace)
#define CGColorDataOlive                CGColorDataWithHexColor( CGHexColorOlive)
#define CGColorDataOliveDrab            CGColorDataWithHexColor( CGHexColorOliveDrab)
#define CGColorDataOrange               CGColorDataWithHexColor( CGHexColorOrange)
#define CGColorDataOrangeRed            CGColorDataWithHexColor( CGHexColorOrangeRed)
#define CGColorDataOrchid               CGColorDataWithHexColor( CGHexColorOrchid)
#define CGColorDataPaleGoldenrod        CGColorDataWithHexColor( CGHexColorPaleGoldenrod)
#define CGColorDataPaleGreen            CGColorDataWithHexColor( CGHexColorPaleGreen)
#define CGColorDataPaleTurquoise        CGColorDataWithHexColor( CGHexColorPaleTurquoise)
#define CGColorDataPaleVioletRed        CGColorDataWithHexColor( CGHexColorPaleVioletRed)
#define CGColorDataPapayaWhip           CGColorDataWithHexColor( CGHexColorPapayaWhip)
#define CGColorDataPeachPuff            CGColorDataWithHexColor( CGHexColorPeachPuff)
#define CGColorDataPeru                 CGColorDataWithHexColor( CGHexColorPeru)
#define CGColorDataPink                 CGColorDataWithHexColor( CGHexColorPink)
#define CGColorDataPlum                 CGColorDataWithHexColor( CGHexColorPlum)
#define CGColorDataPowderBlue           CGColorDataWithHexColor( CGHexColorPowderBlue)
#define CGColorDataPurple               CGColorDataWithHexColor( CGHexColorPurple)
#define CGColorDataRebeccaPurple        CGColorDataWithHexColor( CGHexColorRebeccaPurple)
#define CGColorDataRed                  CGColorDataWithHexColor( CGHexColorRed )
#define CGColorDataRosyBrown            CGColorDataWithHexColor( CGHexColorRosyBrown)
#define CGColorDataRoyalBlue            CGColorDataWithHexColor( CGHexColorRoyalBlue)
#define CGColorDataSaddleBrown          CGColorDataWithHexColor( CGHexColorSaddleBrown)
#define CGColorDataSalmon               CGColorDataWithHexColor( CGHexColorSalmon)
#define CGColorDataSandyBrown           CGColorDataWithHexColor( CGHexColorSandyBrown)
#define CGColorDataSeaGreen             CGColorDataWithHexColor( CGHexColorSeaGreen)
#define CGColorDataSeashell             CGColorDataWithHexColor( CGHexColorSeashell)
#define CGColorDataSienna               CGColorDataWithHexColor( CGHexColorSienna)
#define CGColorDataSilver               CGColorDataWithHexColor( CGHexColorSilver)
#define CGColorDataSkyBlue              CGColorDataWithHexColor( CGHexColorSkyBlue)
#define CGColorDataSlateBlue            CGColorDataWithHexColor( CGHexColorSlateBlue)
#define CGColorDataSlateGray            CGColorDataWithHexColor( CGHexColorSlateGray)
#define CGColorDataSnow                 CGColorDataWithHexColor( CGHexColorSnow)
#define CGColorDataSpringGreen          CGColorDataWithHexColor( CGHexColorSpringGreen)
#define CGColorDataSteelBlue            CGColorDataWithHexColor( CGHexColorSteelBlue)
#define CGColorDataTan                  CGColorDataWithHexColor( CGHexColorTan )
#define CGColorDataTeal                 CGColorDataWithHexColor( CGHexColorTeal)
#define CGColorDataThistle              CGColorDataWithHexColor( CGHexColorThistle)
#define CGColorDataTomato               CGColorDataWithHexColor( CGHexColorTomato)
#define CGColorDataTurquoise            CGColorDataWithHexColor( CGHexColorTurquoise)
#define CGColorDataViolet               CGColorDataWithHexColor( CGHexColorViolet)
#define CGColorDataWheat                CGColorDataWithHexColor( CGHexColorWheat)
#define CGColorDataWhite                CGColorDataWithHexColor( CGHexColorWhite)
#define CGColorDataWhiteSmoke           CGColorDataWithHexColor( CGHexColorWhiteSmoke)
#define CGColorDataYellow               CGColorDataWithHexColor( CGHexColorYellow)
#define CGColorDataYellowGreen          CGColorDataWithHexColor( CGHexColorYellowGreen)



static inline CGColor   CGColorMakeAliceBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorAliceBlue)); }
static inline CGColor   CGColorMakeAntiqueWhite( void)         { return( CGColorMakeWithHexColor( CGHexColorAntiqueWhite)); }
static inline CGColor   CGColorMakeAqua( void)                 { return( CGColorMakeWithHexColor( CGHexColorAqua)); }
static inline CGColor   CGColorMakeAquamarine( void)           { return( CGColorMakeWithHexColor( CGHexColorAquamarine)); }
static inline CGColor   CGColorMakeAzure( void)                { return( CGColorMakeWithHexColor( CGHexColorAzure)); }
static inline CGColor   CGColorMakeBeige( void)                { return( CGColorMakeWithHexColor( CGHexColorBeige)); }
static inline CGColor   CGColorMakeBisque( void)               { return( CGColorMakeWithHexColor( CGHexColorBisque)); }
static inline CGColor   CGColorMakeBlack( void)                { return( CGColorMakeWithHexColor( CGHexColorBlack)); }
static inline CGColor   CGColorMakeBlanchedAlmond( void)       { return( CGColorMakeWithHexColor( CGHexColorBlanchedAlmond)); }
static inline CGColor   CGColorMakeBlue( void)                 { return( CGColorMakeWithHexColor( CGHexColorBlue)); }
static inline CGColor   CGColorMakeBlueViolet( void)           { return( CGColorMakeWithHexColor( CGHexColorBlueViolet)); }
static inline CGColor   CGColorMakeBrown( void)                { return( CGColorMakeWithHexColor( CGHexColorBrown)); }
static inline CGColor   CGColorMakeBurlyWood( void)            { return( CGColorMakeWithHexColor( CGHexColorBurlyWood)); }
static inline CGColor   CGColorMakeCadetBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorCadetBlue)); }
static inline CGColor   CGColorMakeChartreuse( void)           { return( CGColorMakeWithHexColor( CGHexColorChartreuse)); }
static inline CGColor   CGColorMakeChocolate( void)            { return( CGColorMakeWithHexColor( CGHexColorChocolate)); }
static inline CGColor   CGColorMakeCoral( void)                { return( CGColorMakeWithHexColor( CGHexColorCoral)); }
static inline CGColor   CGColorMakeCornflowerBlue( void)       { return( CGColorMakeWithHexColor( CGHexColorCornflowerBlue)); }
static inline CGColor   CGColorMakeCornsilk( void)             { return( CGColorMakeWithHexColor( CGHexColorCornsilk)); }
static inline CGColor   CGColorMakeCrimson( void)              { return( CGColorMakeWithHexColor( CGHexColorCrimson)); }
static inline CGColor   CGColorMakeCyan( void)                 { return( CGColorMakeWithHexColor( CGHexColorCyan)); }
static inline CGColor   CGColorMakeDarkBlue( void)             { return( CGColorMakeWithHexColor( CGHexColorDarkBlue)); }
static inline CGColor   CGColorMakeDarkCyan( void)             { return( CGColorMakeWithHexColor( CGHexColorDarkCyan)); }
static inline CGColor   CGColorMakeDarkGoldenrod( void)        { return( CGColorMakeWithHexColor( CGHexColorDarkGoldenrod)); }
static inline CGColor   CGColorMakeDarkGray( void)             { return( CGColorMakeWithHexColor( CGHexColorDarkGray)); }
static inline CGColor   CGColorMakeDarkGreen( void)            { return( CGColorMakeWithHexColor( CGHexColorDarkGreen)); }
static inline CGColor   CGColorMakeDarkKhaki( void)            { return( CGColorMakeWithHexColor( CGHexColorDarkKhaki)); }
static inline CGColor   CGColorMakeDarkMagenta( void)          { return( CGColorMakeWithHexColor( CGHexColorDarkMagenta)); }
static inline CGColor   CGColorMakeDarkOliveGreen( void)       { return( CGColorMakeWithHexColor( CGHexColorDarkOliveGreen)); }
static inline CGColor   CGColorMakeDarkOrange( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkOrange)); }
static inline CGColor   CGColorMakeDarkOrchid( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkOrchid)); }
static inline CGColor   CGColorMakeDarkRed( void)              { return( CGColorMakeWithHexColor( CGHexColorDarkRed)); }
static inline CGColor   CGColorMakeDarkSalmon( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkSalmon)); }
static inline CGColor   CGColorMakeDarkSeaGreen( void)         { return( CGColorMakeWithHexColor( CGHexColorDarkSeaGreen)); }
static inline CGColor   CGColorMakeDarkSlateBlue( void)        { return( CGColorMakeWithHexColor( CGHexColorDarkSlateBlue)); }
static inline CGColor   CGColorMakeDarkSlateGray( void)        { return( CGColorMakeWithHexColor( CGHexColorDarkSlateGray)); }
static inline CGColor   CGColorMakeDarkTurquoise( void)        { return( CGColorMakeWithHexColor( CGHexColorDarkTurquoise)); }
static inline CGColor   CGColorMakeDarkViolet( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkViolet)); }
static inline CGColor   CGColorMakeDeepPink( void)             { return( CGColorMakeWithHexColor( CGHexColorDeepPink)); }
static inline CGColor   CGColorMakeDeepSkyBlue( void)          { return( CGColorMakeWithHexColor( CGHexColorDeepSkyBlue)); }
static inline CGColor   CGColorMakeDimGray( void)              { return( CGColorMakeWithHexColor( CGHexColorDimGray)); }
static inline CGColor   CGColorMakeDodgerBlue( void)           { return( CGColorMakeWithHexColor( CGHexColorDodgerBlue)); }
static inline CGColor   CGColorMakeFirebrick( void)            { return( CGColorMakeWithHexColor( CGHexColorFirebrick)); }
static inline CGColor   CGColorMakeFloralWhite( void)          { return( CGColorMakeWithHexColor( CGHexColorFloralWhite)); }
static inline CGColor   CGColorMakeForestGreen( void)          { return( CGColorMakeWithHexColor( CGHexColorForestGreen)); }
static inline CGColor   CGColorMakeFuchsia( void)              { return( CGColorMakeWithHexColor( CGHexColorFuchsia)); }
static inline CGColor   CGColorMakeGainsboro( void)            { return( CGColorMakeWithHexColor( CGHexColorGainsboro)); }
static inline CGColor   CGColorMakeGhostWhite( void)           { return( CGColorMakeWithHexColor( CGHexColorGhostWhite)); }
static inline CGColor   CGColorMakeGold( void)                 { return( CGColorMakeWithHexColor( CGHexColorGold)); }
static inline CGColor   CGColorMakeGoldenrod( void)            { return( CGColorMakeWithHexColor( CGHexColorGoldenrod)); }
static inline CGColor   CGColorMakeGray( void)                 { return( CGColorMakeWithHexColor( CGHexColorGray)); }
static inline CGColor   CGColorMakeGreen( void)                { return( CGColorMakeWithHexColor( CGHexColorGreen)); }
static inline CGColor   CGColorMakeGreenYellow( void)          { return( CGColorMakeWithHexColor( CGHexColorGreenYellow)); }
static inline CGColor   CGColorMakeHoneydew( void)             { return( CGColorMakeWithHexColor( CGHexColorHoneydew)); }
static inline CGColor   CGColorMakeHotPink( void)              { return( CGColorMakeWithHexColor( CGHexColorHotPink)); }
static inline CGColor   CGColorMakeIndianRed( void)            { return( CGColorMakeWithHexColor( CGHexColorIndianRed)); }
static inline CGColor   CGColorMakeIndigo( void)               { return( CGColorMakeWithHexColor( CGHexColorIndigo)); }
static inline CGColor   CGColorMakeIvory( void)                { return( CGColorMakeWithHexColor( CGHexColorIvory)); }
static inline CGColor   CGColorMakeKhaki( void)                { return( CGColorMakeWithHexColor( CGHexColorKhaki)); }
static inline CGColor   CGColorMakeLavender( void)             { return( CGColorMakeWithHexColor( CGHexColorLavender)); }
static inline CGColor   CGColorMakeLavenderBlush( void)        { return( CGColorMakeWithHexColor( CGHexColorLavenderBlush)); }
static inline CGColor   CGColorMakeLawnGreen( void)            { return( CGColorMakeWithHexColor( CGHexColorLawnGreen)); }
static inline CGColor   CGColorMakeLemonChiffon( void)         { return( CGColorMakeWithHexColor( CGHexColorLemonChiffon)); }
static inline CGColor   CGColorMakeLightBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorLightBlue)); }
static inline CGColor   CGColorMakeLightCoral( void)           { return( CGColorMakeWithHexColor( CGHexColorLightCoral)); }
static inline CGColor   CGColorMakeLightCyan( void)            { return( CGColorMakeWithHexColor( CGHexColorLightCyan)); }
static inline CGColor   CGColorMakeLightGoldenrodYellow( void) { return( CGColorMakeWithHexColor( CGHexColorLightGoldenrodYellow)); }
static inline CGColor   CGColorMakeLightGray( void)            { return( CGColorMakeWithHexColor( CGHexColorLightGray)); }
static inline CGColor   CGColorMakeLightGreen( void)           { return( CGColorMakeWithHexColor( CGHexColorLightGreen)); }
static inline CGColor   CGColorMakeLightPink( void)            { return( CGColorMakeWithHexColor( CGHexColorLightPink)); }
static inline CGColor   CGColorMakeLightSalmon( void)          { return( CGColorMakeWithHexColor( CGHexColorLightSalmon)); }
static inline CGColor   CGColorMakeLightSeaGreen( void)        { return( CGColorMakeWithHexColor( CGHexColorLightSeaGreen)); }
static inline CGColor   CGColorMakeLightSkyBlue( void)         { return( CGColorMakeWithHexColor( CGHexColorLightSkyBlue)); }
static inline CGColor   CGColorMakeLightSlateGray( void)       { return( CGColorMakeWithHexColor( CGHexColorLightSlateGray)); }
static inline CGColor   CGColorMakeLightSteelBlue( void)       { return( CGColorMakeWithHexColor( CGHexColorLightSteelBlue)); }
static inline CGColor   CGColorMakeLightYellow( void)          { return( CGColorMakeWithHexColor( CGHexColorLightYellow)); }
static inline CGColor   CGColorMakeLime( void)                 { return( CGColorMakeWithHexColor( CGHexColorLime)); }
static inline CGColor   CGColorMakeLimeGreen( void)            { return( CGColorMakeWithHexColor( CGHexColorLimeGreen)); }
static inline CGColor   CGColorMakeLinen( void)                { return( CGColorMakeWithHexColor( CGHexColorLinen)); }
static inline CGColor   CGColorMakeMagenta( void)              { return( CGColorMakeWithHexColor( CGHexColorMagenta)); }
static inline CGColor   CGColorMakeMaroon( void)               { return( CGColorMakeWithHexColor( CGHexColorMaroon)); }
static inline CGColor   CGColorMakeMediumAquamarine( void)     { return( CGColorMakeWithHexColor( CGHexColorMediumAquamarine)); }
static inline CGColor   CGColorMakeMediumBlue( void)           { return( CGColorMakeWithHexColor( CGHexColorMediumBlue)); }
static inline CGColor   CGColorMakeMediumOrchid( void)         { return( CGColorMakeWithHexColor( CGHexColorMediumOrchid)); }
static inline CGColor   CGColorMakeMediumPurple( void)         { return( CGColorMakeWithHexColor( CGHexColorMediumPurple)); }
static inline CGColor   CGColorMakeMediumSeaGreen( void)       { return( CGColorMakeWithHexColor( CGHexColorMediumSeaGreen)); }
static inline CGColor   CGColorMakeMediumSlateBlue( void)      { return( CGColorMakeWithHexColor( CGHexColorMediumSlateBlue)); }
static inline CGColor   CGColorMakeMediumSpringGreen( void)    { return( CGColorMakeWithHexColor( CGHexColorMediumSpringGreen)); }
static inline CGColor   CGColorMakeMediumTurquoise( void)      { return( CGColorMakeWithHexColor( CGHexColorMediumTurquoise)); }
static inline CGColor   CGColorMakeMediumVioletred( void)      { return( CGColorMakeWithHexColor( CGHexColorMediumVioletRed)); }
static inline CGColor   CGColorMakeMidnightBlue( void)         { return( CGColorMakeWithHexColor( CGHexColorMidnightBlue)); }
static inline CGColor   CGColorMakeMintCream( void)            { return( CGColorMakeWithHexColor( CGHexColorMintCream)); }
static inline CGColor   CGColorMakeMistyRose( void)            { return( CGColorMakeWithHexColor( CGHexColorMistyRose)); }
static inline CGColor   CGColorMakeMoccasin( void)             { return( CGColorMakeWithHexColor( CGHexColorMoccasin)); }
static inline CGColor   CGColorMakeNavajoWhite( void)          { return( CGColorMakeWithHexColor( CGHexColorNavajoWhite)); }
static inline CGColor   CGColorMakeNavy( void)                 { return( CGColorMakeWithHexColor( CGHexColorNavy)); }
static inline CGColor   CGColorMakeOldLace( void)              { return( CGColorMakeWithHexColor( CGHexColorOldLace)); }
static inline CGColor   CGColorMakeOlive( void)                { return( CGColorMakeWithHexColor( CGHexColorOlive)); }
static inline CGColor   CGColorMakeOliveDrab( void)            { return( CGColorMakeWithHexColor( CGHexColorOliveDrab)); }
static inline CGColor   CGColorMakeOrange( void)               { return( CGColorMakeWithHexColor( CGHexColorOrange)); }
static inline CGColor   CGColorMakeOrangeRed( void)            { return( CGColorMakeWithHexColor( CGHexColorOrangeRed)); }
static inline CGColor   CGColorMakeOrchid( void)               { return( CGColorMakeWithHexColor( CGHexColorOrchid)); }
static inline CGColor   CGColorMakePaleGoldenrod( void)        { return( CGColorMakeWithHexColor( CGHexColorPaleGoldenrod)); }
static inline CGColor   CGColorMakePaleGreen( void)            { return( CGColorMakeWithHexColor( CGHexColorPaleGreen)); }
static inline CGColor   CGColorMakePaleTurquoise( void)        { return( CGColorMakeWithHexColor( CGHexColorPaleTurquoise)); }
static inline CGColor   CGColorMakePaleVioletRed( void)        { return( CGColorMakeWithHexColor( CGHexColorPaleVioletRed)); }
static inline CGColor   CGColorMakePapayaWhip( void)           { return( CGColorMakeWithHexColor( CGHexColorPapayaWhip)); }
static inline CGColor   CGColorMakePeachPuff( void)            { return( CGColorMakeWithHexColor( CGHexColorPeachPuff)); }
static inline CGColor   CGColorMakePeru( void)                 { return( CGColorMakeWithHexColor( CGHexColorPeru)); }
static inline CGColor   CGColorMakePink( void)                 { return( CGColorMakeWithHexColor( CGHexColorPink)); }
static inline CGColor   CGColorMakePlum( void)                 { return( CGColorMakeWithHexColor( CGHexColorPlum)); }
static inline CGColor   CGColorMakePowderBlue( void)           { return( CGColorMakeWithHexColor( CGHexColorPowderBlue)); }
static inline CGColor   CGColorMakePurple( void)               { return( CGColorMakeWithHexColor( CGHexColorPurple)); }
static inline CGColor   CGColorMakeRebeccaPurple( void)        { return( CGColorMakeWithHexColor( CGHexColorRebeccaPurple)); }
static inline CGColor   CGColorMakeRed( void)                  { return( CGColorMakeWithHexColor( CGHexColorRed)); }
static inline CGColor   CGColorMakeRosyBrown( void)            { return( CGColorMakeWithHexColor( CGHexColorRosyBrown)); }
static inline CGColor   CGColorMakeRoyalBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorRoyalBlue)); }
static inline CGColor   CGColorMakeSaddleBrown( void)          { return( CGColorMakeWithHexColor( CGHexColorSaddleBrown)); }
static inline CGColor   CGColorMakeSalmon( void)               { return( CGColorMakeWithHexColor( CGHexColorSalmon)); }
static inline CGColor   CGColorMakeSandyBrown( void)           { return( CGColorMakeWithHexColor( CGHexColorSandyBrown)); }
static inline CGColor   CGColorMakeSeaGreen( void)             { return( CGColorMakeWithHexColor( CGHexColorSeaGreen)); }
static inline CGColor   CGColorMakeSeashell( void)             { return( CGColorMakeWithHexColor( CGHexColorSeashell)); }
static inline CGColor   CGColorMakeSienna( void)               { return( CGColorMakeWithHexColor( CGHexColorSienna)); }
static inline CGColor   CGColorMakeSilver( void)               { return( CGColorMakeWithHexColor( CGHexColorSilver)); }
static inline CGColor   CGColorMakeSkyBlue( void)              { return( CGColorMakeWithHexColor( CGHexColorSkyBlue)); }
static inline CGColor   CGColorMakeSlateBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorSlateBlue)); }
static inline CGColor   CGColorMakeSlateGray( void)            { return( CGColorMakeWithHexColor( CGHexColorSlateGray)); }
static inline CGColor   CGColorMakeSnow( void)                 { return( CGColorMakeWithHexColor( CGHexColorSnow)); }
static inline CGColor   CGColorMakeSpringGreen( void)          { return( CGColorMakeWithHexColor( CGHexColorSpringGreen)); }
static inline CGColor   CGColorMakeSteelBlue( void)            { return( CGColorMakeWithHexColor( CGHexColorSteelBlue)); }
static inline CGColor   CGColorMakeTan( void)                  { return( CGColorMakeWithHexColor( CGHexColorTan)); }
static inline CGColor   CGColorMakeTeal( void)                 { return( CGColorMakeWithHexColor( CGHexColorTeal)); }
static inline CGColor   CGColorMakeThistle( void)              { return( CGColorMakeWithHexColor( CGHexColorThistle)); }
static inline CGColor   CGColorMakeTomato( void)               { return( CGColorMakeWithHexColor( CGHexColorTomato)); }
static inline CGColor   CGColorMakeTurquoise( void)            { return( CGColorMakeWithHexColor( CGHexColorTurquoise)); }
static inline CGColor   CGColorMakeViolet( void)               { return( CGColorMakeWithHexColor( CGHexColorViolet)); }
static inline CGColor   CGColorMakeWheat( void)                { return( CGColorMakeWithHexColor( CGHexColorWheat)); }
static inline CGColor   CGColorMakeWhite( void)                { return( CGColorMakeWithHexColor( CGHexColorWhite)); }
static inline CGColor   CGColorMakeWhiteSmoke( void)           { return( CGColorMakeWithHexColor( CGHexColorWhiteSmoke)); }
static inline CGColor   CGColorMakeYellow( void)               { return( CGColorMakeWithHexColor( CGHexColorYellow)); }
static inline CGColor   CGColorMakeYellowGreen( void)          { return( CGColorMakeWithHexColor( CGHexColorYellowGreen)); }


#define CGHexColorTransparent           0x00000000
#define CGHexColorClear                 0x00000000
#define CGHexColorPersianBlue           0x005ca9ff

#define CGColorDataTransparent          CGColorDataWithHexColor( 0x00000000)
#define CGColorDataClear                CGColorDataWithHexColor( 0x00000000)
#define CGColorDataPersianBlue          CGColorDataWithHexColor( 0x005ca9ff)

static inline CGColor   CGColorMakeTransparent( void)         { return( CGColorMakeWithHexColor( CGHexColorTransparent)); }
static inline CGColor   CGColorMakeClear ( void)              { return( CGColorMakeWithHexColor( CGHexColorClear)); }
static inline CGColor   CGColorMakePersianBlue( void)         { return( CGColorMakeWithHexColor( CGHexColorPersianBlue)); }


#define CGHexColorAlizarinCrimson      0x4e1500ff
#define CGHexColorBrightRed            0xdb0000ff
#define CGHexColorCadmiumYellow        0xffec00ff
#define CGHexColorDarkSienna           0x5f2e1fff
#define CGHexColorIndianYellow         0xffb800ff
#define CGHexColorMidnightBlack        0x000000ff
#define CGHexColorPhthaloBlue          0x0c0040ff
#define CGHexColorPhthaloGreen         0x102e3cff
#define CGHexColorPrussianBlue         0x021e44ff
#define CGHexColorSapGreen             0x0a3410ff
#define CGHexColorTitaniumWhite        0xffffffff
#define CGHexColorVanDykeBrown         0x221b15ff
#define CGHexColorYellowOchre          0xc79b00ff

#define CGColorDataAlizarinCrimson      CGColorDataWithHexColor( CGHexColorAlizarinCrimson)
#define CGColorDataBrightRed            CGColorDataWithHexColor( CGHexColorBrightRed)
#define CGColorDataCadmiumYellow        CGColorDataWithHexColor( CGHexColorCadmiumYellow)
#define CGColorDataDarkSienna           CGColorDataWithHexColor( CGHexColorDarkSienna)
#define CGColorDataIndianYellow         CGColorDataWithHexColor( CGHexColorIndianYellow)
#define CGColorDataMidnightBlack        CGColorDataWithHexColor( CGHexColorMidnightBlack)
#define CGColorDataPhthaloBlue          CGColorDataWithHexColor( CGHexColorPhthaloBlue)
#define CGColorDataPhthaloGreen         CGColorDataWithHexColor( CGHexColorPhthaloGreen)
#define CGColorDataPrussianBlue         CGColorDataWithHexColor( CGHexColorPrussianBlue)
#define CGColorDataSapGreen             CGColorDataWithHexColor( CGHexColorSapGreen)
#define CGColorDataTitaniumWhite        CGColorDataWithHexColor( CGHexColorTitaniumWhite)
#define CGColorDataVanDykeBrown         CGColorDataWithHexColor( CGHexColorVanDykeBrown)
#define CGColorDataYellowOchre          CGColorDataWithHexColor( CGHexColorYellowOchre)

static inline CGColor   CGColorMakeAlizarinCrimson( void)      { return( CGColorMakeWithHexColor( CGHexColorAlizarinCrimson)); }
static inline CGColor   CGColorMakeBrightRed( void)            { return( CGColorMakeWithHexColor( CGHexColorBrightRed)); }
static inline CGColor   CGColorMakeCadmiumYellow( void)        { return( CGColorMakeWithHexColor( CGHexColorCadmiumYellow)); }
static inline CGColor   CGColorMakeDarkSienna( void)           { return( CGColorMakeWithHexColor( CGHexColorDarkSienna)); }
static inline CGColor   CGColorMakeIndianYellow( void)         { return( CGColorMakeWithHexColor( CGHexColorIndianYellow)); }
static inline CGColor   CGColorMakeMidnightBlack( void)        { return( CGColorMakeWithHexColor( CGHexColorMidnightBlack)); }
static inline CGColor   CGColorMakePhthaloBlue( void)          { return( CGColorMakeWithHexColor( CGHexColorPhthaloBlue)); }
static inline CGColor   CGColorMakePhthaloGreen( void)         { return( CGColorMakeWithHexColor( CGHexColorPhthaloGreen)); }
static inline CGColor   CGColorMakePrussianBlue( void)         { return( CGColorMakeWithHexColor( CGHexColorPrussianBlue)); }
static inline CGColor   CGColorMakeSapGreen( void)             { return( CGColorMakeWithHexColor( CGHexColorSapGreen)); }
static inline CGColor   CGColorMakeTitaniumWhite( void)        { return( CGColorMakeWithHexColor( CGHexColorTitaniumWhite)); }
static inline CGColor   CGColorMakeVanDykeBrown( void)         { return( CGColorMakeWithHexColor( CGHexColorVanDykeBrown)); }
static inline CGColor   CGColorMakeYellowOchre( void)          { return( CGColorMakeWithHexColor( CGHexColorYellowOchre)); }



// TODO: Crayon ColorNames?
//
// Carnation Pink    #FFAACC
// Cerulean          #1DACD6
// Dandelion         #FED85D
// Scarlet           #FC2847
// YellowOrange      #FFAE42
// Sizzling Red   Red Salsa   Tart Orange    Orange Soda
// #FF3855  #FD3A4A  #FB4D46  #FA5B3D
// Bright Yellow  Yellow Sunshine   Slimy Green    Green Lizard
// #FFAA1D  #FFF700  #299617  #A7F432
// Denim Blue  Blue Jeans  Plump Purple   Purple Plum
// #2243B6  #5DADEC  #5946B2  #9C51B6
// Sweet Brown    Brown Sugar    Eerie Black    Black Shadows
// #A83731  #AF6E4D  #1B1B1B  #BFAFB2
// Mango Tango    #E77200
// Robin's Egg Blue  #00CCCC
// Violet Red  #F7468A
// Tickle Me Pink    #FC80A5
// Red Orange  #FF681F
// Chestnut    #B94E48
// Tan   #D99A6C
// Antique Gray   #9F9F9F
// Apple Orchard  #BF3F3F
// Berry Parfait  #A43482
// Black Pearl    #3A3A3A
// Bubble Gum  #DF9ACA
// Butternut Squash  #E74F00
// Caribbean Sea  #67CD95
// Cloudy Sky  #548CD0
// Hot Cocoa   #8F482F
// Iridescent Indigo    #3C32CD
// Lavender Silk  #6B4D82
// Leafy Canopy   #94DDCB
// Liquid Gold    #FFD966
// Mango Purée    #FF6137
// Moonlit Pond   #4F2CD0
// Ocean Foam  #62C9D3
// Orange Peel    #FF8021
// Pesto    #5F7B4A
// Pink Luster    #FFB2E7
// Red Satin   #9F3434
// Sea Glass   #C4EA7F
// Shooting Star  #FFFF65
// Snow Drift  #F3F3F3
// Sunset Shimmer    #F79015


// Color that is common, but not part of any "set" I know about

#define CGHexColorPapaya    0xE56717ff
#define CGColorDataPapaya   CGColorDataWithHexColor( CGHexColorPapaya)
static inline CGColor       CGColorMakePapaya( void)
{
   return( CGColorMakeWithHexColor( CGHexColorPapaya));
}

#endif
