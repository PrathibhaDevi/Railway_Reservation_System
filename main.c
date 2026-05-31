#include<stdio.h>
#include "system.h"

//Menu driven program
int main() {
    Coach* train=initialiseTrain();
    Passenger* plist=NULL;
    Waitlist* wlist=NULL;
    int tid=1;
    FILE* fp;
    fp=fopen("passengers.txt","r");
    if(fp!=NULL) {
        plist=loadPassengers(plist,fp,&tid);
        tid++;
        fclose(fp);
    }
    fp=fopen("seats.txt","r");
    if(fp!=NULL) {
        loadSeats(train,fp);
        fclose(fp);
    }
    fp=fopen("waitlist.txt","r");
    if(fp!=NULL) {
        wlist=loadWaitList(wlist,fp,&tid);
        fclose(fp);
    }
    int flag=1;
    while(flag) {
        int choice;
        printf("\n1.Book Seats\n");
        printf("2.Cancel Seats\n");
        printf("3.Display all passengers list\n");
        printf("4.Display all passengers list sorted by names of particular coach\n");
        printf("5.Display all passengers list sorted by coach-numbers\n");
        printf("6.Display all passengers who were booked lower-berth seats(L/SL) along with their ages\n");
        printf("7.Display all passengers who are senior citizens(age>60yrs) were not booked lower-berth seats(L/SL)\n");
        printf("8.Display number of available seats of each type of coach\n");
        printf("9.Display passengers whose names are in-between the names N1 and N2(both inclusive) as per the lexicographic order\n");
        printf("10.Exit\n");
        printf("Enter choice:");
        scanf("%d",&choice);
        switch(choice) {
            case 1: {
                char type[10];
                int n;
                printf("\nEnter coach type(1AC,2AC,3AC,Sleeper):");
                scanf("%s",type);
                printf("Enter number of tickets(Max limit %d):",LIMIT);
                scanf("%d",&n);
                if(!isValidCoachType(type)) {
                    printf("\nInvalid Coach type!\n");
                }
                else if(!isValidTicketCount(n)) {
                    printf("\nInvalid number of tickets!\n");
                }
                else {
                    char name[n][MAX],dob[n][15],berth[n][3][3],gender[n];
                    int age[n];
                    int i=0;
                    while(i<n) {
                        printf("Enter passenger %d name(Max character %d):",i+1,MAX);
                        scanf("%s",name[i]);
                        printf("Enter passenger %d dob(DD/MM/YYYY):",i+1);
                        scanf("%s",dob[i]);
                        printf("Enter passenger %d berth type 3 prefences(L/M/U/SL/SU):",i+1);
                        scanf("%s %s %s",berth[i][0],berth[i][1],berth[i][2]);
                        printf("Enter passenger %d gender(F/M/O):",i+1);
                        scanf(" %c",&gender[i]);
                        printf("Enter passenger %d age(as per dob):",i+1);
                        scanf("%d",&age[i]);
                        int ok=1;
                        if(!isValidDOB(dob[i])) {
                            printf("Invalid DOB!\n");
                            ok=0;
                        }
                        int j=0;
                        while(j<3) {
                            if(!isValidBerth(berth[i][j])) {
                                printf("Invalid Berth type!\n");
                                ok=0;
                            }
                            j++;
                        }
                        if(!isValidGender(gender[i])) {
                            printf("Invalid Gender!\n");
                            ok=0;
                        }
                        if(!isValidAge(dob[i],age[i])) {
                            printf("Invalid Age!\n");
                            ok=0;
                        }
                        if(ok) {
                            i++;
                        }
                        else {
                            printf("Reenter passenger %d details\n",i+1);
                        }
                    }
                    printf("\n");
                    plist=bookSeats(train,plist,&wlist,n,tid,name,dob,gender,age,type,berth,0);
                    tid++;
                }
                break;
            }
            case 2: {
                int t,m;
                printf("\nEnter ticket id and number of tickets to cancel:");
                scanf("%d %d",&t,&m);
                int totalSeats=cntSeatsForTicketID(plist,t);
                if(!isValidTicketID(plist,t)) {
                    printf("\nInvalid Ticket ID!\n");
                }
                else if(totalSeats==0) {
                    printf("\nNo tickets booked with ticket ID %d\n",t);
                }
                else if(m<0 || m>totalSeats) {
                    printf("\nInvalid number of seats. Only %d seats booked on ticket ID %d\n",totalSeats,t);
                }
                else {
                    int coaches[m],seats[m];
                    int i=0;
                    while(i<m) {
                        printf("Enter ticket %d coach number and seat number:",i+1);
                        scanf("%d %d",&coaches[i],&seats[i]);
                        if(!isValidCoachNummber(coaches[i]) || !isValidSeatNumber(coaches[i],seats[i])) {
                            printf("Invalid coach or seat number!\n");
                        }
                        else if(!isValidCoachSeat(plist,t,coaches[i],seats[i])) {
                            printf("Seat %d in Coach %d is not under ticket ID %d!\n",seats[i],coaches[i],t);
                        }
                        else {
                            i++;
                        }
                    }
                    plist=cancelSeats(train,plist,&wlist,t,coaches,seats,m);
                }
                break;
            }
            case 3: {
                printf("\nPassengers list\n");
                displayPassengers(plist);
                break;
            }
            case 4: {
                int c_no;
                printf("\nEnter coach number for display sorted by names:");
                scanf("%d",&c_no);
                if(!isValidCoachNummber(c_no)) {
                    printf("Invalid coach number!\n");
                }
                else {
                    Passenger* filtered=NULL;
                    filtered=bulidNameTreeForCoach(plist,filtered,c_no);
                    printf("\nPassengers list sorted by names of coach %d\n",c_no);
                    displayPassengers(filtered);
                    freePassengersTree(filtered);
                }
                break;
            }
            case 5: {
                printf("\nPassengers list sorted by coach-numbers:\n");
                Passenger* temp=NULL;
                temp=buildCoachSeatTree(plist,temp);
                displayPassengers(temp);
                freePassengersTree(temp);
                break;
            }
            case 6: {
                printf("\nPassengers who were booked lower-berth seats(L/SL) along with their ages:\n");
                displayLowerBerth(plist);
                break;
            }
            case 7: {
                printf("\nPassengers who are senior citizens(age>60yrs) were not booked lower-berth seats(L/SL):\n");
                displaySeniorLower(plist);
                break;
            }
            case 8: {
                printf("\nNumber of available seats of each type of coach\n");
                displayAvailableSeats(train);
                break;
            }
            case 9: {
                char n1[MAX],n2[MAX];
                printf("Enter names n1 and n2:");
                scanf("%s %s",n1,n2);
                printf("\nPassengers in range [%s-%s] :\n",n1,n2);
                displayRangeSearch(plist,n1,n2);
                break;
            }
            case 10: {
                FILE* fp;
                fp=fopen("passengers.txt","w");
                if(fp!=NULL) {
                    savePassengers(plist,fp);
                    fclose(fp);
                }
                fp=fopen("seats.txt","w");
                if(fp!=NULL) {
                    saveSeats(train,fp);
                    fclose(fp);
                }
                fp=fopen("waitlist.txt","w");
                if(fp!=NULL) {
                    saveWaitList(wlist,fp);
                    fclose(fp);
                }
                freeCoachesTree(train);
                freePassengersTree(plist);
                freeWaitListTree(wlist);
                flag=0;
                printf("\nExiting...\n");
                break;
            }
            default:
                printf("\nInvalid choice\n");   
        }
    }
}