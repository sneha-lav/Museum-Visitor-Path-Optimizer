#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#include "gui.h"

/* =========================================================================
 * COLOUR PALETTE: DARK NAVY + ANTIQUE GOLD — PREMIUM MUSEUM CONTROL CENTRE
 * ========================================================================= */
#define CLR_BG_PRIMARY      RGB(16, 24, 39)    /* Deep navy       #101827 */
#define CLR_BG_SECONDARY    RGB(23, 35, 56)    /* Dark blue       #172338 */
#define CLR_SIDEBAR         RGB(11, 18, 32)    /* Midnight navy   #0B1220 */
#define CLR_PANEL           RGB(29, 42, 61)    /* Panel bg        #1D2A3D */
#define CLR_GOLD_PRIMARY    RGB(198, 161, 91)  /* Antique gold    #C6A15B */
#define CLR_GOLD_SECONDARY  RGB(169, 135, 73)  /* Secondary gold  #A98749 */
#define CLR_TEXT_PRIMARY    RGB(242, 240, 233) /* Ivory text      #F2F0E9 */
#define CLR_TEXT_SECONDARY  RGB(170, 180, 195) /* Slate text      #AAB4C3 */
#define CLR_SUCCESS         RGB(91, 170, 130)  /* Emerald         #5BAA82 */
#define CLR_WARNING         RGB(217, 164, 65)  /* Amber           #D9A441 */
#define CLR_ERROR           RGB(212, 107, 107) /* Coral red       #D46B6B */
#define CLR_BORDER          RGB(51, 65, 85)    /* Border slate    #334155 */

#define SIDEBAR_WIDTH       248
#define HEADER_HEIGHT       76
#define STATUS_HEIGHT       32

/* =========================================================================
 * CONTROL IDENTIFIERS
 * ========================================================================= */
#define ID_NAV_BASE           1000
#define ID_MENU_LOAD_CSV      1101
#define ID_MENU_SAVE_CSV      1102
#define ID_MENU_EXPORT_JSON   1103
#define ID_MENU_RESET_SAMPLE  1104
#define ID_MENU_EXIT          1105
#define ID_MENU_ABOUT         1106

/* Visitor Controls */
#define ID_VIS_ID_EDIT        2001
#define ID_VIS_NAME_EDIT      2002
#define ID_VIS_INT_EDIT       2003
#define ID_VIS_ADD_BTN        2004
#define ID_VIS_LISTVIEW       2005

/* Exhibit Controls */
#define ID_EX_ID_EDIT         2101
#define ID_EX_NAME_EDIT       2102
#define ID_EX_CAT_EDIT        2103
#define ID_EX_SPACE_EDIT      2104
#define ID_EX_INT_EDIT        2105
#define ID_EX_ROOM_EDIT       2106
#define ID_EX_DESC_EDIT       2107
#define ID_EX_ADD_BTN         2108
#define ID_EX_SORT_MERGE_BTN  2109
#define ID_EX_SORT_QUICK_BTN  2110
#define ID_EX_BSEARCH_ID_EDIT 2111
#define ID_EX_BSEARCH_IT_BTN  2112
#define ID_EX_BSEARCH_REC_BTN 2113
#define ID_EX_LISTVIEW        2114

/* Route & Layout Controls */
#define ID_ROUTE_SRC_COMBO    2201
#define ID_ROUTE_DST_COMBO    2202
#define ID_ROUTE_DIJK_BTN     2203
#define ID_ROUTE_BF_BTN       2204
#define ID_ROUTE_FW_BTN       2205
#define ID_ROUTE_TSP_BTN      2206
#define ID_ROUTE_PRIM_BTN     2207
#define ID_ROUTE_KRUSKAL_BTN  2208
#define ID_ROUTE_FLOW_BTN     2209
#define ID_ROUTE_MATCH_BTN    2210

/* Exhibit Optimization Controls */
#define ID_OPT_CAP_EDIT       2301
#define ID_OPT_RUN_BTN        2302

/* Algorithm Workbench Controls (5 Core DAA Categories) */
#define WB_CATEGORY_COUNT     5
#define ID_WB_CAT_DNC_BTN     2401
#define ID_WB_CAT_GREEDY_BTN  2402
#define ID_WB_CAT_DP_BTN      2403
#define ID_WB_CAT_BT_BTN      2404
#define ID_WB_CAT_BB_BTN      2405

/* Scenario Simulation Controls */
#define ID_SCEN_NORMAL_BTN    2501
#define ID_SCEN_SHOCK_BTN     2502
#define ID_SCEN_STRESS_BTN    2503
#define ID_SCEN_COMPARE_BTN   2504

/* Performance Benchmark Controls */
#define ID_BENCH_RUN_BTN      2601

/* Complexity Analysis Section Buttons */
#define ID_COMP_ALL_BTN       2701
#define ID_COMP_REC_BTN       2702
#define ID_COMP_PNP_BTN       2703

/* Shared Output Edit Box */
#define ID_OUTPUT_EDIT        2900

/* =========================================================================
 * APPLICATION STATE STRUCTURE
 * ========================================================================= */
typedef struct {
    Museum museum;
    GuiTab active_tab;
    int active_scenario_id; /* 1=Normal, 2=Shock, 3=Stress */
    char scenario_name[64];
    char status_message[180];
    int status_level;       /* 0=Success(Emerald), 1=Warning(Amber), 2=Error(Coral) */

    /* Active highlighted route on the GDI floor map */
    int highlighted_path[GRAPH_MAX_ROOMS + 2];
    int highlighted_len;
    int highlighted_distance;
    double last_route_ms;
    char active_algo_label[64];

    /* Latest Optimization Summary Metrics for GDI Cards */
    double opt_frac_val;
    double opt_frac_space;
    int opt_dp_val;
    int opt_dp_space;
    int opt_bt_val;
    int opt_fifo_val;
    int opt_lifo_val;
    int opt_lc_val;
    int opt_capacity;

    /* Latest Benchmark Measurements (ms) for GDI Bar Charts */
    double bm_merge_ms[3];
    double bm_quick_ms[3];
    double bm_str_naive_ms;
    double bm_str_rk_ms;
    double bm_str_fa_ms;
    double bm_str_kmp_ms;
    double bm_knap_bt_ms;
    double bm_knap_fifo_ms;
    double bm_knap_lifo_ms;
    double bm_knap_lc_ms;
    int benchmarks_measured;

    /* Fonts & Brushes */
    HFONT font_serif_title;
    HFONT font_page_title;
    HFONT font_section;
    HFONT font_card_val;
    HFONT font_ui;
    HFONT font_ui_bold;
    HFONT font_small;
    HFONT font_mono;

    HBRUSH brush_bg_primary;
    HBRUSH brush_bg_secondary;
    HBRUSH brush_sidebar;
    HBRUSH brush_panel;

    /* Cached Local Museum Architectural Bitmaps (Loaded once in WM_CREATE) */
    HBITMAP bmp_dashboard_hero;
    HBITMAP bmp_sidebar_marble;
    HBITMAP bmp_gallery_banner;
    HBITMAP bmp_rotunda_banner;
    HBITMAP bmp_blueprint_banner;
    HBITMAP bmp_floor_canvas;

    /* Navigation Buttons */
    HWND nav_buttons[TAB_COUNT];
    HWND output_edit;

    /* Visitor Controls */
    HWND vis_id_edit, vis_name_edit, vis_int_edit, vis_add_btn, vis_listview;
    HWND vis_labels[4];

    /* Exhibit Controls */
    HWND ex_id_edit, ex_name_edit, ex_cat_edit, ex_space_edit, ex_int_edit, ex_room_edit, ex_desc_edit;
    HWND ex_add_btn, ex_sort_merge_btn, ex_sort_quick_btn;
    HWND ex_bsearch_edit, ex_bsearch_it_btn, ex_bsearch_rec_btn, ex_listview;
    HWND ex_labels[8];

    /* Route Controls */
    HWND route_src_combo, route_dst_combo;
    HWND route_dijk_btn, route_bf_btn, route_fw_btn, route_tsp_btn;
    HWND route_prim_btn, route_kruskal_btn, route_flow_btn, route_match_btn;
    HWND route_labels[2];

    /* Optimization Controls */
    HWND opt_cap_edit, opt_run_btn, opt_label;

    /* Workbench Controls (5 Core Categories) */
    HWND wb_cat_btns[WB_CATEGORY_COUNT];
    int active_wb_category;

    /* Scenario Controls */
    HWND scen_normal_btn, scen_shock_btn, scen_stress_btn, scen_compare_btn;

    /* Benchmark Controls */
    HWND bench_run_btn;

    /* Complexity Controls */
    HWND comp_all_btn, comp_rec_btn, comp_pnp_btn;
} AppGuiState;

static AppGuiState g_app;

static const char *TAB_TITLES[TAB_COUNT] = {
    "Dashboard",
    "Museum Layout",
    "Visitor Management",
    "Exhibit Management",
    "Route Optimizer",
    "Exhibit Optimization",
    "Algorithm Workbench",
    "Scenario Simulation",
    "Performance Analytics",
    "Complexity Analysis"
};

static const char *TAB_SUBTITLES[TAB_COUNT] = {
    "Executive museum telemetry, gallery capacity status, network flow indicators and live floor topology",
    "High-resolution architectural gallery network, bidirectional corridor capacities and route telemetry",
    "Visitor onboarding registry, demographic interest profiling and real-time directory management",
    "Curated artifact inventory, Merge/Quick Sort ordering and Iterative/Recursive Binary Search indexing",
    "Multi-algorithm pathfinding workspace: Dijkstra, Bellman-Ford, Floyd-Warshall, Held-Karp TSP, MST & Flow",
    "Spatial budget allocation: Fractional Knapsack LP bound vs. 0/1 DP, Backtracking & FIFO/LIFO/LC B&B",
    "Interactive 5-category DAA workbench connected directly to ISO C11 implementations",
    "Operational stress testing across Normal Operation, Capacity/Corridor Shock and 12-Gallery Stress scenarios",
    "Empirical clock() scalability profiling with GDI performance bar charts and asymptotic comparison",
    "Formal recurrence derivations, Master Theorem proofs, P/NP classification and polynomial-time reductions"
};

static const char *WB_CATEGORY_TITLES[WB_CATEGORY_COUNT] = {
    "1. Divide & Conquer",
    "2. Greedy Methods",
    "3. Dynamic Programming",
    "4. Backtracking",
    "5. Branch & Bound"
};

/* =========================================================================
 * OWNER-DRAW BUTTON STYLING & GDI PRIMITIVES
 * ========================================================================= */
static int is_primary_gold_button(int id) {
    return (id == ID_VIS_ADD_BTN || id == ID_EX_ADD_BTN ||
            id == ID_ROUTE_DIJK_BTN || id == ID_OPT_RUN_BTN ||
            id == ID_SCEN_COMPARE_BTN || id == ID_BENCH_RUN_BTN);
}

static void draw_sidebar_glyph(HDC hdc, int index, int cx, int cy, COLORREF color) {
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HBRUSH old_b = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    HPEN old_p = (HPEN)SelectObject(hdc, pen);

    switch (index) {
        case 0: /* Dashboard: 2x2 grid */
            Rectangle(hdc, cx - 7, cy - 7, cx - 1, cy - 1);
            Rectangle(hdc, cx + 1, cy - 7, cx + 7, cy - 1);
            Rectangle(hdc, cx - 7, cy + 1, cx - 1, cy + 7);
            Rectangle(hdc, cx + 1, cy + 1, cx + 7, cy + 7);
            break;
        case 1: /* Layout: connected nodes */
            Ellipse(hdc, cx - 8, cy - 7, cx - 2, cy - 1);
            Ellipse(hdc, cx + 2, cy + 1, cx + 8, cy + 7);
            MoveToEx(hdc, cx - 2, cy - 2, NULL);
            LineTo(hdc, cx + 3, cy + 3);
            break;
        case 2: /* Visitors: person silhouette */
            Ellipse(hdc, cx - 4, cy - 7, cx + 4, cy - 1);
            Arc(hdc, cx - 7, cy, cx + 7, cy + 10, cx + 7, cy + 7, cx - 7, cy + 7);
            break;
        case 3: /* Exhibits: pedestal frame */
            Rectangle(hdc, cx - 6, cy - 7, cx + 6, cy + 3);
            MoveToEx(hdc, cx - 8, cy + 6, NULL);
            LineTo(hdc, cx + 8, cy + 6);
            break;
        case 4: /* Route: compass diamond */
            MoveToEx(hdc, cx, cy - 8, NULL);
            LineTo(hdc, cx + 8, cy);
            LineTo(hdc, cx, cy + 8);
            LineTo(hdc, cx - 8, cy);
            LineTo(hdc, cx, cy - 8);
            break;
        case 5: /* Optimization: balance scale / cube */
            Rectangle(hdc, cx - 7, cy - 5, cx + 7, cy + 7);
            MoveToEx(hdc, cx - 4, cy - 5, NULL);
            LineTo(hdc, cx, cy - 9);
            LineTo(hdc, cx + 4, cy - 5);
            break;
        case 6: /* Workbench: gear / circuit */
            Ellipse(hdc, cx - 6, cy - 6, cx + 6, cy + 6);
            MoveToEx(hdc, cx - 9, cy, NULL); LineTo(hdc, cx + 9, cy);
            MoveToEx(hdc, cx, cy - 9, NULL); LineTo(hdc, cx, cy + 9);
            break;
        case 7: /* Scenarios: three layers */
            MoveToEx(hdc, cx - 7, cy - 5, NULL); LineTo(hdc, cx + 7, cy - 5);
            MoveToEx(hdc, cx - 7, cy, NULL);     LineTo(hdc, cx + 7, cy);
            MoveToEx(hdc, cx - 7, cy + 5, NULL); LineTo(hdc, cx + 7, cy + 5);
            break;
        case 8: /* Analytics: bar chart */
            MoveToEx(hdc, cx - 6, cy + 7, NULL); LineTo(hdc, cx - 6, cy + 1);
            MoveToEx(hdc, cx, cy + 7, NULL);     LineTo(hdc, cx, cy - 6);
            MoveToEx(hdc, cx + 6, cy + 7, NULL); LineTo(hdc, cx + 6, cy - 3);
            break;
        default: /* Complexity: sigma / function */
            MoveToEx(hdc, cx + 5, cy - 6, NULL);
            LineTo(hdc, cx - 5, cy - 6);
            LineTo(hdc, cx + 1, cy);
            LineTo(hdc, cx - 5, cy + 6);
            LineTo(hdc, cx + 5, cy + 6);
            break;
    }

    SelectObject(hdc, old_p);
    SelectObject(hdc, old_b);
    DeleteObject(pen);
}

static void draw_cached_bitmap(HDC hdc, HBITMAP hbm, RECT dst_rc, COLORREF fallback_clr) {
    BITMAP bm;
    HDC hdc_mem;
    HBITMAP old_bm;
    int dst_w = dst_rc.right - dst_rc.left;
    int dst_h = dst_rc.bottom - dst_rc.top;
    if (dst_w <= 0 || dst_h <= 0) return;

    if (!hbm || GetObjectA(hbm, sizeof(bm), &bm) == 0) {
        HBRUSH br = CreateSolidBrush(fallback_clr);
        FillRect(hdc, &dst_rc, br);
        DeleteObject(br);
        return;
    }

    hdc_mem = CreateCompatibleDC(hdc);
    old_bm = (HBITMAP)SelectObject(hdc_mem, hbm);
    SetStretchBltMode(hdc, HALFTONE);
    SetBrushOrgEx(hdc, 0, 0, NULL);
    StretchBlt(hdc, dst_rc.left, dst_rc.top, dst_w, dst_h,
               hdc_mem, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);
    SelectObject(hdc_mem, old_bm);
    DeleteDC(hdc_mem);
}

