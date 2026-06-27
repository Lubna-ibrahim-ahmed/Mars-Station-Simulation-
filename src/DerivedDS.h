#ifndef DERIVED_DS_H
#define DERIVED_DS_H

#include "LinkedQueue.h"
#include "Mission.h"

// ============================================================================
// RDY_NM - Ready Normal Missions Queue with Abort Support
// ============================================================================
class RDY_NM : public LinkedQueue<mission*> {
public:
    // Constructor
    RDY_NM() : LinkedQueue<mission*>() {}
    
    // Destructor
    ~RDY_NM() {}
    
    // Find and remove mission by ID (for abort functionality)
    bool findAndRemove(int missionID, mission*& removedMission) {
        if (isEmpty()) {
            return false;
        }
        
        // Special case: mission is at front
        mission* temp;
        if (peek(temp) && temp->getID() == missionID) {
            dequeue(removedMission);
            return true;
        }
        
        // Need to rebuild the queue to search through it
        LinkedQueue<mission*> tempQueue;
        bool found = false;
        
        // Dequeue all items, skipping the target
        while (dequeue(temp)) {
            if (!found && temp->getID() == missionID) {
                removedMission = temp;
                found = true;
            } else {
                tempQueue.enqueue(temp);
            }
        }
        
        // Restore the queue (without the removed mission)
        while (tempQueue.dequeue(temp)) {
            enqueue(temp);
        }
        
        return found;
    }
};

// ============================================================================
// OUT_missions - Missions Traveling to Target with Abort Support
// ============================================================================
class OUT_missions : public LinkedQueue<mission*> {
public:
    // Constructor
    OUT_missions() : LinkedQueue<mission*>() {}
    
    // Destructor
    ~OUT_missions() {}
    
    // Find and remove mission by ID (for abort functionality)
    bool findAndRemove(int missionID, mission*& removedMission) {
        if (isEmpty()) {
            return false;
        }
        
        // Special case: mission is at front
        mission* temp;
        if (peek(temp) && temp->getID() == missionID) {
            dequeue(removedMission);
            return true;
        }
        
        // Need to rebuild the queue to search through it
        LinkedQueue<mission*> tempQueue;
        bool found = false;
        
        // Dequeue all items, skipping the target
        while (dequeue(temp)) {
            if (!found && temp->getID() == missionID) {
                removedMission = temp;
                found = true;
            } else {
                tempQueue.enqueue(temp);
            }
        }
        
        // Restore the queue (without the removed mission)
        while (tempQueue.dequeue(temp)) {
            enqueue(temp);
        }
        
        return found;
    }
};

#endif // DERIVED_DS_H
