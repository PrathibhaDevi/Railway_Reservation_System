#include "system.h"

//Return maximum of two values
int max(int a,int b) {
    int res=(a>b)?a:b;
    return res;
}

//Return height of seat node
int heightSeat(Seat* node) {
    int h=(node==NULL)?0:node->height;
    return h;
}

//Get balance factor for seat
int getBalanceSeat(Seat* node) {
    int balance=0;
    if(node!=NULL)      balance=heightSeat(node->left)-heightSeat(node->right);
    return balance;
}

//Right rotation to maintain AVL for seat
Seat* rightRotateSeat(Seat* y) {
    Seat* x=y->left;        //New root
    Seat* T2=x->right;      //Subtree
    //Perform rotation
    x->right=y;
    y->left=T2;
    //Update heights after rotation
    y->height=max(heightSeat(y->left),heightSeat(y->right))+1;
    x->height=max(heightSeat(x->left),heightSeat(x->right))+1;
    return x;
}

//Left Rotation to maintain AVL for seat
Seat* leftRotateSeat(Seat* x) {
    Seat* y=x->right;       //New root
    Seat* T2=y->left;       //Subtree
    //Perform rotation
    y->left=x;
    x->right=T2;
    //Update heights after rotation
    x->height=max(heightSeat(x->left),heightSeat(x->right))+1;
    y->height=max(heightSeat(y->left),heightSeat(y->right))+1;
    return y;
}

//Create seat
Seat* createSeatNode(int seat_no) {
    Seat* s=(Seat*)malloc(sizeof(Seat));
    s->seat_no=seat_no;
    s->booked=0;
    //2L 2M 2U 1SL 1SU - 1 Compartment
    int pos=(seat_no-1)%8;
    if(pos==0 || pos==1)    strcpy(s->berth,"L");
    else if(pos==2 || pos==3)    strcpy(s->berth,"M");    
    else if(pos==4 || pos==5)    strcpy(s->berth,"U");
    else if(pos==6)    strcpy(s->berth,"SL"); 
    else    strcpy(s->berth,"SU");
    s->left=NULL;
    s->right=NULL;
    s->height=1;
    return s;
}

//Insert seat into AVL tree
Seat* insertSeat(Seat* root,int seat_no) {
    if(root==NULL) {
        root=createSeatNode(seat_no);
    }
    else {
        //Normal BST insertion
        if(seat_no<root->seat_no) {
            root->left=insertSeat(root->left,seat_no);
        }
        else if(seat_no>root->seat_no) {
            root->right=insertSeat(root->right,seat_no);
        }
        //Update height
        root->height=1+max(heightSeat(root->left),heightSeat(root->right));
        //Check balance
        int balance=getBalanceSeat(root);
        //Perform rotations if unbalanced
        if(balance>1 && seat_no<root->left->seat_no) {
            root=rightRotateSeat(root);         //LL case
        }
        else if(balance<-1 && seat_no>root->right->seat_no) {
            root=leftRotateSeat(root);          //RR case
        }
        else if(balance>1 && seat_no>root->left->seat_no) {
            root->left=leftRotateSeat(root->left);      //LR case
            root=rightRotateSeat(root);
        }
        else if(balance<-1 && seat_no<root->right->seat_no) {
            root->right=rightRotateSeat(root->right);      //RL case
            root=leftRotateSeat(root);
        }
    }
    return root;
}

//Create AVL Tree of seats for a coach
Seat* createSeats(int n) {
    Seat* root=NULL;
    int i=1;
    while(i<=n) {
        root=insertSeat(root,i);
        i++;
    }
    return root;
}

//Return height of coach node
int heightCoach(Coach* node) {
    int h=(node==NULL)?0:node->height;
    return h;
}

//Get balance factor for coach
int getBalanceCoach(Coach* node) {
    int balance=0;
    if(node!=NULL)      balance=heightCoach(node->left)-heightCoach(node->right);
    return balance;
}

//Right rotation to maintain AVL for coach
Coach* rightRotateCoach(Coach* y) {
    Coach* x=y->left;        //New root
    Coach* T2=x->right;      //Subtree
    //Perform rotation
    x->right=y;
    y->left=T2;
    //Update heights after rotation
    y->height=max(heightCoach(y->left),heightCoach(y->right))+1;
    x->height=max(heightCoach(x->left),heightCoach(x->right))+1;
    return x;
}

//Left Rotation to maintain AVL for coach
Coach* leftRotateCoach(Coach* x) {
    Coach* y=x->right;       //New root
    Coach* T2=y->left;       //Subtree
    //Perform rotation
    y->left=x;
    x->right=T2;
    //Update heights after rotation
    x->height=max(heightCoach(x->left),heightCoach(x->right))+1;
    y->height=max(heightCoach(y->left),heightCoach(y->right))+1;
    return y;
}

//Create coach
Coach* createCoachNode(int coach_no,char type[],int cap) {
    Coach* c=(Coach*)malloc(sizeof(Coach));
    c->coach_no=coach_no;
    strcpy(c->type,type);
    c->capacity=cap;
    if(cap==0)      c->seats=NULL;
    else    c->seats=createSeats(cap);
    c->left=NULL;
    c->right=NULL;
    c->height=1;
    return c;
}

//Insert coach into AVL tree 
Coach* insertCoach(Coach* root,int coach_no,char type[],int cap) {
    if(root==NULL) {
        root=createCoachNode(coach_no,type,cap);
    }
    else {
        //Normal BST insertion
        if(coach_no<root->coach_no) {
            root->left=insertCoach(root->left,coach_no,type,cap);
        }
        else if(coach_no>root->coach_no) {
            root->right=insertCoach(root->right,coach_no,type,cap);
        }
        //Update height
        root->height=1+max(heightCoach(root->left),heightCoach(root->right));
        //Check balance
        int balance=getBalanceCoach(root);
        //Perform rotations if unbalanced
        if(balance>1 && coach_no<root->left->coach_no) {
            root=rightRotateCoach(root);         //LL case
        }
        else if(balance<-1 && coach_no>root->right->coach_no) {
            root=leftRotateCoach(root);          //RR case
        }
        else if(balance>1 && coach_no>root->left->coach_no) {
            root->left=leftRotateCoach(root->left);      //LR case
            root=rightRotateCoach(root);
        }
        else if(balance<-1 && coach_no<root->right->coach_no) {
            root->right=rightRotateCoach(root->right);    //RL case
            root=leftRotateCoach(root);
        }
    }
    return root;
}

