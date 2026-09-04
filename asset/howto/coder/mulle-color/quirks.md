<!-- Keywords: lossy, clamping, hue wrap, assertions, OKLab, sRGB, luminance, premultiplied -->

# Quirks

## Color model: gamma-encoded sRGB with straight alpha

`CGColor` stores gamma-encoded (non-linear) sRGB with **straight** (non-premultiplied) alpha. This matches UIColor, nanovg's public API, and CSS hex notation (`#ff8844`).

- **nanovg premultiplies internally** at the shader-uniform boundary. Do not feed it premultiplied colors.
- **HSL/HSV/HSB** operations work in gamma space — matching CSS and design tools. `CGColorDim` behaves like CSS `brightness()`.
- **Functions requiring linear light** (OKLab, `CGColorGetLuminance`, `CGColorGetContrastRatio`) linearize and re-encode internally. The stored representation never changes.
- **GPU blending** happens in gamma space (no `GL_FRAMEBUFFER_SRGB`). CPU compositing (when added) will match.
- **Extended range / P3 is not supported.** Components are clamped to `[0.0, 1.0]`.

## CGColorGetGray vs CGColorGetLuminance

`CGColorGetGray` applies Rec. 709 coefficients directly to the gamma-encoded values and scales by alpha. This is a cheap **luma** (Y') — suitable for sorting, quick thresholding, and compatibility with older code.

`CGColorGetLuminance` linearizes all three channels first, then applies Rec. 709 coefficients. The result is proper **relative luminance** (Y) as defined by WCAG 2.x and IEC 61966-2-1. Use it for:
- WCAG contrast ratio calculations
- `CGColorSuggestTextColor` (which uses it internally)
- Any comparison where "lighter" must mean "more photons"

## Range assertions in debug only

`CGColorMake`, `CGColorMakeWithRGBA`, `CGColorMakeWithRGB`, and all byte-companion functions assert `[0.0, 1.0]` per component (`src/CGColor.h:82-86`). These assertions are stripped in release builds. Validate untrusted input yourself.

## Lossy model round-trips

RGB → HSL → RGB and RGB → HSV → RGB do **not** produce the original value. The header at `src/CGColor.h:417-421` states: *"Lossless back and forth conversion between RGBA and HSBA is not possible."* Store the final color in RGBA; use HSB/HSL/HSV only for manipulation, then convert back once.

## Hue wraparound — 1.0 equals 0.0

All HS* creation functions treat hue `1.0` as identical to hue `0.0` (red). The `CGHSBAComponentsPrepareForInterpolation` function handles this by adjusting start/end hues when the distance crosses the 0.5 threshold (`src/CGColorDiff.h:98-108`). Without calling this prep function, interpolation across red can produce a full 360° spin through all hues.

## Alpha for transparency/opacity is thresholded

`CGAlphaIsTransparent` and `CGAlphaIsOpaque` use bit-depth-based thresholds (default 16-bit), **not** exact `0.0` / `1.0` comparisons. At 16-bit depth, alpha `< 0.5/65536` is transparent; alpha `≥ 1.0 - 0.5/65536` is opaque (`src/CGColor.h:530-531, 547-548`).

## HSB component clamping differs from HSV

HSB clamps saturation and brightness to `[0.0, 1.0]` and wraps negative hues via `fmodf` with absolute value. HSV only asserts h in `[0.0, 1.0]` in debug builds and **does not** clamp sat/value — the R, G, B output is clamped, but inputs are not. When animated values can overshoot, prefer HSB — it handles overshoot gracefully for animation.

## Color equality is memcmp

`CGColorEqualToColor` uses exact bitwise `memcmp` over 16 bytes (`src/CGColor.h:607-608`). Slightly different float paths (e.g., `0.0` vs `-0.0`, or different rounding from RGB→HSL→RGB) will produce inequality even if colors appear identical.

## OKLab conversion linearizes sRGB

`CGColorGetOKLabComponents` and `CGColorMakeWithOKLabComponents` linearize sRGB before applying the OKLab matrices (which are defined on linear sRGB), and re-encode after the inverse. Round-trips are lossy only for colors that map outside the sRGB gamut in the intermediate step. The output components are `Lab[0]` = L (perceptual lightness 0–1), `Lab[1]` = a (green–red), `Lab[2]` = b (blue–yellow), `Lab[3]` = alpha.

## CGColorDiff is the same size as CGColor

`CGColorDiff` has identical 16-byte layout to `CGColor` (`src/CGColorDiff.h:13-16`). The union `CGColorOrColorDiff` exploits this. The file asserts `sizeof(CGColor) == sizeof(CGColorDiff)` at `src/CGColorDiff.h:35`.

## Interpolation clamps x

`CGColorInterpolate` and `CGColorInterpolateAdditive` clamp `x` to `[0.0, 1.0]` (`src/CGColorDiff.h` implementation). Do not pass values outside this range expecting extrapolation.

## Named color lookup is a linear search

`CGColorMakeWithUTF8String` delegates to `CGHexColorMakeWithCommonName` which does an O(n) linear scan of ~147 names (`src/CGColorNames.h:11`). Cache results for repeated lookups.

## No memory management

`CGColor` is a value type (16 bytes, 4 floats). Do not call free, retain, or release on it. Pass by value.
