#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<stdbool.h>
typedef struct {
    int day;
    int month;
    int year;
} Date;
typedef struct Time
{
    int hour;
    int min ;
}Time;

typedef struct Screening {
    int id;                    // unique screening identifier
    Date date;                 
    Time time;              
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
int addMovie(void) {
    Movie *newMovie = (Movie *)malloc(sizeof(Movie));
    if (newMovie == NULL) {
    printf("Memory allocation failed\n");
    return 0;
    }
    printf("Enter movie ID: ");
    scanf("%d", &newMovie->id);
    Movie *curr = head;
    while (curr != NULL) {
        if (curr->id == newMovie->id) {
            printf("A movie with this id already exists\n");
            free(newMovie);
            return 0;
        }
        curr = curr->next;
    }
    printf("Enter movie title: ");
    scanf(" %[^\n]s", newMovie->title);
    printf("Enter movie genre: ");
    scanf(" %[^\n]s", newMovie->genre);
    printf("Enter movie duration (minutes): ");
    scanf("%d", &newMovie->duration);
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
}
void searchMovie(void){
    char title[100];
    printf("Enter movie title to search: ");
    scanf(" %[^\n]s", title);
    Movie *curr = head;
    while(curr!=NULL){
        if (strcmp(strlwr(curr->title), strlwr(title)) == 0) {
            printf("Movie found: ID=%d, Title=%s, Genre=%s, Duration=%d minutes\n", curr->id, curr->title, curr->genre, curr->duration);
            return;
        }
        curr = curr->next;
    }
    printf("Movie not found !!!");
    return;
}
Movie *findMovieById(int id) {
    Movie *curr = head;
    while (curr != NULL) {
        if (curr->id == id) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}
Screening *findScreeningById(Movie *movie, int screeningId) {
    Screening *curr = movie->screenings;
    while (curr != NULL) {
        if (curr->id == screeningId) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}
void addMovieScreening(void) {
    Movie *curr ;
    int movieId;
    printf("Enter movie ID to add screening: ");
    scanf("%d", &movieId);
    curr = findMovieById(movieId);
    if (curr == NULL) {
        printf("Movie not found !!!");
        return;
    }
    Screening *newScreening = (Screening *)malloc(sizeof(Screening));
    if (newScreening == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    printf("Enter screening ID: ");
    bool found = false;
    do{
        scanf("%d", &newScreening->id);
        found = false;
        Screening *s = curr->screenings;
        while(s!=NULL){
            if (s->id == newScreening->id) {
                printf("A screening with this id already exists for this movie. Enter a different screening ID: ");
                found = true;
                break;
                }
            s = s->next;
            } 
    }while (found == true);
    printf("Enter screening date : \n");
    printf("enter the screeing day :");
    scanf("%s", newScreening->date.day);
    printf("\nenter the screening month : ");
    scanf("%s", newScreening->date.month);
    printf("enter the screening year : ");
    scanf("%s", newScreening->date.year);
    printf("Enter screening time (HH:MM): ");
    scanf("%d:%d", &newScreening->time.hour, &newScreening->time.min);
    printf("Enter screening capacity: ");
    scanf("%d", &newScreening->capacity);
    newScreening->availableSeats = newScreening->capacity;
    newScreening->next = NULL;
    if (curr->screenings == NULL) {
        curr->screenings = newScreening;
    } else {
            Screening *last = curr->screenings;
            while (last->next != NULL){
                last = last->next;    
            }
            last->next = newScreening;
            }
            
    printf("Screening added successfully\n");
    return;
    }

    int verify_date(char date[11]){
        int d , m ,y;
        if (sscanf(date,"%d/%d/%d",&d,&m,&y) == 3){
            if (d<1 || d>31 || m <1 || m >12 || y<2026){
                return 0;
            }
            return 1;
        }
        return 0;
    }
int checkdate(int day , int month , int year){
    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 2026){
        return 0;
    }
    return 1;
}
void modifyMovieScreening(void) {
    int movieId, screeningId;
    printf("Enter movie ID to modify screening: ");
    scanf("%d", &movieId);
    Movie *curr = findMovieById(movieId);
    if (curr == NULL){
        printf("Movie not found !!!!");
        return;
    }
    else{
        printf("enter a screening id :  ");
        scanf("%d",&screeningId);
        Screening *curr_screen = findScreeningById(curr, screeningId);
            if (curr_screen != NULL){
                printf("what do you want to change press(1 for date 2 for hour) : ");
                int choice ;
                do {
                    printf("press 1 for date 2 for time : ");
                    scanf("%d",&choice);
                }while(choice != 1 && choice !=2);
                if (choice == 1 ){
                    printf("enter the screeing day :");
                    scanf("%s",curr_screen->date.day);
                    printf("\nenter the screening month : ");
                    scanf("%s", curr_screen->date.month);
                    printf("enter the screening year : ");
                    scanf("%s", curr_screen->date.year);
                    if(checkdate(curr_screen->date.day , curr_screen->date.month , curr_screen->date.year) == 0){
                        printf("invalid date !!!!");
                        return;
                    }
                    printf("screening date has been changed succesfully !!!");
                    return;
                }
                else{
                    printf("Enter new screening time (HH:MM): ");
                    scanf("%d:%d", &curr_screen->time.hour, &curr_screen->time.min); 
                    printf("screening time for the movie %s has been changed succesfully !!!",curr->title);
                    return;
                }
            }
            
        printf("screening not found (wrong Id) !!!!");
        return;
    }
}
void reserveSeat(void) {
    int movieId, screeningId;
    printf("Enter movie ID to reserve seat: ");
    scanf("%d", &movieId);
    Movie *curr = findMovieById(movieId);
    if (curr == NULL) {
        printf("Movie not found !!!");
        return;
    }
    printf("Enter screening ID to reserve seat: ");
    scanf("%d", &screeningId);
    Screening *curr_screen = findScreeningById(curr, screeningId);
    if (curr_screen != NULL) {
        if (curr_screen->availableSeats > 0) {
            printf("how many seats do you want to reserve : ");
            int seats;
            scanf("%d", &seats);
            if (seats <= curr_screen->availableSeats) {
                curr_screen->availableSeats -= seats;
                printf("Seats reserved successfully. Remaining seats: %d\n", curr_screen->availableSeats);
            } else {
                printf("Not enough available seats. Remaining seats: %d\n", curr_screen->availableSeats);
            }
        } else {
            printf("No available seats for this screening.\n");
        }
    } else {
    printf("Screening not found !!!");
}
}

void display_screening (void){
    Movie *curr_movie = head;
    if (curr_movie == NULL) {
        printf("No movies available.\n");
        return;
    }
    while(curr_movie !=NULL){
        printf("MOVIE : %s\n", curr_movie->title);
        Screening *curr_screen = curr_movie->screenings;
        if (curr_screen == NULL) {
            printf("  No screenings available for this movie.\n");
        } else {
            while (curr_screen != NULL) {
                if(curr_screen->availableSeats > 0){
                    printf("  Screening ID: %d, Date: %02d/%02d/%04d, Time: %02d:%02d, Available Seats: %d\n",
                        curr_screen->id, curr_screen->date.day, curr_screen->date.month, curr_screen->date.year,
                        curr_screen->time.hour, curr_screen->time.min, curr_screen->availableSeats);
                }
                curr_screen = curr_screen->next;
            }
        }
        curr_movie=curr_movie->next;
    }
}
void cancel_reservation(void) {
    int movieId, screeningId;
    printf("Enter movie ID to cancel reservation: ");
    scanf("%d", &movieId);
    Movie *curr = findMovieById(movieId);
    if (curr == NULL) {
        printf("Movie not found !!!");
        return;
    }
    printf("Enter screening ID to cancel reservation: ");
    scanf("%d", &screeningId);
    Screening *curr_screen = findScreeningById(curr, screeningId);
    if (curr_screen != NULL) {
       curr_screen->availableSeats=curr_screen->capacity;
       printf("reservation has been canceled successfully !!!");
    } else {
        printf("Screening not found !!!");
    }
}
void display_movies(void) {
    Movie *curr = head;
    if (curr == NULL) {
        printf("No movies available.\n");
        return;
    }
    while (curr != NULL) {
        printf("Movie ID: %d, Title: %s, Genre: %s, Duration: %d minutes\n", curr->id, curr->title, curr->genre, curr->duration);
        Screening *curr_screen = curr->screenings;
        while (curr_screen != NULL) {
            printf("  Screening ID: %d, Date: %02d/%02d/%04d, Time: %02d:%02d, Available Seats: %d\n",
                curr_screen->id, curr_screen->date.day, curr_screen->date.month, curr_screen->date.year,
                curr_screen->time.hour, curr_screen->time.min, curr_screen->availableSeats);
            curr_screen = curr_screen->next;
        }
        curr = curr->next;
    }
}