//Initialise train
//The sequence of coaches is Engine,1AC,Pantry,2AC,3AC,Sleeper
Coach* initialiseTrain() {
    Coach* head=NULL;
    head=insertCoach(head,0,"Engine",0);
    for(int i=0;i<NUM_1AC;i++) {
        head=insertCoach(head,i+1,"1AC",16);
    }
    head=insertCoach(head,50,"PANTRY",0);
    for(int i=0;i<NUM_2AC;i++) {
        head=insertCoach(head,i+101,"2AC",48);
    }
    for(int i=0;i<NUM_3AC;i++) {
        head=insertCoach(head,i+201,"3AC",64);
    }
    for(int i=0;i<NUM_SLEEPER;i++) {
        head=insertCoach(head,i+301,"Sleeper",72);
    }
    return head;
}

//Search coach
Coach* searchCoach(Coach* root,int coach_no) {
    Coach* result=NULL;
    if(root!=NULL) {
        if(coach_no==root->coach_no) {
            result=root;
        }
        else if(coach_no<root->coach_no) {
            result=searchCoach(root->left,coach_no);
        }
        else {
            result=searchCoach(root->right,coach_no);
        }
    }
    return result;
}

//Search seat
Seat* searchSeat(Seat* root,int seat_no) {
    Seat* result=NULL;
    if(root!=NULL) {
        if(seat_no==root->seat_no) {
            result=root;
        }
        else if(seat_no<root->seat_no) {
            result=searchSeat(root->left,seat_no);
        }
        else {
            result=searchSeat(root->right,seat_no);
        }
    }
    return result;
}

//Print order of coaches
void displayOrderCoaches(Coach* root) {
    if(root!=NULL) {
        displayOrderCoaches(root->left);
        printf("%s(%03d) -> ",root->type,root->coach_no);
        displayOrderCoaches(root->right);
    }
}

//Return height of passenger node
int heightWaitList(Waitlist* node) {
    int h=(node==NULL)?0:node->height;
    return h;
}

//Get balance factor for passenger
int getBalanceWaitList(Waitlist* node) {
    int balance=0;
    if(node!=NULL)      balance=heightWaitList(node->left)-heightWaitList(node->right);
    return balance;
}

//Right rotation to maintain AVL for passenger
Waitlist* rightRotateWaitList(Waitlist* y) {
    Waitlist* x=y->left;        //New root
    Waitlist* T2=x->right;      //Subtree
    //Perform rotation
    x->right=y;
    y->left=T2;
    //Update heights after rotation
    y->height=max(heightWaitList(y->left),heightWaitList(y->right))+1;
    x->height=max(heightWaitList(x->left),heightWaitList(x->right))+1;
    return x;
}

//Left Rotation to maintain AVL for passenger
Waitlist* leftRotateWaitList(Waitlist* x) {
    Waitlist* y=x->right;       //New root
    Waitlist* T2=y->left;       //Subtree
    //Perform rotation
    y->left=x;
    x->right=T2;
    //Update heights after rotation
    x->height=max(heightWaitList(x->left),heightWaitList(x->right))+1;
    y->height=max(heightWaitList(y->left),heightWaitList(y->right))+1;
    return y;
}

//Add a booking request to wailist
Waitlist* insertWaitList(Waitlist* root,Waitlist* newNode) {
    if(root==NULL) {
        newNode->left=NULL;
        newNode->right=NULL;
        newNode->height=1;
        root=newNode;
    }
    else {
        //Normal BST insertion
        if(newNode->ticketID<root->ticketID) {
            root->left=insertWaitList(root->left,newNode);
        }
        else if(newNode->ticketID>root->ticketID) {
            root->right=insertWaitList(root->right,newNode);
        }
        //Update height
        root->height=1+max(heightWaitList(root->left),heightWaitList(root->right));
        //Check balance
        int balance=getBalanceWaitList(root);
        //Perform rotations if unbalanced
        if(balance>1 && getBalanceWaitList(root->left)>=0) {
            root=rightRotateWaitList(root);         //LL case
        }
        else if(balance<-1 && getBalanceWaitList(root->right)<=0) {
            root=leftRotateWaitList(root);          //RR case
        }
        else if(balance>1 && getBalanceWaitList(root->left)<0) {
            root->left=leftRotateWaitList(root->left);      //LR case
            root=rightRotateWaitList(root);
        }
        else if(balance<-1 && getBalanceWaitList(root->right)>0) {
            root->right=rightRotateWaitList(root->right);    //RL case
            root=leftRotateWaitList(root);
        }
    }
    return root;
}

//Find min node in waitlist AVL tree(Used to delete)
Waitlist* minWaitList(Waitlist* root) {
    Waitlist* curr=root;
    while(curr->left!=NULL)     curr=curr->left;
    return curr;
}

//Delete booking request from Waitlist 
Waitlist* deleteWaitList(Waitlist* root,int tid) {
    if(root!=NULL) {
        if(tid<root->ticketID) {
            root->left=deleteWaitList(root->left,tid);
        }
        else if(tid>root->ticketID) {
            root->right=deleteWaitList(root->right,tid);
        }
        else {
            //Case 1:No child or One child
            if(root->left==NULL || root->right==NULL) {
                Waitlist* temp;
                if(root->left!=NULL)        temp=root->left;
                else        temp=root->right;
                free(root->names);
                free(root->dobs);
                free(root->genders);
                free(root->ages);
                free(root->pref);
                free(root);
                root=temp;
            }
            //case 2:Two child
            else {
                Waitlist* temp=minWaitList(root->right);
                root->ticketID=temp->ticketID;
                root->n=temp->n;
                strcpy(root->type,temp->type);
                free(root->names);
                free(root->dobs);
                free(root->genders);
                free(root->ages);
                free(root->pref);
                root->names=temp->names;
                root->dobs=temp->dobs;
                root->genders=temp->genders;
                root->ages=temp->ages;
                root->pref=temp->pref;
                root->right=deleteWaitList(root->right,temp->ticketID);
            }
        }
        if(root!=NULL) {
            //Update height
            root->height=1+max(heightWaitList(root->left),heightWaitList(root->right));
            //Check balance
            int balance=getBalanceWaitList(root);
            //Perform rotations if unbalanced
            if(balance>1 && getBalanceWaitList(root->left)>=0) {
                root=rightRotateWaitList(root);         //LL case
            }
            else if(balance<-1 && getBalanceWaitList(root->right)<=0) {
                root=leftRotateWaitList(root);          //RR case
            }
            else if(balance>1 && getBalanceWaitList(root->left)<0) {
                root->left=leftRotateWaitList(root->left);      //LR case
                root=rightRotateWaitList(root);
            }
            else if(balance<-1 && getBalanceWaitList(root->right)>0) {
                root->right=rightRotateWaitList(root->right);    //RL case
                root=leftRotateWaitList(root);
            }
        }
    }
    return root;
}

