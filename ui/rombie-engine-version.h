/*
 * The Rombie Xbox engine's version, year-based (YYYY.N.patch). Read by
 * rombie/package.ps1 for the zip's name, and by version.rc for the exe's
 * version resource, which is what Windows and the browser's "Open Rombie
 * Xbox Engine?" prompt show; Rombie compares it against the minimum it needs
 * when it connects. Change all four together, only when releasing
 * (rombie/RELEASING.md).
 */
#ifndef ROMBIE_ENGINE_VERSION_H
#define ROMBIE_ENGINE_VERSION_H

#define ROMBIE_XBOX_ENGINE_VERSION_MAJOR 2026
#define ROMBIE_XBOX_ENGINE_VERSION_MINOR 1
#define ROMBIE_XBOX_ENGINE_VERSION_PATCH 1
#define ROMBIE_XBOX_ENGINE_VERSION "2026.1.1"

#endif
