/* lv_assert_hook.h - what LVGL does when one of its assertions fails here.
 *
 * LVGL's default handler is `while(1);`, a silent halt. On the cabildo that
 * froze the panel for good: an allocation out of the builtin pool failed,
 * the render task spun inside the UI lock, and touch died with it. The OTA
 * window is opened through that lock, so a frozen panel cannot be updated.
 * abort() instead: a panic the blackbox names, a coredump, and a reboot the
 * trial can judge. Pulled in through CONFIG_LV_ASSERT_HANDLER_INCLUDE and
 * the include path in the project CMakeLists, so LVGL's own sources see it. */
#pragma once
#include <stdlib.h>
#undef LV_ASSERT_HANDLER
#define LV_ASSERT_HANDLER abort();
