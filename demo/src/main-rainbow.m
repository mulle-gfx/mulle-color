#define _GNU_SOURCE

#import "import-private.h"


static CGRect  CGRectGetLeftHalfRect( CGRect rect)
{
   return( CGRectMake( rect.origin.x, rect.origin.y, rect.size.width / 2.0f, rect.size.height));
}


static CGRect  CGRectGetRightHalfRect( CGRect rect)
{
   return( CGRectMake( rect.origin.x + rect.size.width / 2.0f, rect.origin.y, rect.size.width / 2.0f, rect.size.height));
}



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
#define B   { 0xF8, 0xF8, 0xF8, 0xFF }
#define G   { 0xC2, 0xC2, 0xC2, 0xFF }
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
   CGImage   *image;

   image = [[[CGImage alloc] initWithRGBABytes:imagedata
                                    bitmapSize:MulleIntegerSizeMake( 8, 8)
                                  textureFlags:NVG_IMAGE_REPEATX|NVG_IMAGE_REPEATY
                                       context:context] autorelease];
   [image drawRect:rect
           options:NULL
           context:context];
}





static void   drawStuff( CALayer *layer, CGContext *context)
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

   drawGridInRect( context, canvas);

   rect   = CGRectInset( canvas, SPACE, SPACE);
   circle = CACircleMake( CGRectGetBottomPoint( rect), rect.size.width / 2 + (8.0 * factor));
   width  = (CGFloat) WIDTH - (8.0 * factor);
   strip  = (CGFloat) width / n;

   mvgSave( vg);
   for( i = 0; i < n; i++)
   {
      nextCircle = CACircleInset( circle, strip);

      gradient = [CGGradient gradientWithStartColor:colors[ i]
                                           endColor:colors[ i + 1]];
      gradient = [gradient transparentGradient:0.666 + 0.333 * factor];
      gradientCircle = CACircleMake( CGPointMake( circle.center.x,
                                                  circle.center.y - strip / 6.0 * factor),
                                     circle.radius);
      paint = [gradient radialGradientNVGpaintWithCircle:gradientCircle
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
}


int   main( int argc, char *argv[])
{
   return( UIApplicationRunDrawCallbackHz( (CALayerDrawCallback_t *) drawStuff,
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
