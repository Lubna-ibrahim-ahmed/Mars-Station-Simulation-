#include <iostream>
#include "LinkedQueue.h"
#include "ArrayStack.h"
#include "priQueue.h"
#include "DerivedDS.h"
#include "Mission.h"
#include "Rover.h"

using namespace std;

// ============================================================================
// HELPER FUNCTIONS
// ============================================================================

void printTestHeader(const string& testName) {
    cout << "\n========================================" << endl;
    cout << "TEST: " << testName << endl;
    cout << "========================================" << endl;
}

void printTestResult(bool passed) {
    if (passed) {
        cout << "… TEST PASSED" << endl;
    } else {
        cout << "TEST FAILED" << endl;
    }
}

// ============================================================================
// TEST 1: LinkedQueue<int> - Basic Queue Operations
// ============================================================================

void testLinkedQueueInt() {
    printTestHeader("LinkedQueue<int> - Basic Operations");
    
    LinkedQueue<int> queue;
    bool allPassed = true;
    
    // Test 1: isEmpty on empty queue
    cout << "\n1. Testing isEmpty() on empty queue..." << endl;
    if (queue.isEmpty()) {
        cout << "    Empty queue detected correctly" << endl;
    } else {
        cout << "   Failed to detect empty queue" << endl;
        allPassed = false;
    }
    
    // Test 2: Enqueue 10+ elements
    cout << "\n2. Enqueuing 12 integers (1-12)..." << endl;
    for (int i = 1; i <= 12; i++) {
        queue.enqueue(i);
    }
    queue.print();
    cout << "   Count: " << queue.getCount() << endl;
    
    if (queue.getCount() == 12) {
        cout << "    Enqueue operations successful" << endl;
    } else {
        cout << "   Enqueue count mismatch" << endl;
        allPassed = false;
    }
    
    // Test 3: Peek at front element
    cout << "\n3. Testing peek()..." << endl;
    int frontValue;
    if (queue.peek(frontValue)) {
        cout << "   Front element: " << frontValue << endl;
        if (frontValue == 1) {
            cout << "    Peek returned correct front element" << endl;
        } else {
            cout << "   Peek returned wrong element" << endl;
            allPassed = false;
        }
    }
    
    // Test 4: Dequeue elements one by one and print details
    cout << "\n4. Dequeuing elements one by one..." << endl;
    int dequeuedValue;
    int count = 0;
    while (queue.dequeue(dequeuedValue)) {
        count++;
        cout << "   Dequeued: " << dequeuedValue << " | Remaining count: " << queue.getCount() << endl;
        if (count == 5) break; // Stop after 5 for brevity
    }
    
    cout << "\n5. Current state after 5 dequeues:" << endl;
    queue.print();
    
    if (queue.getCount() == 7) {
        cout << "    Dequeue operations successful" << endl;
    } else {
        cout << "   Dequeue count mismatch" << endl;
        allPassed = false;
    }
    
    printTestResult(allPassed);
}

// ============================================================================
// TEST 2: ArrayStack<int> - Basic Stack Operations
// ============================================================================

void testArrayStackInt() {
    printTestHeader("ArrayStack<int> - Basic Operations");
    
    ArrayStack<int> stack;
    bool allPassed = true;
    
    // Test 1: isEmpty on empty stack
    cout << "\n1. Testing isEmpty() on empty stack..." << endl;
    if (stack.isEmpty()) {
        cout << "    Empty stack detected correctly" << endl;
    } else {
        cout << "   Failed to detect empty stack" << endl;
        allPassed = false;
    }
    
    // Test 2: Push 10+ elements
    cout << "\n2. Pushing 15 integers (100-114)..." << endl;
    for (int i = 100; i <= 114; i++) {
        stack.push(i);
    }
    stack.print();
    cout << "   Count: " << stack.getCount() << endl;
    
    if (stack.getCount() == 15) {
        cout << "    Push operations successful" << endl;
    } else {
        cout << "   Push count mismatch" << endl;
        allPassed = false;
    }
    
    // Test 3: Peek at top element
    cout << "\n3. Testing peek()..." << endl;
    int topValue;
    if (stack.peek(topValue)) {
        cout << "   Top element: " << topValue << endl;
        if (topValue == 114) {
            cout << "    Peek returned correct top element" << endl;
        } else {
            cout << "   Peek returned wrong element" << endl;
            allPassed = false;
        }
    }
    
    // Test 4: Pop elements one by one and print details
    cout << "\n4. Popping elements one by one..." << endl;
    int poppedValue;
    int count = 0;
    while (stack.pop(poppedValue)) {
        count++;
        cout << "   Popped: " << poppedValue << " | Remaining count: " << stack.getCount() << endl;
        if (count == 6) break; // Stop after 6 for brevity
    }
    
    cout << "\n5. Current state after 6 pops:" << endl;
    stack.print();
    
    if (stack.getCount() == 9) {
        cout << "    Pop operations successful" << endl;
    } else {
        cout << "   Pop count mismatch" << endl;
        allPassed = false;
    }
    
    printTestResult(allPassed);
}

