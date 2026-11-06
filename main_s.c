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
int addMovie(int id, const char *title, const char *genre, int duration) {
    Movie *newMovie = (Movie *)malloc(sizeof(Movie));
    if (newMovie == NULL) {
    printf("Memory allocation failed\n");
    return 0;
    }
    newMovie->id = id;
    Movie *curr = head;
    while (curr != NULL) {
        if (curr->id == id) {
            printf("A movie with this id already exists\n");
            free(newMovie);
            return 0;
        }
        curr = curr->next;
    }
    strncpy(newMovie->title, title, sizeof(newMovie->title) - 1);
    newMovie->title[sizeof(newMovie->title) - 1] = '\0';
    strncpy(newMovie->genre, genre, sizeof(newMovie->genre) - 1);
    newMovie->genre[sizeof(newMovie->genre) - 1] = '\0';
    newMovie->duration = duration;
    newMovie->screenings = NULL;
    newMovie->next = head;
    head = newMovie;
    return 1;
}
void deleteMovie(int id){
    Movie *curr = head;
    Movie *prev = NULL;
    while(curr!=NULL){
        if (curr->id == id) {
            if (curr->screenings != NULL){
                printf("Cannot delete: this movie still has screenings\n");
                return;
            }
            else {
                if(prev == NULL){
                    head = curr->next ;
                }
                else {
                    prev->next=curr->next;
                }
                free(curr);
                printf("Movie deleted successfully\n");
                return;
            }
        }

        else{
            prev=curr;
            curr=curr->next;
        }
    }
    printf("Movie not found !!!");
    return;
}      // head of the movie list