//Return height of passenger node
int heightPassenger(Passenger* node) {
    int h=(node==NULL)?0:node->height;
    return h;
}

//Get balance factor for passenger
int getBalancePassenger(Passenger* node) {
    int balance=0;
    if(node!=NULL)      balance=heightPassenger(node->left)-heightPassenger(node->right);
    return balance;
}

//Right rotation to maintain AVL for passenger
Passenger* rightRotatePassenger(Passenger* y) {
    Passenger* x=y->left;        //New root
    Passenger* T2=x->right;      //Subtree
    //Perform rotation
    x->right=y;
    y->left=T2;
    //Update heights after rotation
    y->height=max(heightPassenger(y->left),heightPassenger(y->right))+1;
    x->height=max(heightPassenger(x->left),heightPassenger(x->right))+1;
    return x;
}

//Left Rotation to maintain AVL for passenger
Passenger* leftRotatePassenger(Passenger* x) {
    Passenger* y=x->right;       //New root
    Passenger* T2=y->left;       //Subtree
    //Perform rotation
    y->left=x;
    x->right=T2;
    //Update heights after rotation
    x->height=max(heightPassenger(x->left),heightPassenger(x->right))+1;
    y->height=max(heightPassenger(y->left),heightPassenger(y->right))+1;
    return y;
}

//Create passenger 
Passenger* createPassengerNode(int tid,char name[],char dob[],char gender,int age,int coach_no,int seat_no,char berth[]) {
    Passenger* p=(Passenger*)malloc(sizeof(Passenger));
    p->ticketID=tid;
    strcpy(p->name,name);
    strcpy(p->dob,dob);
    p->gender=gender;
    p->age=age;
    p->coach_no=coach_no;
    p->seat_no=seat_no;
    strcpy(p->berth,berth);
    p->left=NULL;
    p->right=NULL;
    p->height=1;
    return p;
}

//Compare name key
int compareKey(Passenger* a,char name[],int coach_no,int seat_no) {
    int res=strcmp(a->name,name);
    if(res==0) {
        if(a->coach_no<coach_no)         res=-1;
        else if(a->coach_no>coach_no)        res=1;
        else {
            if(a->seat_no<seat_no)       res=-1;
            else if(a->seat_no>seat_no)      res=1;
            else    res=0;
        }
    }
    return res;
}

//Insert passenger into AVL tree 
Passenger* insertPassenger(Passenger* root,int tid,char name[],char dob[],char gender,int age,int coach_no,int seat_no,char berth[]) {
    if(root==NULL) {
        root=createPassengerNode(tid,name,dob,gender,age,coach_no,seat_no,berth);
    }
    else {
        //Normal BST insertion
        if(compareKey(root,name,coach_no,seat_no)>0) {
            root->left=insertPassenger(root->left,tid,name,dob,gender,age,coach_no,seat_no,berth);
        }
        else {
            root->right=insertPassenger(root->right,tid,name,dob,gender,age,coach_no,seat_no,berth);
        }
        //Update height
        root->height=1+max(heightPassenger(root->left),heightPassenger(root->right));
        //Check balance
        int balance=getBalancePassenger(root);
        //Perform rotations if unbalanced
        if(balance>1 && compareKey(root->left,name,coach_no,seat_no)>0) {
            root=rightRotatePassenger(root);         //LL case
        }
        else if(balance<-1 && compareKey(root->right,name,coach_no,seat_no)<0) {
            root=leftRotatePassenger(root);          //RR case
        }
        else if(balance>1 && compareKey(root->left,name,coach_no,seat_no)<0) {
            root->left=leftRotatePassenger(root->left);      //LR case
            root=rightRotatePassenger(root);
        }
        else if(balance<-1 && compareKey(root->right,name,coach_no,seat_no)>0) {
            root->right=rightRotatePassenger(root->right);    //RL case
            root=leftRotatePassenger(root);
        }
    }
    return root;
}

//Find min node in passenger AVL tree(Used to delete)
Passenger* minPassenger(Passenger* root) {
    Passenger* curr=root;
    while(curr->left!=NULL)     curr=curr->left;
    return curr;
}

//Delete passenger from AVL tree
Passenger* deletePassenger(Passenger* root,char name[],int coach_no,int seat_no) {
    if(root!=NULL) {
        int cmp=compareKey(root,name,coach_no,seat_no);
        if(cmp>0) {
            root->left=deletePassenger(root->left,name,coach_no,seat_no);
        }
        else if(cmp<0) {
            root->right=deletePassenger(root->right,name,coach_no,seat_no);
        }
        else {
            //Case 1:No child or One child
            if(root->left==NULL || root->right==NULL) {
                Passenger* temp;
                if(root->left!=NULL)    temp=root->left;
                else    temp=root->right;
                free(root);
                root=temp;
            }
            //Case 2:Two child
            else {
                //Inorder successor - minimum value of the right subtree
                Passenger* temp=minPassenger(root->right);
                root->ticketID=temp->ticketID;
                strcpy(root->name,temp->name);
                strcpy(root->dob,temp->dob);
                root->gender=temp->gender;
                root->age=temp->age;
                root->coach_no=temp->coach_no;
                root->seat_no=temp->seat_no;
                strcpy(root->berth,temp->berth);
                root->right=deletePassenger(root->right,temp->name,temp->coach_no,temp->seat_no);
            }
        }
        if(root!=NULL) {
            //Update height
            root->height=1+max(heightPassenger(root->left),heightPassenger(root->right));
            //Check balance
            int balance=getBalancePassenger(root);
            //Perform rotations if unbalanced
            if(balance>1 && getBalancePassenger(root->left)>=0) {
                root=rightRotatePassenger(root);         //LL case
            }
            else if(balance<-1 && getBalancePassenger(root->right)<=0) {
                root=leftRotatePassenger(root);          //RR case
            }
            else if(balance>1 && getBalancePassenger(root->left)<0) {
                root->left=leftRotatePassenger(root->left);      //LR case
                root=rightRotatePassenger(root);
            }
            else if(balance<-1 && getBalancePassenger(root->right)>0) {
                root->right=rightRotatePassenger(root->right);    //RL case
                root=leftRotatePassenger(root);
            }
        }
    }
    return root;
}

