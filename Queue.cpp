/*
 * ============================================================
 *  queue.cpp — FIFO Queue Demo & Tests
 *  Task 1.2: Queue Illustration
 *  Unit 19: Data Structures & Algorithms
 * ============================================================
 *
 *  Demonstrates how a FIFO queue manages the sequence of
 *  trucks entering the SwiftLoad loading bay.
 *
 *  Compile: g++ -std=c++17 -o queue queue.cpp
 *  Run:     ./queue
 * ============================================================
 */

#include <iostream>
#include "queue.h"
using namespace std;

// ── Test helpers ──────────────────────────────────────────────
int passed = 0, failed = 0;
void test(const string& name, bool result) {
    cout << "  [" << (result ? "PASS" : "FAIL") << "] " << name << "\n";
    result ? passed++ : failed++;
}

// ── Demo 1: Truck Loading Bay ─────────────────────────────────
void demoLoadingBay() {
    cout << "\n--- Demo: FIFO Truck Loading Bay ---\n\n";

    TruckQueue bay;

    cout << "  Three trucks arrive at SwiftLoad:\n";
    bay.arrive("Truck-A | Electronics | 08:00");
    bay.arrive("Truck-B | Furniture   | 08:15");
    bay.arrive("Truck-C | Food Supply | 08:30");

    cout << "\n";
    bay.printState();

    cout << "\n  Loading bay opens — serving in arrival order:\n";
    bay.loadNext();
    bay.printState();

    bay.loadNext();
    bay.printState();

    bay.loadNext();
    cout << "  Queue empty: " << (bay.isEmpty() ? "true" : "false") << "\n";

    cout << "\n  Attempting to load from empty queue:\n";
    try {
        bay.loadNext();
    } catch (const underflow_error& e) {
        cout << "  Caught: " << e.what() << "\n";
    }
}

// ── Demo 2: Manual step-by-step state trace ───────────────────
void demoStepByStep() {
    cout << "\n--- Demo: Step-by-step Queue State ---\n\n";

    TruckQueue bay;

    cout << "  Step 1 — Truck-A arrives (enqueue):\n";
    bay.arrive("Truck-A");
    bay.printState();

    cout << "\n  Step 2 — Truck-B arrives (enqueue):\n";
    bay.arrive("Truck-B");
    bay.printState();

    cout << "\n  Step 3 — Truck-C arrives (enqueue):\n";
    bay.arrive("Truck-C");
    bay.printState();

    cout << "\n  Step 4 — Loading bay free. Dequeue Truck-A (FIFO):\n";
    bay.loadNext();
    bay.printState();

    cout << "\n  Step 5 — Truck-A done. Dequeue Truck-B:\n";
    bay.loadNext();
    bay.printState();

    cout << "\n  Step 6 — Truck-B done. Dequeue Truck-C:\n";
    bay.loadNext();
    cout << "  Queue empty: " << (bay.isEmpty() ? "true" : "false") << "\n";
}

// ── Test Suite ────────────────────────────────────────────────
void runTests() {
    cout << "\n--- FIFO Queue Test Suite ---\n";

    // T1: New queue is empty
    { TruckQueue q;
      test("New queue isEmpty = true", q.isEmpty()); }

    // T2: New queue size = 0
    { TruckQueue q;
      test("New queue size = 0", q.size() == 0); }

    // T3: FIFO order — first arrived is first loaded
    { TruckQueue q;
      q.arrive("Truck-A"); q.arrive("Truck-B"); q.arrive("Truck-C");
      test("FIFO: first arrived is first loaded", q.loadNext() == "Truck-A"); }

    // T4: Second dequeue returns second truck
    { TruckQueue q;
      q.arrive("Truck-A"); q.arrive("Truck-B");
      q.loadNext();
      test("Second dequeue returns Truck-B", q.loadNext() == "Truck-B"); }

    // T5: Size increases on arrive
    { TruckQueue q;
      q.arrive("Truck-A"); q.arrive("Truck-B");
      test("Size = 2 after two arrivals", q.size() == 2); }

    // T6: Size decreases on loadNext
    { TruckQueue q;
      q.arrive("Truck-A"); q.arrive("Truck-B"); q.loadNext();
      test("Size = 1 after one loadNext", q.size() == 1); }

    // T7: isEmpty after all dequeued
    { TruckQueue q;
      q.arrive("Truck-A"); q.loadNext();
      test("isEmpty = true after all loaded", q.isEmpty()); }

    // T8: Empty queue throws underflow_error
    { TruckQueue q;
      try { q.loadNext(); test("Empty queue loadNext throws", false); }
      catch (const underflow_error&) { test("Empty queue throws underflow_error", true); } }

    // T9: Empty truck ID rejected
    { TruckQueue q;
      try { q.arrive(""); test("Empty truck ID rejected", false); }
      catch (const invalid_argument&) { test("Empty truck ID throws invalid_argument", true); } }

    // T10: Multiple trucks maintain correct order
    { TruckQueue q;
      q.arrive("A"); q.arrive("B"); q.arrive("C"); q.arrive("D");
      bool order = (q.loadNext() == "A") && (q.loadNext() == "B") &&
                   (q.loadNext() == "C") && (q.loadNext() == "D");
      test("4 trucks dequeued in correct FIFO order", order); }

    cout << "\n  Results: " << passed << " passed, " << failed << " failed\n";
}

// ── Main ──────────────────────────────────────────────────────
int queueDemoMain() {
    cout << "============================================================\n";
    cout << "  Task 1.2 — FIFO Queue: Truck Loading Bay\n";
    cout << "  SwiftLoad Logistics System\n";
    cout << "============================================================\n";

    demoLoadingBay();
    demoStepByStep();
    runTests();

    cout << "\n============================================================\n";
    cout << "  FIFO Queue Demo Complete.\n";
    cout << "============================================================\n";
    return 0;
}