#define _GNU_SOURCE

#import "import-private.h"



#define COLUMNS   8


static BOOL   drawStuff( CGGraphicsLayer *layer, CGContext *context)
{
   CGRect              canvas;
   CGRect              square;
   CGRect              columns[ COLUMNS];
   NSUInteger          i;
   NSUInteger          x, y;
   CGRect              rect;
   CGColor             color;
   NSUInteger          n;
   NSUInteger          nRows;
   float               luminance;

   canvas = [layer canvas];
   canvas = MulleEdgeInsetsInsetRect( MulleEdgeInsetsMake( 14, 14, 14, 14), canvas);

   CGRectPartitionHorizontally( canvas, 2.0, COLUMNS, columns);

   n = CGHexColorCommonNameTableSize;

   nRows = (n + (COLUMNS - 1)) / COLUMNS;
   mulle_flexarray_do( grid, CGRect, 16, nRows * COLUMNS)
   {
      for( i = 0; i < COLUMNS; i++)
         CGRectPartitionVertically( columns[ i], 2.0, nRows, &grid[ nRows * i]);

      [context useFontWithNameUTF8String:"sans"];

      CGContextFontSize( context, 11);
      CGContextCombinedTextAlignment( context, CGTextAlignCenter | CGTextAlignBottom);

      i  = 0;
      for( y = 0; y < nRows; y++)
      {
         for( x = 0; x < COLUMNS; x++)
         {
            if( i < n)
            {
               rect   = grid[ x * nRows + y];   // sic

               square = rect; // CGSizePlaceInRectWithAspectCorrection( CGSizeMake( 1, 1), rect, NO);
               color  = CGColorMakeWithNameAtIndex( i);

               CGContextBeginPath( context);
               CGContextRect( context, square);
               CGContextFillColor( context, color);
               CGContextFill( context);
            }
            ++i;
         }
      }

      i  = 0;
      for( y = 0; y < nRows; y++)
      {
         for( x = 0; x < COLUMNS; x++)
         {
            if( i < n)
            {
               rect   = grid[ x * nRows + y];   // sic

               square = rect; // CGSizePlaceInRectWithAspectCorrection( CGSizeMake( 1, 1), rect, NO);
               color  = CGColorMakeWithNameAtIndex( i);

               luminance = CGColorGetGray( color);
               fprintf( stderr, "%s: %g %s\n", CGColorNameAtIndex( i), luminance, CGColorUTF8String( color));

               if( luminance > 0.33)
                  CGContextTextColor( context, [UIColor blackColor]);
               else
                  CGContextTextColor( context, [UIColor whiteColor]);
               CGContextTextBackgroundColor( context, color);

               CGContextText( context, CGPointMake( CGRectGetMidX( rect), CGRectGetMaxY( rect) - 2), CGColorNameAtIndex( i), 0);
            }
            ++i;
         }
      }
   }
   return( YES);
}


int   main( int argc, char *argv[])
{
   return( UIApplicationRunDrawCallbackHz( (CGGraphicsLayerDrawCallback_t *) drawStuff,
                                           CGSizeMake( 800, 600),
                                           NULL, 
                                           0.0f));
}