//Allocate seats(Reservation)
//First check  if all seat-type preferences are available in the same coach
//If they are not available in the same coach, seats are booked from multiple coaches
//If all seat-types are not available, maximum number of seat-type preferences are booked
//Also if seats are not available, waiting list number may be given to reservation request
Passenger* bookSeats(Coach* ch,Passenger* ph,Waitlist** w,int n,int tid,char names[][MAX],char dobs[][15],char genders[],int ages[],char type[],char pref[][3][3],int fromWaitList) {
    int allocated=0,booked=0;
    int status[n];
    for(int i=0;i<n;i++)    status[i]=0;
    Coach* stack[MAX_STACK];
    int top=-1;
    Coach* c=ch;
    while(c!=NULL || top!=-1) {
        while(c!=NULL) {
            top=top+1;
            stack[top]=c;
            c=c->left;
        }
        c=stack[top];
        top=top-1;
        if(strcmp(c->type,type)==0 && strcmp(c->type,"PANTRY")!=0 && strcmp(c->type,"Engine")!=0 && !allocated) {
            int canBookSameCoach=1;
            int i=0;
            while(i<n) {
                int found=0,p=0;
                while(p<3 && !found) {
                    Seat* s=c->seats;
                    Seat* st[MAX_STACK];
                    int tp=-1;
                    while(s!=NULL || tp!=-1) {
                        while(s!=NULL) {
                            tp=tp+1;
                            st[tp]=s;
                            s=s->left;
                        }
                        s=st[tp];
                        tp=tp-1;
                        if(s->booked==0 && strcmp(s->berth,pref[i][p])==0)      found=1;
                        s=s->right;
                    }
                    p++;
                }
                if(!found) {
                    canBookSameCoach=0;
                }
                i++;
            }
            if(canBookSameCoach) {
                int k=0;
                while(k<n) {
                    int done=0;
                    int p=0;
                    while(p<3) {
                        Seat* s=c->seats;
                        Seat* st[MAX_STACK];
                        int tp=-1;
                        while(s!=NULL || tp!=-1) {
                            while(s!=NULL) {
                                tp=tp+1;
                                st[tp]=s;
                                s=s->left;
                            }
                            s=st[tp];
                            tp=tp-1;
                            if(done==0 && s->booked==0 && strcmp(s->berth,pref[k][p])==0) {
                                s->booked=1;
                                ph=insertPassenger(ph,tid,names[k],dobs[k],genders[k],ages[k],c->coach_no,s->seat_no,s->berth);
                                printf("Same coach booking : %s->Coach %03d Seat %d(%s)\n",names[k],c->coach_no,s->seat_no,s->berth);
                                booked++;
                                status[k]=1;
                                done=1;
                            } 
                            s=s->right;
                        }
                        p++;
                    }
                    k++;
                }
                allocated=1;
            }
        }
        c=c->right;
    }
    if(!allocated) {
        for(int i=0;i<n;i++) {
            Coach* temp=ch;
            int done=0;
            top=-1;
            while(temp!=NULL || top!=-1) {
                while(temp!=NULL) {
                    top++;
                    stack[top]=temp;
                    temp=temp->left;
                }
                temp=stack[top];
                top--;
                if(done==0 && strcmp(temp->type,type)==0 && strcmp(temp->type,"PANTRY")!=0 && strcmp(temp->type,"Engine")!=0) {
                    int p=0;
                    while(p<3) {
                        Seat* s=temp->seats;
                        Seat* st[MAX_STACK];
                        int tp=-1;
                        while(s!=NULL || tp!=-1) {
                            while(s!=NULL) {
                                tp++;
                                st[tp]=s;
                                s=s->left;
                            }
                            s=st[tp];
                            tp--;
                            if(done==0 && s->booked==0 && strcmp(s->berth,pref[i][p])==0) {
                                s->booked=1;
                                ph=insertPassenger(ph,tid,names[i],dobs[i],genders[i],ages[i],temp->coach_no,s->seat_no,s->berth);
                                printf("Booked multi coaches : %s->Coach : %03d seat : %d(%s)\n",names[i],temp->coach_no,s->seat_no,s->berth);
                                booked++;
                                status[i]=1;
                                done=1;
                            } 
                            s=s->right;
                        }
                        p++;
                    }
                }
                temp=temp->right;
            }
        }
        if(booked==n)   allocated=1;
    }
    if(!allocated) {
        for(int i=0;i<n;i++) {
            Coach* temp=ch;
            int done=0;
            top=-1;
            while(temp!=NULL || top!=-1) {
                while(temp!=NULL) {
                    top++;
                    stack[top]=temp;
                    temp=temp->left;
                }
                temp=stack[top];
                top--;
                if(done==0 && strcmp(temp->type,type)==0 && strcmp(temp->type,"PANTRY")!=0 && strcmp(temp->type,"Engine")!=0) {
                    Seat* s=temp->seats;
                    Seat* st[MAX_STACK];
                    int tp=-1;
                    while(s!=NULL || tp!=-1) {
                        while(s!=NULL) {
                            tp++;
                            st[tp]=s;
                            s=s->left;
                        }
                        s=st[tp];
                        tp--;
                        if(done==0 && s->booked==0) {
                            s->booked=1;
                            ph=insertPassenger(ph,tid,names[i],dobs[i],genders[i],ages[i],temp->coach_no,s->seat_no,s->berth);
                            printf("Fall back booking : %s->Coach : %03d seat : %d(%s)\n",names[i],temp->coach_no,s->seat_no,s->berth);
                            booked++;
                            status[i]=1;
                            done=1;
                        } 
                        s=s->right;
                    }
                }
                temp=temp->right;
            }
        }
    } 
    if(booked==n) {
        printf("\nAll %d tickets booked successfully with ticket ID %d\n",n,tid);
    }
    else if(booked>0 && booked<n) {
        printf("\nPartial booking done : %d/%d for ticket ID %d\n",booked,n,tid);
        if(!fromWaitList) {
            int rem=n-booked;
            Waitlist* newNode=(Waitlist*)malloc(sizeof(Waitlist));
            newNode->ticketID=tid;
            newNode->n=rem;
            strcpy(newNode->type,type);
            newNode->names=malloc(rem*sizeof(*newNode->names));
            newNode->dobs=malloc(rem*sizeof(*newNode->dobs));
            newNode->genders=malloc(rem*sizeof(char));
            newNode->ages=malloc(rem*sizeof(int));
            newNode->pref=malloc(rem*sizeof(*newNode->pref));
            int idx=0;
            for(int i=0;i<n;i++) {
                if(status[i]==0) {
                    strcpy(newNode->names[idx],names[i]);
                    strcpy(newNode->dobs[idx],dobs[i]);
                    newNode->genders[idx]=genders[i];
                    newNode->ages[idx]=ages[i];
                    for(int j=0;j<3;j++) {
                        strcpy(newNode->pref[idx][j],pref[i][j]);
                    }
                    idx++;
                }
            }
            newNode->left=NULL;
            newNode->right=NULL;
            newNode->height=1;
            *w=insertWaitList(*w,newNode);
            printf("\nRemaining %d passengers added to waiting list\n",rem);
        }
    }
    else {
        if(!fromWaitList) {
            Waitlist* newNode=(Waitlist*)malloc(sizeof(Waitlist));
            newNode->ticketID=tid;
            newNode->n=n;
            strcpy(newNode->type,type);
            newNode->names=malloc(n*sizeof(*newNode->names));
            newNode->dobs=malloc(n*sizeof(*newNode->dobs));
            newNode->genders=malloc(n*sizeof(char));
            newNode->ages=malloc(n*sizeof(int));
            newNode->pref=malloc(n*sizeof(*newNode->pref));
            int idx=0;
            for(int i=0;i<n;i++) {
                if(status[i]==0) {
                    strcpy(newNode->names[idx],names[i]);
                    strcpy(newNode->dobs[idx],dobs[i]);
                    newNode->genders[idx]=genders[i];
                    newNode->ages[idx]=ages[i];
                    for(int j=0;j<3;j++) {
                        strcpy(newNode->pref[idx][j],pref[i][j]);
                    }
                    idx++;
                }
            }
            newNode->left=NULL;
            newNode->right=NULL;
            newNode->height=1;
            *w=insertWaitList(*w,newNode);
            printf("\nNo seats avaialabe : Waiting list for ticket ID %d\n",tid);
        }
    }
    return ph;
}

