#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Global variables
struct Booking {
    char name[50];
    char pin[5];
    int days;
    char room[20];
    double cost;
};

struct Booking bookings[50];
int booking_count = 0;

// Function prototypes
void mainMenu();
void showRooms();
void createBooking();
void searchBooking();
void deleteBooking();
void viewAll();
void viewLast();

int  main() {
    int gd = DETECT, gm;
    clrscr();
    
    // Initialize graphics
    initgraph(&gd, &gm, "C:\\TC\\BGI");
    
    // Add test data
    strcpy(bookings[0].name, "Test User");
    strcpy(bookings[0].pin, "1234");
    bookings[0].days = 3;
    strcpy(bookings[0].room, "Double Room");
    bookings[0].cost = 240.0;
    booking_count = 1;
    
    while(1) {
        mainMenu();
    }
}

void mainMenu() {
    cleardevice();
    
    // Title
    setcolor(YELLOW);
    settextstyle(1, 0, 4);
    outtextxy(150, 20, "HOTEL MANAGEMENT SYSTEM");
    
    setcolor(WHITE);
    settextstyle(1, 0, 2);
    outtextxy(100, 80, "1. View Available Rooms");
    outtextxy(100, 110, "2. Create New Booking");
    outtextxy(100, 140, "3. View Last Booking");
    outtextxy(100, 170, "4. Search Booking (Admin)");
    outtextxy(100, 200, "5. View All Bookings");
    outtextxy(100, 230, "6. Delete Booking (Admin)");
    outtextxy(100, 260, "7. Exit");
    
    // Booking count
    char buffer[50];
    sprintf(buffer, "Total Bookings: %d", booking_count);
    outtextxy(100, 300, buffer);
    
    // Wait for input
    char choice = getch();
    
    switch(choice) {
        case '1':
            showRooms();
            break;
        case '2':
            createBooking();
            break;
        case '3':
            viewLast();
            break;
        case '4':
            searchBooking();
            break;
        case '5':
            viewAll();
            break;
        case '6':
            deleteBooking();
            break;
        case '7':
            closegraph();
            exit(0);
    }
}

void showRooms() {
    cleardevice();
    
    setcolor(CYAN);
    settextstyle(1, 0, 3);
    outtextxy(150, 30, "AVAILABLE ROOMS");
    
    setcolor(WHITE);
    settextstyle(1, 0, 2);
    
    outtextxy(100, 80, "Single Room - $50 per night");
    outtextxy(100, 110, "Double Room - $80 per night");
    outtextxy(100, 140, "Suite Room - $150 per night");
    outtextxy(100, 170, "Meal Plan: $20 per day");
    
    setcolor(YELLOW);
    outtextxy(100, 220, "Press any key to continue...");
    getch();
}

void createBooking() {
    cleardevice();
    struct Booking newBooking;
    
    setcolor(WHITE);
    settextstyle(1, 0, 2);
    
    // Get name
    outtextxy(100, 50, "Enter Name:");
    gotoxy(20, 5);
    scanf("%s", newBooking.name);
    fflush(stdin);
    
    // Get days
    outtextxy(100, 80, "Enter Days:");
    gotoxy(20, 6);
    scanf("%d", &newBooking.days);
    fflush(stdin);
    
    // Room selection
    outtextxy(100, 110, "Select Room (1-Single, 2-Double, 3-Suite):");
    gotoxy(50, 8);
    char roomChoice = getch();
    
    if(roomChoice == '1') {
        strcpy(newBooking.room, "Single Room");
        newBooking.cost = 50.0 * newBooking.days;
    } else if(roomChoice == '2') {
        strcpy(newBooking.room, "Double Room");
        newBooking.cost = 80.0 * newBooking.days;
    } else {
        strcpy(newBooking.room, "Suite Room");
        newBooking.cost = 150.0 * newBooking.days;
    }
    
    // Generate PIN
    randomize();
    int pin = random(9000) + 1000;
    sprintf(newBooking.pin, "%d", pin);
    
    // Add to array
    bookings[booking_count] = newBooking;
    booking_count++;
    
    // Show success message
    cleardevice();
    setcolor(GREEN);
    outtextxy(100, 100, "Booking Created Successfully!");
    
    char msg[100];
    sprintf(msg, "Your PIN: %s", newBooking.pin);
    outtextxy(100, 130, msg);
    
    sprintf(msg, "Total Cost: $%.2f", newBooking.cost);
    outtextxy(100, 160, msg);
    
    setcolor(YELLOW);
    outtextxy(100, 200, "Press any key to continue...");
    getch();
}

