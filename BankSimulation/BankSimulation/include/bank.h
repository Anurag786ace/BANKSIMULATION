#ifndef BANK_H
#define BANK_H
struct Customer{
    int id;
    double arrivalTime;
};
struct CustomerNode{
    struct Customer customer;
    struct CustomerNode *next;
};
struct Queue{
    struct CustomerNode *front;
    struct CustomerNode *rear;
};
struct Teller{
    int id;
    int busy;
    struct Queue line;
    double totalServiceTime;
    double totalIdleTime;
    double lastEventTime;
};
#define ARRIVAL 1
#define DEPARTURE 2
struct Event {
    int type;
    double time;
    int customerId;
    int tellerId;
    double arrivalTime;
    void (*action)(struct Event, double, double, double);
};
struct EventNode {
    struct Event event;
    struct EventNode *next;
};
void enqueueCustomer(struct Queue *q, struct Customer c);
struct Customer dequeueCustomer(struct Queue *q);
int queueLength(struct Queue *q);

void addEvent(struct Event e);
struct Event popEvent();

void arrivalAction(struct Event e, double now, double avgServiceTime, double simTime);
void departureAction(struct Event e, double now, double avgServiceTime, double simTime);

double randomServiceTime(double avgServiceTime);
double randomArrivalTime(double simTime);

int findShortestQueue();
#endif