//Count number of passengers under a ticket ID
int cntSeatsForTicketID(Passenger* root,int tid) {
    int cnt=0;
    if(root!=NULL) {
        cnt=cnt+cntSeatsForTicketID(root->left,tid);
        if(root->ticketID==tid)     cnt++;
        cnt=cnt+cntSeatsForTicketID(root->right,tid);
    }
    return cnt;
}

//Process waiting list after seats become available
Waitlist* processWaitList(Waitlist* root,Coach* train,Passenger** plist,int* stop) {
    Waitlist* result=root;
    if(result!=NULL && *stop==0) {
        result->left=processWaitList(result->left,train,plist,stop);
        if(*stop==0 && result!=NULL) {
            printf("\nTrying waiting ticket ID %d\n",result->ticketID);
            int before=cntSeatsForTicketID(*plist,result->ticketID);
            *plist=bookSeats(train,*plist,NULL,result->n,result->ticketID,result->names,result->dobs,result->genders,result->ages,result->type,result->pref,1);
            int after=cntSeatsForTicketID(*plist,result->ticketID);
            if(after==before) {
                printf("\nStill waiting...\n");
                *stop=1;
            }    
            else {
                int bookedNow=after-before;
                int rem=result->n-bookedNow;
                if(rem==0) {
                    int tid=result->ticketID;
                    printf("\nWaitlist %d cleared completely\n",tid);
                    result=deleteWaitList(result,tid);
                }
                else {
                    printf("\nPartial Waiting list cleared : %d booked, %d still waiting\n",bookedNow,rem);
                    char (*tempNames)[MAX]=malloc(rem*sizeof(*tempNames));
                    char (*tempDobs)[15]=malloc(rem*sizeof(*tempDobs));
                    char* tempGenders=malloc(rem*sizeof(char));
                    int* tempAges=malloc(rem*sizeof(int));
                    char (*tempPref)[3][3]=malloc(rem*sizeof(*tempPref));
                    int idx=0;
                    for(int i=bookedNow;i<result->n;i++) {
                        strcpy(tempNames[idx],result->names[i]);
                        strcpy(tempDobs[idx],result->dobs[i]);
                        tempGenders[idx]=result->genders[i];
                        tempAges[idx]=result->ages[i];
                        for(int j=0;j<3;j++) {
                            strcpy(tempPref[idx][j],result->pref[i][j]);
                        }
                        idx++;      
                    }
                    free(result->names);
                    free(result->dobs);
                    free(result->genders);
                    free(result->ages);
                    free(result->pref);
                    result->n=rem;
                    result->names=tempNames;
                    result->dobs=tempDobs;
                    result->genders=tempGenders;
                    result->ages=tempAges;
                    result->pref=tempPref;
                }
                *stop=1;
            }
        }
        if(*stop==0 && result!=NULL) {
            result->right=processWaitList(result->right,train,plist,stop);
        }
    }
    return result;
}

//Helper function to cancel seats
Passenger* cancelSeatsUtil(Coach* ch,Passenger* root,int pnr,int coach_no[],int seat_no[],int m,int* cancelled) {
    Passenger* result=root;
    if(root!=NULL) {
        root->left=cancelSeatsUtil(ch,root->left,pnr,coach_no,seat_no,m,cancelled);
        root->right=cancelSeatsUtil(ch,root->right,pnr,coach_no,seat_no,m,cancelled);
        int found=0;
        if(root->ticketID==pnr) {
            int i=0;
            while(i<m && !found) {
                if(root->coach_no==coach_no[i] && root->seat_no==seat_no[i]) {
                    found=1;
                }
                i++;
            }
        }
        if(found) {
            Coach* c=searchCoach(ch,root->coach_no);
            if(c!=NULL) {
                Seat* s=searchSeat(c->seats,root->seat_no);
                if(s!=NULL) {
                    s->booked=0;
                }
            }
            printf("Cancelled : Coach %d Seat %d\n",root->coach_no,root->seat_no);
            Passenger* temp=root;
            result=deletePassenger(root,temp->name,temp->coach_no,temp->seat_no);
            (*cancelled)++;
        }
        else {
            result=root;
        }
    }
    return result;
}