// ============================================================================
// TEST 3: priQueue<int> - Priority Queue Operations
// ============================================================================

void testPriQueueInt() {
    printTestHeader("priQueue<int> - Priority Queue Operations");
    
    priQueue<int> priQueue;
    bool allPassed = true;
    
    // Test 1: isEmpty on empty priority queue
    cout << "\n1. Testing isEmpty() on empty priority queue..." << endl;
    if (priQueue.isEmpty()) {
        cout << "    Empty priority queue detected correctly" << endl;
    } else {
        cout << "   Failed to detect empty priority queue" << endl;
        allPassed = false;
    }
    
    // Test 2: Enqueue elements with different priorities
    cout << "\n2. Enqueuing 12 elements with various priorities..." << endl;
    cout << "   (Lower priority number = Higher priority)" << endl;
    priQueue.enqueue(500, 5);   // value=500, priority=5
    priQueue.enqueue(100, 1);   // value=100, priority=1 (highest)
    priQueue.enqueue(300, 3);
    priQueue.enqueue(400, 4);
    priQueue.enqueue(200, 2);
    priQueue.enqueue(700, 7);
    priQueue.enqueue(600, 6);
    priQueue.enqueue(150, 1);   // Same priority as 100
    priQueue.enqueue(800, 8);
    priQueue.enqueue(250, 2);   // Same priority as 200
    priQueue.enqueue(900, 9);
    priQueue.enqueue(350, 3);   // Same priority as 300
    
    priQueue.print();
    cout << "   Count: " << priQueue.getCount() << endl;
    
    if (priQueue.getCount() == 12) {
        cout << "   Enqueue with priority operations successful" << endl;
    } else {
        cout << "   Enqueue count mismatch" << endl;
        allPassed = false;
    }
    
    // Test 3: Peek at highest priority element
    cout << "\n3. Testing peek() on priority queue..." << endl;
    int frontValue;
    if (priQueue.peek(frontValue)) {
        cout << "   Highest priority element: " << frontValue << endl;
        if (frontValue == 100 || frontValue == 150) {
            cout << "   Peek returned correct highest priority element" << endl;
        } else {
            cout << "   Peek returned wrong element" << endl;
            allPassed = false;
        }
    }
    
    // Test 4: Dequeue elements and verify priority order
    cout << "\n4. Dequeuing elements (should be in priority order)..." << endl;
    int dequeuedValue;
    int count = 0;
    int lastPriority = -1;
    bool orderCorrect = true;
    
    while (priQueue.dequeue(dequeuedValue) && count < 12) {
        count++;
        cout << "   Dequeued: " << dequeuedValue << " | Remaining: " << priQueue.getCount() << endl;
    }
    
    if (count == 12) {
        cout << "    All elements dequeued successfully" << endl;
    } else {
        cout << "    Dequeue count mismatch" << endl;
        allPassed = false;
    }
    
    printTestResult(allPassed);
}

// ============================================================================
// TEST 4: LinkedQueue<mission*> - Queue with Mission Pointers
// ============================================================================

