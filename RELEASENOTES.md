### 0.0.1


feature: make CGColor API configurable and unify symbol visibility

* add CGColorSetAlpha helper to set alpha on a CGColor value
* introduce `CG_COLOR_STRUCT_NAME` to allow alternative struct naming (improves ABI flexibility)
* unify symbol export macros (use `MULLE__COLOR_GLOBAL)` and add missing include.h inclusions to headers






* moved CGHexColor into own project for amalgamation with mulle-gfx


* split color constants and name code into separate files
* rework hexcode to colorname facilities








* rename lots of the Make routines for consistency
* fix CGColorMakeWithGray

* support static initialization of color data






* split off from MulleCG