//Cancel seats(Partail cancellation is also allowed)
Passenger* cancelSeats(Coach* ch,Passenger* ph,Waitlist** w,int pnr,int coach_no[],int seat_no[],int m) {
    int cancelled=0;
    ph=cancelSeatsUtil(ch,ph,pnr,coach_no,seat_no,m,&cancelled);
    if(cancelled>0) {
        printf("\n%d passenger(s) tickets cancelled succesfully\n",cancelled);
        if(*w!=NULL) {
            printf("\nProcessing waitlist...\n");
            int stop=0;
            *w=processWaitList(*w,ch,&ph,&stop);
        }
    }
    return ph;
}

//Display all passengers list
void displayPassengers(Passenger* root) {
    if(root!=NULL) {
        //Traverse left subtree
        displayPassengers(root->left);
        //Print
        printf("TICKET ID : %d , NAME : %s , DATE OF BIRTH : %s , AGE : %d , GENDER : %c , COACH : %03d , SEAT : %d ,BERTH : %s\n",root->ticketID,root->name,root->dob,root->age,root->gender,root->coach_no,root->seat_no,root->berth);
        //Traverse right subtree
        displayPassengers(root->right);
    }
} 

//Display all passengers who were booked lower-berth seats(L/SL) along with their ages
void displayLowerBerth(Passenger* root) {
    if(root!=NULL) {
        //Traverse left subtree
        displayLowerBerth(root->left);
        //Check berth condition and print
        if(strcmp(root->berth,"L")==0 || strcmp(root->berth,"SL")==0) {
            printf("Name : %s , Age : %d\n",root->name,root->age);
        }
        //Traverse right subtree
        displayLowerBerth(root->right);
    }
}

//Display all passengers who are senior citizens(age>60yrs) were not booked lower-berth seats(L/SL)
void displaySeniorLower(Passenger* root) {
    if(root!=NULL) {
        //Traverse left subtree
        displaySeniorLower(root->left);
        //Check age, berth conditions and print
        if(root->age>60 && strcmp(root->berth,"L")!=0 && strcmp(root->berth,"SL")!=0) {
            printf("Name : %s , Age : %d\n",root->name,root->age);
        }
        //Traverse right subtree
        displaySeniorLower(root->right);
    }
}

//Count available seats in a seat AVL tree
int countAvailableSeats(Seat* root) {
    int count=0;
    if(root!=NULL) {
        count=count+countAvailableSeats(root->left);
        if(root->booked==0)     count++;
        count=count+countAvailableSeats(root->right);
    }
    return count;
}

//Display number of available seats of each type of coach.
void displayAvailableSeats(Coach* root) {
    if(root!=NULL) {
        //Traverse left
        displayAvailableSeats(root->left);
        //Skip Engine and Pantry
        if(strcmp(root->type,"Engine")!=0 && strcmp(root->type,"PANTRY")!=0) {
            int freeSeats=countAvailableSeats(root->seats);
            printf("Coach %03d (%s) : Available Seats %d\n",root->coach_no,root->type,freeSeats);
        }
        //Traverse right
        displayAvailableSeats(root->right);
    }
}

//Copy passenger node
Passenger* copyPassengerNode(Passenger* p) {
    Passenger* newNode=(Passenger*)malloc(sizeof(Passenger));
    newNode->ticketID=p->ticketID;
    strcpy(newNode->name,p->name);
    strcpy(newNode->dob,p->dob);
    newNode->gender=p->gender;
    newNode->age=p->age;
    newNode->coach_no=p->coach_no;
    newNode->seat_no=p->seat_no;
    strcpy(newNode->berth,p->berth);
    newNode->left=NULL;
    newNode->right=NULL;
    newNode->height=1;
    return newNode;
}

//Compare 2 passengers based on coach_no and seat_no
int compareCoachSeat(Passenger* a,int coach_no,int seat_no) {
    int result;
    if(coach_no<a->coach_no)        result=-1;
    else if(coach_no>a->coach_no)       result=1;
    else {
        if(seat_no<a->seat_no)      result=-1;
        else if(seat_no>a->seat_no)         result=1;
        else    result=0;
    }
    return result;
}

//Insert passenger by coach-seat key
Passenger* insertByCoachSeat(Passenger* root,Passenger* node) {
    if(root==NULL) {
        root=node;
    }
    else {
        //Normal BST insertion
        int cmp=compareCoachSeat(root,node->coach_no,node->seat_no);
        if(cmp>0)       root->left=insertByCoachSeat(root->left,node);
        else    root->right=insertByCoachSeat(root->right,node);
        //Update height
        root->height=1+max(heightPassenger(root->left),heightPassenger(root->right));
        //Check balance
        int balance=getBalancePassenger(root);
        //Perform rotations if unbalanced
        if(balance>1 && compareCoachSeat(root->left,node->coach_no,node->seat_no)>0) {
            root=rightRotatePassenger(root);         //LL case
        }
        else if(balance<-1 && compareCoachSeat(root->right,node->coach_no,node->seat_no)<0) {
            root=leftRotatePassenger(root);          //RR case
        }
        else if(balance>1 && compareCoachSeat(root->left,node->coach_no,node->seat_no)<0) {
            root->left=leftRotatePassenger(root->left);      //LR case
            root=rightRotatePassenger(root);
        }
        else if(balance<-1 && compareCoachSeat(root->right,node->coach_no,node->seat_no)>0) {
            root->right=rightRotatePassenger(root->right);    //RL case
            root=leftRotatePassenger(root);
        }
    }
    return root;
}

//Build sorted tree by coach_no and seat_no
Passenger* buildCoachSeatTree(Passenger* root,Passenger* newRoot) {
    if(root!=NULL) {
        newRoot=buildCoachSeatTree(root->left,newRoot);
        Passenger* copy=copyPassengerNode(root);
        newRoot=insertByCoachSeat(newRoot,copy);
        newRoot=buildCoachSeatTree(root->right,newRoot);
    }
    return newRoot;
}