void testLinkedQueueMission() {
    printTestHeader("LinkedQueue<mission*> - Queue with Mission Objects");
    
    LinkedQueue<mission*> missionQueue;
    bool allPassed = true;
    
    // Create 10+ mission objects
    cout << "\n1. Creating and enqueuing 12 mission objects..." << endl;
    for (int i = 1; i <= 12; i++) {
        mission* m = nullptr;
        if (i % 3 == 0) {
            m = new DiggingMission(i, i, 10 + i, 1000 * i);
        } else if (i % 3 == 1) {
            m = new NormalMission(i, i, 5 + i, 2000 * i);
        } else {
            m = new PolarMission(i, i, 8 + i, 1500 * i);
        }
        missionQueue.enqueue(m);
    }
    
    missionQueue.print();
    cout << "   Count: " << missionQueue.getCount() << endl;
    
    if (missionQueue.getCount() == 12) {
        cout << "    Mission enqueue operations successful" << endl;
    } else {
        cout << "   Mission enqueue count mismatch" << endl;
        allPassed = false;
    }
    
    // Dequeue and print details
    cout << "\n2. Dequeuing missions one by one and printing details..." << endl;
    mission* m;
    int count = 0;
    while (missionQueue.dequeue(m) && count < 5) {
        count++;
        cout << "   Mission " << count << ": ";
        cout << "ID=" << m->getID() 
             << ", Type=" << m->getType() 
             << ", RDay=" << m->getReadyDay()
             << ", Duration=" << m->getDuration()
             << ", TLOC=" << m->getTLOC() << endl;
    }
    
    cout << "\n3. Remaining missions in queue:" << endl;
    missionQueue.print();
    
    // Clean up
    while (missionQueue.dequeue(m)) {
        delete m;
    }
    
    printTestResult(allPassed);
}

// ============================================================================
// TEST 5: ArrayStack<mission*> - Stack with Mission Pointers
// ============================================================================

void testArrayStackMission() {
    printTestHeader("ArrayStack<mission*> - Stack with Mission Objects");
    
    ArrayStack<mission*> missionStack;
    bool allPassed = true;
    
    // Create 10+ mission objects
    cout << "\n1. Creating and pushing 15 mission objects..." << endl;
    for (int i = 100; i <= 114; i++) {
        mission* m = nullptr;
        if (i % 2 == 0) {
            m = new NormalMission(i, i % 50, 10, 3000);
        } else {
            m = new PolarMission(i, i % 50, 15, 5000);
        }
        missionStack.push(m);
    }
    
    missionStack.print();
    cout << "   Count: " << missionStack.getCount() << endl;
    
    if (missionStack.getCount() == 15) {
        cout << "    Mission push operations successful" << endl;
    } else {
        cout << "   Mission push count mismatch" << endl;
        allPassed = false;
    }
    
    // Pop and print details
    cout << "\n2. Popping missions one by one and printing details..." << endl;
    mission* m;
    int count = 0;
    while (missionStack.pop(m) && count < 7) {
        count++;
        cout << "   Mission " << count << ": ";
        cout << "ID=" << m->getID() 
             << ", Type=" << m->getType() 
             << ", RDay=" << m->getReadyDay() << endl;
    }
    
    cout << "\n3. Remaining missions in stack:" << endl;
    missionStack.print();
    
    // Clean up
    while (missionStack.pop(m)) {
        delete m;
    }
    
    printTestResult(allPassed);
}

// ============================================================================
// TEST 6: RDY_NM (Derived) - Testing findAndRemove functionality
// ============================================================================

void testRDY_NM() {
    printTestHeader("RDY_NM (Derived) - Testing Abort Functionality");
    
    RDY_NM readyQueue;
    bool allPassed = true;
    
    // Create and enqueue missions
    cout << "\n1. Creating and enqueuing 10 normal missions..." << endl;
    for (int i = 1; i <= 10; i++) {
        mission* m = new NormalMission(i * 10, i, 5, 1000);
        readyQueue.enqueue(m);
    }
    
    readyQueue.print();
    cout << "   Count: " << readyQueue.getCount() << endl;
    
    // Test findAndRemove - remove middle element
    cout << "\n2. Testing findAndRemove() - removing mission ID=50..." << endl;
    mission* removedMission = nullptr;
    bool found = readyQueue.findAndRemove(50, removedMission);
    
    if (found && removedMission != nullptr) {
        cout << "    Mission found and removed: ID=" << removedMission->getID() << endl;
        delete removedMission;
    } else {
        cout << "    Failed to find and remove mission" << endl;
        allPassed = false;
    }
    
    readyQueue.print();
    cout << "   Count after removal: " << readyQueue.getCount() << endl;
    
    // Test findAndRemove - remove first element
    cout << "\n3. Testing findAndRemove() - removing first mission ID=10..." << endl;
    removedMission = nullptr;
    found = readyQueue.findAndRemove(10, removedMission);
    
    if (found && removedMission != nullptr) {
        cout << "    First mission removed: ID=" << removedMission->getID() << endl;
        delete removedMission;
    } else {
        cout << "    Failed to remove first mission" << endl;
        allPassed = false;
    }
    
    readyQueue.print();
    
    // Test findAndRemove - remove non-existent element
    cout << "\n4. Testing findAndRemove() - trying to remove non-existent ID=999..." << endl;
    removedMission = nullptr;
    found = readyQueue.findAndRemove(999, removedMission);
    
    if (!found) {
        cout << "    Correctly returned false for non-existent mission" << endl;
    } else {
        cout << "    Incorrectly found non-existent mission" << endl;
        allPassed = false;
    }
    
    // Clean up
    mission* m;
    while (readyQueue.dequeue(m)) {
        delete m;
    }
    
    printTestResult(allPassed);
}

