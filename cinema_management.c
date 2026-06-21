#include <stdio.h>
#include <string.h>
 
char seats[5][5];
char movieNames[3][50] = {"Avengers", "Interstellar", "Inception"};
float moviePrices[3] = {500.0, 450.0, 400.0};
int selectedMovie = 0;
int totalTicketsSold = 0;
float totalRevenue = 0.0;
 
void initSeats() {
	int i, j;
	for (i = 0; i < 5; i++)
		for (j = 0; j < 5; j++)
			seats[i][j] = 'O';
}
 
void displaySeats() {
	int i, j;
	printf("\n========== SEAT MAP ==========\n");
	printf("Movie : %s  |  Price : Rs %.0f\n", movieNames[selectedMovie], moviePrices[selectedMovie]);
	printf("  ");
	for (j = 1; j <= 5; j++)
		printf("  %d", j);
	printf("\n");
	for (i = 0; i < 5; i++) {
		printf("%d ", i + 1);
		for (j = 0; j < 5; j++) {
			printf("  %c", seats[i][j]);
		}
		printf("\n");
	}
	printf("  O = Available    X = Booked\n");
	printf("==============================\n");
}
 
void bookTicket() {
	int row, col;
	displaySeats();
	printf("Enter Row number (1-5): ");
	scanf("%d", &row);
	printf("Enter Column number (1-5): ");
	scanf("%d", &col);
	if (row < 1 || row > 5 || col < 1 || col > 5) {
		printf("Invalid seat number!\n");
		return;
	}
	if (seats[row-1][col-1] == 'X') {
		printf("Sorry! Seat [%d][%d] is already booked.\n", row, col);
	} else {
		seats[row-1][col-1] = 'X';
		totalTicketsSold++;
		totalRevenue += moviePrices[selectedMovie];
		printf("Seat [%d][%d] booked for %s!\n", row, col, movieNames[selectedMovie]);
		printf("Amount Paid: Rs %.0f\n", moviePrices[selectedMovie]);
	}
}
 
void cancelTicket() {
	int row, col;
	displaySeats();
	printf("Enter Row number to cancel (1-5): ");
	scanf("%d", &row);
	printf("Enter Column number to cancel (1-5): ");
	scanf("%d", &col);
	if (row < 1 || row > 5 || col < 1 || col > 5) {
		printf("Invalid seat number!\n");
		return;
	}
	if (seats[row-1][col-1] == 'O') {
		printf("Seat [%d][%d] is not booked.\n", row, col);
	} else {
		seats[row-1][col-1] = 'O';
		totalTicketsSold--;
		totalRevenue -= moviePrices[selectedMovie];
		printf("Seat [%d][%d] cancelled successfully.\n", row, col);
	}
}
 
int countAvailableSeats() {
	int i, j, count = 0;
	for (i = 0; i < 5; i++)
		for (j = 0; j < 5; j++)
			if (seats[i][j] == 'O')
				count++;
	return count;
}
 
void showReport() {
	printf("\n========== CINEMA REPORT ==========\n");
	printf("Movie          : %s\n", movieNames[selectedMovie]);
	printf("Total Seats    : 25\n");
	printf("Seats Booked   : %d\n", totalTicketsSold);
	printf("Seats Available: %d\n", countAvailableSeats());
	printf("Total Revenue  : Rs %.0f\n", totalRevenue);
	printf("====================================\n");
}
 
void selectMovie() {
	int choice, i;
	printf("\n===== SELECT MOVIE =====\n");
	for (i = 0; i < 3; i++)
		printf("%d. %s  (Rs %.0f)\n", i+1, movieNames[i], moviePrices[i]);
	printf("Enter choice (1-3): ");
	scanf("%d", &choice);
	if (choice < 1 || choice > 3) {
		printf("Invalid choice!\n");
	} else {
		selectedMovie = choice - 1;
		initSeats();
		printf("Movie selected: %s\n", movieNames[selectedMovie]);
	}
}
 
int main() {
	int choice;
	initSeats();
 
	printf("************************************\n");
	printf("*   CINEMA MANAGEMENT SYSTEM       *\n");
	printf("************************************\n");
 
	while (1) {
		printf("\n========== MAIN MENU ==========\n");
		printf("1. Select Movie\n");
		printf("2. View Seats\n");
		printf("3. Book Ticket\n");
		printf("4. Cancel Ticket\n");
		printf("5. Show Report\n");
		printf("6. Exit\n");
		printf("================================\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
 
		switch (choice) {
			case 1: selectMovie();  break;
			case 2: displaySeats(); break;
			case 3: bookTicket();   break;
			case 4: cancelTicket(); break;
			case 5: showReport();   break;
			case 6:
				printf("Thank you! Goodbye.\n");
				return 0;
			default:
				printf("Invalid choice! Enter 1-6.\n");
		}
	}
 
	return 0;
}
