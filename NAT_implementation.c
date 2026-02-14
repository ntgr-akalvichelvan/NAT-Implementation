//Network Address Translation
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
Source IP address
Source Port

Destination IP   -> PUBLIC IP for Packet coming from outside network
Destination port

Protocol (TCP/UDP)

After Router (After NAT)

NAT Source IP
NAT Source Port
(NAT Address)

Protocol Number of
TCP = 6
UDP = 17

*/

/*
NAT demonstration.
1. View NAT table
2. Outgoing NAT
3. Incoming NAT
4. Exit
Enter your choice: 2
Enter the Source IP: 192 168 1 10
Enter Source Port: 2019
Enter the Destination IP: 140 24 6 29
Enter Destination Port: 443
Enter the Protocol (TCP: 6 / UDP: 17): 6
Entry Added.
NAT demonstration.
1. View NAT table
2. Outgoing NAT
3. Incoming NAT
4. Exit
Enter your choice: 2
Enter the Source IP: 192 168 2 20
Enter Source Port: 2000
Enter the Destination IP: 140 24 6 29
Enter Destination Port: 443
Enter the Protocol (TCP: 6 / UDP: 17): 17
Entry Added.
NAT demonstration.
1. View NAT table
2. Outgoing NAT
3. Incoming NAT
4. Exit
Enter your choice: 1
                        Inside                  Outside
Src IP : Src Port        Dest IP : Dest Port     NAT IP : NAT Port       Protocol
192.168.2.20 : 2000     140.24.6.29 : 443       200.0.0.19 : 40001      17
                        Inside                  Outside
Src IP : Src Port        Dest IP : Dest Port     NAT IP : NAT Port       Protocol
192.168.1.10 : 2019     140.24.6.29 : 443       200.0.0.19 : 40000      6

PACKET from Outside:
src : 140.24.6.29 : 30000
dest : 200.0.0.19 : 40001 -> 192.168.2.20 : 2000

*/

typedef struct packet{
    int srcIP[4];
    int srcPort;
    int destIP[4];
    int destPort;
    int protocol;
}PACKET;

typedef struct data{
    PACKET pac;
    int NAT_IP[4];
    int NAT_port;
}DATA;

//node in a linked list
typedef struct node{
    DATA row;
    struct node *next;
}NODE;

typedef struct list{
    NODE* head;
    NODE* tail;
    int count;
}LIST;


void printIP(int *IP){
    for(int i=0;i<4;i++){
        printf("%d",IP[i]);
        if(i!= 3){
            printf(".");
        }
    }
    //printf("\n");
}

void getIP(int ip[4]){
    for(int i =0; i<4;i++){
        scanf("%d",&ip[i]);
    }
}

void getPacket(PACKET *p){
    printf("Enter the Source IP: ");
    getIP(p->srcIP);
    printf("Enter Source Port: ");
    scanf("%d",&p->srcPort);
    printf("Enter the Destination IP: ");
    getIP(p->destIP);
    printf("Enter Destination Port: ");
    scanf("%d",&p->destPort);
    printf("Enter the Protocol (TCP: 6 / UDP: 17): ");
    scanf("%d",&p->protocol);
}

void printPacket(PACKET pack){
    printf("========== PACKET ==========\n");
    printf("Source IP: ");
    printIP(pack.srcIP);
    printf("\n");
    printf("Source Port: %d\n",pack.srcPort);
    printf("Destination IP: ");
    printIP(pack.destIP);
    printf("\n");
    printf("Destination Port: %d\n",pack.destPort);
    printf("Protocol: %d\n", pack.protocol);
}


NODE* createNode(DATA d){
    NODE *temp = malloc(sizeof(NODE));
    temp->row = d;
    temp->next = NULL;
    return temp;
}

int compareIP(int ip1[4], int ip2[4]){
    for(int i=0;i<4;i++){
        if(ip1[i] != ip2[i]){
            return 0;
        }
    }
    return 1;
}

int compareEntry(PACKET p1, PACKET p2){
    if(compareIP(p1.srcIP,p2.srcIP) && compareIP(p1.destIP, p2.destIP) && p1.srcPort == p2.srcPort && p1.destPort == p2.destPort){
        return 1;
    }
    return 0;
}

int search(LIST *table, PACKET p){
    NODE* temp = table->head;
    for(int i=0; temp != NULL; i++){
        if(compareEntry(temp->row.pac, p)){
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void insertEntry(LIST* table, PACKET p){
    //static values
    static int natPort = 40000;
    static int natIP[4] = {200,0,0,19};


    if(search(table,p)){
        printf("Entry Already Exist.\n");
        return;
    }

    DATA *dat = malloc(sizeof(DATA));
    dat->pac = p;
    for(int i=0;i<4;i++){
        dat->NAT_IP[i] = natIP[i];
     }

    dat->NAT_port = natPort++;

    NODE* temp = createNode(*dat);

    //Insert at beginning
    if(table->count == 0){
        table->head = temp;
        table->tail = temp;
        table->count++;
    }else{
        temp->next = table->head;
        table->head = temp;
        table->count++;
    }
}

void NATtranslation(LIST table, PACKET p){
    NODE *temp = table.head;

    for(int i=0; temp != NULL; i++){
        if(compareIP(temp->row.NAT_IP, p.destIP) && temp->row.NAT_port == p.destPort){
            for(int j=0;j<4;j++){
                p.destIP[j] = temp->row.pac.srcIP[j];
            }
            p.destPort = temp->row.pac.srcPort;

            printPacket(p);
            return;
        }
        temp = temp->next;
    }
    printf("Entry Does not Exist...\n");
}

void printTable(LIST table){
    NODE* temp = table.head;
    printf("\n============ NAT table ============\n");
    for(int i=0; temp != NULL; i++){
        printf("\t\t\tInside\t\t\tOutside\n");
        printf("Src IP : Src Port\t Dest IP : Dest Port\t NAT IP : NAT Port\t Protocol\n");
        printIP(temp->row.pac.srcIP);
        printf(" : ");
        printf("%d\t", temp->row.pac.srcPort);
        printIP(temp->row.pac.destIP);
        printf(" : ");
        printf("%d\t", temp->row.pac.destPort);
        printIP(temp->row.NAT_IP);
        printf(" : ");
        printf("%d\t", temp->row.NAT_port);
        printf("%d\n\n",temp->row.pac.protocol);

        temp = temp->next;
    }
}



void main(){
    int ch;
    LIST NatTable;

    PACKET p_temp;

    NatTable.head = NULL;
    NatTable.tail = NULL;
    NatTable.count = 0;

    while(1){
        printf("NAT demonstration.\n");
        printf("1. View NAT table\n2. Outgoing NAT\n3. Incoming NAT\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&ch);
        if(ch == 1){
            printTable(NatTable);
        }else if(ch == 2){
            getPacket(&p_temp);
            insertEntry(&NatTable,p_temp);
            printf("Entry Added.\n");
        }else if(ch == 3){
            printf("Enter the Details of Incoming Packet.\n");
            getPacket(&p_temp);
            NATtranslation(NatTable, p_temp);
        }else if(ch == 4){
            printf("Exiting...\n");
            break;
        }else{
            printf("Enter Valid Choice....\n");
        }
    }
}
