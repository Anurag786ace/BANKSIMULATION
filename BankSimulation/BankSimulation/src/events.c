#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "bank.h"

extern struct Teller *tellers;
extern int numTellers;
extern int useSingleQueue;
extern struct Queue sharedQueue;
extern struct EventNode *eventFront;
extern struct EventNode *eventRear;
extern double totalWaitTime;
extern double maxWaitTime;
extern int customersServed;
extern double *customerWaitTimes;

double randomServiceTime(double avgServiceTime) {
    return ((double)rand() / RAND_MAX) * (2.0 * avgServiceTime);
}

double randomArrivalTime(double simTime) {
    return ((double)rand() / RAND_MAX) * simTime;
}

void addEvent(struct Event e) {
    struct EventNode *newNode = (struct EventNode*)malloc(sizeof(struct EventNode));
    newNode->event = e;
    newNode->next = NULL;

    if (eventFront == NULL) {
        eventFront = eventRear = newNode;
        return;
    }

    if (e.time < eventFront->event.time) {
        newNode->next = eventFront;
        eventFront = newNode;
        return;
    }

    struct EventNode *current = eventFront;
    while (current->next != NULL && current->next->event.time <= e.time) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
    if (newNode->next == NULL) eventRear = newNode;
}

struct Event popEvent() {
    struct Event emptyEvent = {0, 0, 0, -1, 0.0, NULL};
    if (eventFront == NULL) return emptyEvent;

    struct EventNode *temp = eventFront;
    struct Event e = temp->event;
    eventFront = eventFront->next;
    if (eventFront == NULL) eventRear = NULL;
    free(temp);
    return e;
}

int findShortestQueue() {
    int shortestIndex = 0;
    int shortestLength = 999999;
    for (int i = 0; i < numTellers; i++) {
        int len = queueLength(&tellers[i].line);
        if (len < shortestLength) {
            shortestLength = len;
            shortestIndex = i;
        }
    }
    return shortestIndex;
}

void departureAction(struct Event e, double now, double avgServiceTime, double simTime) {
    int tellerIndex = e.tellerId;
    double waitTime = now - e.arrivalTime;

    totalWaitTime += waitTime;
    customerWaitTimes[e.customerId] = waitTime;
    if (waitTime > maxWaitTime) maxWaitTime = waitTime;
    customersServed++;

    tellers[tellerIndex].busy = 0;
    double serviceDuration = now - e.arrivalTime;
    tellers[tellerIndex].totalServiceTime += serviceDuration;
    if (now > tellers[tellerIndex].lastEventTime) {
        tellers[tellerIndex].totalIdleTime += now - tellers[tellerIndex].lastEventTime - serviceDuration;
    }
    tellers[tellerIndex].lastEventTime = now;

    if (useSingleQueue && queueLength(&sharedQueue) > 0) {
        struct Customer serve = dequeueCustomer(&sharedQueue);
        tellers[tellerIndex].busy = 1;

        struct Event newEvent;
        newEvent.type = DEPARTURE;
        newEvent.time = now + randomServiceTime(avgServiceTime);
        newEvent.customerId = serve.id;
        newEvent.tellerId = tellerIndex;
        newEvent.arrivalTime = serve.arrivalTime;
        newEvent.action = &departureAction;

        addEvent(newEvent);
    } else if (!useSingleQueue && queueLength(&tellers[tellerIndex].line) > 0) {
        struct Customer serve = dequeueCustomer(&tellers[tellerIndex].line);
        tellers[tellerIndex].busy = 1;

        struct Event newEvent;
        newEvent.type = DEPARTURE;
        newEvent.time = now + randomServiceTime(avgServiceTime);
        newEvent.customerId = serve.id;
        newEvent.tellerId = tellerIndex;
        newEvent.arrivalTime = serve.arrivalTime;
        newEvent.action = &departureAction;

        addEvent(newEvent);
    }

}

void arrivalAction(struct Event e, double now, double avgServiceTime, double simTime) {
    struct Customer c;
    c.id = e.customerId;
    c.arrivalTime = e.arrivalTime;
    if (useSingleQueue) {
        enqueueCustomer(&sharedQueue, c);
        for (int i = 0; i < numTellers; i++) {
            if (!tellers[i].busy && queueLength(&sharedQueue) > 0) {
                struct Customer serve = dequeueCustomer(&sharedQueue);
                tellers[i].busy = 1;
                struct Event newEvent;
                newEvent.type = DEPARTURE;
                newEvent.time = now + randomServiceTime(avgServiceTime);
                newEvent.customerId = serve.id;
                newEvent.tellerId = i;
                newEvent.arrivalTime = serve.arrivalTime;
                newEvent.action = &departureAction;
                addEvent(newEvent);
            }
        }
    } else {
        int tellerIndex = findShortestQueue();
        enqueueCustomer(&tellers[tellerIndex].line, c);
        if (!tellers[tellerIndex].busy) {
            struct Customer serve = dequeueCustomer(&tellers[tellerIndex].line);
            tellers[tellerIndex].busy = 1;
            struct Event newEvent;
            newEvent.type = DEPARTURE;
            newEvent.time = now + randomServiceTime(avgServiceTime);
            newEvent.customerId = serve.id;
            newEvent.tellerId = tellerIndex;
            newEvent.arrivalTime = serve.arrivalTime;
            newEvent.action = &departureAction;
            addEvent(newEvent);
        }
    }
}
