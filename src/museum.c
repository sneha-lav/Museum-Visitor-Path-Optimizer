#include "museum.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void museum_init(Museum *museum) {
    if (!museum) return;
    memset(museum, 0, sizeof(*museum));
    graph_init(&museum->graph, 0);
}

int museum_add_room(Museum *museum, int id, const char *name, int capacity) {
    Room *room;
    int i;
    if (!museum || !name || capacity < 0) return 0;
    for (i = 0; i < museum->room_count; ++i) {
        if (museum->rooms[i].id == id) {
            snprintf(museum->rooms[i].name, sizeof(museum->rooms[i].name), "%s", name);
            museum->rooms[i].capacity = capacity;
            return 1;
        }
    }
    if (museum->room_count >= MAX_ROOMS) return 0;
    room = &museum->rooms[museum->room_count++];
    memset(room, 0, sizeof(*room));
    room->id = id;
    snprintf(room->name, sizeof(room->name), "%s", name);
    room->capacity = capacity;
    if (id + 1 > museum->graph.vertex_count && id + 1 <= GRAPH_MAX_ROOMS) {
        museum->graph.vertex_count = id + 1;
    }
    return 1;
}

int museum_add_exhibit(Museum *museum, int room_id, const Exhibit *exhibit) {
    int i;
    if (!museum || !exhibit) return 0;
    for (i = 0; i < museum->room_count; ++i) {
        Room *room = &museum->rooms[i];
        if (room->id == room_id) {
            Exhibit copy;
            if (room->exhibit_count >= MAX_EXHIBITS_PER_ROOM) return 0;
            copy = *exhibit;
            copy.room_id = room_id;
            if (copy.description[0] == '\0') {
                snprintf(copy.description, MAX_DESC_LENGTH,
                         "%.70s (%.35s exhibit in %.70s)",
                         copy.name, copy.category, room->name);
            }
            room->exhibits[room->exhibit_count++] = copy;
            return 1;
        }
    }
    return 0;
}

int museum_add_visitor(Museum *museum, const Visitor *visitor) {
    if (!museum || !visitor) return 0;
    if (museum->visitor_count >= MAX_VISITORS) return 0;
    museum->visitors[museum->visitor_count++] = *visitor;
    return 1;
}

int museum_add_tour(Museum *museum, const TourEvent *tour) {
    if (!museum || !tour) return 0;
    if (museum->tour_count >= MAX_TOURS) return 0;
    museum->tours[museum->tour_count++] = *tour;
    return 1;
}

int museum_add_guide(Museum *museum, const TourGuide *guide) {
    if (!museum || !guide) return 0;
    if (museum->guide_count >= MAX_GUIDES) return 0;
    museum->guides[museum->guide_count++] = *guide;
    return 1;
}

