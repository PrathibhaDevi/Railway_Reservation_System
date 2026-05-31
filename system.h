#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//Maximum number of characters for passenger name
#define MAX 50

//Max Stack Size
#define MAX_STACK 200

//Max limit of booking at a time
#define LIMIT 10

//Current date to check age is valid or not
#define CURRDATE 20
#define CURRMONTH 4
#define CURRYEAR 2026

//Number of coaches of each type
#define NUM_1AC 2
#define NUM_2AC 2
#define NUM_3AC 2
#define NUM_SLEEPER 2

//Seat AVL node
typedef struct Seat{
    int seat_no;                //Seat number
    int booked;                 //0-free,1-booked
    char berth[3];              //Berth type - L,M,U,SL,SU
    int height;                 //AVL height
    struct Seat *left,*right;   //Pointer to left and right
}Seat;

//Coach AVL node
typedef struct Coach {
    int coach_no;               //Coach number
    char type[10];              //Coach type - 1AC,2AC,3AC,Sleeper
    int capacity;               //Maximum number of passengers
    Seat* seats;                //AVL Tree of seats
    int height;                 //AVL height
    struct Coach *left,*right;  //Pointer to left and right
}Coach;

//Passenger AVL node
typedef struct Passenger {
    int ticketID;                   //Unique ID for passenger
    char name[MAX];                 //Name of passenger
    char dob[15];                   //DoB of passenger
    char gender;                    //Gender of passenger 
    int age;                        //Age of passenger
    int coach_no;                   //Coach number 
    int seat_no;                    //Seat number
    char berth[3];                  //Berth type
    int height;                     //AVL height
    struct Passenger *left,*right;  //Pointer to left and right
}Passenger;

//Wait list AVL node
typedef struct Waitlist {
    int ticketID;                   //Unique ID for passenger
    int n;                          //Number of passengers
    char (*names)[MAX];             //Name of passengers
    char (*dobs)[15];               //DoB of passengers
    char *genders;                  //Gender of passengers 
    int *ages;                      //Age of passengers
    char type[10];                  //Coach type 
    char (*pref)[3][3];             //Berth type preferences
    int height;                     //AVL height
    struct Waitlist *left,*right;   //Pointer to left and right
}Waitlist;

Coach* initialiseTrain();
Passenger* bookSeats(Coach* ch,Passenger* ph,Waitlist** w,int n,int tid,char names[][MAX],char dobs[][15],char genders[],int ages[],char type[],char pref[][3][3],int fromWaitList);
Passenger* cancelSeats(Coach* ch,Passenger* ph,Waitlist** w,int pnr,int coach_no[],int seat_no[],int m);
void displayPassengers(Passenger* root);
void displayLowerBerth(Passenger* root);
void displaySeniorLower(Passenger* root);
void displayAvailableSeats(Coach* root);
void displayRangeSearch(Passenger* root,char N1[],char N2[]);

Passenger* buildCoachSeatTree(Passenger* root,Passenger* newRoot);
Passenger* bulidNameTreeForCoach(Passenger* root,Passenger* newRoot,int coach_no);

void freeSeatsTree(Seat* root);
void freeCoachesTree(Coach* root);
void freePassengersTree(Passenger* root);
void freeWaitListTree(Waitlist* root);

int cntSeatsForTicketID(Passenger* root,int tid);
int isValidCoachType(char type[]);
int isValidTicketCount(int n);
int isValidBerth(char b[]);
int isValidGender(char g);
int isValidDOB(char dob[]);
int isValidAge(char dob[],int age);
int isValidTicketID(Passenger* root,int id);
int isValidCoachSeat(Passenger* root,int tid,int coach_no,int seat_no);
int isValidCoachNummber(int coach_no);
int isValidSeatNumber(int coach_no,int seat_no);

void savePassengers(Passenger* root,FILE* fp);
Passenger* loadPassengers(Passenger* root,FILE* fp,int* maxTid);
void saveSeats(Coach* root,FILE* fp);
void loadSeats(Coach* root,FILE* fp);
void saveWaitList(Waitlist* root,FILE* fp);
Waitlist* loadWaitList(Waitlist* root,FILE* fp,int* maxTid);