static void draw_owner_button(const DRAWITEMSTRUCT *dis) {
    char text[128] = {0};
    int id = (int)dis->CtlID;
    int is_pressed = (dis->itemState & ODS_SELECTED) != 0;
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;

    GetWindowTextA(dis->hwndItem, text, sizeof(text));
    SetBkMode(hdc, TRANSPARENT);

    if (id >= ID_NAV_BASE && id < ID_NAV_BASE + TAB_COUNT) {
        int idx = id - ID_NAV_BASE;
        int is_active = ((int)g_app.active_tab == idx);
        COLORREF bg = is_active ? CLR_BG_SECONDARY : (is_pressed ? CLR_PANEL : CLR_SIDEBAR);
        HBRUSH br = CreateSolidBrush(bg);
        FillRect(hdc, &rc, br);
        DeleteObject(br);

        if (is_active) {
            RECT bar = {rc.left, rc.top + 4, rc.left + 4, rc.bottom - 4};
            HBRUSH br_gold = CreateSolidBrush(CLR_GOLD_PRIMARY);
            FillRect(hdc, &bar, br_gold);
            DeleteObject(br_gold);
        }

        draw_sidebar_glyph(hdc, idx, rc.left + 22, (rc.top + rc.bottom) / 2,
                           is_active ? CLR_GOLD_PRIMARY : CLR_TEXT_SECONDARY);

        SelectObject(hdc, is_active ? g_app.font_ui_bold : g_app.font_ui);
        SetTextColor(hdc, is_active ? CLR_GOLD_PRIMARY : CLR_TEXT_PRIMARY);
        {
            RECT trc = {rc.left + 42, rc.top, rc.right - 8, rc.bottom};
            DrawTextA(hdc, text, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
        return;
    }

    /* Standard or Primary Action Button */
    {
        int is_wb_active = (id >= ID_WB_CAT_DNC_BTN && id <= ID_WB_CAT_BB_BTN &&
                            (id - ID_WB_CAT_DNC_BTN) == g_app.active_wb_category);
        int is_scen_active = ((id == ID_SCEN_NORMAL_BTN && g_app.active_scenario_id == 1) ||
                              (id == ID_SCEN_SHOCK_BTN  && g_app.active_scenario_id == 2) ||
                              (id == ID_SCEN_STRESS_BTN && g_app.active_scenario_id == 3));
        int gold_fill = is_primary_gold_button(id) || is_wb_active || is_scen_active;
        COLORREF fill_clr = gold_fill
            ? (is_pressed ? CLR_GOLD_SECONDARY : CLR_GOLD_PRIMARY)
            : (is_pressed ? CLR_BG_PRIMARY : CLR_PANEL);
        COLORREF border_clr = gold_fill ? CLR_GOLD_PRIMARY : CLR_BORDER;
        COLORREF txt_clr = gold_fill ? CLR_SIDEBAR : CLR_TEXT_PRIMARY;
        HBRUSH br = CreateSolidBrush(fill_clr);
        HPEN pen = CreatePen(PS_SOLID, 1, border_clr);
        HPEN old_p = (HPEN)SelectObject(hdc, pen);
        HBRUSH old_b = (HBRUSH)SelectObject(hdc, br);

        RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 6, 6);

        SelectObject(hdc, gold_fill ? g_app.font_ui_bold : g_app.font_ui);
        SetTextColor(hdc, txt_clr);
        DrawTextA(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        SelectObject(hdc, old_p);
        SelectObject(hdc, old_b);
        DeleteObject(br);
        DeleteObject(pen);
    }
}

static void draw_dark_panel(HDC hdc, int x, int y, int w, int h, const char *header_title, COLORREF accent) {
    HPEN pen = CreatePen(PS_SOLID, 1, CLR_BORDER);
    HBRUSH old_b = (HBRUSH)SelectObject(hdc, g_app.brush_panel);
    HPEN old_p = (HPEN)SelectObject(hdc, pen);
    RECT top_bar = {x, y, x + w, y + 3};
    HBRUSH br_acc = CreateSolidBrush(accent);

    RoundRect(hdc, x, y, x + w, y + h, 8, 8);
    FillRect(hdc, &top_bar, br_acc);

    if (header_title && header_title[0] != '\0') {
        SetBkMode(hdc, TRANSPARENT);
        SelectObject(hdc, g_app.font_ui_bold);
        SetTextColor(hdc, CLR_GOLD_PRIMARY);
        TextOutA(hdc, x + 14, y + 10, header_title, (int)strlen(header_title));
    }

    SelectObject(hdc, old_p);
    SelectObject(hdc, old_b);
    DeleteObject(pen);
    DeleteObject(br_acc);
}

static void draw_kpi_card(HDC hdc, int x, int y, int w, int h,
                          const char *label, const char *big_val, const char *sub_text, COLORREF accent) {
    RECT shadow_rc = {x + 3, y + 3, x + w + 3, y + h + 3};
    HBRUSH br_shadow = CreateSolidBrush(CLR_SIDEBAR);
    HPEN pen = CreatePen(PS_SOLID, 1, CLR_BORDER);
    HPEN pen_inner = CreatePen(PS_SOLID, 1, RGB(43, 59, 84));
    HBRUSH br_acc = CreateSolidBrush(accent);
    HPEN old_p;
    HBRUSH old_b;
    RECT left_strip = {x + 1, y + 6, x + 5, y + h - 6};
    RECT top_glint  = {x + 8, y + 1, x + w - 8, y + 2};

    FillRect(hdc, &shadow_rc, br_shadow);
    DeleteObject(br_shadow);

    old_p = (HPEN)SelectObject(hdc, pen);
    old_b = (HBRUSH)SelectObject(hdc, g_app.brush_panel);
    RoundRect(hdc, x, y, x + w, y + h, 8, 8);

    SelectObject(hdc, pen_inner);
    SelectObject(hdc, GetStockObject(NULL_BRUSH));
    RoundRect(hdc, x + 1, y + 1, x + w - 1, y + h - 1, 6, 6);

    FillRect(hdc, &left_strip, br_acc);
    FillRect(hdc, &top_glint, br_acc);

    SetBkMode(hdc, TRANSPARENT);
    SelectObject(hdc, g_app.font_small);
    SetTextColor(hdc, CLR_TEXT_SECONDARY);
    TextOutA(hdc, x + 16, y + 10, label, (int)strlen(label));

    SelectObject(hdc, g_app.font_card_val);
    SetTextColor(hdc, CLR_TEXT_PRIMARY);
    TextOutA(hdc, x + 16, y + 28, big_val, (int)strlen(big_val));

    SelectObject(hdc, g_app.font_small);
    SetTextColor(hdc, accent);
    TextOutA(hdc, x + 16, y + 60, sub_text, (int)strlen(sub_text));

    SelectObject(hdc, old_p);
    SelectObject(hdc, old_b);
    DeleteObject(pen);
    DeleteObject(pen_inner);
    DeleteObject(br_acc);
}

/* =========================================================================
 * HELPER: CAPTURE STDOUT FROM BACKEND C FUNCTIONS INTO WIN32 EDIT CONTROL
 * ========================================================================= */
typedef void (*CaptureCallback)(void *ctx);

static void set_edit_text_crlf(HWND hwnd_edit, const char *raw_text) {
    size_t len, i, j = 0;
    char *buf;
    if (!hwnd_edit || !raw_text) return;
    len = strlen(raw_text);
    buf = (char *)malloc(len * 2 + 2);
    if (!buf) return;
    for (i = 0; i < len; ++i) {
        if (raw_text[i] == '\n' && (i == 0 || raw_text[i - 1] != '\r')) {
            buf[j++] = '\r';
        }
        buf[j++] = raw_text[i];
    }
    buf[j] = '\0';
    SetWindowTextA(hwnd_edit, buf);
    free(buf);
}

static void capture_backend_stdout(HWND hwnd_edit, CaptureCallback cb, void *ctx) {
    char tmp_path[MAX_PATH];
    char tmp_file[MAX_PATH];
    FILE *fp_read = NULL;
    FILE *redirected = NULL;

    if (!hwnd_edit || !cb) return;

    if (GetTempPathA(MAX_PATH, tmp_path) == 0 ||
        GetTempFileNameA(tmp_path, "mus", 0, tmp_file) == 0) {
        snprintf(tmp_file, sizeof(tmp_file), "data/gui_stdout_tmp.txt");
    }

    fflush(stdout);
    redirected = freopen(tmp_file, "w+", stdout);
    if (redirected) {
        setvbuf(stdout, NULL, _IONBF, 0);
    }

    cb(ctx);
    fflush(stdout);

    redirected = freopen("NUL", "w", stdout);
    (void)redirected;

    fp_read = fopen(tmp_file, "rb");
    if (fp_read) {
        long fsize;
        char *content;
        fseek(fp_read, 0, SEEK_END);
        fsize = ftell(fp_read);
        fseek(fp_read, 0, SEEK_SET);
        if (fsize > 0 && fsize < 2 * 1024 * 1024) {
            content = (char *)malloc((size_t)fsize + 1);
            if (content) {
                size_t rd = fread(content, 1, (size_t)fsize, fp_read);
                content[rd] = '\0';
                set_edit_text_crlf(hwnd_edit, content);
                free(content);
            }
        } else if (fsize == 0) {
            set_edit_text_crlf(hwnd_edit, "(No output produced by operation.)\n");
        }
        fclose(fp_read);
    } else {
        set_edit_text_crlf(hwnd_edit, "Error: Could not read temporary output buffer.\n");
    }
    remove(tmp_file);
}

static void set_status(HWND hwnd, int level, const char *msg) {
    RECT rc;
    g_app.status_level = level;
    snprintf(g_app.status_message, sizeof(g_app.status_message), "%s", msg ? msg : "Ready");
    if (hwnd) {
        GetClientRect(hwnd, &rc);
        rc.top = rc.bottom - STATUS_HEIGHT;
        InvalidateRect(hwnd, &rc, FALSE);
    }
}

/* =========================================================================
 * POPULATE LISTVIEWS & COMBOBOXES FROM MUSEUM STATE
 * ========================================================================= */
static void style_dark_listview(HWND lv) {
    if (!lv) return;
    ListView_SetExtendedListViewStyle(lv, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    ListView_SetBkColor(lv, CLR_BG_SECONDARY);
    ListView_SetTextBkColor(lv, CLR_BG_SECONDARY);
    ListView_SetTextColor(lv, CLR_TEXT_PRIMARY);
}

static void refresh_room_combos(void) {
    int i;
    if (!g_app.route_src_combo || !g_app.route_dst_combo) return;
    SendMessageA(g_app.route_src_combo, CB_RESETCONTENT, 0, 0);
    SendMessageA(g_app.route_dst_combo, CB_RESETCONTENT, 0, 0);
    for (i = 0; i < g_app.museum.room_count; ++i) {
        char item[128];
        snprintf(item, sizeof(item), "Room %d: %s",
                 g_app.museum.rooms[i].id, g_app.museum.rooms[i].name);
        SendMessageA(g_app.route_src_combo, CB_ADDSTRING, 0, (LPARAM)item);
        SendMessageA(g_app.route_dst_combo, CB_ADDSTRING, 0, (LPARAM)item);
    }
    SendMessageA(g_app.route_src_combo, CB_SETCURSEL, 0, 0);
    if (g_app.museum.room_count > 1) {
        SendMessageA(g_app.route_dst_combo, CB_SETCURSEL,
                     (WPARAM)(g_app.museum.room_count - 1), 0);
    } else {
        SendMessageA(g_app.route_dst_combo, CB_SETCURSEL, 0, 0);
    }
}

static void refresh_visitors_listview(void) {
    int i;
    if (!g_app.vis_listview) return;
    ListView_DeleteAllItems(g_app.vis_listview);
    for (i = 0; i < g_app.museum.visitor_count; ++i) {
        LVITEMA lvi;
        char id_str[32];
        snprintf(id_str, sizeof(id_str), "VIS-%03d", g_app.museum.visitors[i].id);
        memset(&lvi, 0, sizeof(lvi));
        lvi.mask = LVIF_TEXT;
        lvi.iItem = i;
        lvi.iSubItem = 0;
        lvi.pszText = id_str;
        ListView_InsertItem(g_app.vis_listview, &lvi);
        ListView_SetItemText(g_app.vis_listview, i, 1, g_app.museum.visitors[i].name);
        ListView_SetItemText(g_app.vis_listview, i, 2, g_app.museum.visitors[i].interest);
    }
}

static void populate_exhibits_listview_from_array(const Exhibit list[], int count) {
    int i;
    if (!g_app.ex_listview) return;
    ListView_DeleteAllItems(g_app.ex_listview);
    for (i = 0; i < count; ++i) {
        LVITEMA lvi;
        char buf_id[32], buf_room[32], buf_space[32], buf_int[32];
        Exhibit copy = list[i];
        snprintf(buf_id, sizeof(buf_id), "%d", copy.id);
        snprintf(buf_room, sizeof(buf_room), "Room %d", copy.room_id);
        snprintf(buf_space, sizeof(buf_space), "%d units", copy.space_required);
        snprintf(buf_int, sizeof(buf_int), "%d / 100", copy.visitor_interest);

        memset(&lvi, 0, sizeof(lvi));
        lvi.mask = LVIF_TEXT;
        lvi.iItem = i;
        lvi.iSubItem = 0;
        lvi.pszText = buf_id;
        ListView_InsertItem(g_app.ex_listview, &lvi);
        ListView_SetItemText(g_app.ex_listview, i, 1, copy.name);
        ListView_SetItemText(g_app.ex_listview, i, 2, copy.category);
        ListView_SetItemText(g_app.ex_listview, i, 3, buf_room);
        ListView_SetItemText(g_app.ex_listview, i, 4, buf_space);
        ListView_SetItemText(g_app.ex_listview, i, 5, buf_int);
        ListView_SetItemText(g_app.ex_listview, i, 6, copy.description);
    }
}

static void refresh_exhibits_listview(void) {
    Exhibit list[MAX_EXHIBITS];
    int count = museum_get_all_exhibits(&g_app.museum, list, MAX_EXHIBITS);
    populate_exhibits_listview_from_array(list, count);
}

/* =========================================================================
 * BACKEND EXECUTION WRAPPERS FOR WORKBENCH, OPTIMIZATION, BENCHMARKS & COMPLEXITY
 * ========================================================================= */
static void cb_wb_dnc(void *ctx) {
    demo_divide_and_conquer((const Museum *)ctx);
}

static void cb_wb_greedy(void *ctx) {
    const Museum *m = (const Museum *)ctx;
    Exhibit list[MAX_EXHIBITS];
    TourEvent sel[MAX_TOURS];
    int hall_assign[MAX_TOURS];
    int count = museum_get_all_exhibits(m, list, MAX_EXHIBITS);
    int sel_count = activity_selection_tours(m->tours, m->tour_count, sel);
    int halls = interval_partitioning_tours(m->tours, m->tour_count, hall_assign);
    int i;

    puts("============================================================================");
    puts("  CATEGORY 2: GREEDY ALGORITHMS WORKBENCH");
    puts("============================================================================");
    printf("\n1) Activity Selection (Single Guide Maximum Non-Overlapping Tours = %d/%d):\n",
           sel_count, m->tour_count);
    for (i = 0; i < sel_count; ++i) {
        printf("   - [%02d:%02d - %02d:%02d] %-30s (Room %d)\n",
               sel[i].start_time / 60, sel[i].start_time % 60,
               sel[i].end_time / 60, sel[i].end_time % 60,
               sel[i].title, sel[i].room_id);
    }
    printf("\n2) Interval Partitioning (Minimum Lecture Halls for All Tours): %d halls\n", halls);
    printf("\n3) Fractional Knapsack (Greedy Density Bound at W=25): %.2f interest score\n",
           fractional_knapsack_exhibits(list, count, 25));
    if (count > 0) huffman_coding_demo(list[0].description);
    dijkstra_shortest_path(&m->graph, 0, m->graph.vertex_count - 1);
    prim_mst(&m->graph);
    kruskal_mst(&m->graph);
}

static void cb_wb_dp(void *ctx) {
    const Museum *m = (const Museum *)ctx;
    Exhibit list[MAX_EXHIBITS];
    int fw[GRAPH_MAX_ROOMS][GRAPH_MAX_ROOMS];
    int dims[5] = {10, 30, 5, 60, 20};
    int rA[6] = {0, 1, 2, 3, 4, 1}, rB[6] = {0, 2, 1, 3, 0, 4}, lcs_seq[6];
    double probs[6] = {0.25, 0.20, 0.15, 0.15, 0.15, 0.10};
    int tour[GRAPH_MAX_ROOMS + 1];
    int count = museum_get_all_exhibits(m, list, MAX_EXHIBITS);
    int i, j, lcs_len, tsp_cost;

    puts("============================================================================");
    puts("  CATEGORY 3: DYNAMIC PROGRAMMING WORKBENCH");
    puts("============================================================================");
    knapsack_exhibits(list, count, 25);
    printf("\n2) Matrix-Chain Multiplication (10x30, 30x5, 5x60, 60x20): %d scalar mults\n",
           matrix_chain_order(dims, 4));
    lcs_len = lcs_visitor_routes(rA, 6, rB, 6, lcs_seq);
    printf("\n3) Longest Common Subsequence (Visitor Trajectory Similarity): length = %d | Rooms: ", lcs_len);
    for (i = 0; i < lcs_len; ++i) printf("R%d ", lcs_seq[i]);
    printf("\n\n4) Optimal Binary Search Tree (Kiosk Lookup Cost): %.3f expected comparisons\n",
           optimal_bst_exhibits(list, probs, (count < 6) ? count : 6));
    bellman_ford_shortest_path(&m->graph, 0, m->graph.vertex_count - 1);
    floyd_warshall_all_pairs(&m->graph, fw);
    puts("\n6) Floyd-Warshall All-Pairs Shortest Distance Matrix:");
    for (i = 0; i < m->graph.vertex_count; ++i) {
        printf("   From R%d: ", i);
        for (j = 0; j < m->graph.vertex_count; ++j) {
            if (fw[i][j] >= GRAPH_INF) printf(" INF ");
            else printf("%4d ", fw[i][j]);
        }
        putchar('\n');
    }
    tsp_cost = tsp_held_karp(&m->graph, 0, tour);
    printf("\n7) Held-Karp Exact DP Travelling Salesperson Tour: %d units | ", tsp_cost);
    if (tsp_cost < GRAPH_INF) {
        for (i = 0; i <= m->graph.vertex_count; ++i)
            printf("R%d%s", tour[i], (i < m->graph.vertex_count) ? " -> " : "\n");
    }
}

static void cb_wb_bt(void *ctx) {
    const Museum *m = (const Museum *)ctx;
    Exhibit list[MAX_EXHIBITS];
    int chosen[MAX_EXHIBITS] = {0};
    int board[8];
    int count = museum_get_all_exhibits(m, list, MAX_EXHIBITS);
    int i, bt_val;

    puts("============================================================================");
    puts("  CATEGORY 4: BACKTRACKING WORKBENCH (N-Queens, Subset Sum, 0/1 Knapsack)");
    puts("============================================================================");
    solve_n_queens(4, board, 1);
    printf("\n[Sum of Subsets Backtracking] Exact Gallery Floor Target = 25 space units:\n");
    if (subset_sum_exhibits(list, count, 25, chosen)) {
        printf("  Matching Exhibits: ");
        for (i = 0; i < count; ++i) {
            if (chosen[i]) printf("[%s: %d u] ", list[i].name, list[i].space_required);
        }
        putchar('\n');
    }
    bt_val = knapsack_backtracking(list, (count > 24) ? 24 : count, 25, chosen);
    printf("\n[0/1 Knapsack Backtracking with Fractional Bound Pruning (W=25)]:\n");
    printf("  Optimal Interest Score: %d | Chosen Exhibits: ", bt_val);
    for (i = 0; i < count; ++i) {
        if (chosen[i]) printf("[%s (sp=%d, val=%d)] ", list[i].name, list[i].space_required, list[i].visitor_interest);
    }
    putchar('\n');
}

static void cb_wb_bb(void *ctx) {
    const Museum *m = (const Museum *)ctx;
    Exhibit list[MAX_EXHIBITS];
    int c_fifo[MAX_EXHIBITS] = {0}, c_lifo[MAX_EXHIBITS] = {0}, c_lc[MAX_EXHIBITS] = {0};
    int n_fifo = 0, n_lifo = 0, n_lc = 0;
    int count = museum_get_all_exhibits(m, list, MAX_EXHIBITS);
    int b_cnt = (count > 24) ? 24 : count;
    int v_fifo = knapsack_bb_fifo_solve(list, b_cnt, 25, c_fifo, &n_fifo);
    int v_lifo = knapsack_bb_lifo_solve(list, b_cnt, 25, c_lifo, &n_lifo);
    int v_lc   = knapsack_bb_least_cost_solve(list, b_cnt, 25, c_lc, &n_lc);

    puts("============================================================================");
    puts("  CATEGORY 5: BRANCH-AND-BOUND WORKBENCH (FIFO Queue, LIFO Stack, Least-Cost PQ)");
    puts("============================================================================");
    printf("  1) FIFO Branch-and-Bound (Breadth-First Queue)    : Value = %d | Nodes Visited = %d\n", v_fifo, n_fifo);
    printf("  2) LIFO Branch-and-Bound (Depth-First Stack)      : Value = %d | Nodes Visited = %d\n", v_lifo, n_lifo);
    printf("  3) Least-Cost Branch-and-Bound (Priority Queue)   : Value = %d | Nodes Visited = %d\n", v_lc, n_lc);
    puts("\n  All three exact Branch-and-Bound variants converge to the identical global optimum.");
}

static void cb_run_scenarios(void *ctx) {
    (void)ctx;
    run_three_scenarios_comparison();
}

static void cb_run_benchmarks_and_record(void *ctx) {
    int sizes[3] = {100, 300, 600};
    int s, i, rep, pos = 0, acc = 0;
    clock_t t0, t1;
    char text_buf[4096];
    const char *pat = "RenaissanceMasterpiece";
    Museum m;
    Exhibit list[MAX_EXHIBITS];
    int count;
    (void)ctx;

    for (s = 0; s < 3; ++s) {
        int n = sizes[s];
        Exhibit *arr = (Exhibit *)malloc((size_t)n * sizeof(Exhibit));
        if (!arr) continue;

        t0 = clock();
        for (rep = 0; rep < 200; ++rep) {
            for (i = 0; i < n; ++i) {
                arr[i].id = n - i;
                arr[i].visitor_interest = (i * 37 + 13) % 100;
                arr[i].space_required = 5 + (i % 10);
            }
            merge_sort_exhibits(arr, n);
        }
        t1 = clock();
        g_app.bm_merge_ms[s] = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

        t0 = clock();
        for (rep = 0; rep < 200; ++rep) {
            for (i = 0; i < n; ++i) {
                arr[i].id = n - i;
                arr[i].visitor_interest = (i * 37 + 13) % 100;
                arr[i].space_required = 5 + (i % 10);
            }
            quick_sort_exhibits_by_interest(arr, n);
        }
        t1 = clock();
        g_app.bm_quick_ms[s] = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;
        free(arr);
    }

    memset(text_buf, 'A', sizeof(text_buf) - 1);
    text_buf[sizeof(text_buf) - 1] = '\0';
    memcpy(text_buf + 3800, pat, strlen(pat));

    t0 = clock();
    for (rep = 0; rep < 2000; ++rep) pos ^= string_match_naive(text_buf, pat);
    t1 = clock();
    g_app.bm_str_naive_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

    t0 = clock();
    for (rep = 0; rep < 2000; ++rep) pos ^= string_match_rabin_karp(text_buf, pat);
    t1 = clock();
    g_app.bm_str_rk_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

    t0 = clock();
    for (rep = 0; rep < 500; ++rep) pos ^= string_match_finite_automaton(text_buf, pat);
    t1 = clock();
    g_app.bm_str_fa_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

    t0 = clock();
    for (rep = 0; rep < 2000; ++rep) pos ^= string_match_kmp(text_buf, pat);
    t1 = clock();
    g_app.bm_str_kmp_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

    museum_load_stress_scenario(&m);
    count = museum_get_all_exhibits(&m, list, 20);

    t0 = clock();
    for (rep = 0; rep < 500; ++rep) acc += knapsack_backtracking(list, count, 40, NULL);
    t1 = clock();
    g_app.bm_knap_bt_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

    t0 = clock();
    for (rep = 0; rep < 500; ++rep) acc += knapsack_bb_fifo(list, count, 40);
    t1 = clock();
    g_app.bm_knap_fifo_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

    t0 = clock();
    for (rep = 0; rep < 500; ++rep) acc += knapsack_bb_lifo(list, count, 40);
    t1 = clock();
    g_app.bm_knap_lifo_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

    t0 = clock();
    for (rep = 0; rep < 500; ++rep) acc += knapsack_bb_least_cost(list, count, 40);
    t1 = clock();
    g_app.bm_knap_lc_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;

    g_app.benchmarks_measured = 1;
    if (pos == -999999 || acc == -999999) putchar('\n');

    puts("================================================================================");
    puts("  EMPIRICAL SCALABILITY BENCHMARKS (Measured via C11 clock() Hardware Timer)");
    puts("================================================================================");
    printf("  %-30s | %-12s | %-12s | %-22s\n", "Algorithm", "Workload", "Measured ms", "Asymptotic Bound");
    puts("  ------------------------------------------------------------------------------");
    for (s = 0; s < 3; ++s) {
        printf("  %-30s | N=%-4d (200x)| %9.3f ms | Theta(n log n) time\n",
               "Merge Sort", sizes[s], g_app.bm_merge_ms[s]);
        printf("  %-30s | N=%-4d (200x)| %9.3f ms | Avg Theta(n log n)\n",
               "Quick Sort", sizes[s], g_app.bm_quick_ms[s]);
    }
    printf("  %-30s | L=4095(2000x)| %9.3f ms | O((n-m+1)m)\n", "Naive String Match", g_app.bm_str_naive_ms);
    printf("  %-30s | L=4095(2000x)| %9.3f ms | Avg Theta(n+m)\n", "Rabin-Karp Match", g_app.bm_str_rk_ms);
    printf("  %-30s | L=4095 (500x)| %9.3f ms | O(m^3|Sigma| + n)\n", "Finite Automaton Match", g_app.bm_str_fa_ms);
    printf("  %-30s | L=4095(2000x)| %9.3f ms | Theta(n+m) linear\n", "KMP String Match", g_app.bm_str_kmp_ms);
    printf("  %-30s | N=20,W=40    | %9.3f ms | O(2^n) DFS bound pruned\n", "0/1 Knapsack Backtracking", g_app.bm_knap_bt_ms);
    printf("  %-30s | N=20,W=40    | %9.3f ms | O(2^n) BFS Queue B&B\n", "0/1 Knapsack FIFO B&B", g_app.bm_knap_fifo_ms);
    printf("  %-30s | N=20,W=40    | %9.3f ms | O(2^n) DFS Stack B&B\n", "0/1 Knapsack LIFO B&B", g_app.bm_knap_lifo_ms);
    printf("  %-30s | N=20,W=40    | %9.3f ms | Best-First PQ B&B\n", "0/1 Knapsack Least-Cost B&B", g_app.bm_knap_lc_ms);
    puts("================================================================================");
}

static void cb_run_complexity_full(void *ctx) {
    (void)ctx;
    display_complexity_and_reduction_report();
}

static void cb_run_complexity_recurrences(void *ctx) {
    (void)ctx;
    puts("================================================================================");
    puts("  FORMAL RECURRENCE RELATIONS: MASTER THEOREM & SUBSTITUTION PROOFS");
    puts("================================================================================");
    puts("\n1. MASTER THEOREM SOLUTIONS  T(n) = a T(n/b) + f(n):");
    puts("   * Binary Search (Iterative & Recursive):");
    puts("     Recurrence : T(n) = 1 * T(n/2) + Theta(1)");
    puts("     Parameters : a = 1, b = 2, n^(log_b a) = n^0 = 1, f(n) = Theta(1)");
    puts("     Verdict    : Master Theorem Case 2 => T(n) = Theta(log n)\n");
    puts("   * Merge Sort & Maximum Subarray (Divide-and-Conquer):");
    puts("     Recurrence : T(n) = 2 * T(n/2) + Theta(n)");
    puts("     Parameters : a = 2, b = 2, n^(log_b a) = n^1 = n, f(n) = Theta(n)");
    puts("     Verdict    : Master Theorem Case 2 => T(n) = Theta(n log n)\n");
    puts("   * Strassen Matrix Multiplication:");
    puts("     Recurrence : T(n) = 7 * T(n/2) + Theta(n^2)");
    puts("     Parameters : a = 7, b = 2, n^(log_2 7) ~= n^2.8074 > f(n) = Theta(n^2)");
    puts("     Verdict    : Master Theorem Case 1 => T(n) = Theta(n^(log_2 7)) ~= Theta(n^2.807)\n");
    puts("2. WHEN MASTER THEOREM DOES NOT APPLY (SUBSTITUTION / ITERATION METHOD):");
    puts("   * Quick Sort Worst-Case (Unbalanced Partition):");
    puts("     Recurrence : T(n) = T(n - 1) + Theta(n)  [Not of form aT(n/b)]");
    puts("     Unrolling  : T(n) = T(n-2) + (n-1) + n = sum_{k=1..n} k = n(n+1)/2 = O(n^2)\n");
    puts("   * Held-Karp TSP & State-Space Backtracking:");
    puts("     Recurrence : T(n) = n * T(n - 1) + O(1)  [Variable branching factor]");
    puts("     Solution   : O(n!) by tree expansion; reduced to Theta(n^2 * 2^n) via bitmask DP.");
}

static void cb_run_complexity_pnp(void *ctx) {
    (void)ctx;
    puts("================================================================================");
    puts("  COMPLEXITY CLASSES (P, NP, NP-COMPLETE, NP-HARD) & POLYNOMIAL REDUCTIONS");
    puts("================================================================================");
    puts("\n1. TRACTABLE POLYNOMIAL-TIME PROBLEMS (CLASS P):");
    puts("   * Shortest Paths : Dijkstra O(V^2 + E), Bellman-Ford Theta(VE), Floyd-Warshall Theta(V^3)");
    puts("   * Spanning Trees : Prim Theta(V^2), Kruskal O(E log E)");
    puts("   * Flow & Match   : Ford-Fulkerson / Edmonds-Karp O(VE^2), Bipartite Matching O(VE)");
    puts("   * String Search  : KMP Theta(n + m), Finite Automaton O(m^3|Sigma| + n)\n");
    puts("2. INTRACTABLE DECISION & OPTIMIZATION PROBLEMS (NP-COMPLETE & NP-HARD):");
    puts("   * 0/1 Exhibit Placement Decision (NP-Complete; Pseudo-polynomial O(nW) via DP)");
    puts("   * Exact Gallery Space Subset-Sum Decision (NP-Complete)");
    puts("   * Full-Museum TSP Tour Decision (NP-Complete; Optimization version is NP-Hard)\n");
    puts("3. POLYNOMIAL-TIME REDUCTION PROOF: SUBSET-SUM <=_p 0/1 EXHIBIT PLACEMENT:");
    puts("   * Input  : Set S = {s_1, ..., s_n} of positive integers and target sum T.");
    puts("   * Mapping: Construct n exhibits where exhibit i has space_required = s_i and");
    puts("              visitor_interest = s_i. Set gallery space budget W = T and target score K = T.");
    puts("   * Proof  : Transformation runs in O(n) linear time. A subset A subseteq S satisfies");
    puts("              sum_{i in A} s_i = T iff the corresponding exhibits fit within space W <= T");
    puts("              and achieve visitor interest >= T. Hence 0/1 Exhibit Placement is NP-Complete.");
}

typedef struct {
    int capacity;
} OptRunCtx;

static void print_whole_exhibit_selection(const char *algo_title, const char *paradigm_desc,
                                          const Exhibit list[], int count, const int chosen[],
                                          int capacity, int total_val, double elapsed_ms, int nodes_visited) {
    int i, sel_count = 0, used_space = 0;
    for (i = 0; i < count; ++i) {
        if (chosen[i]) {
            sel_count++;
            used_space += list[i].space_required;
        }
    }
    printf("\n----------------------------------------------------------------------------\n");
    printf("%s\n", algo_title);
    printf("  Mode           : WHOLE-EXHIBIT (0/1 Discrete Selection - No Splitting Allowed)\n");
    printf("  Method         : %s\n", paradigm_desc);
    printf("  Total Value    : %d interest points\n", total_val);
    printf("  Space Consumed : %d / %d units (%d units remaining)\n",
           used_space, capacity, capacity - used_space);
    if (nodes_visited > 0) {
        printf("  Execution Time : %.4f ms (avg over 200 runs) | State-Space Nodes Visited: %d\n",
               elapsed_ms, nodes_visited);
    } else {
        printf("  Execution Time : %.4f ms (avg over 200 runs)\n", elapsed_ms);
    }
    printf("  Selected Whole Exhibits (%d chosen):\n", sel_count);
    if (sel_count == 0) {
        puts("    (No whole exhibit fits within the specified capacity.)");
    } else {
        for (i = 0; i < count; ++i) {
            if (chosen[i]) {
                printf("    - [100.0%% WHOLE] ID %-2d | %-26s | Space: %2d | Value: %3d (Room %d)\n",
                       list[i].id, list[i].name, list[i].space_required,
                       list[i].visitor_interest, list[i].room_id);
            }
        }
    }
}

static void cb_run_optimization(void *ctx) {
    OptRunCtx *o = (OptRunCtx *)ctx;
    Exhibit list[MAX_EXHIBITS], frac_items[MAX_EXHIBITS];
    double frac_ratios[MAX_EXHIBITS] = {0.0};
    int chosen_dp[MAX_EXHIBITS] = {0};
    int chosen_bt[MAX_EXHIBITS] = {0};
    int chosen_fifo[MAX_EXHIBITS] = {0};
    int chosen_lifo[MAX_EXHIBITS] = {0};
    int chosen_lc[MAX_EXHIBITS] = {0};
    int count = museum_get_all_exhibits(&g_app.museum, list, MAX_EXHIBITS);
    int b_count = (count > 24) ? 24 : count;
    int frac_taken = 0, dp_space = 0, i, rep;
    int nodes_fifo = 0, nodes_lifo = 0, nodes_lc = 0;
    double frac_space = 0.0, frac_val = 0.0;
    int dp_val = 0, bt_val = 0, fifo_val = 0, lifo_val = 0, lc_val = 0;
    double t_frac_ms, t_dp_ms, t_bt_ms, t_fifo_ms, t_lifo_ms, t_lc_ms;
    clock_t t0, t1;

    puts("============================================================================");
    printf("  EXHIBIT PLACEMENT OPTIMIZATION REPORT (Space Budget = %d units)\n", o->capacity);
    printf("  Active Scenario: %s | Candidate Exhibits: %d\n", g_app.scenario_name, count);
    puts("============================================================================");

    if (count <= 0) {
        puts("\n[Notice] No exhibits are currently loaded in the museum.");
        return;
    }
    if (o->capacity <= 0) {
        puts("\n[Notice] Available display space budget is 0 units. No exhibits can be placed.");
        return;
    }

    t0 = clock();
    for (rep = 0; rep < 200; ++rep) {
        frac_val = fractional_knapsack_solve(list, count, o->capacity,
                                             frac_items, frac_ratios, &frac_taken, &frac_space);
    }
    t1 = clock();
    t_frac_ms = (1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC) / 200.0;

    t0 = clock();
    for (rep = 0; rep < 200; ++rep) {
        dp_val = knapsack_dp_solve(list, count, o->capacity, chosen_dp, &dp_space);
    }
    t1 = clock();
    t_dp_ms = (1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC) / 200.0;

    t0 = clock();
    for (rep = 0; rep < 200; ++rep) {
        bt_val = knapsack_backtracking(list, b_count, o->capacity, chosen_bt);
    }
    t1 = clock();
    t_bt_ms = (1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC) / 200.0;

    t0 = clock();
    for (rep = 0; rep < 200; ++rep) {
        fifo_val = knapsack_bb_fifo_solve(list, b_count, o->capacity, chosen_fifo, &nodes_fifo);
    }
    t1 = clock();
    t_fifo_ms = (1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC) / 200.0;

    t0 = clock();
    for (rep = 0; rep < 200; ++rep) {
        lifo_val = knapsack_bb_lifo_solve(list, b_count, o->capacity, chosen_lifo, &nodes_lifo);
    }
    t1 = clock();
    t_lifo_ms = (1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC) / 200.0;

    t0 = clock();
    for (rep = 0; rep < 200; ++rep) {
        lc_val = knapsack_bb_least_cost_solve(list, b_count, o->capacity, chosen_lc, &nodes_lc);
    }
    t1 = clock();
    t_lc_ms = (1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC) / 200.0;

    g_app.opt_capacity   = o->capacity;
    g_app.opt_frac_val   = frac_val;
    g_app.opt_frac_space = frac_space;
    g_app.opt_dp_val     = dp_val;
    g_app.opt_dp_space   = dp_space;
    g_app.opt_bt_val     = bt_val;
    g_app.opt_fifo_val   = fifo_val;
    g_app.opt_lifo_val   = lifo_val;
    g_app.opt_lc_val     = lc_val;

    puts("\n----------------------------------------------------------------------------");
    puts("1) FRACTIONAL KNAPSACK (Greedy Density Allocation / LP Upper Bound)");
    puts("  Mode           : FRACTIONAL SELECTION (Allows partial/modular exhibit slices)");
    puts("  Method         : Greedy sort by value/space ratio O(n log n)");
    printf("  Total Value    : %.2f interest points (LP Relaxation Upper Bound)\n", frac_val);
    printf("  Space Consumed : %.2f / %d units (%.2f units remaining)\n",
           frac_space, o->capacity, (double)o->capacity - frac_space);
    printf("  Execution Time : %.4f ms (avg over 200 runs)\n", t_frac_ms);
    printf("  Selected Exhibits (%d items, final item may be fractional):\n", frac_taken);
    for (i = 0; i < frac_taken; ++i) {
        double pct = frac_ratios[i] * 100.0;
        double sp_used = frac_ratios[i] * (double)frac_items[i].space_required;
        double val_gained = frac_ratios[i] * (double)frac_items[i].visitor_interest;
        printf("    - [%5.1f%% %s] ID %-2d | %-26s | Space: %5.2f/%2d | Value: %6.2f/%3d\n",
               pct, (frac_ratios[i] < 0.9999) ? "FRAC " : "WHOLE",
               frac_items[i].id, frac_items[i].name,
               sp_used, frac_items[i].space_required,
               val_gained, frac_items[i].visitor_interest);
    }

    print_whole_exhibit_selection(
        "2) 0/1 KNAPSACK - DYNAMIC PROGRAMMING (Bottom-Up Table)",
        "Exact Dynamic Programming O(n * W) time and space",
        list, count, chosen_dp, o->capacity, dp_val, t_dp_ms, 0);

    print_whole_exhibit_selection(
        "3) 0/1 KNAPSACK - BACKTRACKING (DFS with Fractional Bound Pruning)",
        "Depth-first state-space tree with fractional upper-bound pruning",
        list, b_count, chosen_bt, o->capacity, bt_val, t_bt_ms, 0);

    print_whole_exhibit_selection(
        "4) 0/1 KNAPSACK - FIFO BRANCH-AND-BOUND (Breadth-First Queue)",
        "Breadth-first FIFO queue state-space exploration",
        list, b_count, chosen_fifo, o->capacity, fifo_val, t_fifo_ms, nodes_fifo);

    print_whole_exhibit_selection(
        "5) 0/1 KNAPSACK - LIFO BRANCH-AND-BOUND (Depth-First Stack)",
        "Explicit LIFO stack state-space exploration",
        list, b_count, chosen_lifo, o->capacity, lifo_val, t_lifo_ms, nodes_lifo);

    print_whole_exhibit_selection(
        "6) 0/1 KNAPSACK - LEAST-COST BRANCH-AND-BOUND (Best-First Priority Queue)",
        "Priority-queue search expanding node with highest fractional upper bound",
        list, b_count, chosen_lc, o->capacity, lc_val, t_lc_ms, nodes_lc);

    puts("\n============================================================================");
    puts("  COMPARATIVE SUMMARY TABLE (Fractional vs. 0/1 Whole-Exhibit Solvers)");
    puts("============================================================================");
    printf("  %-34s | %-12s | %-10s | %-10s | %-10s\n",
           "Algorithm", "Selection", "Space Used", "Total Val", "Time (ms)");
    puts("  --------------------------------------------------------------------------");
    printf("  %-34s | %-12s | %6.2f / %-2d | %10.2f | %8.4f ms\n",
           "1. Fractional Knapsack (Greedy)", "Fractional", frac_space, o->capacity, frac_val, t_frac_ms);
    printf("  %-34s | %-12s | %6d / %-2d | %10d | %8.4f ms\n",
           "2. 0/1 Knapsack (Dynamic Prog.)", "Whole (0/1)", dp_space, o->capacity, dp_val, t_dp_ms);
    printf("  %-34s | %-12s | %6d / %-2d | %10d | %8.4f ms\n",
           "3. 0/1 Knapsack (Backtracking)", "Whole (0/1)", dp_space, o->capacity, bt_val, t_bt_ms);
    printf("  %-34s | %-12s | %6d / %-2d | %10d | %8.4f ms\n",
           "4. 0/1 Knapsack (FIFO B&B)", "Whole (0/1)", dp_space, o->capacity, fifo_val, t_fifo_ms);
    printf("  %-34s | %-12s | %6d / %-2d | %10d | %8.4f ms\n",
           "5. 0/1 Knapsack (LIFO B&B)", "Whole (0/1)", dp_space, o->capacity, lifo_val, t_lifo_ms);
    printf("  %-34s | %-12s | %6d / %-2d | %10d | %8.4f ms\n",
           "6. 0/1 Knapsack (Least-Cost B&B)", "Whole (0/1)", dp_space, o->capacity, lc_val, t_lc_ms);
    puts("============================================================================");
}

typedef struct {
    int mode; /* 1=Dijkstra, 2=BF, 3=FW, 4=TSP, 5=Prim, 6=Kruskal, 7=MaxFlow, 8=Matching */
    int src;
    int dst;
} RouteRunCtx;

static void cb_run_route(void *ctx) {
    RouteRunCtx *r = (RouteRunCtx *)ctx;
    clock_t t0 = clock(), t1;
    int rep;

    if (r->mode == 1) {
        dijkstra_shortest_path(&g_app.museum.graph, r->src, r->dst);
        for (rep = 0; rep < 500; ++rep)
            dijkstra_get_path(&g_app.museum.graph, r->src, r->dst, NULL, NULL);
    } else if (r->mode == 2) {
        bellman_ford_shortest_path(&g_app.museum.graph, r->src, r->dst);
    } else if (r->mode == 3) {
        int fw[GRAPH_MAX_ROOMS][GRAPH_MAX_ROOMS];
        int i, j, n = g_app.museum.graph.vertex_count;
        floyd_warshall_all_pairs(&g_app.museum.graph, fw);
        printf("[Floyd-Warshall] All-Pairs Shortest Distance Matrix (%dx%d):\n\n", n, n);
        for (i = 0; i < n; ++i) {
            printf("  From Room %2d: ", i);
            for (j = 0; j < n; ++j) {
                if (fw[i][j] >= GRAPH_INF) printf(" INF ");
                else printf("%4d ", fw[i][j]);
            }
            putchar('\n');
        }
        if (r->src >= 0 && r->src < n && r->dst >= 0 && r->dst < n) {
            printf("\nSelected Pair (Room %d -> Room %d) Distance = %d units\n",
                   r->src, r->dst, fw[r->src][r->dst]);
        }
    } else if (r->mode == 4) {
        int tour[GRAPH_MAX_ROOMS + 1];
        int cost = tsp_held_karp(&g_app.museum.graph, r->src, tour);
        int i, n = g_app.museum.graph.vertex_count;
        puts("[Held-Karp Exact Dynamic Programming TSP - Full Museum Closed Tour]");
        if (cost < GRAPH_INF) {
            printf("Optimal Tour Total Distance: %d units\nOptimal Sequence: ", cost);
            for (i = 0; i <= n; ++i) {
                printf("Room %d%s", tour[i], (i < n) ? " -> " : "\n");
            }
        } else {
            puts("Graph disconnected or too large for exact TSP.");
        }
    } else if (r->mode == 5) {
        prim_mst(&g_app.museum.graph);
    } else if (r->mode == 6) {
        kruskal_mst(&g_app.museum.graph);
    } else if (r->mode == 7) {
        int flow = ford_fulkerson_max_flow(&g_app.museum.graph, r->src, r->dst);
        printf("[Ford-Fulkerson / Edmonds-Karp Maximum Crowd Throughput]\n");
        printf("  Source: Room %d (%s) -> Sink: Room %d (%s)\n",
               r->src, g_app.museum.rooms[r->src].name,
               r->dst, g_app.museum.rooms[r->dst].name);
        printf("  Maximum Sustained Visitor Throughput: %d visitors/hour\n", flow);
    } else if (r->mode == 8) {
        int match[MAX_ROOMS];
        int matched = max_bipartite_matching_guides(&g_app.museum, match);
        int i;
        printf("[Maximum Bipartite Matching: Specialist Tour Guides -> Galleries (%d/%d)]\n",
               matched, g_app.museum.room_count);
        for (i = 0; i < g_app.museum.room_count; ++i) {
            if (match[i] >= 0) {
                printf("  Room %d (%-18s) <-- %s [%s]\n",
                       i, g_app.museum.rooms[i].name,
                       g_app.museum.guides[match[i]].name,
                       g_app.museum.guides[match[i]].specialty);
            }
        }
    }
    t1 = clock();
    g_app.last_route_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;
    printf("\nMeasured Execution Time: %.4f ms\n", g_app.last_route_ms);
}

/* =========================================================================
 * GDI RENDERING: FLOOR PLAN GRAPH, DASHBOARD, CHARTS & CARDS
 * ========================================================================= */
static int is_edge_on_highlighted_path(int u, int v) {
    int i;
    for (i = 0; i + 1 < g_app.highlighted_len; ++i) {
        int a = g_app.highlighted_path[i];
        int b = g_app.highlighted_path[i + 1];
        if ((a == u && b == v) || (a == v && b == u)) return 1;
    }
    return 0;
}

static void compute_room_coordinates(int n, RECT canvas, POINT pts_out[]) {
    int cx = (canvas.left + canvas.right) / 2;
    int cy = (canvas.top + canvas.bottom - 34) / 2;
    int rx = (canvas.right - canvas.left) / 2 - 105;
    int ry = (canvas.bottom - canvas.top - 48) / 2 - 58;
    int i;

    if (rx < 80) rx = 80;
    if (ry < 55) ry = 55;

    if (n == 5) {
        pts_out[0].x = canvas.left + 125;  pts_out[0].y = cy;
        pts_out[1].x = cx - 95;            pts_out[1].y = canvas.top + 68;
        pts_out[2].x = cx - 45;            pts_out[2].y = canvas.bottom - 95;
        pts_out[3].x = cx + 190;           pts_out[3].y = canvas.top + 68;
        pts_out[4].x = canvas.right - 125; pts_out[4].y = cy + 20;
        return;
    }
    for (i = 0; i < n; ++i) {
        double angle = -3.14159265358979323846 / 2.0 +
                       (2.0 * 3.14159265358979323846 * i) / (double)(n > 0 ? n : 1);
        pts_out[i].x = cx + (int)(rx * cos(angle));
        pts_out[i].y = cy + (int)(ry * sin(angle));
    }
}

static void draw_museum_floor_map(HDC hdc, RECT canvas, const char *panel_title) {
    POINT pts[GRAPH_MAX_ROOMS];
    int n = g_app.museum.room_count;
    int i, e;
    HPEN pen_border, pen_grid, pen_edge, pen_highlight, pen_glow, pen_node_gold, old_pen;
    HBRUSH brush_canvas, brush_node, brush_node_hi, brush_pill, old_brush;
    RECT inner_bmp = {canvas.left + 2, canvas.top + 2, canvas.right - 2, canvas.bottom - 30};

    brush_canvas = CreateSolidBrush(CLR_BG_SECONDARY);
    pen_border   = CreatePen(PS_SOLID, 1, CLR_BORDER);
    old_pen      = (HPEN)SelectObject(hdc, pen_border);
    old_brush    = (HBRUSH)SelectObject(hdc, brush_canvas);
    RoundRect(hdc, canvas.left, canvas.top, canvas.right, canvas.bottom, 8, 8);

    /* Render subtle darkened classical rotunda & architectural grid backdrop */
    draw_cached_bitmap(hdc, g_app.bmp_floor_canvas, inner_bmp, CLR_BG_SECONDARY);

    /* Subtle architectural grid lines */
    pen_grid = CreatePen(PS_DOT, 1, RGB(34, 49, 74));
    SelectObject(hdc, pen_grid);
    SetBkMode(hdc, TRANSPARENT);
    for (i = canvas.left + 60; i < canvas.right - 20; i += 60) {
        MoveToEx(hdc, i, canvas.top + 32, NULL);
        LineTo(hdc, i, canvas.bottom - 36);
    }
    for (i = canvas.top + 60; i < canvas.bottom - 40; i += 60) {
        MoveToEx(hdc, canvas.left + 12, i, NULL);
        LineTo(hdc, canvas.right - 12, i);
    }

    if (panel_title && panel_title[0] != '\0') {
        SelectObject(hdc, g_app.font_ui_bold);
        SetTextColor(hdc, CLR_GOLD_PRIMARY);
        TextOutA(hdc, canvas.left + 16, canvas.top + 10, panel_title, (int)strlen(panel_title));
    }

    if (n <= 0) {
        SelectObject(hdc, old_pen);
        SelectObject(hdc, old_brush);
        DeleteObject(pen_border);
        DeleteObject(pen_grid);
        DeleteObject(brush_canvas);
        return;
    }

    compute_room_coordinates(n, canvas, pts);

    pen_edge      = CreatePen(PS_SOLID, 2, RGB(78, 96, 124));
    pen_glow      = CreatePen(PS_SOLID, 8, RGB(88, 72, 42));
    pen_highlight = CreatePen(PS_SOLID, 3, CLR_GOLD_PRIMARY);
    pen_node_gold = CreatePen(PS_SOLID, 2, CLR_GOLD_PRIMARY);
    brush_pill    = CreateSolidBrush(CLR_SIDEBAR);

    /* Draw corridor connections & pill badges */
    SelectObject(hdc, g_app.font_small);
    for (e = 0; e < g_app.museum.graph.edge_count; ++e) {
        int u = g_app.museum.graph.edges[e].from;
        int v = g_app.museum.graph.edges[e].to;
        if (u < v && u < n && v < n) {
            int hi = is_edge_on_highlighted_path(u, v);
            int mx = (pts[u].x + pts[v].x) / 2;
            int my = (pts[u].y + pts[v].y) / 2;
            char lbl[40];
            RECT pill_rc = {mx - 36, my - 10, mx + 36, my + 10};

            if (hi) {
                SelectObject(hdc, pen_glow);
                MoveToEx(hdc, pts[u].x, pts[u].y, NULL);
                LineTo(hdc, pts[v].x, pts[v].y);
            }
            SelectObject(hdc, hi ? pen_highlight : pen_edge);
            MoveToEx(hdc, pts[u].x, pts[u].y, NULL);
            LineTo(hdc, pts[v].x, pts[v].y);

            SelectObject(hdc, hi ? pen_node_gold : pen_border);
            SelectObject(hdc, brush_pill);
            RoundRect(hdc, pill_rc.left, pill_rc.top, pill_rc.right, pill_rc.bottom, 6, 6);

            snprintf(lbl, sizeof(lbl), "d:%d c:%d",
                     g_app.museum.graph.edges[e].weight,
                     g_app.museum.graph.edges[e].capacity);
            SetTextColor(hdc, hi ? CLR_GOLD_PRIMARY : CLR_TEXT_SECONDARY);
            DrawTextA(hdc, lbl, -1, &pill_rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
    }

    /* Draw gallery room nodes with drop shadows & double-line architectural frames */
    brush_node    = CreateSolidBrush(RGB(22, 34, 52));
    brush_node_hi = CreateSolidBrush(RGB(34, 48, 42));

    for (i = 0; i < n; ++i) {
        int on_path = 0, k;
        RECT r_node, r_shadow, r_top;
        char title[64], sub[64];
        HBRUSH br_top, br_sh;

        for (k = 0; k < g_app.highlighted_len; ++k) {
            if (g_app.highlighted_path[k] == i) {
                on_path = 1;
                break;
            }
        }
        r_node.left   = pts[i].x - 78;
        r_node.top    = pts[i].y - 27;
        r_node.right  = pts[i].x + 78;
        r_node.bottom = pts[i].y + 27;

        r_shadow.left   = r_node.left + 4;
        r_shadow.top    = r_node.top + 4;
        r_shadow.right  = r_node.right + 4;
        r_shadow.bottom = r_node.bottom + 4;
        br_sh = CreateSolidBrush(CLR_SIDEBAR);
        FillRect(hdc, &r_shadow, br_sh);
        DeleteObject(br_sh);

        SelectObject(hdc, on_path ? pen_node_gold : pen_border);
        SelectObject(hdc, on_path ? brush_node_hi : brush_node);
        RoundRect(hdc, r_node.left, r_node.top, r_node.right, r_node.bottom, 10, 10);

        r_top.left = r_node.left + 3;
        r_top.top = r_node.top + 1;
        r_top.right = r_node.right - 3;
        r_top.bottom = r_node.top + 4;
        br_top = CreateSolidBrush(on_path ? CLR_GOLD_PRIMARY : CLR_SUCCESS);
        FillRect(hdc, &r_top, br_top);
        DeleteObject(br_top);

        SelectObject(hdc, g_app.font_ui_bold);
        SetTextColor(hdc, on_path ? CLR_GOLD_PRIMARY : CLR_TEXT_PRIMARY);
        snprintf(title, sizeof(title), "R%d: %.17s", g_app.museum.rooms[i].id, g_app.museum.rooms[i].name);
        TextOutA(hdc, r_node.left + 10, r_node.top + 8, title, (int)strlen(title));

        SelectObject(hdc, g_app.font_small);
        SetTextColor(hdc, CLR_TEXT_SECONDARY);
        snprintf(sub, sizeof(sub), "Cap:%d  |  Exhibits:%d",
                 g_app.museum.rooms[i].capacity, g_app.museum.rooms[i].exhibit_count);
        TextOutA(hdc, r_node.left + 10, r_node.top + 28, sub, (int)strlen(sub));
    }

    /* Footer Legend & Active Route Telemetry */
    {
        RECT footer_rc = {canvas.left + 1, canvas.bottom - 30, canvas.right - 1, canvas.bottom - 1};
        HBRUSH br_foot = CreateSolidBrush(CLR_SIDEBAR);
        FillRect(hdc, &footer_rc, br_foot);
        DeleteObject(br_foot);

        SelectObject(hdc, g_app.font_small);
        if (g_app.highlighted_len > 0) {
            char route_banner[320] = "ACTIVE ROUTE TELEMETRY: ";
            for (i = 0; i < g_app.highlighted_len; ++i) {
                char seg[24];
                snprintf(seg, sizeof(seg), "R%d%s",
                         g_app.highlighted_path[i],
                         (i + 1 < g_app.highlighted_len) ? " -> " : "");
                strcat(route_banner, seg);
            }
            {
                char tail[160];
                snprintf(tail, sizeof(tail), "   |   Total Distance: %d units   |   Algorithm: %.50s",
                         g_app.highlighted_distance, g_app.active_algo_label);
                strcat(route_banner, tail);
            }
            SetTextColor(hdc, CLR_GOLD_PRIMARY);
            TextOutA(hdc, canvas.left + 16, canvas.bottom - 23, route_banner, (int)strlen(route_banner));
        } else {
            const char *hint = "LEGEND: Slate Nodes = Galleries  |  Gold Border = Active Route  |  Corridor Pill: d=distance, c=hourly capacity";
            SetTextColor(hdc, CLR_TEXT_SECONDARY);
            TextOutA(hdc, canvas.left + 16, canvas.bottom - 23, hint, (int)strlen(hint));
        }
    }

    SelectObject(hdc, old_pen);
    SelectObject(hdc, old_brush);
    DeleteObject(pen_border);
    DeleteObject(pen_grid);
    DeleteObject(pen_edge);
    DeleteObject(pen_glow);
    DeleteObject(pen_highlight);
    DeleteObject(pen_node_gold);
    DeleteObject(brush_canvas);
    DeleteObject(brush_node);
    DeleteObject(brush_node_hi);
    DeleteObject(brush_pill);
}

static void draw_dashboard_view(HDC hdc, RECT rc) {
    Exhibit list[MAX_EXHIBITS];
    int ex_count = museum_get_all_exhibits(&g_app.museum, list, MAX_EXHIBITS);
    int total_cap = 0, total_space = 0, i;
    int max_flow = ford_fulkerson_max_flow(&g_app.museum.graph, 0, g_app.museum.graph.vertex_count - 1);
    int mst_cost = prim_mst(&g_app.museum.graph);
    char v1[40], v2[40], v3[40], v4[40], s1[64], s2[64], s3[64], s4[64];
    int avail_w = rc.right - SIDEBAR_WIDTH - 40;
    int card_w = (avail_w - 36) / 4;
    RECT hero_rc, map_rc;
    HPEN pen_gold, old_p;

    if (card_w < 150) card_w = 150;
    for (i = 0; i < g_app.museum.room_count; ++i) total_cap += g_app.museum.rooms[i].capacity;
    for (i = 0; i < ex_count; ++i) total_space += list[i].space_required;

    /* 1. Grand Classical Museum Rotunda Hero Banner */
    hero_rc.left   = SIDEBAR_WIDTH + 20;
    hero_rc.top    = 84;
    hero_rc.right  = rc.right - 20;
    hero_rc.bottom = 186;
    draw_cached_bitmap(hdc, g_app.bmp_dashboard_hero, hero_rc, CLR_BG_SECONDARY);

    pen_gold = CreatePen(PS_SOLID, 1, CLR_GOLD_SECONDARY);
    old_p = (HPEN)SelectObject(hdc, pen_gold);
    SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, hero_rc.left, hero_rc.top, hero_rc.right, hero_rc.bottom);
    SelectObject(hdc, old_p);
    DeleteObject(pen_gold);

    SetBkMode(hdc, TRANSPARENT);
    SelectObject(hdc, g_app.font_small);
    SetTextColor(hdc, CLR_GOLD_PRIMARY);
    TextOutA(hdc, hero_rc.left + 18, hero_rc.top + 12,
             "CLASSICAL ARCHITECTURAL TELEMETRY  |  REAL-TIME CURATORIAL CONTROL ROOM", 71);

    SelectObject(hdc, g_app.font_page_title);
    SetTextColor(hdc, CLR_TEXT_PRIMARY);
    TextOutA(hdc, hero_rc.left + 18, hero_rc.top + 32,
             "Grand Rotunda & Gallery Operations", 34);

    SelectObject(hdc, g_app.font_ui);
    SetTextColor(hdc, CLR_TEXT_SECONDARY);
    TextOutA(hdc, hero_rc.left + 18, hero_rc.top + 66,
             "Integrated visitor pathfinding, spatial exhibit allocation, and capacitated corridor flow telemetry.", 100);

    /* 2. Four Elevated KPI Cards */
    snprintf(v1, sizeof(v1), "%d Galleries", g_app.museum.room_count);
    snprintf(s1, sizeof(s1), "Total Capacity: %d visitors", total_cap);

    snprintf(v2, sizeof(v2), "%d Exhibits", ex_count);
    snprintf(s2, sizeof(s2), "Display Space: %d units", total_space);

    snprintf(v3, sizeof(v3), "%d Visitors", g_app.museum.visitor_count);
    snprintf(s3, sizeof(s3), "%d Tours  |  %d Guides", g_app.museum.tour_count, g_app.museum.guide_count);

    snprintf(v4, sizeof(v4), "%d vis/hr", max_flow);
    snprintf(s4, sizeof(s4), "Max Flow  |  MST Cost: %d", mst_cost);

    draw_kpi_card(hdc, SIDEBAR_WIDTH + 20, 198, card_w, 84,
                  "MUSEUM GALLERIES & CAPACITY", v1, s1, CLR_GOLD_PRIMARY);
    draw_kpi_card(hdc, SIDEBAR_WIDTH + 20 + (card_w + 12), 198, card_w, 84,
                  "CURATED ARTIFACT INVENTORY", v2, s2, CLR_SUCCESS);
    draw_kpi_card(hdc, SIDEBAR_WIDTH + 20 + (card_w + 12) * 2, 198, card_w, 84,
                  "VISITOR & TOUR OPERATIONS", v3, s3, CLR_WARNING);
    draw_kpi_card(hdc, SIDEBAR_WIDTH + 20 + (card_w + 12) * 3, 198, card_w, 84,
                  "CORRIDOR FLOW & MST BACKBONE", v4, s4, CLR_GOLD_SECONDARY);

    /* 3. Visual Centrepiece: Museum Floor Graph */
    map_rc.left   = SIDEBAR_WIDTH + 20;
    map_rc.top    = 294;
    map_rc.right  = rc.right - 20;
    map_rc.bottom = rc.bottom - STATUS_HEIGHT - 12;
    draw_museum_floor_map(hdc, map_rc, "ARCHITECTURAL GALLERY TOPOLOGY & LIVE ROUTE OVERLAY");
}

static void draw_optimization_summary_cards(HDC hdc, RECT rc) {
    int avail_w = rc.right - SIDEBAR_WIDTH - 40;
    int card_w = (avail_w - 24) / 3;
    char v1[48], s1[80], v2[48], s2[80], v3[48], s3[80];

    snprintf(v1, sizeof(v1), "%.2f pts (FRAC)", g_app.opt_frac_val);
    snprintf(s1, sizeof(s1), "Greedy LP Upper Bound | Space: %.1f/%d", g_app.opt_frac_space, g_app.opt_capacity);

    snprintf(v2, sizeof(v2), "%d pts (WHOLE 0/1)", g_app.opt_dp_val);
    snprintf(s2, sizeof(s2), "Exact 0/1 Knapsack DP | Space: %d/%d", g_app.opt_dp_space, g_app.opt_capacity);

    snprintf(v3, sizeof(v3), "BT:%d | B&B:%d", g_app.opt_bt_val, g_app.opt_lc_val);
    snprintf(s3, sizeof(s3), "FIFO:%d  LIFO:%d  Least-Cost:%d (Verified)",
             g_app.opt_fifo_val, g_app.opt_lifo_val, g_app.opt_lc_val);

    draw_kpi_card(hdc, SIDEBAR_WIDTH + 20, 132, card_w, 82,
                  "FRACTIONAL KNAPSACK (ALLOWS SPLITTING)", v1, s1, CLR_WARNING);
    draw_kpi_card(hdc, SIDEBAR_WIDTH + 20 + card_w + 12, 132, card_w, 82,
                  "0/1 KNAPSACK DP (WHOLE EXHIBITS ONLY)", v2, s2, CLR_SUCCESS);
    draw_kpi_card(hdc, SIDEBAR_WIDTH + 20 + (card_w + 12) * 2, 132, card_w, 82,
                  "EXACT STATE-SPACE SEARCH CONVERGENCE", v3, s3, CLR_GOLD_PRIMARY);
}

static void draw_scenario_cards(HDC hdc, RECT rc) {
    int avail_w = rc.right - SIDEBAR_WIDTH - 40;
    int card_w = (avail_w - 24) / 3;
    int x1 = SIDEBAR_WIDTH + 20;
    int x2 = x1 + card_w + 12;
    int x3 = x2 + card_w + 12;

    draw_kpi_card(hdc, x1, 132, card_w, 82,
                  (g_app.active_scenario_id == 1) ? "SCENARIO 1 [ACTIVE]" : "SCENARIO 1",
                  "Normal Operation",
                  "5 Galleries, 8 Exhibits, 7 Balanced Corridors",
                  (g_app.active_scenario_id == 1) ? CLR_GOLD_PRIMARY : CLR_BORDER);

    draw_kpi_card(hdc, x2, 132, card_w, 82,
                  (g_app.active_scenario_id == 2) ? "SCENARIO 2 [ACTIVE]" : "SCENARIO 2",
                  "Capacity Shock",
                  "Corridor 1-2 Closed, Gallery 2 Space Cut to 18",
                  (g_app.active_scenario_id == 2) ? CLR_WARNING : CLR_TEXT_SECONDARY);

    draw_kpi_card(hdc, x3, 132, card_w, 82,
                  (g_app.active_scenario_id == 3) ? "SCENARIO 3 [ACTIVE]" : "SCENARIO 3",
                  "Stress Case (12x48)",
                  "12 Galleries, 48 Artifacts, Dense Corridor Mesh",
                  (g_app.active_scenario_id == 3) ? CLR_ERROR : CLR_TEXT_SECONDARY);
}

static void draw_horizontal_bar(HDC hdc, int x, int y, int max_bar_w,
                                const char *label, double val_ms, double max_ms, COLORREF bar_clr) {
    int bar_w;
    char val_str[32];
    RECT bar_rc;
    HBRUSH br;

    if (max_ms <= 0.0001) max_ms = 1.0;
    bar_w = (int)((val_ms / max_ms) * (double)max_bar_w);
    if (bar_w < 6) bar_w = 6;
    if (bar_w > max_bar_w) bar_w = max_bar_w;

    SetBkMode(hdc, TRANSPARENT);
    SelectObject(hdc, g_app.font_small);
    SetTextColor(hdc, CLR_TEXT_PRIMARY);
    TextOutA(hdc, x, y, label, (int)strlen(label));

    bar_rc.left   = x + 118;
    bar_rc.top    = y + 2;
    bar_rc.right  = x + 118 + bar_w;
    bar_rc.bottom = y + 15;
    br = CreateSolidBrush(bar_clr);
    FillRect(hdc, &bar_rc, br);
    DeleteObject(br);

    snprintf(val_str, sizeof(val_str), "%.2f ms", val_ms);
    SetTextColor(hdc, CLR_GOLD_PRIMARY);
    TextOutA(hdc, bar_rc.right + 8, y, val_str, (int)strlen(val_str));
}

static void draw_benchmark_charts(HDC hdc, RECT rc) {
    int avail_w = rc.right - SIDEBAR_WIDTH - 40;
    int col_w = (avail_w - 24) / 3;
    int x1 = SIDEBAR_WIDTH + 20;
    int x2 = x1 + col_w + 12;
    int x3 = x2 + col_w + 12;
    int bar_max = col_w - 195;
    double max_sort = 1.0, max_str = 1.0, max_knap = 1.0;
    int i;

    if (bar_max < 50) bar_max = 50;

    for (i = 0; i < 3; ++i) {
        if (g_app.bm_merge_ms[i] > max_sort) max_sort = g_app.bm_merge_ms[i];
        if (g_app.bm_quick_ms[i] > max_sort) max_sort = g_app.bm_quick_ms[i];
    }
    if (g_app.bm_str_naive_ms > max_str) max_str = g_app.bm_str_naive_ms;
    if (g_app.bm_str_rk_ms > max_str)    max_str = g_app.bm_str_rk_ms;
    if (g_app.bm_str_fa_ms > max_str)    max_str = g_app.bm_str_fa_ms;
    if (g_app.bm_str_kmp_ms > max_str)   max_str = g_app.bm_str_kmp_ms;

    if (g_app.bm_knap_bt_ms > max_knap)   max_knap = g_app.bm_knap_bt_ms;
    if (g_app.bm_knap_fifo_ms > max_knap) max_knap = g_app.bm_knap_fifo_ms;
    if (g_app.bm_knap_lifo_ms > max_knap) max_knap = g_app.bm_knap_lifo_ms;
    if (g_app.bm_knap_lc_ms > max_knap)   max_knap = g_app.bm_knap_lc_ms;

    draw_dark_panel(hdc, x1, 132, col_w, 138, "SORTING SCALABILITY (200x Trials)", CLR_GOLD_PRIMARY);
    draw_horizontal_bar(hdc, x1 + 12, 162, bar_max, "Merge Sort N=100", g_app.bm_merge_ms[0], max_sort, CLR_GOLD_PRIMARY);
    draw_horizontal_bar(hdc, x1 + 12, 182, bar_max, "Quick Sort N=100", g_app.bm_quick_ms[0], max_sort, CLR_SUCCESS);
    draw_horizontal_bar(hdc, x1 + 12, 202, bar_max, "Merge Sort N=300", g_app.bm_merge_ms[1], max_sort, CLR_GOLD_PRIMARY);
    draw_horizontal_bar(hdc, x1 + 12, 222, bar_max, "Quick Sort N=300", g_app.bm_quick_ms[1], max_sort, CLR_SUCCESS);
    draw_horizontal_bar(hdc, x1 + 12, 242, bar_max, "Merge Sort N=600", g_app.bm_merge_ms[2], max_sort, CLR_GOLD_PRIMARY);

    draw_dark_panel(hdc, x2, 132, col_w, 138, "STRING MATCHING (L=4095 Text)", CLR_SUCCESS);
    draw_horizontal_bar(hdc, x2 + 12, 165, bar_max, "Naive O(nm)",        g_app.bm_str_naive_ms, max_str, CLR_WARNING);
    draw_horizontal_bar(hdc, x2 + 12, 190, bar_max, "Rabin-Karp",         g_app.bm_str_rk_ms,    max_str, CLR_GOLD_PRIMARY);
    draw_horizontal_bar(hdc, x2 + 12, 215, bar_max, "Finite Automaton",   g_app.bm_str_fa_ms,    max_str, CLR_ERROR);
    draw_horizontal_bar(hdc, x2 + 12, 240, bar_max, "KMP Theta(n+m)",     g_app.bm_str_kmp_ms,   max_str, CLR_SUCCESS);

    draw_dark_panel(hdc, x3, 132, col_w, 138, "0/1 KNAPSACK SEARCH (500x N=20)", CLR_WARNING);
    draw_horizontal_bar(hdc, x3 + 12, 165, bar_max, "Backtracking",       g_app.bm_knap_bt_ms,   max_knap, CLR_GOLD_PRIMARY);
    draw_horizontal_bar(hdc, x3 + 12, 190, bar_max, "FIFO Queue B&B",     g_app.bm_knap_fifo_ms, max_knap, CLR_WARNING);
    draw_horizontal_bar(hdc, x3 + 12, 215, bar_max, "LIFO Stack B&B",     g_app.bm_knap_lifo_ms, max_knap, CLR_SUCCESS);
    draw_horizontal_bar(hdc, x3 + 12, 240, bar_max, "Least-Cost PQ B&B",  g_app.bm_knap_lc_ms,   max_knap, CLR_GOLD_SECONDARY);
}

/* =========================================================================
 * VISIBILITY & LAYOUT MANAGEMENT WHEN SWITCHING TABS
 * ========================================================================= */
static void show_group(HWND list[], int count, int show) {
    int i;
    for (i = 0; i < count; ++i) {
        if (list[i]) ShowWindow(list[i], show ? SW_SHOW : SW_HIDE);
    }
}

static void layout_workbench_buttons(int client_right) {
    int x0 = SIDEBAR_WIDTH + 20;
    int avail_w = client_right - SIDEBAR_WIDTH - 40;
    int gap = 14;
    int btn_w = (avail_w - 2 * gap) / 3;
    int row2_total_w, row2_x0;

    if (btn_w < 180) btn_w = 180;
    row2_total_w = 2 * btn_w + gap;
    row2_x0 = x0 + (avail_w - row2_total_w) / 2;
    if (row2_x0 < x0) row2_x0 = x0;

    /* First Row: Divide & Conquer, Greedy Methods, Dynamic Programming */
    if (g_app.wb_cat_btns[0]) MoveWindow(g_app.wb_cat_btns[0], x0,                    88, btn_w, 34, TRUE);
    if (g_app.wb_cat_btns[1]) MoveWindow(g_app.wb_cat_btns[1], x0 + (btn_w + gap),    88, btn_w, 34, TRUE);
    if (g_app.wb_cat_btns[2]) MoveWindow(g_app.wb_cat_btns[2], x0 + (btn_w + gap) * 2,88, btn_w, 34, TRUE);

    /* Second Row: Backtracking, Branch & Bound (Centered & Evenly Sized) */
    if (g_app.wb_cat_btns[3]) MoveWindow(g_app.wb_cat_btns[3], row2_x0,               130, btn_w, 34, TRUE);
    if (g_app.wb_cat_btns[4]) MoveWindow(g_app.wb_cat_btns[4], row2_x0 + btn_w + gap, 130, btn_w, 34, TRUE);
}

static void switch_active_tab(HWND hwnd_main, GuiTab new_tab) {
    int i;
    RECT rc;
    g_app.active_tab = new_tab;

    ShowWindow(g_app.vis_id_edit, SW_HIDE);
    ShowWindow(g_app.vis_name_edit, SW_HIDE);
    ShowWindow(g_app.vis_int_edit, SW_HIDE);
    ShowWindow(g_app.vis_add_btn, SW_HIDE);
    ShowWindow(g_app.vis_listview, SW_HIDE);
    show_group(g_app.vis_labels, 4, 0);

    ShowWindow(g_app.ex_id_edit, SW_HIDE);
    ShowWindow(g_app.ex_name_edit, SW_HIDE);
    ShowWindow(g_app.ex_cat_edit, SW_HIDE);
    ShowWindow(g_app.ex_space_edit, SW_HIDE);
    ShowWindow(g_app.ex_int_edit, SW_HIDE);
    ShowWindow(g_app.ex_room_edit, SW_HIDE);
    ShowWindow(g_app.ex_desc_edit, SW_HIDE);
    ShowWindow(g_app.ex_add_btn, SW_HIDE);
    ShowWindow(g_app.ex_sort_merge_btn, SW_HIDE);
    ShowWindow(g_app.ex_sort_quick_btn, SW_HIDE);
    ShowWindow(g_app.ex_bsearch_edit, SW_HIDE);
    ShowWindow(g_app.ex_bsearch_it_btn, SW_HIDE);
    ShowWindow(g_app.ex_bsearch_rec_btn, SW_HIDE);
    ShowWindow(g_app.ex_listview, SW_HIDE);
    show_group(g_app.ex_labels, 8, 0);

    ShowWindow(g_app.route_src_combo, SW_HIDE);
    ShowWindow(g_app.route_dst_combo, SW_HIDE);
    ShowWindow(g_app.route_dijk_btn, SW_HIDE);
    ShowWindow(g_app.route_bf_btn, SW_HIDE);
    ShowWindow(g_app.route_fw_btn, SW_HIDE);
    ShowWindow(g_app.route_tsp_btn, SW_HIDE);
    ShowWindow(g_app.route_prim_btn, SW_HIDE);
    ShowWindow(g_app.route_kruskal_btn, SW_HIDE);
    ShowWindow(g_app.route_flow_btn, SW_HIDE);
    ShowWindow(g_app.route_match_btn, SW_HIDE);
    show_group(g_app.route_labels, 2, 0);

    ShowWindow(g_app.opt_cap_edit, SW_HIDE);
    ShowWindow(g_app.opt_run_btn, SW_HIDE);
    ShowWindow(g_app.opt_label, SW_HIDE);

    show_group(g_app.wb_cat_btns, WB_CATEGORY_COUNT, 0);

    ShowWindow(g_app.scen_normal_btn, SW_HIDE);
    ShowWindow(g_app.scen_shock_btn, SW_HIDE);
    ShowWindow(g_app.scen_stress_btn, SW_HIDE);
    ShowWindow(g_app.scen_compare_btn, SW_HIDE);

    ShowWindow(g_app.bench_run_btn, SW_HIDE);
    ShowWindow(g_app.comp_all_btn, SW_HIDE);
    ShowWindow(g_app.comp_rec_btn, SW_HIDE);
    ShowWindow(g_app.comp_pnp_btn, SW_HIDE);
    ShowWindow(g_app.output_edit, SW_HIDE);

    GetClientRect(hwnd_main, &rc);

    switch (new_tab) {
        case TAB_DASHBOARD:
        case TAB_LAYOUT:
            break;

        case TAB_VISITORS:
            show_group(g_app.vis_labels, 4, 1);
            ShowWindow(g_app.vis_id_edit, SW_SHOW);
            ShowWindow(g_app.vis_name_edit, SW_SHOW);
            ShowWindow(g_app.vis_int_edit, SW_SHOW);
            ShowWindow(g_app.vis_add_btn, SW_SHOW);
            MoveWindow(g_app.vis_listview, SIDEBAR_WIDTH + 20, 172,
                       rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 172 - STATUS_HEIGHT - 14, TRUE);
            ShowWindow(g_app.vis_listview, SW_SHOW);
            refresh_visitors_listview();
            break;

        case TAB_EXHIBITS:
            show_group(g_app.ex_labels, 8, 1);
            ShowWindow(g_app.ex_id_edit, SW_SHOW);
            ShowWindow(g_app.ex_name_edit, SW_SHOW);
            ShowWindow(g_app.ex_cat_edit, SW_SHOW);
            ShowWindow(g_app.ex_space_edit, SW_SHOW);
            ShowWindow(g_app.ex_int_edit, SW_SHOW);
            ShowWindow(g_app.ex_room_edit, SW_SHOW);
            ShowWindow(g_app.ex_desc_edit, SW_SHOW);
            ShowWindow(g_app.ex_add_btn, SW_SHOW);
            ShowWindow(g_app.ex_sort_merge_btn, SW_SHOW);
            ShowWindow(g_app.ex_sort_quick_btn, SW_SHOW);
            ShowWindow(g_app.ex_bsearch_edit, SW_SHOW);
            ShowWindow(g_app.ex_bsearch_it_btn, SW_SHOW);
            ShowWindow(g_app.ex_bsearch_rec_btn, SW_SHOW);
            MoveWindow(g_app.ex_listview, SIDEBAR_WIDTH + 20, 206,
                       rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 206 - STATUS_HEIGHT - 14, TRUE);
            ShowWindow(g_app.ex_listview, SW_SHOW);
            refresh_exhibits_listview();
            break;

        case TAB_ROUTE: {
            RouteRunCtx r = {1, 0, g_app.museum.room_count - 1};
            show_group(g_app.route_labels, 2, 1);
            ShowWindow(g_app.route_src_combo, SW_SHOW);
            ShowWindow(g_app.route_dst_combo, SW_SHOW);
            ShowWindow(g_app.route_dijk_btn, SW_SHOW);
            ShowWindow(g_app.route_bf_btn, SW_SHOW);
            ShowWindow(g_app.route_fw_btn, SW_SHOW);
            ShowWindow(g_app.route_tsp_btn, SW_SHOW);
            ShowWindow(g_app.route_prim_btn, SW_SHOW);
            ShowWindow(g_app.route_kruskal_btn, SW_SHOW);
            ShowWindow(g_app.route_flow_btn, SW_SHOW);
            ShowWindow(g_app.route_match_btn, SW_SHOW);
            MoveWindow(g_app.output_edit, SIDEBAR_WIDTH + 20, 462,
                       rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 462 - STATUS_HEIGHT - 12, TRUE);
            ShowWindow(g_app.output_edit, SW_SHOW);
            capture_backend_stdout(g_app.output_edit, cb_run_route, &r);
            break;
        }

        case TAB_OPTIMIZE: {
            OptRunCtx o = {25};
            char buf[32];
            GetWindowTextA(g_app.opt_cap_edit, buf, sizeof(buf));
            if (atoi(buf) > 0) o.capacity = atoi(buf);
            ShowWindow(g_app.opt_label, SW_SHOW);
            ShowWindow(g_app.opt_cap_edit, SW_SHOW);
            ShowWindow(g_app.opt_run_btn, SW_SHOW);
            MoveWindow(g_app.output_edit, SIDEBAR_WIDTH + 20, 224,
                       rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 224 - STATUS_HEIGHT - 12, TRUE);
            ShowWindow(g_app.output_edit, SW_SHOW);
            capture_backend_stdout(g_app.output_edit, cb_run_optimization, &o);
            break;
        }

        case TAB_WORKBENCH:
            layout_workbench_buttons(rc.right);
            show_group(g_app.wb_cat_btns, WB_CATEGORY_COUNT, 1);
            MoveWindow(g_app.output_edit, SIDEBAR_WIDTH + 20, 176,
                       rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 176 - STATUS_HEIGHT - 12, TRUE);
            ShowWindow(g_app.output_edit, SW_SHOW);
            g_app.active_wb_category = 0;
            capture_backend_stdout(g_app.output_edit, cb_wb_dnc, &g_app.museum);
            break;

        case TAB_SCENARIOS:
            ShowWindow(g_app.scen_normal_btn, SW_SHOW);
            ShowWindow(g_app.scen_shock_btn, SW_SHOW);
            ShowWindow(g_app.scen_stress_btn, SW_SHOW);
            ShowWindow(g_app.scen_compare_btn, SW_SHOW);
            MoveWindow(g_app.output_edit, SIDEBAR_WIDTH + 20, 224,
                       rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 224 - STATUS_HEIGHT - 12, TRUE);
            ShowWindow(g_app.output_edit, SW_SHOW);
            capture_backend_stdout(g_app.output_edit, cb_run_scenarios, NULL);
            break;

        case TAB_BENCHMARKS:
            ShowWindow(g_app.bench_run_btn, SW_SHOW);
            MoveWindow(g_app.output_edit, SIDEBAR_WIDTH + 20, 280,
                       rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 280 - STATUS_HEIGHT - 12, TRUE);
            ShowWindow(g_app.output_edit, SW_SHOW);
            capture_backend_stdout(g_app.output_edit, cb_run_benchmarks_and_record, NULL);
            break;

        case TAB_COMPLEXITY:
            ShowWindow(g_app.comp_all_btn, SW_SHOW);
            ShowWindow(g_app.comp_rec_btn, SW_SHOW);
            ShowWindow(g_app.comp_pnp_btn, SW_SHOW);
            MoveWindow(g_app.output_edit, SIDEBAR_WIDTH + 20, 132,
                       rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 132 - STATUS_HEIGHT - 12, TRUE);
            ShowWindow(g_app.output_edit, SW_SHOW);
            capture_backend_stdout(g_app.output_edit, cb_run_complexity_full, NULL);
            break;

        default:
            break;
    }

    for (i = 0; i < TAB_COUNT; ++i) {
        if (g_app.nav_buttons[i]) InvalidateRect(g_app.nav_buttons[i], NULL, TRUE);
    }
    InvalidateRect(hwnd_main, NULL, TRUE);
}

/* =========================================================================
 * INITIALIZE CHILD CONTROLS
 * ========================================================================= */
static void set_font_all(HWND hwnd, HFONT font) {
    if (hwnd) SendMessageA(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
}

static HWND create_owner_btn(HWND parent, const char *text, int x, int y, int w, int h, int id) {
    HWND btn = CreateWindowExA(
        0, "BUTTON", text,
        WS_CHILD | BS_OWNERDRAW,
        x, y, w, h,
        parent, (HMENU)(INT_PTR)id, GetModuleHandleA(NULL), NULL);
    set_font_all(btn, g_app.font_ui);
    return btn;
}

static void create_all_controls(HWND hwnd) {
    int i;
    LVCOLUMNA col;
    int x0 = SIDEBAR_WIDTH + 20;

    /* Left Sidebar Owner-Draw Navigation Buttons */
    for (i = 0; i < TAB_COUNT; ++i) {
        g_app.nav_buttons[i] = CreateWindowExA(
            0, "BUTTON", TAB_TITLES[i],
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            12, 86 + i * 44, SIDEBAR_WIDTH - 24, 38,
            hwnd, (HMENU)(INT_PTR)(ID_NAV_BASE + i), GetModuleHandleA(NULL), NULL);
        set_font_all(g_app.nav_buttons[i], g_app.font_ui);
    }

    /* Shared Monospace Dark Output Console Edit Box */
    g_app.output_edit = CreateWindowExA(
        WS_EX_CLIENTEDGE, "EDIT", "",
        WS_CHILD | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
        x0, 220, 980, 440,
        hwnd, (HMENU)ID_OUTPUT_EDIT, GetModuleHandleA(NULL), NULL);
    set_font_all(g_app.output_edit, g_app.font_mono);

    /* --- TAB 3: VISITOR MANAGEMENT CONTROLS --- */
    g_app.vis_labels[0] = CreateWindowExA(0, "STATIC", "Visitor ID:", WS_CHILD, x0, 96, 75, 22, hwnd, NULL, NULL, NULL);
    g_app.vis_id_edit   = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "4", WS_CHILD | ES_AUTOHSCROLL, x0 + 78, 93, 65, 26, hwnd, (HMENU)ID_VIS_ID_EDIT, NULL, NULL);
    g_app.vis_labels[1] = CreateWindowExA(0, "STATIC", "Full Name:", WS_CHILD, x0 + 160, 96, 78, 22, hwnd, NULL, NULL, NULL);
    g_app.vis_name_edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "Ananya Deshmukh", WS_CHILD | ES_AUTOHSCROLL, x0 + 240, 93, 195, 26, hwnd, (HMENU)ID_VIS_NAME_EDIT, NULL, NULL);
    g_app.vis_labels[2] = CreateWindowExA(0, "STATIC", "Interest Profile:", WS_CHILD, x0 + 450, 96, 110, 22, hwnd, NULL, NULL, NULL);
    g_app.vis_int_edit  = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "Art", WS_CHILD | ES_AUTOHSCROLL, x0 + 565, 93, 130, 26, hwnd, (HMENU)ID_VIS_INT_EDIT, NULL, NULL);
    g_app.vis_add_btn   = create_owner_btn(hwnd, "Register Visitor", x0 + 710, 91, 160, 30, ID_VIS_ADD_BTN);
    g_app.vis_labels[3] = CreateWindowExA(0, "STATIC", "REGISTERED MUSEUM VISITORS DIRECTORY", WS_CHILD, x0, 144, 340, 22, hwnd, NULL, NULL, NULL);

    g_app.vis_listview = CreateWindowExA(
        WS_EX_CLIENTEDGE, WC_LISTVIEWA, "",
        WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        x0, 172, 980, 480,
        hwnd, (HMENU)ID_VIS_LISTVIEW, GetModuleHandleA(NULL), NULL);
    style_dark_listview(g_app.vis_listview);

    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT | LVCF_WIDTH;
    col.cx = 160; col.pszText = "Registry ID"; ListView_InsertColumn(g_app.vis_listview, 0, &col);
    col.cx = 430; col.pszText = "Visitor Full Name"; ListView_InsertColumn(g_app.vis_listview, 1, &col);
    col.cx = 440; col.pszText = "Curatorial Interest Category"; ListView_InsertColumn(g_app.vis_listview, 2, &col);

    for (i = 0; i < 4; ++i) set_font_all(g_app.vis_labels[i], g_app.font_ui_bold);
    set_font_all(g_app.vis_id_edit, g_app.font_ui);
    set_font_all(g_app.vis_name_edit, g_app.font_ui);
    set_font_all(g_app.vis_int_edit, g_app.font_ui);
    set_font_all(g_app.vis_listview, g_app.font_ui);

    /* --- TAB 4: EXHIBIT MANAGEMENT CONTROLS --- */
    g_app.ex_labels[0] = CreateWindowExA(0, "STATIC", "ID:", WS_CHILD, x0, 94, 24, 22, hwnd, NULL, NULL, NULL);
    g_app.ex_id_edit   = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "9", WS_CHILD | ES_AUTOHSCROLL, x0 + 26, 91, 46, 25, hwnd, (HMENU)ID_EX_ID_EDIT, NULL, NULL);
    g_app.ex_labels[1] = CreateWindowExA(0, "STATIC", "Name:", WS_CHILD, x0 + 82, 94, 46, 22, hwnd, NULL, NULL, NULL);
    g_app.ex_name_edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "Astrolabe Navigation Disc", WS_CHILD | ES_AUTOHSCROLL, x0 + 130, 91, 185, 25, hwnd, (HMENU)ID_EX_NAME_EDIT, NULL, NULL);
    g_app.ex_labels[2] = CreateWindowExA(0, "STATIC", "Category:", WS_CHILD, x0 + 325, 94, 66, 22, hwnd, NULL, NULL, NULL);
    g_app.ex_cat_edit  = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "Science", WS_CHILD | ES_AUTOHSCROLL, x0 + 393, 91, 95, 25, hwnd, (HMENU)ID_EX_CAT_EDIT, NULL, NULL);
    g_app.ex_labels[3] = CreateWindowExA(0, "STATIC", "Space:", WS_CHILD, x0 + 498, 94, 46, 22, hwnd, NULL, NULL, NULL);
    g_app.ex_space_edit= CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "6", WS_CHILD | ES_AUTOHSCROLL, x0 + 546, 91, 45, 25, hwnd, (HMENU)ID_EX_SPACE_EDIT, NULL, NULL);
    g_app.ex_labels[4] = CreateWindowExA(0, "STATIC", "Interest:", WS_CHILD, x0 + 600, 94, 58, 22, hwnd, NULL, NULL, NULL);
    g_app.ex_int_edit  = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "91", WS_CHILD | ES_AUTOHSCROLL, x0 + 660, 91, 45, 25, hwnd, (HMENU)ID_EX_INT_EDIT, NULL, NULL);
    g_app.ex_labels[5] = CreateWindowExA(0, "STATIC", "Room:", WS_CHILD, x0 + 715, 94, 44, 22, hwnd, NULL, NULL, NULL);
    g_app.ex_room_edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "1", WS_CHILD | ES_AUTOHSCROLL, x0 + 762, 91, 42, 25, hwnd, (HMENU)ID_EX_ROOM_EDIT, NULL, NULL);

    g_app.ex_labels[6] = CreateWindowExA(0, "STATIC", "Description:", WS_CHILD, x0, 128, 82, 22, hwnd, NULL, NULL, NULL);
    g_app.ex_desc_edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "Medieval brass celestial astrolabe for astronomical measurement", WS_CHILD | ES_AUTOHSCROLL, x0 + 86, 125, 490, 25, hwnd, (HMENU)ID_EX_DESC_EDIT, NULL, NULL);
    g_app.ex_add_btn   = create_owner_btn(hwnd, "Add Exhibit to Room", x0 + 588, 123, 175, 28, ID_EX_ADD_BTN);

    g_app.ex_sort_merge_btn  = create_owner_btn(hwnd, "Merge Sort (Interest Desc)", x0, 164, 185, 30, ID_EX_SORT_MERGE_BTN);
    g_app.ex_sort_quick_btn  = create_owner_btn(hwnd, "Quick Sort (ID Asc)", x0 + 195, 164, 160, 30, ID_EX_SORT_QUICK_BTN);
    g_app.ex_labels[7]       = CreateWindowExA(0, "STATIC", "Search ID:", WS_CHILD, x0 + 375, 170, 72, 22, hwnd, NULL, NULL, NULL);
    g_app.ex_bsearch_edit    = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "4", WS_CHILD | ES_AUTOHSCROLL, x0 + 450, 166, 52, 26, hwnd, (HMENU)ID_EX_BSEARCH_ID_EDIT, NULL, NULL);
    g_app.ex_bsearch_it_btn  = create_owner_btn(hwnd, "Iterative Binary Search", x0 + 512, 164, 175, 30, ID_EX_BSEARCH_IT_BTN);
    g_app.ex_bsearch_rec_btn = create_owner_btn(hwnd, "Recursive Binary Search", x0 + 696, 164, 175, 30, ID_EX_BSEARCH_REC_BTN);

    g_app.ex_listview = CreateWindowExA(
        WS_EX_CLIENTEDGE, WC_LISTVIEWA, "",
        WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        x0, 206, 980, 450,
        hwnd, (HMENU)ID_EX_LISTVIEW, GetModuleHandleA(NULL), NULL);
    style_dark_listview(g_app.ex_listview);

    col.cx = 55;  col.pszText = "ID";           ListView_InsertColumn(g_app.ex_listview, 0, &col);
    col.cx = 200; col.pszText = "Exhibit Name"; ListView_InsertColumn(g_app.ex_listview, 1, &col);
    col.cx = 105; col.pszText = "Category";     ListView_InsertColumn(g_app.ex_listview, 2, &col);
    col.cx = 80;  col.pszText = "Gallery";      ListView_InsertColumn(g_app.ex_listview, 3, &col);
    col.cx = 85;  col.pszText = "Space";        ListView_InsertColumn(g_app.ex_listview, 4, &col);
    col.cx = 90;  col.pszText = "Interest";     ListView_InsertColumn(g_app.ex_listview, 5, &col);
    col.cx = 415; col.pszText = "Curatorial Description"; ListView_InsertColumn(g_app.ex_listview, 6, &col);

    for (i = 0; i < 8; ++i) set_font_all(g_app.ex_labels[i], g_app.font_ui_bold);
    set_font_all(g_app.ex_id_edit, g_app.font_ui);
    set_font_all(g_app.ex_name_edit, g_app.font_ui);
    set_font_all(g_app.ex_cat_edit, g_app.font_ui);
    set_font_all(g_app.ex_space_edit, g_app.font_ui);
    set_font_all(g_app.ex_int_edit, g_app.font_ui);
    set_font_all(g_app.ex_room_edit, g_app.font_ui);
    set_font_all(g_app.ex_desc_edit, g_app.font_ui);
    set_font_all(g_app.ex_bsearch_edit, g_app.font_ui);
    set_font_all(g_app.ex_listview, g_app.font_ui);

    /* --- TAB 5: ROUTE OPTIMIZER CONTROLS (8 Distinct Graph / Flow Algorithms) --- */
    g_app.route_labels[0] = CreateWindowExA(0, "STATIC", "Origin Room:", WS_CHILD, x0, 92, 92, 22, hwnd, NULL, NULL, NULL);
    g_app.route_src_combo = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, x0 + 95, 88, 210, 200, hwnd, (HMENU)ID_ROUTE_SRC_COMBO, NULL, NULL);
    g_app.route_labels[1] = CreateWindowExA(0, "STATIC", "Target Room:", WS_CHILD, x0 + 325, 92, 92, 22, hwnd, NULL, NULL, NULL);
    g_app.route_dst_combo = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, x0 + 420, 88, 210, 200, hwnd, (HMENU)ID_ROUTE_DST_COMBO, NULL, NULL);

    g_app.route_dijk_btn    = create_owner_btn(hwnd, "Dijkstra Path",      x0,       124, 114, 30, ID_ROUTE_DIJK_BTN);
    g_app.route_bf_btn      = create_owner_btn(hwnd, "Bellman-Ford",       x0 + 120, 124, 114, 30, ID_ROUTE_BF_BTN);
    g_app.route_fw_btn      = create_owner_btn(hwnd, "Floyd-Warshall",     x0 + 240, 124, 118, 30, ID_ROUTE_FW_BTN);
    g_app.route_tsp_btn     = create_owner_btn(hwnd, "Held-Karp TSP",      x0 + 364, 124, 118, 30, ID_ROUTE_TSP_BTN);
    g_app.route_prim_btn    = create_owner_btn(hwnd, "Prim MST",           x0 + 488, 124, 102, 30, ID_ROUTE_PRIM_BTN);
    g_app.route_kruskal_btn = create_owner_btn(hwnd, "Kruskal MST",        x0 + 596, 124, 108, 30, ID_ROUTE_KRUSKAL_BTN);
    g_app.route_flow_btn    = create_owner_btn(hwnd, "Ford-Fulkerson",     x0 + 710, 124, 122, 30, ID_ROUTE_FLOW_BTN);
    g_app.route_match_btn   = create_owner_btn(hwnd, "Bipartite Match",    x0 + 838, 124, 126, 30, ID_ROUTE_MATCH_BTN);

    set_font_all(g_app.route_labels[0], g_app.font_ui_bold);
    set_font_all(g_app.route_labels[1], g_app.font_ui_bold);
    set_font_all(g_app.route_src_combo, g_app.font_ui);
    set_font_all(g_app.route_dst_combo, g_app.font_ui);

    /* --- TAB 6: EXHIBIT OPTIMIZATION CONTROLS --- */
    g_app.opt_label    = CreateWindowExA(0, "STATIC", "Gallery Display Space Budget (units):", WS_CHILD, x0, 94, 265, 22, hwnd, NULL, NULL, NULL);
    g_app.opt_cap_edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "25", WS_CHILD | ES_AUTOHSCROLL, x0 + 270, 91, 75, 26, hwnd, (HMENU)ID_OPT_CAP_EDIT, NULL, NULL);
    g_app.opt_run_btn  = create_owner_btn(hwnd, "Execute All 6 Knapsack Solvers (Fractional, DP, Backtracking & B&B)", x0 + 360, 89, 460, 30, ID_OPT_RUN_BTN);
    set_font_all(g_app.opt_label, g_app.font_ui_bold);
    set_font_all(g_app.opt_cap_edit, g_app.font_ui);

    /* --- TAB 7: ALGORITHM WORKBENCH CONTROLS (5 Categories in 3 + 2 Balanced Layout) --- */
    for (i = 0; i < WB_CATEGORY_COUNT; ++i) {
        g_app.wb_cat_btns[i] = create_owner_btn(
            hwnd, WB_CATEGORY_TITLES[i],
            x0, 88, 310, 34,
            ID_WB_CAT_DNC_BTN + i);
    }
    {
        RECT init_rc;
        GetClientRect(hwnd, &init_rc);
        layout_workbench_buttons(init_rc.right);
    }

    /* --- TAB 8: SCENARIO SIMULATION CONTROLS --- */
    g_app.scen_normal_btn  = create_owner_btn(hwnd, "Run Scenario 1: Normal Operation",   x0,       89, 235, 32, ID_SCEN_NORMAL_BTN);
    g_app.scen_shock_btn   = create_owner_btn(hwnd, "Run Scenario 2: Capacity Shock",     x0 + 245, 89, 235, 32, ID_SCEN_SHOCK_BTN);
    g_app.scen_stress_btn  = create_owner_btn(hwnd, "Run Scenario 3: Stress (12x48)",     x0 + 490, 89, 235, 32, ID_SCEN_STRESS_BTN);
    g_app.scen_compare_btn = create_owner_btn(hwnd, "Compare All Three Scenarios",        x0 + 735, 89, 225, 32, ID_SCEN_COMPARE_BTN);

    /* --- TAB 9: PERFORMANCE ANALYTICS CONTROLS --- */
    g_app.bench_run_btn = create_owner_btn(hwnd, "Execute Empirical clock() Scalability Benchmarks & Update Charts", x0, 89, 430, 32, ID_BENCH_RUN_BTN);

    /* --- TAB 10: COMPLEXITY ANALYSIS CONTROLS --- */
    g_app.comp_all_btn = create_owner_btn(hwnd, "Full Technical Report (All Sections)", x0,       89, 260, 32, ID_COMP_ALL_BTN);
    g_app.comp_rec_btn = create_owner_btn(hwnd, "Recurrence Relations & Master Theorem", x0 + 272, 89, 280, 32, ID_COMP_REC_BTN);
    g_app.comp_pnp_btn = create_owner_btn(hwnd, "P / NP Classification & Reductions",    x0 + 564, 89, 270, 32, ID_COMP_PNP_BTN);

    refresh_room_combos();
    refresh_visitors_listview();
    refresh_exhibits_listview();
}

