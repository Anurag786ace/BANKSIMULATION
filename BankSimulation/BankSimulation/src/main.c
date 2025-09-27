#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "bank.h"

struct Teller *tellers = NULL;
int numTellers = 0, numCustomers = 0;
double simTime = 0, avgServiceTime = 0;
int useSingleQueue = 0;
struct Queue sharedQueue = {NULL, NULL};
struct EventNode *eventFront = NULL, *eventRear = NULL;
double totalWaitTime = 0, maxWaitTime = 0;
int customersServed = 0;
double *customerWaitTimes = NULL;

void resetGlobals() {
    eventFront = eventRear = NULL;
    sharedQueue.front = sharedQueue.rear = NULL;
    totalWaitTime = maxWaitTime = customersServed = 0;
    for (int i = 0; i < numTellers; i++) {
        tellers[i].busy = 0;
        tellers[i].line.front = tellers[i].line.rear = NULL;
        tellers[i].totalServiceTime = tellers[i].totalIdleTime = tellers[i].lastEventTime = 0;
    }
    if (customerWaitTimes) free(customerWaitTimes);
    customerWaitTimes = malloc(sizeof(double) * numCustomers);
}
void runSimulation(int queueType, const char *label) {
    useSingleQueue = queueType;
    resetGlobals();
    for (int i = 0; i < numCustomers; i++) {
        struct Event e;
        e.type = ARRIVAL;
        e.time = randomArrivalTime(simTime);
        e.customerId = i;
        e.tellerId = -1;
        e.arrivalTime = e.time;
        e.action = &arrivalAction;
        addEvent(e);
    }
    printf("\n===== %s =====\n", label);
    while (eventFront != NULL) {
        struct Event e = popEvent();
        e.action(e, e.time, avgServiceTime, simTime);
    }
    double mean = totalWaitTime / numCustomers, var = 0;
    for (int i = 0; i < numCustomers; i++) var += pow(customerWaitTimes[i] - mean, 2);
    double stddev = sqrt(var/numCustomers);
    printf("\n--- Simulation Summary (%s) ---\n", label);
    printf("Total customers served: %d\n", customersServed);
    printf("Number of tellers: %d\n", numTellers);
    printf("Queuing type: %s\n", useSingleQueue ? "Single Queue" : "Separate Queues");
    printf("Average wait time: %.2f minutes\n", mean);
    printf("Standard deviation: %.2f\n", stddev);
    printf("Maximum wait time: %.2f minutes\n", maxWaitTime);
    double totalService = 0, totalIdle = 0;
    for (int i = 0; i < numTellers; i++) {
        totalService += tellers[i].totalServiceTime;
        totalIdle += tellers[i].totalIdleTime;
    }
    printf("Total teller service time: %.2f minutes\n", totalService);
    printf("Total teller idle time: %.2f minutes\n", totalIdle);

}
int main(int argc, char *argv[]) {
    srand(time(NULL));
    numCustomers = atoi(argv[1]);
    numTellers = atoi(argv[2]);
    simTime = atof(argv[3]);
    avgServiceTime = atof(argv[4]);
    tellers = malloc(sizeof(struct Teller) * numTellers);
    customerWaitTimes = malloc(sizeof(double) * numCustomers);
    runSimulation(1, "Single Queue");
    runSimulation(0, "Separate Queues");
    free(tellers); free(customerWaitTimes);
    return 0;
}