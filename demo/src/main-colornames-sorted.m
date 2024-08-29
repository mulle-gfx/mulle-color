#define _GNU_SOURCE

#import "import-private.h"



#define COLUMNS   8


static int   compare_color( const void *a, const void *b)
{
   return( CGColorCompare( *(CGColor *) a, *(CGColor *) b));
}


static BOOL   drawStuff( CGGraphicsLayer *layer, CGContext *context)
{
   struct NVGcontext   *vg;
   CGRect              canvas;
   CGRect              square;
   CGRect              columns[ COLUMNS];
   NSUInteger          i;
   NSUInteger          x, y;
   CGRect              rect;
   CGColor             color;
   NSUInteger          n;
   NSUInteger          nRows;
   float               gray;
   char                *name;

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

         vg = CGContextGetNVGContext( context);
         nvgFontSize( vg, 11);
         nvgTextAlign( vg, NVG_ALIGN_CENTER | NVG_ALIGN_BOTTOM);

         i  = 0;
         for( y = 0; y < nRows; y++)
         {
            for( x = 0; x < COLUMNS; x++)
            {
               if( i < n)
               {
                  rect   = grid[ x * nRows + y];   // sic
                  square = rect; // CGSizePlaceInRectWithAspectCorrection( CGSizeMake( 1, 1), rect, NO);
                  color  = colors[ i];

                  nvgBeginPath( vg);
                  nvgRect( vg, square.origin.x, square.origin.y, square.size.width, square.size.height);
                  nvgFillColor( vg, color);
                  nvgFill( vg);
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
                  color  = colors[ i];
                  name   = CGColorUTF8String( color);
                  name   = name ? name : CGColorUTF8String( color);

                  gray = CGColorGetGray( color);
                  fprintf( stderr, "%s: %g %s\n", name, gray, CGColorUTF8String( color));

                  if( gray > 0.33)
                     nvgTextColor( vg, [UIColor blackColor]);
                  else
                     nvgTextColor( vg, [UIColor whiteColor]);
                  nvgTextBackgroundColor( vg, color);

                  nvgText( vg, CGRectGetMidX( rect), CGRectGetMaxY( rect) -2, name, NULL);
               }
               ++i;
            }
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