/* =========================================================================
 * SCREENSHOT CAPTURE UTILITY (24-BIT BMP) FOR SELF-TEST VERIFICATION
 * ========================================================================= */
static int save_window_bmp(HWND hwnd, const char *filepath) {
    RECT rc;
    int w, h, stride;
    HDC hdc_win, hdc_mem;
    HBITMAP hbm, old_bm;
    BITMAPINFOHEADER bih;
    BITMAPFILEHEADER bfh;
    unsigned char *pixels;
    FILE *fp;

    if (!hwnd || !filepath) return 0;
    GetClientRect(hwnd, &rc);
    w = rc.right - rc.left;
    h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return 0;

    hdc_win = GetDC(hwnd);
    hdc_mem = CreateCompatibleDC(hdc_win);
    hbm = CreateCompatibleBitmap(hdc_win, w, h);
    old_bm = (HBITMAP)SelectObject(hdc_mem, hbm);

    if (!PrintWindow(hwnd, hdc_mem, PW_CLIENTONLY)) {
        BitBlt(hdc_mem, 0, 0, w, h, hdc_win, 0, 0, SRCCOPY);
    }

    stride = ((w * 3 + 3) & ~3);
    pixels = (unsigned char *)malloc((size_t)stride * (size_t)h);
    if (!pixels) {
        SelectObject(hdc_mem, old_bm);
        DeleteObject(hbm);
        DeleteDC(hdc_mem);
        ReleaseDC(hwnd, hdc_win);
        return 0;
    }

    memset(&bih, 0, sizeof(bih));
    bih.biSize = sizeof(bih);
    bih.biWidth = w;
    bih.biHeight = h;
    bih.biPlanes = 1;
    bih.biBitCount = 24;
    bih.biCompression = BI_RGB;
    GetDIBits(hdc_mem, hbm, 0, (UINT)h, pixels, (BITMAPINFO *)&bih, DIB_RGB_COLORS);

    memset(&bfh, 0, sizeof(bfh));
    bfh.bfType = 0x4D42; /* 'BM' */
    bfh.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    bfh.bfSize = bfh.bfOffBits + (DWORD)(stride * h);

    fp = fopen(filepath, "wb");
    if (fp) {
        fwrite(&bfh, sizeof(bfh), 1, fp);
        fwrite(&bih, sizeof(bih), 1, fp);
        fwrite(pixels, 1, (size_t)stride * (size_t)h, fp);
        fclose(fp);
    }

    free(pixels);
    SelectObject(hdc_mem, old_bm);
    DeleteObject(hbm);
    DeleteDC(hdc_mem);
    ReleaseDC(hwnd, hdc_win);
    return 1;
}

