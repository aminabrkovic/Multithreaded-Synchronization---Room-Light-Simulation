#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
// Shared variables
int peopleInRoom = 0;
pthread_mutex_t roomLock = PTHREAD_MUTEX_INITIALIZER;
// Light control functions
void switchOn() {
    printf("Light is ON (first person entered).\n");
}
void switchOff() {
    printf("Light is OFF (last person exited).\n");
}
// Called when someone enters the room
void personEnter() {
    pthread_mutex_lock(&roomLock);
    if (peopleInRoom == 0) {
        switchOn();
    }
    peopleInRoom++;
    printf(">> Person ENTERED | peopleInRoom = %d\n", peopleInRoom);
    pthread_mutex_unlock(&roomLock);
}
// Called when someone exits the room
void personExit() {
    pthread_mutex_lock(&roomLock);
    peopleInRoom--;
    printf("<< Person EXITED  | peopleInRoom = %d\n", peopleInRoom);
    if (peopleInRoom == 0) {
        switchOff();
    }
    pthread_mutex_unlock(&roomLock);
}
// Each person runs this
void* personThread(void* arg) {
    personEnter();
    sleep(rand() % 4 + 1);  // Simulate time in room 
    personExit();
    return NULL;
}
int main() {
    srand(time(NULL));  // Seed randomness
    int numPeople = rand() % 8 + 3;  // Random number between 3 and 10
    pthread_t people[numPeople];
    printf("Simulation Start: %d People\n", numPeople);
    for (int i = 0; i < numPeople; i++) {
        pthread_create(&people[i], NULL, personThread, NULL);
        usleep((rand() % 500 + 200) * 1000);  // Random delay before next person
    }
    for (int i = 0; i < numPeople; i++) {
        pthread_join(people[i], NULL);
    }
    pthread_mutex_destroy(&roomLock);
    printf("Simulation End\n");
    return 0;
}

