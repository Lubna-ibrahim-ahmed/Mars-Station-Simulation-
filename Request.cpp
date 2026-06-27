#include "Request.h"
#include "MarsStation.h"
#include "Mission.h"

// ============================================================================
// newRequest::Operate() Implementation
// ============================================================================
void newRequest::Operate() {
    if (station == nullptr) {
        cerr << "Error: Station pointer not set in newRequest!" << endl;
        return;
    }
    
    // Create new mission based on type
    mission* m = nullptr;
    
    if (missionType == 'N') {
        m = new NormalMission(ID, requestDay, duration, tloc);
    } else if (missionType == 'P') {
        m = new PolarMission(ID, requestDay, duration, tloc);
    } else if (missionType == 'D') {
        m = new DiggingMission(ID, requestDay, duration, tloc);
    }
    
    // Add to appropriate RDY list via station
    // Calls MarsStation::InsertMission(mission*)
    if (m != nullptr) {
        station->InsertMission(m);
    }
}

// ============================================================================
// abortRequest::Operate() Implementation
// ============================================================================
void abortRequest::Operate() {
    if (station == nullptr) {
        cerr << "Error: Station pointer not set in abortRequest!" << endl;
        return;
    }
    
    // Process abort request
    // Calls MarsStation::AbortMission(missionID)
    station->AbortMission(ID);
}
