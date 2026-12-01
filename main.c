#include "museum.h"
#include "algorithms.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int read_int(const char *prompt) {
    char buffer[128];
    char *end;
    long value;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buffer, sizeof(buffer), stdin)) return 0;
        value = strtol(buffer, &end, 10);
        if (end == buffer || (*end != '\n' && *end != '\0' && *end != '\r')) {
            puts("Please enter a valid integer.");
            continue;
        }
        return (int)value;
    }
}

static void read_line(const char *prompt, char *out, size_t size) {
    printf("%s", prompt);
    if (fgets(out, (int)size, stdin)) {
        out[strcspn(out, "\r\n")] = '\0';
    } else {
        out[0] = '\0';
    }
}

int main(void) {
    Museum museum;
    int choice;

    museum_init(&museum);
    museum_load_sample_data(&museum);

    do {
        puts("\n======================================================================");
        puts("       MUSEUM VISITOR PATH & EXHIBIT PLACEMENT OPTIMIZER (C11)");
        puts("======================================================================");
        puts("  [Museum Management & Data I/O]");
        puts("   1. View museum overview (rooms, capacities, exhibits, visitors)");
        puts("   2. View corridor graph connections & capacities");
        puts("   3. Register a new visitor");
        puts("   4. Add a new exhibit to a room");
        puts("   5. Load / Save / Export museum dataset (CSV & JSON)");
        puts("  [Core Routing, Sorting & Exhibit Placement]");
        puts("   6. Shortest route: Dijkstra vs Bellman-Ford vs Floyd-Warshall");
        puts("   7. Sort & Search exhibits (Merge Sort, Quick Sort, Binary Search)");
        puts("   8. Optimize exhibit selection (Fractional Greedy vs 0/1 Knapsack DP)");
        puts("   9. Full-museum optimal tour (Held-Karp TSP) & Infrastructure MST");
        puts("  [Complete Syllabus Algorithm Workbenches]");
        puts("  10. Divide & Conquer Suite (Max Subarray, Fast Power, Celebrity, Strassen)");
        puts("  11. Greedy & Dynamic Programming Suite (Scheduling, Huffman, MCM, LCS, OBST)");
        puts("  12. Backtracking & Branch-and-Bound Suite (N-Queens, Subset Sum, FIFO/LIFO/LC B&B)");
        puts("  13. Network Flow, Bipartite Matching, CRT & String Matching Suite");
        puts("  [Scenarios, Benchmarks & Complexity Analysis]");
        puts("  14. Run 3 Realistic Cultural Technology Scenarios (Normal, Shock, Stress)");
        puts("  15. Run Empirical Performance Benchmarks (clock() timing)");
        puts("  16. View Recurrence Solutions, P/NP Classification & Reduction Report");
        puts("   0. Exit");
        puts("----------------------------------------------------------------------");

        choice = read_int("Enter choice (0-16): ");

        switch (choice) {
            case 1:
                museum_display_overview(&museum);
                break;

            case 2:
                graph_display(&museum.graph);
                break;

            case 3: {
                Visitor v;
                memset(&v, 0, sizeof(v));
                v.id = read_int("Visitor ID: ");
                read_line("Visitor name: ", v.name, sizeof(v.name));
                read_line("Visitor interest/category: ", v.interest, sizeof(v.interest));
                if (v.id <= 0 || v.name[0] == '\0') {
                    puts("Invalid visitor details.");
                } else if (museum_add_visitor(&museum, &v)) {
                    puts("Visitor registered successfully.");
                } else {
                    puts("Visitor storage is full.");
                }
                break;
            }

            case 4: {
                Exhibit e;
                int room_id;
                memset(&e, 0, sizeof(e));
                e.id = read_int("Exhibit ID: ");
                read_line("Exhibit name: ", e.name, sizeof(e.name));
                read_line("Category: ", e.category, sizeof(e.category));
                e.space_required = read_int("Space required (positive integer): ");
                e.visitor_interest = read_int("Visitor-interest score (0-100): ");
                room_id = read_int("Room ID: ");
                read_line("Short description (optional): ", e.description, sizeof(e.description));
                if (e.id <= 0 || e.space_required <= 0 || e.visitor_interest < 0 || e.visitor_interest > 100) {
                    puts("Invalid exhibit details.");
                } else if (museum_add_exhibit(&museum, room_id, &e)) {
                    puts("Exhibit added successfully.");
                } else {
                    puts("Room not found or exhibit storage is full.");
                }
                break;
            }

            case 5: {
                int io_op;
                puts("\n--- Dataset & Persistence Menu ---");
                puts("1. Load from data/sample_museum.csv");
                puts("2. Reset to rich default sample dataset");
                puts("3. Save current museum to data/exported_museum.csv");
                puts("4. Export current museum report to data/museum_report.json");
                io_op = read_int("Select option (1-4): ");
                if (io_op == 1) {
                    int n = museum_load_from_csv(&museum, "data/sample_museum.csv");
                    if (n > 0) printf("Loaded %d exhibit records from data/sample_museum.csv.\n", n);
                    else puts("Failed to load data/sample_museum.csv.");
                } else if (io_op == 2) {
                    museum_load_sample_data(&museum);
                    puts("Restored rich default sample museum dataset.");
                } else if (io_op == 3) {
                    if (museum_save_to_csv(&museum, "data/exported_museum.csv"))
                        puts("Saved museum dataset to data/exported_museum.csv.");
                    else
                        puts("Error saving CSV file.");
                } else if (io_op == 4) {
                    if (museum_export_report_json(&museum, "data/museum_report.json"))
                        puts("Exported JSON report to data/museum_report.json.");
                    else
                        puts("Error exporting JSON file.");
                } else {
                    puts("Invalid persistence option.");
                }
                break;
            }

            case 6: {
                int max_r = museum.graph.vertex_count - 1;
                int src = read_int("Starting room ID: ");
                int dst = read_int("Destination room ID: ");
                int fw[GRAPH_MAX_ROOMS][GRAPH_MAX_ROOMS];
                if (src < 0 || dst < 0 || src > max_r || dst > max_r) {
                    printf("Invalid room ID. Valid IDs are 0 to %d.\n", max_r);
                    break;
                }
                dijkstra_shortest_path(&museum.graph, src, dst);
                bellman_ford_shortest_path(&museum.graph, src, dst);
                floyd_warshall_all_pairs(&museum.graph, fw);
                if (fw[src][dst] < GRAPH_INF) {
                    printf("[Floyd-Warshall] All-Pairs Lookup Distance (R%d -> R%d): %d units\n",
                           src, dst, fw[src][dst]);
                }
                break;
            }

            case 7: {
                Exhibit list_ms[MAX_EXHIBITS], list_qs[MAX_EXHIBITS];
                int count = museum_get_all_exhibits(&museum, list_ms, MAX_EXHIBITS);
                int i, target_id, idx_it, idx_rec;
                memcpy(list_qs, list_ms, (size_t)count * sizeof(Exhibit));

                merge_sort_exhibits(list_ms, count);
                puts("\n[Merge Sort] Exhibits by descending visitor-interest score:");
                for (i = 0; i < count; ++i) {
                    printf("  ID %-3d | %-26s | %-10s | Space: %2d | Interest: %3d\n",
                           list_ms[i].id, list_ms[i].name, list_ms[i].category,
                           list_ms[i].space_required, list_ms[i].visitor_interest);
                }

                quick_sort_exhibits_by_id(list_qs, count);
                target_id = read_int("\nEnter Exhibit ID to search via Binary Search (or 0 to skip): ");
                if (target_id > 0) {
                    idx_it  = binary_search_exhibit_iterative(list_qs, count, target_id);
                    idx_rec = binary_search_exhibit_recursive(list_qs, 0, count - 1, target_id);
                    if (idx_it >= 0 && idx_it == idx_rec) {
                        printf("Found Exhibit ID %d: %s (%s, Room %d, Space %d, Interest %d)\n",
                               list_qs[idx_it].id, list_qs[idx_it].name, list_qs[idx_it].category,
                               list_qs[idx_it].room_id, list_qs[idx_it].space_required,
                               list_qs[idx_it].visitor_interest);
                    } else {
                        printf("Exhibit ID %d not found.\n", target_id);
                    }
                }
                break;
            }

            case 8: {
                Exhibit list[MAX_EXHIBITS];
                int count = museum_get_all_exhibits(&museum, list, MAX_EXHIBITS);
                int capacity = read_int("Available display-space units (0-10000): ");
                if (capacity < 0 || capacity > 10000) {
                    puts("Capacity must be between 0 and 10000.");
                    break;
                }
                printf("\n[Fractional Knapsack Greedy Upper Bound]: %.2f interest score\n",
                       fractional_knapsack_exhibits(list, count, capacity));
                knapsack_exhibits(list, count, capacity);
                printf("[Least-Cost Branch & Bound Exact Verification]: %d interest score\n",
                       knapsack_bb_least_cost(list, count, capacity));
                break;
            }

            case 9: {
                int tour[GRAPH_MAX_ROOMS + 1];
                int cost = tsp_held_karp(&museum.graph, 0, tour);
                int i;
                puts("\n[Held-Karp Exact Dynamic Programming TSP]");
                if (cost < GRAPH_INF) {
                    printf("Optimal Full-Museum Tour Distance: %d units\nRoute: ", cost);
                    for (i = 0; i <= museum.graph.vertex_count; ++i) {
                        printf("Room %d%s", tour[i], (i < museum.graph.vertex_count) ? " -> " : "\n");
                    }
                } else {
                    puts("No complete tour possible (graph disconnected or too large).");
                }
                prim_mst(&museum.graph);
                kruskal_mst(&museum.graph);
                break;
            }

            case 10:
                demo_divide_and_conquer(&museum);
                break;

            case 11:
                demo_greedy_and_dp(&museum);
                break;

            case 12:
                demo_backtracking_and_bb(&museum);
                break;

            case 13: {
                char pattern[80];
                read_line("Enter keyword to search across exhibit descriptions (press Enter for 'robotics'): ",
                          pattern, sizeof(pattern));
                demo_flow_string_math(&museum, pattern);
                break;
            }

            case 14:
                run_three_scenarios_comparison();
                break;

            case 15:
                run_performance_benchmarks();
                break;

            case 16:
                display_complexity_and_reduction_report();
                break;

            case 0:
                puts("Thank you for using Museum Optimizer!");
                break;

            default:
                puts("Invalid menu choice. Please enter a number between 0 and 16.");
        }
    } while (choice != 0);

    return 0;
}