void searchBooking() {
    cleardevice();
    
    // Admin check
    char username[20], password[20];
    
    setcolor(WHITE);
    outtextxy(100, 50, "Admin Login Required");
    outtextxy(100, 80, "Username: ");
    gotoxy(20, 6);
    scanf("%s", username);
    
    outtextxy(100, 110, "Password: ");
    gotoxy(20, 7);
    scanf("%s", password);
    
    if(strcmp(username, "admin") != 0 || strcmp(password, "admin123") != 0) {
        setcolor(RED);
        outtextxy(100, 150, "Access Denied!");
        getch();
        return;
    }
    
    // Search
    char searchPin[5];
    cleardevice();
    outtextxy(100, 50, "Enter PIN to search:");
    gotoxy(30, 4);
    scanf("%s", searchPin);
    
    int found = 0;
    for(int i = 0; i < booking_count; i++) {
        if(strcmp(bookings[i].pin, searchPin) == 0) {
            cleardevice();
            setcolor(GREEN);
            outtextxy(100, 50, "Booking Found!");
            
            char info[100];
            sprintf(info, "Name: %s", bookings[i].name);
            outtextxy(100, 80, info);
            
            sprintf(info, "Room: %s", bookings[i].room);
            outtextxy(100, 110, info);
            
            sprintf(info, "Cost: $%.2f", bookings[i].cost);
            outtextxy(100, 140, info);
            
            found = 1;
            break;
        }
    }
    
    if(!found) {
        setcolor(RED);
        outtextxy(100, 100, "No booking found!");
    }
    
    setcolor(YELLOW);
    outtextxy(100, 200, "Press any key to continue...");
    getch();
}

void deleteBooking() {
    cleardevice();
    
    // Admin check
    char username[20], password[20];
    
    setcolor(WHITE);
    outtextxy(100, 50, "Admin Login Required");
    outtextxy(100, 80, "Username: ");
    gotoxy(20, 6);
    scanf("%s", username);
    
    outtextxy(100, 110, "Password: ");
    gotoxy(20, 7);
    scanf("%s", password);
    
    if(strcmp(username, "admin") != 0 || strcmp(password, "admin123") != 0) {
        setcolor(RED);
        outtextxy(100, 150, "Access Denied!");
        getch();
        return;
    }
    
    // Delete booking
    char deletePin[5];
    cleardevice();
    outtextxy(100, 50, "Enter PIN to delete:");
    gotoxy(30, 4);
    scanf("%s", deletePin);
    
    int found = -1;
    for(int i = 0; i < booking_count; i++) {
        if(strcmp(bookings[i].pin, deletePin) == 0) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        setcolor(RED);
        outtextxy(100, 100, "No booking found!");
    } else {
        // Confirm deletion
        cleardevice();
        setcolor(YELLOW);
        outtextxy(100, 50, "Confirm Delete (Y/N):");
        char confirm = getch();
        
        if(confirm == 'Y' || confirm == 'y') {
            // Delete by shifting
            for(int i = found; i < booking_count - 1; i++) {
                bookings[i] = bookings[i + 1];
            }
            booking_count--;
            
            setcolor(GREEN);
            outtextxy(100, 100, "Booking Deleted!");
        } else {
            setcolor(WHITE);
            outtextxy(100, 100, "Deletion Cancelled");
        }
    }
    
    setcolor(YELLOW);
    outtextxy(100, 200, "Press any key to continue...");
    getch();
}

void viewAll() {
    if(booking_count == 0) {
        cleardevice();
        setcolor(RED);
        outtextxy(100, 100, "No bookings available!");
        getch();
        return;
    }
    
    int page = 0;
    int itemsPerPage = 8;
    
    while(1) {
        cleardevice();
        
        setcolor(CYAN);
        outtextxy(150, 20, "ALL BOOKINGS");
        
        setcolor(WHITE);
        outtextxy(50, 60, "PIN   NAME                 ROOM           COST");
        outtextxy(50, 80, "-----------------------------------------------");
        
        int start = page * itemsPerPage;
        int end = start + itemsPerPage;
        if(end > booking_count) end = booking_count;
        
        int y = 100;
        for(int i = start; i < end; i++) {
            char line[100];
            sprintf(line, "%-5s %-20s %-15s $%.2f", 
                    bookings[i].pin, 
                    bookings[i].name, 
                    bookings[i].room, 
                    bookings[i].cost);
            outtextxy(50, y, line);
            y += 20;
        }
        
        // Page info
        char pageInfo[50];
        sprintf(pageInfo, "Page %d", page + 1);
        outtextxy(500, 20, pageInfo);
        
        setcolor(YELLOW);
        outtextxy(100, 300, "ESC-Back  <-Prev  Next->");
        
        char key = getch();
        if(key == 27) break; // ESC
        
        if(key == 0 || key == 224) {
            key = getch();
            if(key == 75 && page > 0) { // Left arrow
                page--;
            }
            if(key == 77 && (page + 1) * itemsPerPage < booking_count) { // Right arrow
                page++;
            }
        }
    }
}

void viewLast() {
    if(booking_count == 0) {
        cleardevice();
        setcolor(RED);
        outtextxy(100, 100, "No bookings available!");
        getch();
        return;
    }
    
    cleardevice();
    setcolor(CYAN);
    outtextxy(150, 30, "LAST BOOKING");
    
    struct Booking last = bookings[booking_count - 1];
    
    char info[100];
    setcolor(WHITE);
    sprintf(info, "Name: %s", last.name);
    outtextxy(100, 80, info);
    
    sprintf(info, "PIN: %s", last.pin);
    outtextxy(100, 110, info);
    
    sprintf(info, "Room: %s", last.room);
    outtextxy(100, 140, info);
    
    sprintf(info, "Days: %d", last.days);
    outtextxy(100, 170, info);
    
    sprintf(info, "Cost: $%.2f", last.cost);
    outtextxy(100, 200, info);
    
    setcolor(YELLOW);
    outtextxy(100, 250, "Press any key to continue...");
    getch();
}
