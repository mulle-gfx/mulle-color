#define _GNU_SOURCE

#import "import-private.h"



#define COLUMNS   8


static int   compare_color( const void *a, const void *b)
{
   float  aGray;
   float  bGray;

   aGray = CGColorGetGray( *(CGColor *) a);
   bGray = CGColorGetGray( *(CGColor *) b);
   if( aGray == bGray)
      return( memcmp( a, b, sizeof( CGColor)));
   return( aGray < bGray ? -1 : +1);
}


static BOOL   drawStuff( CGGraphicsLayer *layer, CGContext *context)
{
   CGRect              canvas;
   CGRect              columns[ COLUMNS];
   NSUInteger          i;
   NSUInteger          x, y;
   CGRect              rect;
   CGColor             color;
   NSUInteger          n;
   NSUInteger          nRows;
   char                buf[ 64];
   float               gray;

   canvas = [layer canvas];
   canvas = MulleEdgeInsetsInsetRect( MulleEdgeInsetsMake( 14, 14, 14, 14), canvas);

   n = CGHexColorCommonNameTableSize;
   mulle_flexarray_do( colors, CGColor, 16, n)
   {
      for( i = 0; i < n; i++)
         colors[ i] = CGColorMakeWithNameAtIndex( i);

      qsort( colors,
             n,
             sizeof( CGColor),
             (int (*)(const void *, const void *)) compare_color);

      CGRectPartitionHorizontally( canvas, 2.0, COLUMNS, columns);

      nRows = (n + (COLUMNS - 1)) / COLUMNS;
      mulle_flexarray_do( grid, CGRect, 16, nRows * COLUMNS)
      {
         for( i = 0; i < COLUMNS; i++)
            CGRectPartitionVertically( columns[ i], 2.0, nRows, &grid[ nRows * i]);

         [context useFontWithNameUTF8String:"sans"];

         CGContextFontSize( context, 11);
         CGContextCombinedTextAlignment( context, CGTextAlignRight | CGTextAlignBottom);

         CGContextShapeAntiAlias( context, 0);
         i  = 0;
         for( y = 0; y < nRows; y++)
         {
            for( x = 0; x < COLUMNS; x++)
            {
               if( i < n)
               {
                  rect   = grid[ x * nRows + y];   // sic
                  color  = colors[ i];

                  CGContextBeginPath( context);
                  CGContextMoveTo( context, CGPointMake( rect.origin.x, rect.origin.y));
                  CGContextLineTo( context, CGPointMake( rect.origin.x, CGRectGetMaxY( rect)));
                  CGContextLineTo( context, CGPointMake( CGRectGetMaxX( rect), CGRectGetMinY( rect)));
                  CGContextClosePath( context);
                  CGContextFillColor( context, color);
                  CGContextFill( context);

                  CGContextBeginPath( context);
                  CGContextMoveTo( context, CGPointMake( rect.origin.x, CGRectGetMaxY( rect)));
                  CGContextLineTo( context, CGPointMake( CGRectGetMaxX( rect), CGRectGetMaxY( rect)));
                  CGContextLineTo( context, CGPointMake( CGRectGetMaxX( rect), CGRectGetMinY( rect)));
                  CGContextClosePath( context);
                  gray = CGColorGetGray( color);
                  CGContextFillColor( context, CGColorMakeWithGray( gray));
                  CGContextFill( context);

                  if( gray > 0.33)
                     CGContextTextColor( context, [UIColor blackColor]);
                  else
                     CGContextTextColor( context, [UIColor whiteColor]);
                  CGContextTextBackgroundColor( context, CGColorMakeWithGray( gray));

                  sprintf( buf, "%.3f", gray);
                  CGContextText( context, CGPointMake( CGRectGetMaxX( rect) - 2, CGRectGetMaxY( rect) - 2), buf, 0);
               }
               ++i;
            }
         }
         CGContextShapeAntiAlias( context, 1);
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
