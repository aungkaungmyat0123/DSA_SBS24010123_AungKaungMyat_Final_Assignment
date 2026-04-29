/*
 * ============================================================
 *  queue.h — FIFO Queue ADT (Truck Loading Bay)
 *  Task 1.2: Queue Illustration
 *  Unit 19: Data Structures & Algorithms
 * ============================================================
 *
 *  TruckQueue manages trucks entering the SwiftLoad loading
 *  bay using a First In, First Out (FIFO) structure.
 *
 *  Operations:
 *    arrive(truckID)  — enqueue truck at the rear
 *    loadNext()       — dequeue truck from the front
 *    printState()     — display current queue (front → rear)
 *    isEmpty()        — true if no trucks are waiting
 *    size()           — number of trucks currently waiting
 * ============================================================
 */

#ifndef QUEUE_H
#define QUEUE_H

#include <queue>
#include <string>
#include <stdexcept>
#include <iostream>

class TruckQueue {
private:
    std::queue<std::string> bay;

public:
    // arrive(truckID) — Enqueue truck at rear
    // pre:  truckID is non-empty
    // post: truck added to rear; size increases by 1
    void arrive(const std::string& truckID) {
        if (truckID.empty())
            throw std::invalid_argument("ERROR: Truck ID must not be empty.");
        bay.push(truckID);
        std::cout << "  [ARRIVE] " << truckID << " joined the queue.\n";
    }

    // loadNext() — Dequeue truck from front (FIFO)
    // pre:  queue is not empty
    // post: front truck removed and returned; size decreases by 1
    std::string loadNext() {
        if (bay.empty())
            throw std::underflow_error(
                "ERROR: No trucks waiting — loading bay is idle.");
        std::string truck = bay.front();
        bay.pop();
        std::cout << "  [LOAD]   " << truck << " is now being loaded.\n";
        return truck;
    }

    bool isEmpty() const { return bay.empty(); }
    int  size()    const { return (int)bay.size(); }

    // Print current queue state: front → rear
    void printState() const {
        std::queue<std::string> temp = bay;
        std::cout << "  Queue (front → rear): [ ";
        while (!temp.empty()) {
            std::cout << temp.front();
            temp.pop();
            if (!temp.empty()) std::cout << " | ";
        }
        std::cout << " ]  (" << bay.size() << " waiting)\n";
    }
};

#endif // QUEUE_H