void museum_load_sample_data(Museum *museum) {
    Exhibit e;
    TourEvent t;
    TourGuide g;
    int attendance[14] = {-12, 18, 25, -8, 32, 40, -15, 28, 35, -20, 15, -5, 22, -10};
    int i;

    if (!museum) return;
    museum_init(museum);

    museum_add_room(museum, 0, "Ancient History", 50);
    museum_add_room(museum, 1, "Science Gallery", 40);
    museum_add_room(museum, 2, "Art Gallery", 35);
    museum_add_room(museum, 3, "Technology Hall", 60);
    museum_add_room(museum, 4, "Modern History", 45);
    graph_init(&museum->graph, 5);

    e = (Exhibit){1, "Ancient Coins", "History", 5, 80, 0, "Rare bronze and gold Imperial Roman and Mauryan coins"};
    museum_add_exhibit(museum, 0, &e);
    e = (Exhibit){2, "Stone Sculptures", "Art", 8, 70, 0, "Classical carved marble and sandstone relief sculptures"};
    museum_add_exhibit(museum, 0, &e);
    e = (Exhibit){3, "Solar System Model", "Science", 10, 95, 1, "Interactive heliocentric planetary orbital mechanics model"};
    museum_add_exhibit(museum, 1, &e);
    e = (Exhibit){4, "Renaissance Paintings", "Art", 12, 90, 2, "Florentine oil paintings showcasing perspective and chiaroscuro"};
    museum_add_exhibit(museum, 2, &e);
    e = (Exhibit){5, "Robotics Display", "Technology", 15, 100, 3, "Autonomous humanoid robotics and neural control systems"};
    museum_add_exhibit(museum, 3, &e);
    e = (Exhibit){6, "Freedom Movement Archive", "History", 7, 85, 4, "Original manuscripts, photographs and independence chronicles"};
    museum_add_exhibit(museum, 4, &e);
    e = (Exhibit){7, "Quantum Optics Bench", "Science", 9, 88, 1, "Laser interferometry and photon entanglement demonstration"};
    museum_add_exhibit(museum, 1, &e);
    e = (Exhibit){8, "Egyptian Papyrus Scroll", "History", 6, 92, 0, "Hieroglyphic Book of the Dead papyrus fragment from Thebes"};
    museum_add_exhibit(museum, 0, &e);

    museum->visitor_count = 3;
    museum->visitors[0] = (Visitor){1, "Aarav Sharma", "Science"};
    museum->visitors[1] = (Visitor){2, "Meera Nair", "History"};
    museum->visitors[2] = (Visitor){3, "Rohan Verma", "Technology"};

    /* Corridor connections: (graph, from, to, distance, capacity_per_hour) */
    graph_add_undirected_capacitated_edge(&museum->graph, 0, 1, 10, 45);
    graph_add_undirected_capacitated_edge(&museum->graph, 0, 2, 15, 35);
    graph_add_undirected_capacitated_edge(&museum->graph, 1, 2, 5, 30);
    graph_add_undirected_capacitated_edge(&museum->graph, 1, 3, 12, 50);
    graph_add_undirected_capacitated_edge(&museum->graph, 2, 3, 8, 40);
    graph_add_undirected_capacitated_edge(&museum->graph, 2, 4, 10, 35);
    graph_add_undirected_capacitated_edge(&museum->graph, 3, 4, 6, 55);

    /* Sample guided tour events (minutes from midnight: 540 = 09:00) */
    t = (TourEvent){101, "Ancient Civilizations Walk", "History", 0, 540, 600};    museum_add_tour(museum, &t);
    t = (TourEvent){102, "Space & Cosmos Talk", "Science", 1, 570, 630};           museum_add_tour(museum, &t);
    t = (TourEvent){103, "Renaissance Masterpieces", "Art", 2, 600, 660};          museum_add_tour(museum, &t);
    t = (TourEvent){104, "AI & Robotics Live Demo", "Technology", 3, 615, 675};    museum_add_tour(museum, &t);
    t = (TourEvent){105, "Quantum Physics Tour", "Science", 1, 660, 720};          museum_add_tour(museum, &t);
    t = (TourEvent){106, "Modern History Seminar", "History", 4, 690, 750};        museum_add_tour(museum, &t);
    t = (TourEvent){107, "Evening Heritage Highlights", "History", 0, 750, 810};   museum_add_tour(museum, &t);

    /* Sample tour guides for bipartite matching */
    memset(&g, 0, sizeof(g));
    g.id = 1; snprintf(g.name, sizeof(g.name), "Dr. Kavita Rao"); snprintf(g.specialty, sizeof(g.specialty), "History");
    g.can_lead_room[0] = 1; g.can_lead_room[4] = 1; museum_add_guide(museum, &g);

    memset(&g, 0, sizeof(g));
    g.id = 2; snprintf(g.name, sizeof(g.name), "Prof. Vikram Sen"); snprintf(g.specialty, sizeof(g.specialty), "Science");
    g.can_lead_room[1] = 1; g.can_lead_room[3] = 1; museum_add_guide(museum, &g);

    memset(&g, 0, sizeof(g));
    g.id = 3; snprintf(g.name, sizeof(g.name), "Elena Rostova"); snprintf(g.specialty, sizeof(g.specialty), "Art");
    g.can_lead_room[0] = 1; g.can_lead_room[2] = 1; museum_add_guide(museum, &g);

    memset(&g, 0, sizeof(g));
    g.id = 4; snprintf(g.name, sizeof(g.name), "Arjun Mehta"); snprintf(g.specialty, sizeof(g.specialty), "Technology");
    g.can_lead_room[1] = 1; g.can_lead_room[3] = 1; museum_add_guide(museum, &g);

    memset(&g, 0, sizeof(g));
    g.id = 5; snprintf(g.name, sizeof(g.name), "Nadia Yusuf"); snprintf(g.specialty, sizeof(g.specialty), "History/Art");
    g.can_lead_room[2] = 1; g.can_lead_room[4] = 1; museum_add_guide(museum, &g);

    museum->attendance_days = 14;
    for (i = 0; i < 14; ++i) {
        museum->daily_attendance[i] = attendance[i];
    }
}

void museum_load_shock_scenario(Museum *museum) {
    /* Scenario 2: Capacity / Constraint Shock
     * Gallery 2 (Art Gallery) has reduced capacity (only 18 display units),
     * direct corridor (1-2) and (2-3) are closed/restricted, creating a bottleneck.
     */
    museum_load_sample_data(museum);
    museum->rooms[2].capacity = 18;
    graph_init(&museum->graph, 5);
    graph_add_undirected_capacitated_edge(&museum->graph, 0, 1, 10, 25);
    graph_add_undirected_capacitated_edge(&museum->graph, 0, 2, 22, 15);
    /* Corridor 1-2 closed for maintenance; detour required */
    graph_add_undirected_capacitated_edge(&museum->graph, 1, 3, 18, 20);
    graph_add_undirected_capacitated_edge(&museum->graph, 2, 4, 14, 15);
    graph_add_undirected_capacitated_edge(&museum->graph, 3, 4, 6, 25);
}