//Compare 2 passenger names in lexicographic order
int compareNamesForCoach(Passenger* a,Passenger* b) {
    int res=strcmp(a->name,b->name);
    if(res==0) {
        if(a->seat_no<b->seat_no)       res=-1;
        else if(a->seat_no>b->seat_no)      res=1;
    }
    return res;
}

//Insert passenger by name key for particular coach
Passenger* insertNameForCoach(Passenger* root,Passenger* node) {
    if(root==NULL) {
        root=node;
    }
    else {
        //Normal BST insertion
        if(compareNamesForCoach(node,root)<0) {
            root->left=insertNameForCoach(root->left,node);
        }
        else {
            root->right=insertNameForCoach(root->right,node);
        }
        //Update height
        root->height=1+max(heightPassenger(root->left),heightPassenger(root->right));
        //Check balance
        int balance=getBalancePassenger(root);
        //Perform rotations if unbalanced
        if(balance>1 && compareNamesForCoach(node,root->left)<0) {
            root=rightRotatePassenger(root);         //LL case
        }
        else if(balance<-1 && compareNamesForCoach(node,root->right)>0) {
            root=leftRotatePassenger(root);          //RR case
        }
        else if(balance>1 && compareNamesForCoach(node,root->left)>0) {
            root->left=leftRotatePassenger(root->left);      //LR case
            root=rightRotatePassenger(root);
        }
        else if(balance<-1 && compareNamesForCoach(node,root->right)>0) {
            root->right=rightRotatePassenger(root->right);    //RL case
            root=leftRotatePassenger(root);
        }
    }
    return root;
}

//Build sorted tree by name of particluar coach
Passenger* bulidNameTreeForCoach(Passenger* root,Passenger* newRoot,int coach_no) {
    if(root!=NULL) {
        newRoot=bulidNameTreeForCoach(root->left,newRoot,coach_no);
        if(root->coach_no==coach_no) {
            Passenger* temp=copyPassengerNode(root);
            newRoot=insertNameForCoach(newRoot,temp);
        }
        newRoot=bulidNameTreeForCoach(root->right,newRoot,coach_no);
    }
    return newRoot;
}

//Check name is in Range or not(b/w n1 n2)
int inRange(char name[],char n1[],char n2[]) {
    return (strcmp(name,n1)>=0 && strcmp(name,n2)<=0);
}

//Display passengers whose names are in-between the names N1 and N2(both inclusive) as per the lexicographic order
void displayRangeSearch(Passenger* root,char N1[],char N2[]) {
    if(root!=NULL) {
        //Traverse left subtree
        displayRangeSearch(root->left,N1,N2);
        //Check if it is in range
        if(inRange(root->name,N1,N2)) {
            printf("TICKET ID : %d , NAME : %s , DATE OF BIRTH : %s , AGE : %d , GENDER : %c , COACH : %03d , SEAT : %d ,BERTH : %s\n",root->ticketID,root->name,root->dob,root->age,root->gender,root->coach_no,root->seat_no,root->berth);
        }
        //Traverse right subtree
        displayRangeSearch(root->right,N1,N2);
    }
}

//Free seats AVL tree
void freeSeatsTree(Seat* root) {
    if(root!=NULL) {
        freeSeatsTree(root->left);
        freeSeatsTree(root->right);
        free(root);
    }
}

//Free coaches AVL tree
void freeCoachesTree(Coach* root) {
    if(root!=NULL) {
        freeCoachesTree(root->left);
        freeCoachesTree(root->right);
        freeSeatsTree(root->seats);
        free(root);
    }
}

//Free passengers AVL tree
void freePassengersTree(Passenger* root) {
    if(root!=NULL) {
        freePassengersTree(root->left);
        freePassengersTree(root->right);
        free(root);
    }
}

//Free waitlist AVL tree
void freeWaitListTree(Waitlist* root) {
    if(root!=NULL) {
        freeWaitListTree(root->left);
        freeWaitListTree(root->right);
        free(root->names);
        free(root->dobs);
        free(root->genders);
        free(root->ages);
        free(root->pref);
        free(root);
    }
}

//Check given coach type is valid or not
int isValidCoachType(char type[]) {
    int valid=0;
    if(strcmp(type,"1AC")==0)       valid=1;
    if(strcmp(type,"2AC")==0)       valid=1;
    if(strcmp(type,"3AC")==0)       valid=1;
    if(strcmp(type,"Sleeper")==0)       valid=1;
    return valid;
}

//Check given number of tickets are valid or not
int isValidTicketCount(int n) {
    int valid=0;
    if(n>0 && n<=LIMIT)     valid=1;
    return valid;
}

//Check given berth type is valid or not
int isValidBerth(char b[]) {
    int valid=0;
    if(strcmp(b,"L")==0 || strcmp(b,"M")==0 || strcmp(b,"U")==0)    valid=1;
    if(strcmp(b,"SL")==0 || strcmp(b,"SU")==0)    valid=1;
    return valid;
}

//Check given gender is valid or not
int isValidGender(char g) {
    int valid=0;
    if(g=='F' || g=='M' || g=='O')      valid=1;
    return valid;
}

