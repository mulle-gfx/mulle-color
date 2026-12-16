### 0.0.4



* README now shows how to add mulle-color as a CMake subproject via FetchContent, including linking against the `mulle-color` target
* install instructions reworked around a ``PREFIX_DIR`` variable with ``MULLE_SDK_PATH`/`CMAKE_INSTALL_PREFIX`/`CMAKE_PREFIX_PATH``
* added download links for the latest tar and zip archives



* Document that mulle-color is a component of the mulle-gfx library and is usually not added or installed on its own
* Recommend adding it as an individual component via `mulle-sde add github:mulle-gfx/mulle-color`, or its sources via `clib`, replacing the CMake FetchContent subproject instructions
* Simplify the standalone cmake install snippet to use ``CMAKE_INSTALL_PREFIX`` and ``CMAKE_PREFIX_PATH``



* rewrite AGENTS.md into a concise situation-to-command map for mulle-sde workflows
* point the mulle-sde reference in cola/mulle-sde.md.bud to the new documentation site

### 0.0.3



* README now shows how to add mulle-color as a CMake subproject via FetchContent, including linking against the `mulle-color` target
* install instructions reworked around a ``PREFIX_DIR`` variable with ``MULLE_SDK_PATH`/`CMAKE_INSTALL_PREFIX`/`CMAKE_PREFIX_PATH``
* added download links for the latest tar and zip archives



* Document that mulle-color is a component of the mulle-gfx library and is usually not added or installed on its own
* Recommend adding it as an individual component via `mulle-sde add github:mulle-gfx/mulle-color`, or its sources via `clib`, replacing the CMake FetchContent subproject instructions
* Simplify the standalone cmake install snippet to use ``CMAKE_INSTALL_PREFIX`` and ``CMAKE_PREFIX_PATH``



* rewrite AGENTS.md into a concise situation-to-command map for mulle-sde workflows
* point the mulle-sde reference in cola/mulle-sde.md.bud to the new documentation site

### 0.0.2




* short hex forms (#rgb/#rgba) now expand each nibble to a full byte, so alpha "#f0" resolves to 0xff instead of 0xf0
* rgba() percentages are parsed correctly (unit offset no longer breaks subsequent values)
* negative hue values now wrap correctly instead of producing inverted values