void museum_load_stress_scenario(Museum *museum) {
    /* Scenario 3: Large-data stress case (12 rooms, 48 exhibits, dense graph) */
    int r, k, id = 1;
    static const char *cats[4] = {"History", "Science", "Art", "Technology"};
    museum_init(museum);
    for (r = 0; r < 12; ++r) {
        char rname[MAX_NAME_LENGTH];
        snprintf(rname, sizeof(rname), "Gallery Wing %d (%s)", r, cats[r % 4]);
        museum_add_room(museum, r, rname, 50 + (r * 5));
    }
    graph_init(&museum->graph, 12);
    for (r = 0; r < 12; ++r) {
        for (k = 0; k < 4; ++k) {
            Exhibit e;
            memset(&e, 0, sizeof(e));
            e.id = id;
            snprintf(e.name, sizeof(e.name), "Artifact #%02d-%s", id, cats[(r + k) % 4]);
            snprintf(e.category, sizeof(e.category), "%s", cats[(r + k) % 4]);
            e.space_required = 4 + ((id * 3) % 14);
            e.visitor_interest = 55 + ((id * 17) % 46);
            e.room_id = r;
            snprintf(e.description, sizeof(e.description),
                     "Curated %s collection item #%d in Wing %d", e.category, id, r);
            museum_add_exhibit(museum, r, &e);
            id++;
        }
        if (r + 1 < 12) {
            graph_add_undirected_capacitated_edge(&museum->graph, r, r + 1, 6 + (r % 5), 40 + (r * 3));
        }
        if (r + 2 < 12) {
            graph_add_undirected_capacitated_edge(&museum->graph, r, r + 2, 11 + (r % 7), 30 + (r * 2));
        }
        if (r + 3 < 12) {
            graph_add_undirected_capacitated_edge(&museum->graph, r, r + 3, 16 + (r % 4), 25 + r);
        }
    }
    museum->attendance_days = 14;
    for (r = 0; r < 14; ++r) {
        museum->daily_attendance[r] = ((r % 3 == 0) ? -18 : 24) + (r * 2);
    }
}

void museum_display_overview(const Museum *museum) {
    int i, j, total_exhibits = 0;
    if (!museum) return;
    puts("\n======================================================");
    puts("               MUSEUM SYSTEM OVERVIEW");
    puts("======================================================");
    printf("Total Rooms: %d | Registered Visitors: %d | Scheduled Tours: %d | Tour Guides: %d\n",
           museum->room_count, museum->visitor_count, museum->tour_count, museum->guide_count);
    for (i = 0; i < museum->room_count; ++i) {
        const Room *room = &museum->rooms[i];
        int used_space = 0;
        for (j = 0; j < room->exhibit_count; ++j) {
            used_space += room->exhibits[j].space_required;
        }
        printf("\n[Room %d] %s (Capacity: %d visitors, Display Space Used: %d units)\n",
               room->id, room->name, room->capacity, used_space);
        if (room->exhibit_count == 0) {
            puts("  (no exhibits assigned)");
        }
        for (j = 0; j < room->exhibit_count; ++j) {
            const Exhibit *e = &room->exhibits[j];
            printf("  - ID %-3d | %-26s | %-10s | Space: %2d | Interest: %3d\n",
                   e->id, e->name, e->category, e->space_required, e->visitor_interest);
            total_exhibits++;
        }
    }
    printf("\nTotal Exhibits Across Museum: %d\n", total_exhibits);
    if (museum->visitor_count > 0) {
        puts("\nRegistered Visitors:");
        for (i = 0; i < museum->visitor_count; ++i) {
            printf("  - Visitor #%d: %s (Interest: %s)\n",
                   museum->visitors[i].id, museum->visitors[i].name, museum->visitors[i].interest);
        }
    }
}

int museum_get_all_exhibits(const Museum *museum, Exhibit output[], int max_count) {
    int i, j, count = 0;
    if (!museum || !output || max_count <= 0) return 0;
    for (i = 0; i < museum->room_count; ++i) {
        for (j = 0; j < museum->rooms[i].exhibit_count && count < max_count; ++j) {
            output[count++] = museum->rooms[i].exhibits[j];
        }
    }
    return count;
}

