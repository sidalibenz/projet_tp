#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h>
#include<windows.h>

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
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
 
Movie *head = NULL;           // head of the movie list
void clear_screen(){
    printf("\033[H\033[J"); 
}
void touch_to_continue(){
    printf("\n\n\n");
    while(!_kbhit()){   
        printf("\rpress any key to continue : ");
        Sleep(500);
        printf("\r                            ");
        Sleep(500);
    }
    _getch();
}
void clear_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);   // discard the rest of the line
}
int rest_of_line_is_blank(void) {
    int c, blank = 1;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (c != ' ' && c != '\t' && c != '\r') blank = 0;   // e.g. the "s" in "1s"
    }
    return blank;
}
int read_int(int *out) {
    if (scanf("%d", out) != 1) {
        clear_buffer();
        return 0;
    }
    return rest_of_line_is_blank();   // "1s" or "5 abc" is rejected
}
int read_time(int *hour, int *min) {
    if (scanf("%d:%d", hour, min) != 2) {
        clear_buffer();
        return 0;
    }
    return rest_of_line_is_blank();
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
int checkdate(int day , int month , int year){
    if(month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12){
        return 1;
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11){
        if (day >30){
            return 0;
        }
        return 1;
    }
    else if (month == 2){
        if ((year %4 ==0 && year %100 !=0) || (year %400==0)){
            if (day >29){
                return 0;
            }
            return 1;
        }
        else{
            if (day >28){
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
int check_time(int hour , int min){
    if (hour < 0 || hour > 23 || min < 0 || min > 59){
        return 0;
    }
    return 1;
}
void addMovie(void) {
    Movie *newMovie = (Movie *)malloc(sizeof(Movie));
    if (newMovie == NULL) {
    printf(RED"Error: Memory allocation failed.\n"RESET);
    touch_to_continue();
    return;
    }
    printf("Enter movie ID: ");
    if (!read_int(&newMovie->id)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        free(newMovie);
        touch_to_continue();
        return;
    }
    Movie *curr = head;
        if (findMovieById(newMovie->id)) {
            printf(RED"Error: A movie with this ID already exists.\n"RESET);
            free(newMovie);
            touch_to_continue();
            return;
        }
    printf("Enter movie title: ");
    scanf(" %99[^\n]", newMovie->title);
    clear_buffer();
    printf("Enter movie genre: ");
    scanf(" %49[^\n]", newMovie->genre);
    clear_buffer();
    printf("Enter movie duration (minutes): ");
    if (!read_int(&newMovie->duration)) {
        printf(RED"Error: Invalid input. Please check your entry and try again.\n"RESET);
        touch_to_continue();
        free(newMovie);
        return;
    }
    if (newMovie->duration <= 0) {
        printf(RED"\nDuration must be greater than zero.\n"RESET);
        touch_to_continue();
        free(newMovie);
        return;
    }
    newMovie->screenings = NULL;
    newMovie->next = head;
    head = newMovie;
    printf(GREEN"Success: Movie added successfully.\n"RESET);
    touch_to_continue();
    return; 
}
void display_movies_with_screenings()
{
    Movie *curr_movie = head;

    if (curr_movie == NULL)
    {
        printf(RED "Error: No movies are available.\n" RESET);
        return;
    }

    while (curr_movie != NULL)
    {
        printf("\n" BOLD "[%d] %s" RESET "\n", curr_movie->id, curr_movie->title);

        Screening *curr_screen = curr_movie->screenings;

        if (curr_screen == NULL)
        {
            printf("    (no screenings)\n");
        }

        while (curr_screen != NULL)
        {
            printf("    #%-3d %02d/%02d/%04d  %02d:%02d  seats: %d/%d\n",
                   curr_screen->id,
                   curr_screen->date.day, curr_screen->date.month, curr_screen->date.year,
                   curr_screen->time.hour, curr_screen->time.min,
                   curr_screen->availableSeats, curr_screen->capacity);

            curr_screen = curr_screen->next;
        }

        curr_movie = curr_movie->next;
    }
    printf("\n\n");
}
void deleteMovie(){
    if (head == NULL){
        printf(RED"Error: No movies have been added yet.\n"RESET);
        touch_to_continue();
        return ;
    }
    display_movies_with_screenings();
    int id;
    printf("Enter movie ID to delete: ");
    if (!read_int(&id)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        touch_to_continue();
        return;
    }
    Movie *curr = head;
    Movie *prev = NULL;
    while(curr!=NULL){
        if (curr->id == id) {
            if (curr->screenings != NULL){
                printf(RED"Error: This movie cannot be deleted because it still has screenings.\n"RESET);
                touch_to_continue();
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
                printf(GREEN"Success: Movie deleted successfully.\n"RESET);
                touch_to_continue();
                return;
            }
        }
 
        else{
            prev=curr;
            curr=curr->next;
        }
    }
    printf(RED"Error: Movie not found. Please check the movie ID.\n"RESET);
    touch_to_continue();
    return;
}
void to_lower_copy(const char *src, char *dst) {
    int i = 0;
    for (; src[i] != '\0'; i++) {
        dst[i] = (src[i] >= 'A' && src[i] <= 'Z') ? src[i] + 32 : src[i];
    }
    dst[i] = '\0';
}
void searchMovie(void){
    if(head==NULL){
        printf(RED"Error: No movies have been added yet.\n"RESET);
        touch_to_continue();
        return;
    }
    char title[100], query[100], current[100];
    printf("Enter movie title to search: ");
    scanf(" %99[^\n]", title);
    clear_buffer();
    to_lower_copy(title, query);
    int found = 0;
    Movie *curr = head;
    while(curr!=NULL){
        to_lower_copy(curr->title, current);
        if (strstr(current, query) != NULL) {
            printf(GREEN"Success: Movie found. ID: %d | Title: %s | Genre: %s | Duration: %d minutes\n"RESET, curr->id, curr->title, curr->genre, curr->duration);
            found++;
        }
        curr = curr->next;
    }
    if (found == 0) printf(RED"Error: Movie not found. Please check the movie ID.\n"RESET);
    touch_to_continue();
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
int check_screening_date_and_time(Movie *movie, Date date, Time time) {
    Screening *curr = movie->screenings;
    while (curr != NULL) {
        if (curr->date.day == date.day && curr->date.month == date.month && curr->date.year == date.year &&
            curr->time.hour == time.hour && curr->time.min == time.min) {
            return 0; // Screening with the same date and time already exists
        }
        curr = curr->next;
    }
    return 1; // No screening with the same date and time found
}
void addMovieScreening(void) {
    display_movies_with_screenings();
     if(head==NULL){
        touch_to_continue();
        return;
    }
    Movie *movie ;
    int movieId;
    printf("Enter movie ID to add screening: ");
    if (!read_int(&movieId)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        touch_to_continue();
        return;
    }
    movie = findMovieById(movieId);
    if (movie == NULL) {
        printf(RED"Error: Movie not found. Please check the movie ID.\n"RESET);
        touch_to_continue();
        return;
    }
    Screening *newScreening = (Screening *)malloc(sizeof(Screening));
    if (newScreening == NULL) {
        printf(RED"Error: Memory allocation failed.\n"RESET);
        touch_to_continue();
        return;
    }
    printf("Enter screening ID: ");
    if (!read_int(&newScreening->id)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    if(findScreeningById(movie,newScreening->id)){
        printf(RED"Error: A screening with this ID already exists.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    printf("Enter screening date : \n");
    printf("\t enter the screeing day :");
    if (!read_int(&newScreening->date.day)||newScreening->date.day>31 || newScreening->date.day<1) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    printf("\t enter the screening month : ");
    if (!read_int(&newScreening->date.month) || newScreening->date.month<1 || newScreening->date.month>12) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    printf("\t enter the screening year : ");
    if (!read_int(&newScreening->date.year) || newScreening->date.year<2026) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
     if (checkdate(newScreening->date.day, newScreening->date.month, newScreening->date.year) == 0) {
        printf(RED"Error: Invalid date. Please enter a valid calendar date.\n" RESET);
        free(newScreening);
        touch_to_continue();
        return;
        }
    printf("Enter screening time (HH:MM): ");
    if (!read_time(&newScreening->time.hour, &newScreening->time.min)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    if (check_time(newScreening->time.hour, newScreening->time.min) == 0) {
        printf(RED"Error: Invalid time. Please use the 24-hour HH:MM format.\n" RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    if (check_screening_date_and_time(movie, newScreening->date, newScreening->time) == 0) {
        printf(RED"Error: This movie already has a screening at that date and time.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    printf("Enter screening capacity: ");
    if (!read_int(&newScreening->capacity)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    if (newScreening->capacity <= 0) {
        printf(RED"Error: Screening capacity must be greater than zero.\n"RESET);
        free(newScreening);
        touch_to_continue();
        return;
    }
    newScreening->availableSeats = newScreening->capacity;
    newScreening->next = NULL;
    if (movie->screenings == NULL) {
        movie->screenings = newScreening;
    } else {
            Screening *last = movie->screenings;
            while (last->next != NULL){
                last = last->next;    
            }
            last->next = newScreening;
            }
            
    printf(GREEN"Success: Screening added successfully.\n"RESET);
    touch_to_continue();
    return;
    }
void modifyMovieScreening(void) {
    display_movies_with_screenings();
     if(head==NULL){
        touch_to_continue();
        return;
    }
    int movieId, screeningId;
    printf("Enter movie ID to modify screening: ");
    if (!read_int(&movieId)) {
        printf(RED"\nInvalid input."RESET);
        touch_to_continue();
        return;
    }
    Movie *movie = findMovieById(movieId);
    if (movie == NULL){
        printf(RED"Error: Movie not found. Please check the movie ID.\n"RESET);
        touch_to_continue();
        return;
    }
    else{
        printf("enter a screening id :  ");
        if (!read_int(&screeningId)) {
            printf(RED"Error: Invalid input. Please check your entry and try again.\n"RESET);
            touch_to_continue();
            return;
        }
        Screening *curr_screen = findScreeningById(movie, screeningId);
        if (curr_screen != NULL){
            printf("what do you want to change press(1 for date 2 for hour) : ");
            int choice ;            
            if (!read_int(&choice)) {
                printf(RED"Error: Invalid input. Please check your entry and try again.\n"RESET);
                touch_to_continue();
                return;
                }
            if (choice == 1) {
                Date new_date;
                printf("Enter screening date:\n");
                printf("Enter the screening day: ");
                if (!read_int(&new_date.day) || new_date.day>31 || new_date.day<1) {
                    printf(RED"Error: Invalid input. Please check your entry and try again.\n"RESET);
                    touch_to_continue();
                    return;
                    }
                printf("Enter the screening month: ");
                if (!read_int(&new_date.month)||new_date.month>12 || new_date.month<1) {
                    printf(RED"Error: Invalid input. Please check your entry and try again.\n"RESET);
                    touch_to_continue();
                    return;
                    }
                printf("Enter the screening year: ");
                if (!read_int(&new_date.year) || new_date.year<2026) {
                    printf(RED"Error: Invalid input. Please check your entry and try again.\n"RESET);
                    touch_to_continue();
                    return;
                    }
                if (checkdate(new_date.day, new_date.month, new_date.year) == 0) {
                    printf(RED"Error: Invalid date. Please enter a valid calendar date.\n" RESET);
                    touch_to_continue();
                    return;
                    }
                if (check_screening_date_and_time(movie, new_date, curr_screen->time) == 0) {
                    printf(RED"Error: This movie already has a screening at that date and time.\n"RESET);
                    touch_to_continue();
                    return;
                    
                }
                curr_screen->date.day = new_date.day;
                curr_screen->date.month = new_date.month;
                curr_screen->date.year = new_date.year;
                printf(GREEN"Success: Screening date updated successfully.\n"RESET);
                touch_to_continue();
                    return;
                }
                if (choice == 2) {
                    Time new_time;
                    printf("Enter new screening time (HH:MM): ");
                    if (!read_time(&new_time.hour, &new_time.min)) {
                        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
                        touch_to_continue();
                        return;
                    }
                    if (check_time(new_time.hour, new_time.min) == 0) {
                        printf(RED"Error: Invalid time. Please use the 24-hour HH:MM format.\n" RESET);
                        touch_to_continue();
                        return;
                    }
                    if (check_screening_date_and_time(movie, curr_screen->date, new_time) == 0) {
                        printf(RED"Error: This movie already has a screening at that date and time.\n"RESET);
                        touch_to_continue();
                        return;
                    }
                    curr_screen->time.hour = new_time.hour;
                    curr_screen->time.min = new_time.min;
                    printf(GREEN"Success: Screening time for \"%s\" updated successfully.\n"RESET, movie->title);
                    touch_to_continue();
                    return;
                }
                else{
                    printf(RED"Error: Invalid choice. Please select 1 (date) or 2 (time).\n" RESET);
                    touch_to_continue();
                    return;
                }
            }
            
        printf(RED"Error: Screening not found. Please check the screening ID.\n" RESET);
        touch_to_continue();
        return;
    }
}
void reserveSeat(void) {
     if(head==NULL){
        printf(RED"Error: No movies are available.\n"RESET);
        touch_to_continue();
        return;
    }
    display_movies_with_screenings();
    int movieId, screeningId;
    printf("Enter movie ID to reserve seat: ");
    if (!read_int(&movieId)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        touch_to_continue();
        return;
    }
    Movie *curr = findMovieById(movieId);
    if (curr == NULL) {
        printf(RED"Error: Movie not found. Please check the movie ID.\n"RESET);
        touch_to_continue();
        return;
    }
    if(curr->screenings == NULL){
        printf(RED"Error: This movie has no screenings.\n"RESET);
        touch_to_continue();
        return;
    }
    printf("Enter screening ID to reserve seat: ");
    if (!read_int(&screeningId)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        touch_to_continue();
        return;
    }
    Screening *curr_screen = findScreeningById(curr, screeningId);
    if (curr_screen != NULL) {
        if (curr_screen->availableSeats > 0) {
            printf("how many seats do you want to reserve : ");
            int seats;
            if (!read_int(&seats)) {
                printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
                touch_to_continue();
                return;
            }
            if (seats <= 0) {
                printf(RED"Number of seats must be greater than zero.\n"RESET);
                touch_to_continue();
                return;
            }
            if (seats <= curr_screen->availableSeats) {
                curr_screen->availableSeats -= seats;
                printf(GREEN"Success: Seats reserved. Remaining seats: %d.\n"RESET, curr_screen->availableSeats);
                touch_to_continue();
            } else {
                printf(RED"Error: Not enough available seats. Seats remaining: %d.\n"RESET, curr_screen->availableSeats);
                touch_to_continue();
            }
        } else {
            printf(RED"Error: This screening is fully booked.\n"RESET);
            touch_to_continue();
        }
    } else {
    printf(RED"Error: Screening not found. Please check the screening ID.\n"RESET);
    touch_to_continue();
}
}
void cancel_reservation()
{
    display_movies_with_screenings();
    if (head == NULL){
        touch_to_continue();
        return ;
    }
    int movie_id, screening_id, seats;

    printf("Enter movie ID: ");
    if (!read_int(&movie_id)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        touch_to_continue();
        return;
    }

    Movie *curr_movie = findMovieById(movie_id);

    if (curr_movie == NULL)
    {
        printf(RED"Error: Movie not found. Please check the movie ID.\n"RESET);
        touch_to_continue();
        return;
    }

    printf("Enter screening ID: ");
    if (!read_int(&screening_id)) {
        printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
        touch_to_continue();
        return;
    }

    Screening *curr_screen = findScreeningById(curr_movie, screening_id);

    if (curr_screen == NULL)
    {
        printf(RED"Error: Screening not found. Please check the screening ID.\n"RESET);
        touch_to_continue();
        return;
    }

    printf("Enter number of seats to cancel: ");
    if (!read_int(&seats))
    {
        printf(RED"Error: Invalid number of seats. Please enter a whole number.\n"RESET);
        touch_to_continue();
        return;
    }

    if (seats <= 0)
    {
        printf(RED"Error: The number of seats must be greater than zero.\n"RESET);
        touch_to_continue();
        return;
    }

    if (curr_screen->availableSeats + seats > curr_screen->capacity)
    {
        printf(RED"Error: You cannot restore that many seats.\n"RESET);
        printf("Maximum seats you can restore: %d\n",
               curr_screen->capacity - curr_screen->availableSeats);
        touch_to_continue();
        return;
    }

    curr_screen->availableSeats += seats;

    printf(GREEN"Success: %d seat(s) restored successfully.\n"RESET, seats);
    printf("Available seats: %d/%d\n",
           curr_screen->availableSeats,
           curr_screen->capacity);
    touch_to_continue();
}
void display_movies_and_their_screening(void) {
    Movie *curr = head;
    if (curr == NULL) {
        printf(RED "Error: No movies are available.\n" RESET);
        touch_to_continue();
        return;
    }

    while (curr != NULL) {
        printf("\n" BOLD YELLOW "[ID : %d] %s" RESET "  (%s, %d min)\n",
               curr->id, curr->title, curr->genre, curr->duration);

        Screening *curr_screen = curr->screenings;
        while (curr_screen != NULL) {
            const char *color = curr_screen->availableSeats == 0 ? RED
                              : curr_screen->availableSeats <= 10 ? YELLOW
                              : GREEN;

            printf("  " CYAN "%s--" RESET " Screening #%d | %02d/%02d/%04d | %02d:%02d | Seats: %s%d" RESET "\n",
                   curr_screen->next == NULL ? "`" : "|",
                   curr_screen->id,
                   curr_screen->date.day, curr_screen->date.month, curr_screen->date.year,
                   curr_screen->time.hour, curr_screen->time.min,
                   color, curr_screen->availableSeats);
            curr_screen = curr_screen->next;
        }
        curr = curr->next;
    }
    printf("\n");
    touch_to_continue();
}
void display_availabale_screening(void){
    Movie *curr_movie = head;
    if (curr_movie == NULL) {
        printf(RED "Error: No movies are available.\n" RESET);
        touch_to_continue();
        return;
    }


    while (curr_movie != NULL) {
        printf("\n" BOLD YELLOW " MOVIE : %s" RESET "\n", curr_movie->title);

        Screening *curr_screen = curr_movie->screenings;
        if (curr_screen == NULL) {
            printf(RED "   No screenings are available for this movie.\n" RESET);
        } else {
            printf("   +------+------------+-------+-------+\n");
            printf("   | " BOLD "%-4s" RESET " | " BOLD "%-10s" RESET " | " BOLD "%-5s" RESET " | " BOLD "%-5s" RESET " |\n",
                   "ID", "Date", "Time", "Seats");
            printf("   +------+------------+-------+-------+\n");

            while (curr_screen != NULL) {
                if (curr_screen->availableSeats > 0) {
                    printf("   |ID: %-4d | %02d/%02d/%04d | %02d:%02d | %s%-5d" RESET " |\n",
                           curr_screen->id,
                           curr_screen->date.day, curr_screen->date.month, curr_screen->date.year,
                           curr_screen->time.hour, curr_screen->time.min,
                           curr_screen->availableSeats <= 10 ? YELLOW : GREEN,
                           curr_screen->availableSeats);
                }
                curr_screen = curr_screen->next;
            }
            printf("   +------+------------+-------+-------+\n");
        }
        curr_movie = curr_movie->next;
    }

    printf("\n");
    touch_to_continue();
}
void display_statistics(void) {
    Movie *curr_movie = head;
    Screening *curr_screen = NULL;
    int count_movies = 0;
    int count_screenings = 0;
    int count_full_screenings = 0;
    if (curr_movie == NULL) {
        printf(RED"Error: No movies are available.\n"RESET);
        touch_to_continue();
        return;
    }
        while(curr_movie != NULL){
            count_movies++;
            curr_screen = curr_movie->screenings;
            while(curr_screen != NULL){
                count_screenings++;
                if (curr_screen->availableSeats == 0) {
                    count_full_screenings++;
                }
                curr_screen = curr_screen->next;
            }
            curr_movie = curr_movie->next;
        }
    printf("Statistics:\n");
    printf("Total movies: %d\n", count_movies);
    printf("Total screenings: %d\n", count_screenings);
    printf("Full screenings: %d\n", count_full_screenings);
    touch_to_continue();
}
int compare_titles(const char *a, const char *b) {
    char la[100], lb[100];
    to_lower_copy(a, la);
    to_lower_copy(b, lb);
    return strcmp(la, lb);
}
Movie *sortMoviesByTitle(Movie *head)
{
    if (head == NULL || head->next == NULL)
    {
        return head;
    }
    Movie *temp = head;
    Movie *sorted = NULL;

    while (temp != NULL)
    {
        Movie *current = temp;
        temp = temp->next;

        if (sorted == NULL || compare_titles(current->title, sorted->title) < 0)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Movie *temp = sorted;
            while (temp->next != NULL && compare_titles(current->title, temp->next->title) >= 0)
            {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
    }

    return sorted;
}
void display_sorted_list(){
    head = sortMoviesByTitle(head);
    Movie *sorted = head;
    if(sorted == NULL){
        printf(RED"Error: No movies have been added yet.\n"RESET);
    } 
    while(sorted!=NULL){
        printf("\n" BOLD YELLOW "[ID : %d] %s" RESET "  (%s, %d min)\n",
               sorted->id, sorted->title, sorted->genre, sorted->duration);
        sorted = sorted->next;
    }
    touch_to_continue();
}
void freeMemory(void) {
    Movie *curr_movie = head;
    while (curr_movie != NULL) {
        Screening *curr_screen = curr_movie->screenings;
        while (curr_screen != NULL) {
            Screening *temp_screen = curr_screen;
            curr_screen = curr_screen->next;
            free(temp_screen);
        }
        Movie *temp_movie = curr_movie;
        curr_movie = curr_movie->next;
        free(temp_movie);
    }
}
void loading_bar(const char *message) {
    const int width = 30;
    if (message != NULL) printf(BOLD CYAN "%s" RESET "\n\n", message);
    for (int i = 0; i <= width; i++) {
        printf("\r[" GREEN);
        for (int j = 0; j < i; j++) putchar('#');
        printf(RESET);
        for (int j = i; j < width; j++) putchar('-');
        printf("] %3d%%", i * 100 / width);
        fflush(stdout);
        Sleep(40);
    }
    printf("\n");
}
void display_project(){
    printf("+===========================================================================================================+\n");
    printf("|                                  People's Democratic Republic of Algeria                                  |\n");
    printf("|                        Ministry of Higher Education and Scientific Research                               |\n");
    printf("|                    University of Science and Technology Houari Boumediene (USTHB)                         |\n");
    printf("|                          Module: Algorithms and Data Structures 3 (ASD3)                                  |\n");
    printf("|                                        project n 8 : cinema management                                    |\n");
    printf("|                                                                                                           |\n");
    printf("|                                                                                                           |\n");
    printf("|       prepared by :                                                                                       |\n");
    printf("|                                                                                                           |\n");
    printf("|               sidali benazzouz   G 4   252531613609                                                       |\n");
    printf("|               khelil wassim      G 4   242431454419                                                       |\n");
    printf("|               selatnia Mohamed   G 4   252531382812                                                       |\n");
    printf("|                            GROUP N : 21                                                                   |\n");
    printf("|                                                                                                           |\n");
    printf("|                                                                                                           |\n");
    printf("|                                                                                                           |\n");
    printf("+===========================================================================================================+");
    touch_to_continue();
}
void print_header(const char *title) {
    printf(BOLD CYAN "=== %s ===" RESET "\n\n", title);
}
void menu_movies_and_screening_mngmnt(void) {
    int choice;
    do {
        clear_screen();
        printf(BOLD"\nMOVIES & SCREENINGS\n"RESET);
        printf(CYAN"    |-- 1." RESET " Add Movie\n");
        printf(CYAN"    |-- 2." RESET " Delete Movie\n");
        printf(CYAN"    |-- 3." RESET " Add Screening\n");
        printf(CYAN"    |-- 4." RESET " Modify Screening\n");
        printf(CYAN"    |-- 5." RESET " Reserve Seat\n");
        printf(CYAN"    |-- 6." RESET " Cancel Reservation\n");
        printf(CYAN"    `-- 7." RESET " Return to main menu\n");
        printf("Enter your choice (1-7): ");
 
        if (!read_int(&choice)) {
            choice = 0;
            printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
            continue;
        }
        clear_screen();
        switch (choice) {
            case 1: print_header("Add Movie"); addMovie(); break;
            case 2: print_header("Delete Movie"); deleteMovie(); break;
            case 3: print_header("Add Screening"); addMovieScreening(); break;
            case 4: print_header("Modify Screening"); modifyMovieScreening(); break;
            case 5: print_header("Reserve Seats"); reserveSeat(); break;
            case 6: print_header("Cancel Reservation"); cancel_reservation(); break;
            case 7: printf("Returning to main menu.\n"); break;
            default: printf(RED"Error: Invalid choice. Please select a valid menu option.\n"RESET);
        }
    } while (choice != 7);
}
void menu_filter_and_search_movies(void) {
    int choice;
    do {
        clear_screen();
        printf(BOLD"\nFILTER AND SEARCH MOVIES\n"RESET);
        printf(CYAN"    |-- 1." RESET " Search Movie by Title\n");
        printf(CYAN"    |-- 2." RESET " sort movies by title\n");
        printf(CYAN"    |-- 3." RESET " Display All Movies and their screenings\n");
        printf(CYAN"    |-- 4." RESET " Display availables Screenings\n");
        printf(CYAN"    |-- 5." RESET " Display Statistics\n");
        printf(CYAN"    `-- 6." RESET " Return to Main Menu\n");
        printf("Enter your choice (1-6): ");
 
        if (!read_int(&choice)) {
            choice = 0;
            printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
            continue;
        }
        clear_screen();
        switch (choice) {
            case 1:
                print_header("Search Movie by Title"); searchMovie();
                break;
            case 2 :
                print_header("Movies Sorted by Title"); display_sorted_list();
                break;
            case 3 :
            print_header("All Movies and Screenings"); display_movies_and_their_screening();
            break;
            case 4:
                print_header("Available Screenings"); display_availabale_screening();
                break;
            case 5:
                print_header("Statistics"); display_statistics();
                break;
            case 6:
                printf("Returning to main menu.\n");
                break;
            default:
                printf(RED"Error: Invalid choice. Please try again.\n"RESET);
        }
    } while (choice != 6);
}
void main_menu() {
    int choice;
    do {
        clear_screen();
        printf(BOLD"\nMAIN MENU\n"RESET);
        printf(CYAN"    |-- 1." RESET " Movies and Screening Management\n");
        printf(CYAN"    |-- 2." RESET " Filter and Search Movies\n");
        printf(CYAN"    `-- 3." RESET " Exit\n");
        printf("Enter your choice (1-3): ");
        if (!read_int(&choice)) {
            printf(RED"Error: Invalid input. Please enter a valid integer.\n"RESET);
            continue;
        }
        clear_screen();
        switch (choice) {
            case 1:
                menu_movies_and_screening_mngmnt();
                break;
            case 2:
                menu_filter_and_search_movies();
                break;
            case 3:
                loading_bar("Freeing memory and exiting...");
                freeMemory();
                exit(0);
            default:
                printf(RED"Error: Invalid choice. Please try again.\n"RESET);
        }
    } while (1);
}
int main(void) {
    clear_screen();
    loading_bar("Loading Cinema Management...");
    clear_screen();
    display_project();
    main_menu();
    return 0;
}