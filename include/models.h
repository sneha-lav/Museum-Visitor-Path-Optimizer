#ifndef MODELS_H
#define MODELS_H

#define MAX_NAME_LENGTH 80
#define MAX_CATEGORY_LENGTH 40
#define MAX_DESC_LENGTH 256
#define MAX_EXHIBITS_PER_ROOM 30
#define MAX_ROOMS 20
#define MAX_VISITORS 200
#define MAX_EXHIBITS (MAX_ROOMS * MAX_EXHIBITS_PER_ROOM)
#define MAX_TOURS 50
#define MAX_GUIDES 20

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    int space_required;
    int visitor_interest;
    int room_id;
    char description[MAX_DESC_LENGTH];
} Exhibit;

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int capacity;
    int exhibit_count;
    Exhibit exhibits[MAX_EXHIBITS_PER_ROOM];
} Room;

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char interest[MAX_CATEGORY_LENGTH];
} Visitor;

typedef struct {
    int id;
    char title[MAX_NAME_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    int room_id;
    int start_time; /* Minutes from opening (e.g. 9:00 AM = 540) */
    int end_time;   /* Minutes from opening */
} TourEvent;

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char specialty[MAX_CATEGORY_LENGTH];
    int can_lead_room[MAX_ROOMS]; /* 1 if qualified for room i, 0 otherwise */
} TourGuide;

#endif
