#include <iostream>
#include <pthread.h>
#include <unistd.h>
using namespace std;

int capacity = 2;     // Max elevator capacity
int current = 0;      // Current passengers

pthread_mutex_t lock;
pthread_cond_t cond;

void* passenger(void* arg) {
    int id = *((int*)arg);  // Get passenger ID

    pthread_mutex_lock(&lock);

    while (current == capacity) {
        cout << "Passenger " << id << " is waiting (Elevator Full)\n";
        pthread_cond_wait(&cond, &lock); // Wait if elevator is full
    }

    current++;
    cout << "Passenger " << id << " entered elevator. Current: "
         << current << endl;

    pthread_mutex_unlock(&lock);

    sleep(3); // Elevator ride time simulation

    pthread_mutex_lock(&lock);

    current--;
    cout << "Passenger " << id << " exited elevator. Current: "
         << current << endl;

    pthread_cond_signal(&cond); // Signal waiting passengers
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t t[5];
    int ids[5] = {1, 2, 3, 4, 5};

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond, NULL);

    // Create all passengers at once to ensure overlapping
    for (int i = 0; i < 5; i++) {
        pthread_create(&t[i], NULL, passenger, (void*)&ids[i]);
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(t[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}