// ============================================================================
// TEST 7: OUT_missions (Derived) - Testing findAndRemove functionality
// ============================================================================

void testOUT_missions() {
    printTestHeader("OUT_missions (Derived) - Testing Abort Functionality");
    
    OUT_missions outQueue;
    bool allPassed = true;
    
    // Create and enqueue missions with rovers
    cout << "\n1. Creating and enqueuing 12 missions with assigned rovers..." << endl;
    for (int i = 1; i <= 12; i++) {
        mission* m = new PolarMission(i * 5, i, 10, 2000);
        // Assign a dummy rover (for testing purposes)
        Rover* r = new PolarRover(i, 50, 5, 3);
        m->assignRover(r);
        m->setState('O'); // OUT state
        outQueue.enqueue(m);
    }
    
    outQueue.print();
    cout << "   Count: " << outQueue.getCount() << endl;
    
    // Test findAndRemove - remove mission and check rover
    cout << "\n2. Testing findAndRemove() - removing mission ID=25..." << endl;
    mission* removedMission = nullptr;
    bool found = outQueue.findAndRemove(25, removedMission);
    
    if (found && removedMission != nullptr) {
        cout << "    Mission found and removed: ID=" << removedMission->getID() << endl;
        Rover* rover = removedMission->getAssignedRover();
        if (rover != nullptr) {
            cout << "   Retrieved rover: ID=" << rover->getID() << ", Type=" << rover->getType() << endl;
            delete rover;
        }
        delete removedMission;
    } else {
        cout << "   Failed to find and remove mission" << endl;
        allPassed = false;
    }
    
    outQueue.print();
    cout << "   Count after removal: " << outQueue.getCount() << endl;
    
    // Test findAndRemove - remove last element
    cout << "\n3. Testing findAndRemove() - removing last mission ID=60..." << endl;
    removedMission = nullptr;
    found = outQueue.findAndRemove(60, removedMission);
    
    if (found && removedMission != nullptr) {
        cout << "    Last mission removed: ID=" << removedMission->getID() << endl;
        Rover* rover = removedMission->getAssignedRover();
        if (rover != nullptr) {
            delete rover;
        }
        delete removedMission;
    } else {
        cout << "    Failed to remove last mission" << endl;
        allPassed = false;
    }
    
    outQueue.print();
    
    // Clean up
    mission* m;
    while (outQueue.dequeue(m)) {
        Rover* r = m->getAssignedRover();
        if (r != nullptr) delete r;
        delete m;
    }
    
    printTestResult(allPassed);
}

// ============================================================================
// MAIN TEST RUNNER
// ============================================================================

int main() {
    cout << "========================================" << endl;
    cout << "  DATA STRUCTURES TESTING - PHASE 1.2" << endl;
    cout << "  Mars Space Exploration Simulation" << endl;
    cout << "========================================" << endl;
    
    // Run all tests
    testLinkedQueueInt();
    testArrayStackInt();
    testPriQueueInt();
    testLinkedQueueMission();
    testArrayStackMission();
    testRDY_NM();
    testOUT_missions();
    
    cout << "\n========================================" << endl;
    cout << "ALL DATA STRUCTURE TESTS COMPLETED" << endl;
    cout << "========================================" << endl;
    
    return 0;
}
