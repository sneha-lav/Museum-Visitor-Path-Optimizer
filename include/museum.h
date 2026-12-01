#ifndef MUSEUM_H
#define MUSEUM_H

#include "models.h"
#include "graph.h"

typedef struct {
    int room_count;
    Room rooms[MAX_ROOMS];
    int visitor_count;
    Visitor visitors[MAX_VISITORS];
    int tour_count;
    TourEvent tours[MAX_TOURS];
    int guide_count;
    TourGuide guides[MAX_GUIDES];
    Graph graph;
    int daily_attendance[14];
    int attendance_days;
} Museum;

void museum_init(Museum *museum);
void museum_load_sample_data(Museum *museum);
void museum_load_shock_scenario(Museum *museum);
void museum_load_stress_scenario(Museum *museum);
void museum_display_overview(const Museum *museum);
int museum_add_room(Museum *museum, int id, const char *name, int capacity);
int museum_add_visitor(Museum *museum, const Visitor *visitor);
int museum_add_exhibit(Museum *museum, int room_id, const Exhibit *exhibit);
int museum_add_tour(Museum *museum, const TourEvent *tour);
int museum_add_guide(Museum *museum, const TourGuide *guide);
int museum_get_all_exhibits(const Museum *museum, Exhibit output[], int max_count);
int museum_load_from_csv(Museum *museum, const char *filepath);
int museum_save_to_csv(const Museum *museum, const char *filepath);
int museum_export_report_json(const Museum *museum, const char *filepath);

#endif
