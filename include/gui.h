#ifndef GUI_H
#define GUI_H

#include "museum.h"
#include "algorithms.h"

/* Navigation Tabs (10 Views required by specification) */
typedef enum {
    TAB_DASHBOARD = 0,
    TAB_LAYOUT = 1,
    TAB_VISITORS = 2,
    TAB_EXHIBITS = 3,
    TAB_ROUTE = 4,
    TAB_OPTIMIZE = 5,
    TAB_WORKBENCH = 6,
    TAB_SCENARIOS = 7,
    TAB_BENCHMARKS = 8,
    TAB_COMPLEXITY = 9,
    TAB_COUNT = 10
} GuiTab;

/* Launches the Win32 GUI application window and runs the message loop.
 * - auto_self_test: if non-zero, programmatically exercises all 10 tabs and
 *   algorithm actions via Win32 messages and exits with code 0 on success.
 * - screenshot_dir: if non-NULL, saves 24-bit BMP screenshots of all 10
 *   redesigned views into the specified directory during self-test.
 */
int run_museum_gui(int auto_self_test, const char *screenshot_dir);

#endif
