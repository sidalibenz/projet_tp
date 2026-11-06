#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
typedef struct Screening {
    int id;                    // unique screening identifier
    char date[11];             // "DD/MM/YYYY"
    char time[6];              // "HH:MM"
    int capacity;              // total seats
    int availableSeats;        // <= capacity
    struct Screening *next;
} Screening;

typedef struct Movie {
    int id;                    // unique movie identifier
    char title[100];
    char genre[50];
    int duration;              // minutes
    Screening *screenings;     // head of this movie's screening list
    struct Movie *next;
} Movie;

Movie *head = NULL;            // head of the movie list
