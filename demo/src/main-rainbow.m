#define _GNU_SOURCE

#import "import-private.h"

enum ColorModel
{
   RGB,
   HSL,
   HSV
};

#define SPACE  10
#define WIDTH  120

static void   drawGridInRect( CGContext  *context, CGRect rect)
{
#define B   { 0xF8, 0xF8, 0xF8, 0x7F } // notice the alpha
#define G   { 0xC2, 0xC2, 0xC2, 0x7F }
   static uint8_t   imagedata[ 8][ 8][ 4] =
   {
       { B, B, B, B,  G, G, G, G },
       { B, B, B, B,  G, G, G, G },
       { B, B, B, B,  G, G, G, G },
       { B, B, B, B,  G, G, G, G },

       { G, G, G, G,  B, B, B, B },
       { G, G, G, G,  B, B, B, B },
       { G, G, G, G,  B, B, B, B },
       { G, G, G, G,  B, B, B, B },
   };
   static MulleUIResourceStorageKeyDefine( grid);

   CGImage   *image;

   image = [context imageWithRGBABytes:imagedata
                            bitmapSize:CGPixelSizeMake( 8, 8)
                          textureFlags:CGImageFlagRepeatX|CGImageFlagRepeatY
                        nameUTF8String:NULL
                           resourceKey:MulleUIResourceStorageKey( grid)];
   [image drawRect:rect
           options:NULL
           context:context];
}


static BOOL   drawStuff( CGGraphicsLayer *layer, CGContext *context)
{
   CGRect              canvas;
   CGRect              rect;
   CACircle            circle;
   CACircle            gradientCircle;
   CACircle            nextCircle;
   CGGradient          *gradient;
   CGPaint             *paint;
   NSUInteger          i;
   NSUInteger          n;
   CGFloat             alpha;
   CGFloat             factor;
   CGFloat             strip;
   CGFloat             width;
   static CGColor      colors[] =
   {
      CGColorDataRed,
      CGColorDataOrange,
      CGColorDataYellow,
      CGColorDataLime,
      CGColorDataBlue,
      CGColorDataIndigo,
      CGColorDataViolet
   };

   n      = sizeof( colors) / sizeof( CGColor) - 1;
   factor = CGContextGetBackAndForthAnimationFactor( context, 60);

   canvas = [layer canvas];


   CGContextFillRectWithColor( context, canvas, CGColorMakeBlack());

   /* 1 */
   CGContextSave( context);
   {
      alpha = 0.5 + 0.05 * factor;
      CGContextGlobalCompositeOperation( context, CGCompositeOperationLighter);
      gradient = [CGGradient gradientWithStartColor:CGColorBySettingAlpha( CGColorMakeRed(), alpha)
                                           endColor:CGColorBySettingAlpha( CGColorMakeBlack(), alpha)
                                           rotation:0.125];
      CGContextFillRectWithPaintable( context, canvas, gradient);
      gradient = [CGGradient gradientWithStartColor:CGColorBySettingAlpha( CGColorMakeLimeGreen(), alpha)
                                           endColor:CGColorBySettingAlpha( CGColorMakeBlack(), alpha)
                                           rotation:0.125 + 0.25];
      CGContextFillRectWithPaintable( context, canvas, gradient);
      gradient = [CGGradient gradientWithStartColor:CGColorBySettingAlpha( CGColorMakeBlue(), alpha)
                                           endColor:CGColorBySettingAlpha( CGColorMakeBlack(), alpha)
                                           rotation:0.75];
      CGContextFillRectWithPaintable( context, canvas, gradient);

      /* 2 */
      drawGridInRect( context, canvas);
   }
   CGContextRestore( context);


   /* 3 */
   rect   = CGRectInset( canvas, SPACE, SPACE);
   circle = CACircleMakeWithCenterAndRadius( CGRectGetBottom( rect), rect.size.width / 2 + (8.0 * factor));
   width  = (CGFloat) WIDTH - (8.0 * factor);
   strip  = (CGFloat) width / n;

   CGContextSave( context);
   for( i = 0; i < n; i++)
   {
      nextCircle     = CACircleInset( circle, strip);
      gradientCircle = CACircleMakeWithCenterAndRadius( CGPointMake( circle.center.x,
                                                  circle.center.y - strip / 6.0 * factor),
                                     circle.radius);
      gradient       = [CGGradient radialGradientWithCircle:gradientCircle
                                                      color:colors[ i + 1]
                                                innerRadius:nextCircle.radius
                                                 innerColor:colors[ i]];
      paint          = [gradient transparentPaint:0.25 + 0.5 * factor];

      CGContextBeginPath( context);
      CGContextArcFromAngleToAngle( context, nextCircle, CAAngleWest, CAAngleEast, CARotationDirectionClockWise);

      // need a little overlap to smudge alias uglies..
      if( i != 0)
         circle = CACircleExtrude( circle, 0.1);
      CGContextArcFromAngleToAngle( context, circle, CAAngleEast, CAAngleWest, CARotationDirectionCounterClockWise);

      CGContextFillPaintable( context, paint);

      circle = nextCircle;
   }
   CGContextRestore( context);
   return( YES);
}


int   main( int argc, char *argv[])
{
   return( UIApplicationRunDrawCallbackHz( (CGGraphicsLayerDrawCallback_t *) drawStuff,
                                           CGSizeMake( 640, 400),
                                           NULL, 
                                           60.0f));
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
