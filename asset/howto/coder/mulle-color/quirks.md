<!-- Keywords: lossy, clamping, hue wrap, assertions, OKLab experimental -->

# Quirks

## Range assertions in debug only

`CGColorMake`, `CGColorMakeWithRGBA`, `CGColorMakeWithRGB`, and all byte-companion functions assert `[0.0, 1.0]` per component (`src/CGColor.h:82-86`). These assertions are stripped in release builds. Validate untrusted input yourself.

## Lossy model round-trips

RGB → HSL → RGB and RGB → HSV → RGB do **not** produce the original value. The header at `src/CGColor.h:417-421` states: *"Lossless back and forth conversion between RGBA and HSBA is not possible."* Store the final color in RGBA; use HSB/HSL/HSV only for manipulation, then convert back once.

## Hue wraparound — 1.0 equals 0.0

All HS* creation functions treat hue `1.0` as identical to hue `0.0` (red). The `CGHSBAComponentsPrepareForInterpolation` function handles this by adjusting start/end hues when the distance crosses the 0.5 threshold (`src/CGColorDiff.h:98-108`). Without calling this prep function, interpolation across red can produce a full 360° spin through all hues.

## Alpha for transparency/opacity is thresholded

`CGAlphaIsTransparent` and `CGAlphaIsOpaque` use bit-depth-based thresholds (default 16-bit), **not** exact `0.0` / `1.0` comparisons. At 16-bit depth, alpha `< 0.5/65536` is transparent; alpha `≥ 1.0 - 0.5/65536` is opaque (`src/CGColor.h:530-531, 547-548`).

## HSB component clamping differs from HSV

HSB clamps saturation and brightness to `[0.0, 1.0]` and wraps negative hues via `fmodf` with absolute value. HSV clamps h via `fmodf` but **does not** clamp sat/value (`src/CGColor.h:274-277` comment). When animated values can overshoot, prefer HSB — it handles overshoot gracefully for animation.

## Color equality is memcmp

`CGColorEqualToColor` uses exact bitwise `memcmp` over 16 bytes (`src/CGColor.h:607-608`). Slightly different float paths (e.g., `0.0` vs `-0.0`, or different rounding from RGB→HSL→RGB) will produce inequality even if colors appear identical.

## OKLab is experimental

`src/CGColor.h:298-299` marks OKLab as `// TODO: this is experimental, not sure if 100% correct`. Round-trips are lossy and outputs outside `[0, 1]` are clamped. Only use if you understand OKLab limitations.

## CGColorDiff is the same size as CGColor

`CGColorDiff` has identical 16-byte layout to `CGColor` (`src/CGColorDiff.h:13-16`). The union `CGColorOrColorDiff` exploits this. The file asserts `sizeof(CGColor) == sizeof(CGColorDiff)` at `src/CGColorDiff.h:35`.

## Interpolation clamps x

`CGColorInterpolate` and `CGColorInterpolateAdditive` clamp `x` to `[0.0, 1.0]` (`src/CGColorDiff.h` implementation). Do not pass values outside this range expecting extrapolation.

## Named color lookup is a linear search

`CGColorMakeWithUTF8String` delegates to `CGHexColorMakeWithCommonName` which does an O(n) linear scan of ~147 names (`src/CGColorNames.h:11`). Cache results for repeated lookups.

## No memory management

`CGColor` is a value type (16 bytes, 4 floats). Do not call free, retain, or release on it. Pass by value.