//Check if year is leap year
int isLeap(int year) {
    int leap=0;
    if(year%400==0)     leap=1;
    else if(year%4==0 && year%100!=0)       leap=1;
    return leap;
}
//Check given date of Birth is valid or not
int isValidDOB(char dob[]) {
    int valid=0;
    int d=0,m=0,y=0;
    int daysInMonth[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(sscanf(dob,"%d/%d/%d",&d,&m,&y)==3) {
        if(y>0 && y<=CURRYEAR) {
            if(m>=1 && m<=12) {
                if(isLeap(y))       daysInMonth[1]=29;
                if(d>=1 && d<=daysInMonth[m-1])       valid=1;
            }
        }
    }
    return valid;
}

//Calculate age using dob
int calculateAge(int d,int m,int y) {
    int cd=CURRDATE,cm=CURRMONTH,cy=CURRYEAR;
    int age=cy-y;
    if(m>cm || (m==cm && d>cd))    age--;
    return age;
}
//Check given age is valid or not
int isValidAge(char dob[],int age) {
    int valid=0;
    int d=0,m=0,y=0;
    if(sscanf(dob,"%d/%d/%d",&d,&m,&y)==3) {
        int realAge=calculateAge(d,m,y);
        if(age>0 && age==realAge)   valid=1;
    }
    return valid;
}

//Check given ticketID is valid or not
int isValidTicketID(Passenger* root,int id) {
    int valid=0;
    if(root!=NULL) {
        if(root->ticketID==id)      valid=1;
        if(!valid)      valid=isValidTicketID(root->left,id);
        if(!valid)      valid=isValidTicketID(root->right,id);
    }
    return valid;
}

//Check given coach and seat numbers are valid for cancellation or not
int isValidCoachSeat(Passenger* root,int tid,int coach_no,int seat_no) {
    int valid=0;
    if(root!=NULL) {
        if(root->ticketID==tid && root->coach_no==coach_no && root->seat_no==seat_no)       valid=1;
        if(!valid)      valid=isValidCoachSeat(root->left,tid,coach_no,seat_no);
        if(!valid)      valid=isValidCoachSeat(root->right,tid,coach_no,seat_no);
    }
    return valid;
}

//Check given coach number is valid or not
int isValidCoachNummber(int coach_no) {
    int valid=0;
    if(coach_no>=1 && coach_no<1+NUM_1AC)     valid=1;
    else if(coach_no>=101 && coach_no<100+NUM_2AC)       valid=1;
    else if(coach_no>=201 && coach_no<200+NUM_3AC)        valid=1;
    else if(coach_no>=301 && coach_no<300+NUM_SLEEPER)    valid=1;
    return valid;
}

//Check given seat number is valid or not
int isValidSeatNumber(int coach_no,int seat_no) {
    int valid=0;
    int maxSeats=0;
    if(coach_no>=1 && coach_no<1+NUM_1AC)     maxSeats=16;
    else if(coach_no>=101 && coach_no<100+NUM_2AC)       maxSeats=48;
    else if(coach_no>=201 && coach_no<200+NUM_3AC)        maxSeats=64;
    else if(coach_no>=301 && coach_no<300+NUM_SLEEPER)    maxSeats=72;
    if(seat_no>=1 && seat_no<=maxSeats)     valid=1;
    return valid;
}

//Save Passengers list in .txt file
void savePassengers(Passenger* root,FILE* fp) {
    if(root!=NULL) {
        savePassengers(root->left,fp);
        fprintf(fp,"%d|%s|%s|%c|%d|%d|%d|%s\n",root->ticketID,root->name,root->dob,root->gender,root->age,root->coach_no,root->seat_no,root->berth);
        savePassengers(root->right,fp);
    }
}

//Load Passengers list from .txt file
//Also get max ticketID from .txt file 
Passenger* loadPassengers(Passenger* root,FILE* fp,int* maxTid) {
    Passenger temp;
    while(fscanf(fp,"%d|%[^|]|%[^|]|%c|%d|%d|%d|%s\n",&temp.ticketID,temp.name,temp.dob,&temp.gender,&temp.age,&temp.coach_no,&temp.seat_no,temp.berth)!=EOF) {
        if(temp.ticketID>*maxTid)       *maxTid=temp.ticketID;
        root=insertPassenger(root,temp.ticketID,temp.name,temp.dob,temp.gender,temp.age,temp.coach_no,temp.seat_no,temp.berth);
    }
    return root;
}

//Save seats information in .txt file
void saveSeats(Coach* root,FILE* fp) {
    if(root!=NULL) {
        saveSeats(root->left,fp);
        if(strcmp(root->type,"Engine")!=0 && strcmp(root->type,"PANTRY")!=0) {
            Seat* s=root->seats;
            Seat* stack[MAX_STACK];
            int top=-1;
            while(s!=NULL || top!=-1) {
                while(s!=NULL) {
                    top++;
                    stack[top]=s;
                    s=s->left;
                }
                s=stack[top];
                top--;
                fprintf(fp,"%d|%d|%d\n",root->coach_no,s->seat_no,s->booked);
                s=s->right;
            }
        }
        saveSeats(root->right,fp);
    }
}

//Load seats information from .txt file
void loadSeats(Coach* root,FILE* fp) {
    int coach_no,seat_no,booked;
    while(fscanf(fp,"%d|%d|%d",&coach_no,&seat_no,&booked)!=EOF) {
        Coach* c=searchCoach(root,coach_no);
        if(c!=NULL) {
            Seat* s=searchSeat(c->seats,seat_no);
            if(s!=NULL)     s->booked=booked;
        }
    }
}

//Save Waiting list in .txt file
void saveWaitList(Waitlist* root,FILE* fp) {
    if(root!=NULL) {
        saveWaitList(root->left,fp);
        fprintf(fp,"%d|%d|%s\n",root->ticketID,root->n,root->type);
        for(int i=0;i<root->n;i++) {
            fprintf(fp,"%s|%s|%c|%d|%2s|%2s|%2s",root->names[i],root->dobs[i],root->genders[i],root->ages[i],root->pref[i][0],root->pref[i][1],root->pref[i][2]);
            fprintf(fp,"\n");
        }
        saveWaitList(root->right,fp);
    }
}

//Load Waiting list from .txt file
Waitlist* loadWaitList(Waitlist* root,FILE* fp,int* maxTid) {
    int tid,n;
    char nodeType[10];
    while(fscanf(fp,"%d|%d|%9s",&tid,&n,nodeType)==3) {
        Waitlist* node=(Waitlist*)malloc(sizeof(Waitlist));
        node->ticketID=tid;
        if(node->ticketID>*maxTid)       *maxTid=node->ticketID;
        node->n=n;
        strcpy(node->type,nodeType);
        node->names=malloc(n*sizeof(*node->names));
        node->dobs=malloc(n*sizeof(*node->dobs));
        node->genders=malloc(n*sizeof(char));
        node->ages=malloc(n*sizeof(int));
        node->pref=malloc(n*sizeof(*node->pref));
        for(int i=0;i<n;i++) {
            fscanf(fp,"%49[^|]|%14[^|]|%c|%d|%2[^|]|%2[^|]|%2s\n",node->names[i],node->dobs[i],&node->genders[i],&node->ages[i],node->pref[i][0],node->pref[i][1],node->pref[i][2]);
        }
        node->left=NULL;
        node->right=NULL;
        node->height=1;
        root=insertWaitList(root,node);
    }
    return root;
}