int museum_load_from_csv(Museum *museum, const char *filepath) {
    FILE *fp;
    char line[512];
    int loaded = 0;
    if (!museum || !filepath) return 0;
    fp = fopen(filepath, "r");
    if (!fp) return 0;

    museum_init(museum);
    /* Skip header line */
    if (!fgets(line, sizeof(line), fp)) {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        int room_id, capacity, ex_id, space_req, interest;
        char room_name[MAX_NAME_LENGTH];
        char ex_name[MAX_NAME_LENGTH];
        char category[MAX_CATEGORY_LENGTH];
        Exhibit e;

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        if (sscanf(line, "%d,%79[^,],%d,%d,%79[^,],%39[^,],%d,%d",
                   &room_id, room_name, &capacity, &ex_id, ex_name, category, &space_req, &interest) == 8) {
            museum_add_room(museum, room_id, room_name, capacity);
            memset(&e, 0, sizeof(e));
            e.id = ex_id;
            snprintf(e.name, sizeof(e.name), "%s", ex_name);
            snprintf(e.category, sizeof(e.category), "%s", category);
            e.space_required = space_req;
            e.visitor_interest = interest;
            e.room_id = room_id;
            snprintf(e.description, sizeof(e.description),
                     "%.70s (%.35s collection in %.70s)", ex_name, category, room_name);
            museum_add_exhibit(museum, room_id, &e);
            loaded++;
        }
    }
    fclose(fp);

    /* Ensure default corridors exist if rooms 0..4 were loaded */
    if (museum->room_count >= 5 && museum->graph.edge_count == 0) {
        graph_init(&museum->graph, museum->room_count);
        graph_add_undirected_capacitated_edge(&museum->graph, 0, 1, 10, 45);
        graph_add_undirected_capacitated_edge(&museum->graph, 0, 2, 15, 35);
        graph_add_undirected_capacitated_edge(&museum->graph, 1, 2, 5, 30);
        graph_add_undirected_capacitated_edge(&museum->graph, 1, 3, 12, 50);
        graph_add_undirected_capacitated_edge(&museum->graph, 2, 3, 8, 40);
        graph_add_undirected_capacitated_edge(&museum->graph, 2, 4, 10, 35);
        graph_add_undirected_capacitated_edge(&museum->graph, 3, 4, 6, 55);
    }
    return loaded;
}

int museum_save_to_csv(const Museum *museum, const char *filepath) {
    FILE *fp;
    int i, j;
    if (!museum || !filepath) return 0;
    fp = fopen(filepath, "w");
    if (!fp) return 0;
    fprintf(fp, "room_id,room_name,capacity,exhibit_id,exhibit_name,category,space_required,visitor_interest\n");
    for (i = 0; i < museum->room_count; ++i) {
        const Room *r = &museum->rooms[i];
        for (j = 0; j < r->exhibit_count; ++j) {
            const Exhibit *e = &r->exhibits[j];
            fprintf(fp, "%d,%s,%d,%d,%s,%s,%d,%d\n",
                    r->id, r->name, r->capacity,
                    e->id, e->name, e->category, e->space_required, e->visitor_interest);
        }
    }
    fclose(fp);
    return 1;
}

int museum_export_report_json(const Museum *museum, const char *filepath) {
    FILE *fp;
    int i, j;
    if (!museum || !filepath) return 0;
    fp = fopen(filepath, "w");
    if (!fp) return 0;
    fprintf(fp, "{\n");
    fprintf(fp, "  \"project\": \"Project 43: Museum Visitor Path and Exhibit Placement Optimizer\",\n");
    fprintf(fp, "  \"room_count\": %d,\n", museum->room_count);
    fprintf(fp, "  \"visitor_count\": %d,\n", museum->visitor_count);
    fprintf(fp, "  \"rooms\": [\n");
    for (i = 0; i < museum->room_count; ++i) {
        const Room *r = &museum->rooms[i];
        fprintf(fp, "    {\n");
        fprintf(fp, "      \"id\": %d,\n      \"name\": \"%s\",\n      \"capacity\": %d,\n",
                r->id, r->name, r->capacity);
        fprintf(fp, "      \"exhibits\": [\n");
        for (j = 0; j < r->exhibit_count; ++j) {
            const Exhibit *e = &r->exhibits[j];
            fprintf(fp, "        {\"id\": %d, \"name\": \"%s\", \"category\": \"%s\", \"space\": %d, \"interest\": %d}%s\n",
                    e->id, e->name, e->category, e->space_required, e->visitor_interest,
                    (j + 1 < r->exhibit_count) ? "," : "");
        }
        fprintf(fp, "      ]\n    }%s\n", (i + 1 < museum->room_count) ? "," : "");
    }
    fprintf(fp, "  ]\n}\n");
    fclose(fp);
    return 1;
}
