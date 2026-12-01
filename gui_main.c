#include <windows.h>
#include <string.h>
#include "gui.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    int auto_test = 0;
    const char *shot_dir = NULL;
    char dir_buf[MAX_PATH] = {0};
    (void)hInstance;
    (void)hPrevInstance;
    (void)nCmdShow;

    if (lpCmdLine && strstr(lpCmdLine, "--self-test") != NULL) {
        const char *p;
        auto_test = 1;
        p = strstr(lpCmdLine, "--screenshots=");
        if (p) {
            p += strlen("--screenshots=");
            strncpy(dir_buf, p, MAX_PATH - 1);
            dir_buf[strcspn(dir_buf, " \t\r\n\"")] = '\0';
            if (dir_buf[0] != '\0') shot_dir = dir_buf;
        }
    }
    return run_museum_gui(auto_test, shot_dir);
}