/* =========================================================================
 * MAIN WINDOW PROCEDURE
 * ========================================================================= */
static LRESULT CALLBACK MuseumWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            HMENU hMenuBar = CreateMenu();
            HMENU hFileMenu = CreatePopupMenu();
            HMENU hScenMenu = CreatePopupMenu();
            HMENU hHelpMenu = CreatePopupMenu();

            AppendMenuA(hFileMenu, MF_STRING, ID_MENU_LOAD_CSV, "Load Museum from CSV (data/sample_museum.csv)");
            AppendMenuA(hFileMenu, MF_STRING, ID_MENU_SAVE_CSV, "Save Museum to CSV (data/exported_museum.csv)");
            AppendMenuA(hFileMenu, MF_STRING, ID_MENU_EXPORT_JSON, "Export Museum Report to JSON (data/museum_report.json)");
            AppendMenuA(hFileMenu, MF_SEPARATOR, 0, NULL);
            AppendMenuA(hFileMenu, MF_STRING, ID_MENU_RESET_SAMPLE, "Reset Default Sample Museum");
            AppendMenuA(hFileMenu, MF_SEPARATOR, 0, NULL);
            AppendMenuA(hFileMenu, MF_STRING, ID_MENU_EXIT, "Exit");

            AppendMenuA(hScenMenu, MF_STRING, ID_SCEN_NORMAL_BTN, "Scenario 1: Normal Operation");
            AppendMenuA(hScenMenu, MF_STRING, ID_SCEN_SHOCK_BTN, "Scenario 2: Capacity / Corridor Shock");
            AppendMenuA(hScenMenu, MF_STRING, ID_SCEN_STRESS_BTN, "Scenario 3: Large-Data Stress Case");

            AppendMenuA(hHelpMenu, MF_STRING, ID_MENU_ABOUT, "About Project 43 (C11 Museum Control Centre)");

            AppendMenuA(hMenuBar, MF_POPUP, (UINT_PTR)hFileMenu, "&File");
            AppendMenuA(hMenuBar, MF_POPUP, (UINT_PTR)hScenMenu, "&Scenarios");
            AppendMenuA(hMenuBar, MF_POPUP, (UINT_PTR)hHelpMenu, "&Help");
            SetMenu(hwnd, hMenuBar);

            g_app.font_serif_title = CreateFontA(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_ROMAN, "Georgia");
            g_app.font_page_title  = CreateFontA(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_ROMAN, "Georgia");
            g_app.font_section     = CreateFontA(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
            g_app.font_card_val    = CreateFontA(23, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
            g_app.font_ui          = CreateFontA(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
            g_app.font_ui_bold     = CreateFontA(15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
            g_app.font_small       = CreateFontA(13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
            g_app.font_mono        = CreateFontA(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");

            g_app.brush_bg_primary   = CreateSolidBrush(CLR_BG_PRIMARY);
            g_app.brush_bg_secondary = CreateSolidBrush(CLR_BG_SECONDARY);
            g_app.brush_sidebar      = CreateSolidBrush(CLR_SIDEBAR);
            g_app.brush_panel        = CreateSolidBrush(CLR_PANEL);

            /* Load local museum architectural BMP assets once (graceful NULL fallback if missing) */
            g_app.bmp_dashboard_hero   = (HBITMAP)LoadImageA(NULL, "assets/bg_dashboard_hero.bmp",   IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            g_app.bmp_sidebar_marble   = (HBITMAP)LoadImageA(NULL, "assets/bg_sidebar_marble.bmp",   IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            g_app.bmp_gallery_banner   = (HBITMAP)LoadImageA(NULL, "assets/bg_gallery_banner.bmp",   IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            g_app.bmp_rotunda_banner   = (HBITMAP)LoadImageA(NULL, "assets/bg_rotunda_banner.bmp",   IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            g_app.bmp_blueprint_banner = (HBITMAP)LoadImageA(NULL, "assets/bg_blueprint_banner.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            g_app.bmp_floor_canvas     = (HBITMAP)LoadImageA(NULL, "assets/bg_floor_canvas.bmp",     IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

            museum_init(&g_app.museum);
            museum_load_sample_data(&g_app.museum);
            g_app.active_scenario_id = 1;
            snprintf(g_app.scenario_name, sizeof(g_app.scenario_name), "Normal Operation");
            snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Dijkstra Shortest Path");
            g_app.highlighted_distance = dijkstra_get_path(&g_app.museum.graph, 0, 4,
                                                           g_app.highlighted_path, &g_app.highlighted_len);

            create_all_controls(hwnd);
            switch_active_tab(hwnd, TAB_DASHBOARD);
            set_status(hwnd, 0, "System initialized. Active route Room 0 -> Room 4 computed via Dijkstra.");
            return 0;
        }

        case WM_DRAWITEM: {
            const DRAWITEMSTRUCT *dis = (const DRAWITEMSTRUCT *)lParam;
            if (dis && dis->CtlType == ODT_BUTTON) {
                draw_owner_button(dis);
                return TRUE;
            }
            break;
        }

        case WM_SIZE: {
            RECT rc;
            GetClientRect(hwnd, &rc);
            layout_workbench_buttons(rc.right);
            if (g_app.vis_listview) {
                MoveWindow(g_app.vis_listview, SIDEBAR_WIDTH + 20, 172,
                           rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 172 - STATUS_HEIGHT - 14, TRUE);
            }
            if (g_app.ex_listview) {
                MoveWindow(g_app.ex_listview, SIDEBAR_WIDTH + 20, 206,
                           rc.right - SIDEBAR_WIDTH - 40, rc.bottom - 206 - STATUS_HEIGHT - 14, TRUE);
            }
            if (g_app.output_edit && IsWindowVisible(g_app.output_edit)) {
                int top_y = (g_app.active_tab == TAB_ROUTE) ? 462 :
                            (g_app.active_tab == TAB_OPTIMIZE || g_app.active_tab == TAB_SCENARIOS) ? 224 :
                            (g_app.active_tab == TAB_WORKBENCH) ? 176 :
                            (g_app.active_tab == TAB_BENCHMARKS) ? 280 : 132;
                MoveWindow(g_app.output_edit, SIDEBAR_WIDTH + 20, top_y,
                           rc.right - SIDEBAR_WIDTH - 40, rc.bottom - top_y - STATUS_HEIGHT - 12, TRUE);
            }
            InvalidateRect(hwnd, NULL, TRUE);
            return 0;
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdcStatic = (HDC)wParam;
            SetTextColor(hdcStatic, CLR_TEXT_SECONDARY);
            SetBkColor(hdcStatic, CLR_BG_PRIMARY);
            return (INT_PTR)g_app.brush_bg_primary;
        }

        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX: {
            HDC hdcEdit = (HDC)wParam;
            SetTextColor(hdcEdit, CLR_TEXT_PRIMARY);
            SetBkColor(hdcEdit, CLR_BG_SECONDARY);
            return (INT_PTR)g_app.brush_bg_secondary;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);

            if (id >= ID_NAV_BASE && id < ID_NAV_BASE + TAB_COUNT) {
                GuiTab t = (GuiTab)(id - ID_NAV_BASE);
                switch_active_tab(hwnd, t);
                set_status(hwnd, 0, TAB_TITLES[t]);
                return 0;
            }

            switch (id) {
                case ID_MENU_LOAD_CSV: {
                    int n = museum_load_from_csv(&g_app.museum, "data/sample_museum.csv");
                    if (n > 0) {
                        snprintf(g_app.scenario_name, sizeof(g_app.scenario_name), "CSV Dataset (%d exhibits)", n);
                        refresh_room_combos();
                        refresh_exhibits_listview();
                        g_app.highlighted_distance = dijkstra_get_path(&g_app.museum.graph, 0,
                                                                       g_app.museum.room_count - 1,
                                                                       g_app.highlighted_path, &g_app.highlighted_len);
                        InvalidateRect(hwnd, NULL, TRUE);
                        set_status(hwnd, 0, "Loaded museum dataset from data/sample_museum.csv.");
                    } else {
                        set_status(hwnd, 2, "Error: Could not open or parse data/sample_museum.csv.");
                    }
                    return 0;
                }

                case ID_MENU_SAVE_CSV:
                    if (museum_save_to_csv(&g_app.museum, "data/exported_museum.csv")) {
                        set_status(hwnd, 0, "Saved current museum dataset to data/exported_museum.csv.");
                    } else {
                        set_status(hwnd, 2, "Error: Could not write data/exported_museum.csv.");
                    }
                    return 0;

                case ID_MENU_EXPORT_JSON:
                    if (museum_export_report_json(&g_app.museum, "data/museum_report.json")) {
                        set_status(hwnd, 0, "Exported structured JSON report to data/museum_report.json.");
                    } else {
                        set_status(hwnd, 2, "Error: Could not write data/museum_report.json.");
                    }
                    return 0;

                case ID_MENU_RESET_SAMPLE:
                    museum_load_sample_data(&g_app.museum);
                    g_app.active_scenario_id = 1;
                    snprintf(g_app.scenario_name, sizeof(g_app.scenario_name), "Normal Operation");
                    refresh_room_combos();
                    refresh_visitors_listview();
                    refresh_exhibits_listview();
                    g_app.highlighted_distance = dijkstra_get_path(&g_app.museum.graph, 0, 4,
                                                                   g_app.highlighted_path, &g_app.highlighted_len);
                    InvalidateRect(hwnd, NULL, TRUE);
                    set_status(hwnd, 0, "Restored default sample museum dataset.");
                    return 0;

                case ID_MENU_ABOUT:
                    MessageBoxA(hwnd,
                        "Project 43: Museum Visitor Path and Exhibit Placement Optimizer\n"
                        "Theme: Dark Navy + Antique Gold Control Centre\n"
                        "Implementation: Pure ISO C11 + Native Win32 API & GDI",
                        "About Museum Operations Control Centre", MB_OK | MB_ICONINFORMATION);
                    return 0;

                case ID_MENU_EXIT:
                    PostQuitMessage(0);
                    return 0;

                case ID_VIS_ADD_BTN: {
                    Visitor v;
                    char id_buf[32];
                    memset(&v, 0, sizeof(v));
                    GetWindowTextA(g_app.vis_id_edit, id_buf, sizeof(id_buf));
                    GetWindowTextA(g_app.vis_name_edit, v.name, sizeof(v.name));
                    GetWindowTextA(g_app.vis_int_edit, v.interest, sizeof(v.interest));
                    v.id = atoi(id_buf);
                    if (v.id <= 0 || v.name[0] == '\0' || v.interest[0] == '\0') {
                        set_status(hwnd, 1, "Validation Warning: Enter a positive Visitor ID, Full Name, and Interest Category.");
                        return 0;
                    }
                    if (museum_add_visitor(&g_app.museum, &v)) {
                        char next_id[32];
                        snprintf(next_id, sizeof(next_id), "%d", v.id + 1);
                        SetWindowTextA(g_app.vis_id_edit, next_id);
                        refresh_visitors_listview();
                        set_status(hwnd, 0, "Registered new visitor into museum directory.");
                    } else {
                        set_status(hwnd, 2, "Error: Visitor directory capacity reached.");
                    }
                    return 0;
                }

                case ID_EX_ADD_BTN: {
                    Exhibit e;
                    char b_id[32], b_sp[32], b_in[32], b_rm[32];
                    int room_id;
                    memset(&e, 0, sizeof(e));
                    GetWindowTextA(g_app.ex_id_edit, b_id, sizeof(b_id));
                    GetWindowTextA(g_app.ex_name_edit, e.name, sizeof(e.name));
                    GetWindowTextA(g_app.ex_cat_edit, e.category, sizeof(e.category));
                    GetWindowTextA(g_app.ex_space_edit, b_sp, sizeof(b_sp));
                    GetWindowTextA(g_app.ex_int_edit, b_in, sizeof(b_in));
                    GetWindowTextA(g_app.ex_room_edit, b_rm, sizeof(b_rm));
                    GetWindowTextA(g_app.ex_desc_edit, e.description, sizeof(e.description));

                    e.id = atoi(b_id);
                    e.space_required = atoi(b_sp);
                    e.visitor_interest = atoi(b_in);
                    room_id = atoi(b_rm);

                    if (e.id <= 0 || e.name[0] == '\0' || e.space_required <= 0 ||
                        e.visitor_interest < 0 || e.visitor_interest > 100) {
                        set_status(hwnd, 1, "Validation Warning: Ensure Exhibit ID > 0, Space > 0, and Interest is 0..100.");
                        return 0;
                    }
                    if (museum_add_exhibit(&g_app.museum, room_id, &e)) {
                        char next_id[32];
                        snprintf(next_id, sizeof(next_id), "%d", e.id + 1);
                        SetWindowTextA(g_app.ex_id_edit, next_id);
                        refresh_exhibits_listview();
                        set_status(hwnd, 0, "Added new exhibit to gallery room.");
                    } else {
                        set_status(hwnd, 2, "Error: Target Room ID not found or room exhibit capacity full.");
                    }
                    return 0;
                }

                case ID_EX_SORT_MERGE_BTN: {
                    Exhibit list[MAX_EXHIBITS];
                    int count = museum_get_all_exhibits(&g_app.museum, list, MAX_EXHIBITS);
                    merge_sort_exhibits(list, count);
                    populate_exhibits_listview_from_array(list, count);
                    set_status(hwnd, 0, "Sorted exhibits by descending visitor interest using Merge Sort O(n log n).");
                    return 0;
                }

                case ID_EX_SORT_QUICK_BTN: {
                    Exhibit list[MAX_EXHIBITS];
                    int count = museum_get_all_exhibits(&g_app.museum, list, MAX_EXHIBITS);
                    quick_sort_exhibits_by_id(list, count);
                    populate_exhibits_listview_from_array(list, count);
                    set_status(hwnd, 0, "Sorted exhibits by ascending ID using Quick Sort O(n log n).");
                    return 0;
                }

                case ID_EX_BSEARCH_IT_BTN:
                case ID_EX_BSEARCH_REC_BTN: {
                    Exhibit list[MAX_EXHIBITS];
                    int count = museum_get_all_exhibits(&g_app.museum, list, MAX_EXHIBITS);
                    char buf[32], msg_bar[220];
                    int target_id, idx;
                    GetWindowTextA(g_app.ex_bsearch_edit, buf, sizeof(buf));
                    target_id = atoi(buf);
                    quick_sort_exhibits_by_id(list, count);
                    populate_exhibits_listview_from_array(list, count);

                    idx = (id == ID_EX_BSEARCH_IT_BTN)
                        ? binary_search_exhibit_iterative(list, count, target_id)
                        : binary_search_exhibit_recursive(list, 0, count - 1, target_id);
                    if (idx >= 0) {
                        ListView_SetItemState(g_app.ex_listview, idx, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
                        ListView_EnsureVisible(g_app.ex_listview, idx, FALSE);
                        SetFocus(g_app.ex_listview);
                        snprintf(msg_bar, sizeof(msg_bar),
                                 "%s Binary Search O(log n) matched ID %d -> Row #%d: %s (Room %d, Interest %d)",
                                 (id == ID_EX_BSEARCH_IT_BTN) ? "Iterative" : "Recursive",
                                 target_id, idx + 1, list[idx].name, list[idx].room_id, list[idx].visitor_interest);
                        set_status(hwnd, 0, msg_bar);
                    } else {
                        snprintf(msg_bar, sizeof(msg_bar),
                                 "Binary Search: Exhibit ID %d not found in catalog.", target_id);
                        set_status(hwnd, 1, msg_bar);
                    }
                    return 0;
                }

                case ID_ROUTE_DIJK_BTN:
                case ID_ROUTE_BF_BTN:
                case ID_ROUTE_FW_BTN:
                case ID_ROUTE_TSP_BTN:
                case ID_ROUTE_PRIM_BTN:
                case ID_ROUTE_KRUSKAL_BTN:
                case ID_ROUTE_FLOW_BTN:
                case ID_ROUTE_MATCH_BTN: {
                    RouteRunCtx r;
                    r.src = (int)SendMessageA(g_app.route_src_combo, CB_GETCURSEL, 0, 0);
                    r.dst = (int)SendMessageA(g_app.route_dst_combo, CB_GETCURSEL, 0, 0);
                    if (r.src < 0) r.src = 0;
                    if (r.dst < 0) r.dst = g_app.museum.room_count - 1;

                    if (id == ID_ROUTE_DIJK_BTN) {
                        r.mode = 1;
                        snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Dijkstra Shortest Path");
                        g_app.highlighted_distance = dijkstra_get_path(&g_app.museum.graph, r.src, r.dst,
                                                                       g_app.highlighted_path, &g_app.highlighted_len);
                    } else if (id == ID_ROUTE_BF_BTN) {
                        r.mode = 2;
                        snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Bellman-Ford Shortest Path");
                        g_app.highlighted_distance = dijkstra_get_path(&g_app.museum.graph, r.src, r.dst,
                                                                       g_app.highlighted_path, &g_app.highlighted_len);
                    } else if (id == ID_ROUTE_FW_BTN) {
                        r.mode = 3;
                        snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Floyd-Warshall All-Pairs");
                    } else if (id == ID_ROUTE_TSP_BTN) {
                        int tour[GRAPH_MAX_ROOMS + 1];
                        int cost = tsp_held_karp(&g_app.museum.graph, r.src, tour);
                        r.mode = 4;
                        snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Held-Karp Exact DP TSP");
                        if (cost < GRAPH_INF) {
                            int k;
                            g_app.highlighted_len = g_app.museum.graph.vertex_count + 1;
                            for (k = 0; k < g_app.highlighted_len; ++k) g_app.highlighted_path[k] = tour[k];
                            g_app.highlighted_distance = cost;
                        }
                    } else if (id == ID_ROUTE_PRIM_BTN) {
                        r.mode = 5;
                        snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Prim's MST Backbone");
                    } else if (id == ID_ROUTE_KRUSKAL_BTN) {
                        r.mode = 6;
                        snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Kruskal's MST Backbone");
                    } else if (id == ID_ROUTE_FLOW_BTN) {
                        r.mode = 7;
                        snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Ford-Fulkerson Crowd Flow");
                    } else {
                        r.mode = 8;
                        snprintf(g_app.active_algo_label, sizeof(g_app.active_algo_label), "Bipartite Guide Matching");
                    }
                    capture_backend_stdout(g_app.output_edit, cb_run_route, &r);
                    InvalidateRect(hwnd, NULL, TRUE);
                    set_status(hwnd, 0, g_app.active_algo_label);
                    return 0;
                }

                case ID_OPT_RUN_BTN: {
                    OptRunCtx o;
                    char buf[32];
                    GetWindowTextA(g_app.opt_cap_edit, buf, sizeof(buf));
                    o.capacity = atoi(buf);
                    if (o.capacity <= 0 || o.capacity > 10000) {
                        set_status(hwnd, 1, "Validation Warning: Display space budget must be between 1 and 10000 units.");
                        return 0;
                    }
                    capture_backend_stdout(g_app.output_edit, cb_run_optimization, &o);
                    InvalidateRect(hwnd, NULL, TRUE);
                    set_status(hwnd, 0, "Executed Fractional Knapsack, 0/1 DP, Backtracking, and FIFO/LIFO/Least-Cost B&B.");
                    return 0;
                }

                case ID_WB_CAT_DNC_BTN:
                case ID_WB_CAT_GREEDY_BTN:
                case ID_WB_CAT_DP_BTN:
                case ID_WB_CAT_BT_BTN:
                case ID_WB_CAT_BB_BTN: {
                    int idx = id - ID_WB_CAT_DNC_BTN;
                    int k;
                    g_app.active_wb_category = idx;
                    for (k = 0; k < WB_CATEGORY_COUNT; ++k) InvalidateRect(g_app.wb_cat_btns[k], NULL, TRUE);

                    if (id == ID_WB_CAT_DNC_BTN)         capture_backend_stdout(g_app.output_edit, cb_wb_dnc, &g_app.museum);
                    else if (id == ID_WB_CAT_GREEDY_BTN) capture_backend_stdout(g_app.output_edit, cb_wb_greedy, &g_app.museum);
                    else if (id == ID_WB_CAT_DP_BTN)     capture_backend_stdout(g_app.output_edit, cb_wb_dp, &g_app.museum);
                    else if (id == ID_WB_CAT_BT_BTN)     capture_backend_stdout(g_app.output_edit, cb_wb_bt, &g_app.museum);
                    else                                 capture_backend_stdout(g_app.output_edit, cb_wb_bb, &g_app.museum);
                    set_status(hwnd, 0, WB_CATEGORY_TITLES[idx]);
                    return 0;
                }

                case ID_SCEN_NORMAL_BTN:
                    museum_load_sample_data(&g_app.museum);
                    g_app.active_scenario_id = 1;
                    snprintf(g_app.scenario_name, sizeof(g_app.scenario_name), "Normal Operation");
                    refresh_room_combos();
                    refresh_visitors_listview();
                    refresh_exhibits_listview();
                    g_app.highlighted_distance = dijkstra_get_path(&g_app.museum.graph, 0,
                                                                   g_app.museum.room_count - 1,
                                                                   g_app.highlighted_path, &g_app.highlighted_len);
                    if (g_app.active_tab == TAB_SCENARIOS) {
                        capture_backend_stdout(g_app.output_edit, cb_run_scenarios, NULL);
                    }
                    InvalidateRect(hwnd, NULL, TRUE);
                    set_status(hwnd, 0, "Activated Scenario 1: Normal Operation (5 Galleries, 8 Exhibits).");
                    return 0;

                case ID_SCEN_SHOCK_BTN:
                    museum_load_shock_scenario(&g_app.museum);
                    g_app.active_scenario_id = 2;
                    snprintf(g_app.scenario_name, sizeof(g_app.scenario_name), "Capacity Shock");
                    refresh_room_combos();
                    refresh_visitors_listview();
                    refresh_exhibits_listview();
                    g_app.highlighted_distance = dijkstra_get_path(&g_app.museum.graph, 0,
                                                                   g_app.museum.room_count - 1,
                                                                   g_app.highlighted_path, &g_app.highlighted_len);
                    if (g_app.active_tab == TAB_SCENARIOS) {
                        capture_backend_stdout(g_app.output_edit, cb_run_scenarios, NULL);
                    }
                    InvalidateRect(hwnd, NULL, TRUE);
                    set_status(hwnd, 1, "Activated Scenario 2: Capacity / Constraint Shock (Corridor 1-2 closed).");
                    return 0;

                case ID_SCEN_STRESS_BTN:
                    museum_load_stress_scenario(&g_app.museum);
                    g_app.active_scenario_id = 3;
                    snprintf(g_app.scenario_name, sizeof(g_app.scenario_name), "Stress Case (12x48)");
                    refresh_room_combos();
                    refresh_visitors_listview();
                    refresh_exhibits_listview();
                    g_app.highlighted_distance = dijkstra_get_path(&g_app.museum.graph, 0,
                                                                   g_app.museum.room_count - 1,
                                                                   g_app.highlighted_path, &g_app.highlighted_len);
                    if (g_app.active_tab == TAB_SCENARIOS) {
                        capture_backend_stdout(g_app.output_edit, cb_run_scenarios, NULL);
                    }
                    InvalidateRect(hwnd, NULL, TRUE);
                    set_status(hwnd, 0, "Activated Scenario 3: Large-Data Stress Case (12 Galleries, 48 Exhibits).");
                    return 0;

                case ID_SCEN_COMPARE_BTN:
                    capture_backend_stdout(g_app.output_edit, cb_run_scenarios, NULL);
                    InvalidateRect(hwnd, NULL, TRUE);
                    set_status(hwnd, 0, "Executed full cross-scenario comparison across Normal, Shock, and Stress datasets.");
                    return 0;

                case ID_BENCH_RUN_BTN:
                    set_status(hwnd, 1, "Running empirical clock() scalability benchmarks...");
                    capture_backend_stdout(g_app.output_edit, cb_run_benchmarks_and_record, NULL);
                    InvalidateRect(hwnd, NULL, TRUE);
                    set_status(hwnd, 0, "Completed empirical clock() scalability benchmarks and updated GDI charts.");
                    return 0;

                case ID_COMP_ALL_BTN:
                    capture_backend_stdout(g_app.output_edit, cb_run_complexity_full, NULL);
                    set_status(hwnd, 0, "Displayed complete Complexity Analysis & Polynomial Reduction report.");
                    return 0;

                case ID_COMP_REC_BTN:
                    capture_backend_stdout(g_app.output_edit, cb_run_complexity_recurrences, NULL);
                    set_status(hwnd, 0, "Displayed Recurrence Relations, Master Theorem & Substitution proofs.");
                    return 0;

                case ID_COMP_PNP_BTN:
                    capture_backend_stdout(g_app.output_edit, cb_run_complexity_pnp, NULL);
                    set_status(hwnd, 0, "Displayed P / NP / NP-Complete Classification & Subset-Sum Reduction proof.");
                    return 0;
            }
            break;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc, sidebar_rc, header_rc, status_rc, gold_line;
            Exhibit list[MAX_EXHIBITS];
            int ex_count = museum_get_all_exhibits(&g_app.museum, list, MAX_EXHIBITS);

            GetClientRect(hwnd, &rc);

            /* 1. Left Midnight Navy Sidebar with Classical Marble Colonnade Texture */
            sidebar_rc.left   = 0;
            sidebar_rc.top    = 0;
            sidebar_rc.right  = SIDEBAR_WIDTH;
            sidebar_rc.bottom = rc.bottom;
            draw_cached_bitmap(hdc, g_app.bmp_sidebar_marble, sidebar_rc, CLR_SIDEBAR);

            SetBkMode(hdc, TRANSPARENT);
            SelectObject(hdc, g_app.font_serif_title);
            SetTextColor(hdc, CLR_GOLD_PRIMARY);
            TextOutA(hdc, 18, 18, "MUSEUM OPTIMIZER", 16);

            SelectObject(hdc, g_app.font_small);
            SetTextColor(hdc, CLR_TEXT_SECONDARY);
            TextOutA(hdc, 18, 44, "PROJECT 43  |  OPERATIONS CENTRE", 32);

            gold_line.left = 18; gold_line.top = 68; gold_line.right = SIDEBAR_WIDTH - 18; gold_line.bottom = 69;
            {
                HBRUSH br_gold = CreateSolidBrush(CLR_GOLD_SECONDARY);
                FillRect(hdc, &gold_line, br_gold);
                DeleteObject(br_gold);
            }

            /* 2. Top Header Banner with Section-Specific Museum Imagery */
            header_rc.left   = SIDEBAR_WIDTH;
            header_rc.top    = 0;
            header_rc.right  = rc.right;
            header_rc.bottom = HEADER_HEIGHT;
            {
                HBITMAP banner_bmp = g_app.bmp_blueprint_banner;
                if (g_app.active_tab == TAB_EXHIBITS || g_app.active_tab == TAB_OPTIMIZE) {
                    banner_bmp = g_app.bmp_gallery_banner;
                } else if (g_app.active_tab == TAB_DASHBOARD ||
                           g_app.active_tab == TAB_VISITORS ||
                           g_app.active_tab == TAB_SCENARIOS) {
                    banner_bmp = g_app.bmp_rotunda_banner;
                }
                draw_cached_bitmap(hdc, banner_bmp, header_rc, CLR_BG_SECONDARY);
            }

            gold_line.left = SIDEBAR_WIDTH; gold_line.top = HEADER_HEIGHT - 2;
            gold_line.right = rc.right;     gold_line.bottom = HEADER_HEIGHT;
            {
                HBRUSH br_div = CreateSolidBrush(CLR_GOLD_SECONDARY);
                FillRect(hdc, &gold_line, br_div);
                DeleteObject(br_div);
            }

            SelectObject(hdc, g_app.font_page_title);
            SetTextColor(hdc, CLR_TEXT_PRIMARY);
            TextOutA(hdc, SIDEBAR_WIDTH + 20, 14,
                     TAB_TITLES[g_app.active_tab], (int)strlen(TAB_TITLES[g_app.active_tab]));

            SelectObject(hdc, g_app.font_ui);
            SetTextColor(hdc, CLR_TEXT_SECONDARY);
            TextOutA(hdc, SIDEBAR_WIDTH + 20, 46,
                     TAB_SUBTITLES[g_app.active_tab], (int)strlen(TAB_SUBTITLES[g_app.active_tab]));

            /* 3. View-Specific Custom GDI Panels */
            if (g_app.active_tab == TAB_DASHBOARD) {
                draw_dashboard_view(hdc, rc);
            } else if (g_app.active_tab == TAB_LAYOUT) {
                RECT map_rc = {SIDEBAR_WIDTH + 20, 88, rc.right - 20, rc.bottom - STATUS_HEIGHT - 12};
                draw_museum_floor_map(hdc, map_rc, "FULL-CANVAS ARCHITECTURAL FLOOR LAYOUT & CORRIDOR CAPACITIES");
            } else if (g_app.active_tab == TAB_ROUTE) {
                RECT map_rc = {SIDEBAR_WIDTH + 20, 162, rc.right - 20, 452};
                draw_museum_floor_map(hdc, map_rc, "LIVE ROUTE TELEMETRY & CORRIDOR TOPOLOGY");
            } else if (g_app.active_tab == TAB_OPTIMIZE) {
                draw_optimization_summary_cards(hdc, rc);
            } else if (g_app.active_tab == TAB_SCENARIOS) {
                draw_scenario_cards(hdc, rc);
            } else if (g_app.active_tab == TAB_BENCHMARKS) {
                draw_benchmark_charts(hdc, rc);
            }

            /* 4. Custom GDI Bottom Status Bar */
            status_rc.left   = SIDEBAR_WIDTH;
            status_rc.top    = rc.bottom - STATUS_HEIGHT;
            status_rc.right  = rc.right;
            status_rc.bottom = rc.bottom;
            FillRect(hdc, &status_rc, g_app.brush_sidebar);

            {
                COLORREF dot_clr = (g_app.status_level == 0) ? CLR_SUCCESS :
                                   (g_app.status_level == 1) ? CLR_WARNING : CLR_ERROR;
                HBRUSH br_dot = CreateSolidBrush(dot_clr);
                HPEN pen_dot = CreatePen(PS_SOLID, 1, dot_clr);
                HBRUSH old_b = (HBRUSH)SelectObject(hdc, br_dot);
                HPEN old_p = (HPEN)SelectObject(hdc, pen_dot);
                char status_text[380];

                Ellipse(hdc, SIDEBAR_WIDTH + 18, rc.bottom - 20, SIDEBAR_WIDTH + 28, rc.bottom - 10);
                SelectObject(hdc, old_b);
                SelectObject(hdc, old_p);
                DeleteObject(br_dot);
                DeleteObject(pen_dot);

                snprintf(status_text, sizeof(status_text),
                         "SCENARIO: %s   |   ROOMS: %d   |   EXHIBITS: %d   |   VISITORS: %d   |   STATUS: %s",
                         g_app.scenario_name, g_app.museum.room_count, ex_count,
                         g_app.museum.visitor_count, g_app.status_message);
                SelectObject(hdc, g_app.font_small);
                SetTextColor(hdc, CLR_TEXT_PRIMARY);
                TextOutA(hdc, SIDEBAR_WIDTH + 36, rc.bottom - 22, status_text, (int)strlen(status_text));
            }

            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DESTROY:
            if (g_app.font_serif_title) DeleteObject(g_app.font_serif_title);
            if (g_app.font_page_title)  DeleteObject(g_app.font_page_title);
            if (g_app.font_section)     DeleteObject(g_app.font_section);
            if (g_app.font_card_val)    DeleteObject(g_app.font_card_val);
            if (g_app.font_ui)          DeleteObject(g_app.font_ui);
            if (g_app.font_ui_bold)     DeleteObject(g_app.font_ui_bold);
            if (g_app.font_small)       DeleteObject(g_app.font_small);
            if (g_app.font_mono)        DeleteObject(g_app.font_mono);
            if (g_app.brush_bg_primary)   DeleteObject(g_app.brush_bg_primary);
            if (g_app.brush_bg_secondary) DeleteObject(g_app.brush_bg_secondary);
            if (g_app.brush_sidebar)      DeleteObject(g_app.brush_sidebar);
            if (g_app.brush_panel)        DeleteObject(g_app.brush_panel);
            if (g_app.bmp_dashboard_hero)   DeleteObject(g_app.bmp_dashboard_hero);
            if (g_app.bmp_sidebar_marble)   DeleteObject(g_app.bmp_sidebar_marble);
            if (g_app.bmp_gallery_banner)   DeleteObject(g_app.bmp_gallery_banner);
            if (g_app.bmp_rotunda_banner)   DeleteObject(g_app.bmp_rotunda_banner);
            if (g_app.bmp_blueprint_banner) DeleteObject(g_app.bmp_blueprint_banner);
            if (g_app.bmp_floor_canvas)     DeleteObject(g_app.bmp_floor_canvas);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int run_museum_gui(int auto_self_test, const char *screenshot_dir) {
    WNDCLASSEXA wc;
    HWND hwnd;
    MSG msg;
    INITCOMMONCONTROLSEX icex;

    memset(&g_app, 0, sizeof(g_app));
    icex.dwSize = sizeof(icex);
    icex.dwICC = ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES | ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icex);

    memset(&wc, 0, sizeof(wc));
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = MuseumWndProc;
    wc.hInstance     = GetModuleHandleA(NULL);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hbrBackground = CreateSolidBrush(CLR_BG_PRIMARY);
    wc.lpszClassName = "MuseumOptimizerControlCentreWndClass";

    if (!RegisterClassExA(&wc)) {
        MessageBoxA(NULL, "Failed to register Win32 window class.", "Fatal Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    hwnd = CreateWindowExA(
        0,
        "MuseumOptimizerControlCentreWndClass",
        "Museum Visitor Path & Exhibit Placement Optimizer — Operations Control Centre (C11)",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        40, 30, 1340, 760,
        NULL, NULL, GetModuleHandleA(NULL), NULL);

    if (!hwnd) {
        MessageBoxA(NULL, "Failed to create main application window.", "Fatal Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    if (auto_self_test) {
        int t;
        int self_test_failed = 0;
        char verify_buf[8192];
        static const char *shot_names[TAB_COUNT] = {
            "view_01_dashboard.bmp",
            "view_02_layout.bmp",
            "view_03_visitors.bmp",
            "view_04_exhibits.bmp",
            "view_05_route.bmp",
            "view_06_optimize.bmp",
            "view_07_workbench.bmp",
            "view_08_scenarios.bmp",
            "view_09_benchmarks.bmp",
            "view_10_complexity.bmp"
        };

        for (t = 0; t < TAB_COUNT; ++t) {
            MSG peek_msg;
            SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_NAV_BASE + t, BN_CLICKED), 0);
            if (t == TAB_OPTIMIZE) {
                SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_OPT_RUN_BTN, BN_CLICKED), 0);
                GetWindowTextA(g_app.output_edit, verify_buf, sizeof(verify_buf));
                if (strstr(verify_buf, "FRACTIONAL KNAPSACK") == NULL ||
                    strstr(verify_buf, "DYNAMIC PROGRAMMING") == NULL ||
                    strstr(verify_buf, "BACKTRACKING") == NULL ||
                    strstr(verify_buf, "FIFO BRANCH-AND-BOUND") == NULL ||
                    strstr(verify_buf, "LIFO BRANCH-AND-BOUND") == NULL ||
                    strstr(verify_buf, "LEAST-COST BRANCH-AND-BOUND") == NULL) {
                    self_test_failed = 1;
                }
            }
            while (PeekMessageA(&peek_msg, NULL, 0, 0, PM_REMOVE)) {
                TranslateMessage(&peek_msg);
                DispatchMessageA(&peek_msg);
            }
            RedrawWindow(hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
            if (screenshot_dir && screenshot_dir[0] != '\0') {
                char path[MAX_PATH];
                snprintf(path, sizeof(path), "%s/%s", screenshot_dir, shot_names[t]);
                save_window_bmp(hwnd, path);
            }
        }

        /* Exercise remaining interactive buttons across views */
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_VIS_ADD_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_EX_ADD_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_EX_SORT_MERGE_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_EX_SORT_QUICK_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_EX_BSEARCH_IT_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_EX_BSEARCH_REC_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_ROUTE_DIJK_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_ROUTE_BF_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_ROUTE_FW_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_ROUTE_TSP_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_ROUTE_PRIM_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_ROUTE_KRUSKAL_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_ROUTE_FLOW_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_ROUTE_MATCH_BTN, BN_CLICKED), 0);
        for (t = 0; t < WB_CATEGORY_COUNT; ++t) {
            SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_WB_CAT_DNC_BTN + t, BN_CLICKED), 0);
            GetWindowTextA(g_app.output_edit, verify_buf, sizeof(verify_buf));
            if (verify_buf[0] == '\0') {
                self_test_failed = 1;
            }
        }
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_SCEN_SHOCK_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_SCEN_STRESS_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_SCEN_NORMAL_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_COMP_REC_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_COMP_PNP_BTN, BN_CLICKED), 0);
        SendMessageA(hwnd, WM_COMMAND, MAKEWPARAM(ID_COMP_ALL_BTN, BN_CLICKED), 0);

        DestroyWindow(hwnd);
        if (self_test_failed) return 2;
    }

    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return (int)msg.wParam;
}