//
//                           ,╓≤æKª╨╙╙▓█D"╙╙╙*╨¥W▄╓,
//                      ╓▄ª╙└╧▓        █           ⁿ▓▓ª╦w
//                  ╓#╜^*█⌐   `╕       █           ╓▌    `╙%w
//               ╓ΦΓ      █    ╙⌐     ,█,,,Φ      ╓▌         ╙¥▄
//            ,▄▀ █▄       █µ,╓╝,╓≤╗≡≡ª╨╨╨¥≡∞╗w╓,ª█,  ,       ]▄▀V,
//          ,Φ└   ║"▀▄     ,▄▀╨"                 "╙¥▓▓       ▄▀  º▄¥,
//        ,#▌Φ▓▄╓  Φ `█Q▄M╙                           ╙¥▄ ,▄▀ ╙▄⌐`  `Φ
//       ▄▀   `V,"▀▀¼╓╩└                                 ╙¥▓╗ ,       ╙▄
//      Φ       `¥═▄▀                            ╒          ▀▄          ▓
//    .▓         ╓▓]V▄H       ▓                 ,Å            ▀,         ▀
//    █      ,-ª▓╛  `██▀½      "▄  ,╓╓╓╓;╓▄▄▄▄╗▄█,             ╙▄         ▀
//   █  `██▄   ▓. - Φ█═.~     ,≤█▄▀-      `   █└"▀▀▀▀▄╓╓╓╓       ▌    ██▄, █
//  ║⌐  " ▀   ▓╨⌐   }▀`      ,█  `           █      .█▀▄▄███▄     ▌  ` ▀    ▌
//  ▌        ▐M A   '┴      ▌                ▀        ╙█▌████▌    ╙▄        ║⌐
// ║⌐        █⌐'║▄ Γr2«    ║▀                 ▄▄▄      ╙▌▄███      █         ▌
// █]     ,▄▐H  ██████═ª  ╓` ▄█▀▀▀▀█▄        ████     ╓███` `╙╙║█  ▐H        █
// █ "% ,▄▀ ║░╠K█═╣███^   ╛╓█▀      ▐█         ,╓╓═ª╙└   █      ╙█▄▐▌▓######▌╫
// █║▄▄▄█▄▄▄║H:  "╙▀███▄╓▄,█▌╓▄,,▄∩  ██p$ΦΦ▀▀▀▀▀ΦΦΦR≡≥▄╓ ║▄       ╙j▌` ▄▀╙╗ `╫
// █"      ╙▐H-═M ▄███████¥█H "^╙    '█, ,«^``     `     ║▌        ▐M▄▀    "Φ█
// ║        !█▄▄████≤═^`╓█ █▌╓▀╦▄▀█   ╙█⌐               ╓█▌        ▓ `       █
//  ▌      ,▄██╫██ ▄█═╜" █▌▐█╣Hj⌐ █    █▌╙¥w,           ██▄       ╓▌        ▐M
//  ╢"▄▄#▀▀╙╟█Ü███▀`▀█  ║██J█▄▌jH █    ██    ╙▀W▄;    ,██  `╙w,   █▄     ,╓ █
//   █╙     ▐███▌▀█w ▀█ ╠██████j▌║█▌   ▀██▄       `╙▓██▀w,     ╙╗█'`"▀█▀╙"`║`
//   ╙▌     Φ████████▄██ ███████████    ═██▀W▄,   ╓█▀└         ╓▀ "    ╙▄ ╓▀
//    ╙▄     ╙▀███╙█▄▐██▄,╙▀█████▄▀▄▀▄   ,█M╗ ▀▄██▀╙""*ⁿ═─≈-,,▄▌,        ▄▀
//     `▌╙µ,▄Φ▀x███▄██████████▀V███▀╙└ ,▄#▌████▀`"*«,      .█▀▄▀▄,      ▄╛
//       ▀Ö█  ;▓████████▄▄█▀▄╙W "V▄██▀▀│▄███▀└ ▀╦     "*═╥▄▀ ║,  ║▀▄  ,▓
//        ╙W▀ '█████╨▀▀█████████   "▀▀████└      ╙▄   ,▄▀'   `▀▀╣H ▐▀▄▀
//          ╙▄  ▀▀Γ╓▌  ▄▀ⁿ`╙▀███      ██▌         ╓█R▀▄A█        ▀▀▄▀
//            ╙W,Φ╙  ║█        ▄╙╙ª%≡╦██≤≤╗╗≡≡╜▀▀   ╣▌   █╕     ,▄▀
//              `▀▄M█┘        ║▀▌   ╫"    *Φ▄  █       Φ` ▀▌, ▄M╙
//                 "▀╦,       M ╙▌  ▀       `█W▐▌       wæQ▄▀╙
//                     ╙▀W╥,╓╣   ╙█║        ╫M  █    ,╓▄╝╙`
//                          ╙╙▀%▄▄▄▌,≤▄_▄≡,▐▓▓▄▄#ª▀"`
