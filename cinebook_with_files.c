//   CineBook - Movie Ticket Booking System

#include <stdio.h>

char movies[3][30] = {"Yeh jawani hai dewani", "Jawani Phir Nahi Aani", "Golmaal"};
int prices[3] = {800, 700, 600};   
int seats[3][20];                  
int vipExtra = 300;               

// load seats from file
void loadSeats() {
    FILE *fp;
    int i, j;

    fp = fopen("seats.txt", "r");   // "r" = read
    if (fp == NULL) {
        return;   
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 20; j++) {
            fscanf(fp, "%d", &seats[i][j]);
        }
    }
    fclose(fp);
}

// save seats to file 
void saveSeats() {
    FILE *fp;
    int i, j;

    fp = fopen("seats.txt", "w");   
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 20; j++) {
            fprintf(fp, "%d ", seats[i][j]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

// show all movies
void showMovies() {
    int i;
    printf("\nAVAILABLE MOVIES\n");
    for (i = 0; i < 3; i++) {
        printf("%d. %s  | Standard: Rs %d  | VIP: Rs %d\n",
               i + 1, movies[i], prices[i], prices[i] + vipExtra);
    }
}

// show seats of a movie 
void showSeats(int movie) {
    int i;
    printf("\n---- SEATS (X = booked) ----\n");
    printf("Seats 1-10  = Standard\n");
    printf("Seats 11-20 = VIP\n\n");
    for (i = 0; i < 20; i++) {
        if (seats[movie][i] == 1) {
            printf("[ X] ");
        } else {
            printf("[%2d] ", i + 1);
        }
        // next line after every 5 seats
        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }
}

// book tickets 
void bookTicket() {
    int movie, tickets, i, t, s;
    int freeSeats = 0;
    int chosenSeats[20];   
    int total = 0;
    int ticketPrice, discount, finalAmount;
    FILE *fp;

    // select a movie
    showMovies();
    printf("\nSelect movie (1-3): ");
    scanf("%d", &movie);
    while (movie < 1 || movie > 3) {
        printf("Invalid choice! Select movie (1-3): ");
        scanf("%d", &movie);
    }
    movie = movie - 1;   

    //count how many seats are free
    for (i = 0; i < 20; i++) {
        if (seats[movie][i] == 0) {
            freeSeats++;
        }
    }
    if (freeSeats == 0) {
        printf("Sorry, this movie is housefull!\n");
        return;
    }

    // select number of tickets
    printf("How many tickets do you want (1-%d)? ", freeSeats);
    scanf("%d", &tickets);
    while (tickets < 1 || tickets > freeSeats) {
        printf("Invalid number! Enter tickets (1-%d): ", freeSeats);
        scanf("%d", &tickets);
    }

    for (t = 0; t < tickets; t++) {
        showSeats(movie);

        printf("\nSelect seat for ticket %d: ", t + 1);
        scanf("%d", &s);

        while (s < 1 || s > 20 || seats[movie][s - 1] == 1) {
            printf("Invalid or already booked! Select another seat: ");
            scanf("%d", &s);
        }

        seats[movie][s - 1] = 1;   //booked seat
        chosenSeats[t] = s;        

        ticketPrice = prices[movie];
        if (s > 10) {
            ticketPrice = ticketPrice + vipExtra;   // VIP seat
        }
        total = total + ticketPrice;
    }

    // discount (10% if 4 or more tickets)
    discount = 0;
    if (tickets >= 4) {
        discount = total / 10;
    }
    finalAmount = total - discount;

    // show final booking details on screen
    printf("\nBOOKING DETAILS\n");
    printf("Movie    : %s\n", movies[movie]);
    printf("Tickets  : %d\n", tickets);
    for (t = 0; t < tickets; t++) {
        printf("Seat No. %d", chosenSeats[t]);
        if (chosenSeats[t] > 10) {
            printf(" (VIP)\n");
        } else {
            printf(" (Standard)\n");
        }
    }
    printf("Total    : Rs %d\n", total);
    printf("Discount : Rs %d\n", discount);
    printf("To Pay   : Rs %d\n", finalAmount);
    printf("=====================================\n");

    // save the booking in bookings.txt
    fp = fopen("bookings.txt", "a");   
    fprintf(fp, "Movie: %s | Tickets: %d | Seats:", movies[movie], tickets);
    for (t = 0; t < tickets; t++) {
        fprintf(fp, " %d", chosenSeats[t]);
    }
    fprintf(fp, " | Total: Rs %d | Discount: Rs %d | Paid: Rs %d\n", total, discount, finalAmount);
    fclose(fp);

    // save the updated seats in seats.txt
    saveSeats();

    printf("Booking saved in file.\n");
}

// show all old bookings from file
void showOldBookings() {
    FILE *fp;
    char line[200];

    fp = fopen("bookings.txt", "r");
    if (fp == NULL) {
        printf("\nNo bookings found yet.\n");
        return;
    }
    printf("\nALL BOOKINGS\n");
    while (fgets(line, 200, fp) != NULL) {   // read one line at a time until file ends
        printf("%s", line);
    }
    fclose(fp);
}

// Main function 
int main() {
    int choice, i, j;

    // at the start make all seats free
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 20; j++) {
            seats[i][j] = 0;
        }
    }

    // then load old bookings from the file s
    loadSeats();

    printf("***** WELCOME TO CINEBOOK *****\n");

    do {
        printf("\nMAIN MENU\n");
        printf("1. Book Tickets\n");
        printf("2. View All Bookings\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            bookTicket();
        } else if (choice == 2) {
            showOldBookings();
        } else if (choice == 3) {
            printf("Thank you for using CineBook. Goodbye!\n");
        } else {
            printf("Invalid choice! Try again.\n");
        }
    } while (choice != 3);

    return 0;
}
