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
                          textureFlags:NVG_IMAGE_REPEATX|NVG_IMAGE_REPEATY
                        nameUTF8String:NULL
                           resourceKey:MulleUIResourceStorageKey( grid)];
   [image drawRect:rect
           options:NULL
           context:context];
}


static BOOL   drawStuff( CGGraphicsLayer *layer, CGContext *context)
{
   struct NVGcontext   *vg;
   CGRect              canvas;
   CGRect              rect;
   struct NVGpaint     paint;
   CACircle            circle;
   CACircle            gradientCircle;
   CACircle            nextCircle;
   CGGradient          *gradient;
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

   n      = sizeof( colors) / sizeof(NVGcolor) - 1;
   factor = CGContextGetBackAndForthAnimationFactor( context, 60);

   vg     = CGContextGetNVGContext( context);
   canvas = [layer canvas];


   mvgFillRectWithColor( vg, canvas, CGColorMakeBlack());

   /* 1 */
   mvgSave( vg);
   {
      alpha = 0.5 + 0.05 * factor;
      mvgGlobalCompositeOperation( vg, NVG_LIGHTER);
      gradient = [CGGradient gradientWithStartColor:CGColorBySettingAlpha( CGColorMakeRed(), alpha)
                                           endColor:CGColorBySettingAlpha( CGColorMakeBlack(), alpha)
                                           rotation:0.125];
      mvgFillRectWithGradient( vg, canvas, gradient);
      gradient = [CGGradient gradientWithStartColor:CGColorBySettingAlpha( CGColorMakeLimeGreen(), alpha)
                                           endColor:CGColorBySettingAlpha( CGColorMakeBlack(), alpha)
                                           rotation:0.125 + 0.25];
      mvgFillRectWithGradient( vg, canvas, gradient);
      gradient = [CGGradient gradientWithStartColor:CGColorBySettingAlpha( CGColorMakeBlue(), alpha)
                                           endColor:CGColorBySettingAlpha( CGColorMakeBlack(), alpha)
                                           rotation:0.75];
      mvgFillRectWithGradient( vg, canvas, gradient);

      /* 2 */
      drawGridInRect( context, canvas);
   }
   mvgRestore( vg);


   /* 3 */
   rect   = CGRectInset( canvas, SPACE, SPACE);
   circle = CACircleMakeWithPointAndRadius( CGRectGetBottom( rect), rect.size.width / 2 + (8.0 * factor));
   width  = (CGFloat) WIDTH - (8.0 * factor);
   strip  = (CGFloat) width / n;

   mvgSave( vg);
   for( i = 0; i < n; i++)
   {
      nextCircle     = CACircleInset( circle, strip);
      gradient       = [CGGradient gradientWithStartColor:colors[ i]
                                                 endColor:colors[ i + 1]];
      gradient       = [gradient transparentGradient:0.25 + 0.5 * factor];
      gradientCircle = CACircleMakeWithPointAndRadius( CGPointMake( circle.center.x,
                                                  circle.center.y - strip / 6.0 * factor),
                                     circle.radius);
      paint          = [gradient radialGradientNVGpaintWithCircle:gradientCircle
                                                      innerRadius:nextCircle.radius
                                                       NVGcontext:vg];

      mvgBeginPath( vg);
      mvgArc( vg, nextCircle, CAAngleWest, CAAngleEast, NVG_CW);

      // need a little overlap to smudge alias uglies..
      if( i != 0)
         circle = CACircleExtrude( circle, 0.1);
      mvgArc( vg, circle, CAAngleEast, CAAngleWest, NVG_CCW);

      mvgFillPaint( vg, paint);
      mvgFill( vg);

      circle = nextCircle;
   }
   mvgRestore( vg);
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
