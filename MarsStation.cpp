#include "MarsStation.h"
#include "Request.h"
#include <iomanip>
#include <algorithm>

// ============================================================================
// MarsStation Class Implementation
// ============================================================================

// Constructor
MarsStation::MarsStation() 
    : currentDay(1), totalSimulationDays(0),
      numDiggingRovers(0), numPolarRovers(0), numNormalRovers(0),
      speedDigging(0), speedPolar(0), speedNormal(0),
      missionsBeforeCheckup(0), checkupDurationDigging(0),
      checkupDurationPolar(0), checkupDurationNormal(0),
      mode('I'), totalMissions(0), totalNormalMissions(0),
      totalPolarMissions(0), totalDiggingMissions(0), totalAutoAborted(0),
      sumWaitDays(0.0), sumExecutionDays(0.0), sumTurnaroundDays(0.0) {
    
    // Seed random number generator
    srand(static_cast<unsigned int>(time(0)));
}

// Destructor - Clean up all dynamically allocated objects
MarsStation::~MarsStation() {
    // Clean up all missions in all lists
    mission* m;
    
    // RDY missions
    while (RDY_DM.dequeue(m)) delete m;
    while (RDY_NormalMissions.dequeue(m)) delete m;
    while (RDY_PM.dequeue(m)) delete m;
    
    // OUT missions
    while (OUT_MissionsList.dequeue(m)) delete m;
    
    // EXEC missions
    while (EXEC_missions.dequeue(m)) delete m;
    
    // BACK missions
    while (BACK_missions.dequeue(m)) delete m;
    
    // DONE missions
    while (DONE_missions.pop(m)) delete m;
    
    // Aborted missions
    while (Aborted_missions.dequeue(m)) delete m;
    
    // Clean up all rovers
    Rover* r;
    while (Available_DR.dequeue(r)) delete r;
    while (Available_PR.dequeue(r)) delete r;
    while (Available_NR.dequeue(r)) delete r;
    while (Checkup_Rovers.dequeue(r)) delete r;
    
    // Clean up all requests (polymorphic deletion)
    request* req;
    while (Requests.dequeue(req)) delete req;
}

// ============================================================================
// Methods called by request::Operate() - Per Appendix A
// ============================================================================

// Called by newRequest::Operate() - Adds mission to appropriate RDY list
void MarsStation::InsertMission(mission* m) {
    if (m == nullptr) return;
    
    char type = m->getType();
    
    if (type == 'N') {
        RDY_NormalMissions.enqueue(m);
    } else if (type == 'P') {
        RDY_PM.enqueue(m);
    } else if (type == 'D') {
        RDY_DM.enqueue(m);
    }
}

// Called by abortRequest::Operate() - Aborts specified mission
void MarsStation::AbortMission(int missionID) {
    mission* m = nullptr;
    bool found = false;
    
    // Check RDY_NormalMissions
    if (RDY_NormalMissions.findAndRemove(missionID, m)) {
        found = true;
        m->setState('A');
        Aborted_missions.enqueue(m);
        return;
    }
    
    // Check OUT missions (if already launched)
    if (OUT_MissionsList.findAndRemove(missionID, m)) {
        found = true;
        
        // Return rover to available
        Rover* r = m->getAssignedRover();
        if (r != nullptr) {
            if (r->getType() == 'D') {
                Available_DR.enqueue(r);
            } else if (r->getType() == 'P') {
                Available_PR.enqueue(r);
            } else if (r->getType() == 'N') {
                Available_NR.enqueue(r);
            }
        }
        
        // Abort mission
        m->setState('A');
        Aborted_missions.enqueue(m);
        return;
    }
    
    if (!found) {
        // Mission not found or can't be aborted
        cerr << "Warning: Cannot abort mission " << missionID << endl;
    }
}

// ============================================================================
// FILE I/O FUNCTIONS
// ============================================================================

bool MarsStation::LoadInputFile(const string& filename) {
    ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        cerr << "Error: Cannot open input file " << filename << endl;
        return false;
    }
    
    // Line 1: Rover counts (D P N)
    inputFile >> numDiggingRovers >> numPolarRovers >> numNormalRovers;
    
    // Line 2: Rover speeds (SD SP SN)
    inputFile >> speedDigging >> speedPolar >> speedNormal;
    
    // Line 3: Checkup parameters (M CD CP CN)
    inputFile >> missionsBeforeCheckup >> checkupDurationDigging 
              >> checkupDurationPolar >> checkupDurationNormal;
    
    // Create all rovers and add to available lists
    // Create Digging Rovers
    for (int i = 1; i <= numDiggingRovers; i++) {
        Rover* dr = new DiggingRover(i, speedDigging, missionsBeforeCheckup, 
                                     checkupDurationDigging);
        Available_DR.enqueue(dr);
    }
    
    // Create Polar Rovers
    for (int i = 1; i <= numPolarRovers; i++) {
        Rover* pr = new PolarRover(numDiggingRovers + i, speedPolar, 
                                   missionsBeforeCheckup, checkupDurationPolar);
        Available_PR.enqueue(pr);
    }
    
    // Create Normal Rovers
    for (int i = 1; i <= numNormalRovers; i++) {
        Rover* nr = new NormalRover(numDiggingRovers + numPolarRovers + i, 
                                    speedNormal, missionsBeforeCheckup, 
                                    checkupDurationNormal);
        Available_NR.enqueue(nr);
    }
    
    // Line 4: Number of requests
    int numRequests;
    inputFile >> numRequests;
    
    // Read all requests - NOW CREATES DERIVED CLASS OBJECTS
    for (int i = 0; i < numRequests; i++) {
        char requestType;
        inputFile >> requestType;
        
        request* req = nullptr;  // Base class pointer
        
        if (requestType == 'R') {
            // New mission request: R TYP RDAY DUR TLOC ID
            char missionType;
            int rday, duration, tloc, id;
            inputFile >> missionType >> rday >> duration >> tloc >> id;
            
            // Create derived class newRequest
            req = new newRequest(missionType, rday, id, duration, tloc);
            // req = new newRequest(missionType, rday, duration, tloc, id);
            req->setStation(this);
            Requests.enqueue(req);
            
            // Count total missions by type
            totalMissions++;
            if (missionType == 'N') totalNormalMissions++;
            else if (missionType == 'P') totalPolarMissions++;
            else if (missionType == 'D') totalDiggingMissions++;
            
        } else if (requestType == 'X') {
            // Abort request: X XD ID
            int abortDay, id;
            inputFile >> abortDay >> id;
            
            // Create derived class abortRequest
            req = new abortRequest(abortDay, id);
            req->setStation(this);
            Requests.enqueue(req);
        }
    }
    
    inputFile.close();
    return true;
}

bool MarsStation::GenerateOutputFile(const string& filename) {
    ofstream outputFile(filename);
    if (!outputFile.is_open()) {
        cerr << "Error: Cannot create output file " << filename << endl;
        return false;
    }
    
    // Header line
    outputFile << "FDay\tID\tRDay\tWDays\tMDUR\tTDays" << endl;
    
    // Convert stack to temporary array for sorting
    int doneCount = DONE_missions.getCount();
    mission** doneArray = new mission*[doneCount];
    
    // Pop all missions from stack
    int index = 0;
    mission* m;
    while (DONE_missions.pop(m)) {
        doneArray[index++] = m;
    }
    
    // Sort by FDay in DESCENDING order (bubble sort for simplicity)
    for (int i = 0; i < doneCount - 1; i++) {
        for (int j = 0; j < doneCount - i - 1; j++) {
            if (doneArray[j]->getFinishDay() < doneArray[j + 1]->getFinishDay()) {
                mission* temp = doneArray[j];
                doneArray[j] = doneArray[j + 1];
                doneArray[j + 1] = temp;
            }
        }
    }
    
    // Write sorted missions to file
    for (int i = 0; i < doneCount; i++) {
        mission* m = doneArray[i];
        outputFile << m->getFinishDay() << "\t"
                   << m->getID() << "\t"
                   << m->getReadyDay() << "\t"
                   << m->getWaitDays() << "\t"
                   << m->getDuration() << "\t"
                   << m->getTurnaroundDays() << endl;
    }
    
    // Calculate statistics directly from doneArray
    sumWaitDays = 0.0;
    sumExecutionDays = 0.0;
    sumTurnaroundDays = 0.0;
    
    for (int i = 0; i < doneCount; i++) {
        sumWaitDays += doneArray[i]->getWaitDays();
        sumExecutionDays += doneArray[i]->getDuration();
        sumTurnaroundDays += doneArray[i]->getTurnaroundDays();
    }
    
    outputFile << "\nMissions: " << totalMissions 
               << "\t[N: " << totalNormalMissions 
               << ", P: " << totalPolarMissions 
               << ", D: " << totalDiggingMissions << "]" << endl;
    
    outputFile << "Rovers: " << (numDiggingRovers + numPolarRovers + numNormalRovers)
               << "\t[N: " << numNormalRovers 
               << ", P: " << numPolarRovers 
               << ", D: " << numDiggingRovers << "]" << endl;
    
    double avgWait = (doneCount > 0) ? sumWaitDays / doneCount : 0.0;
    double avgExec = (doneCount > 0) ? sumExecutionDays / doneCount : 0.0;
    double avgTurn = (doneCount > 0) ? sumTurnaroundDays / doneCount : 0.0;
    
    outputFile << fixed << setprecision(2);
    outputFile << "Avg Wait = " << avgWait 
               << ", Avg Exec = " << avgExec 
               << ", Avg Turn = " << avgTurn << endl;
    
    double percentWaitExec = (avgExec > 0) ? (avgWait / avgExec) * 100.0 : 0.0;
    double percentAutoAbort = (totalPolarMissions > 0) 
                             ? (static_cast<double>(totalAutoAborted) / totalPolarMissions) * 100.0 
                             : 0.0;
    
    outputFile << "% Avg_Wait/Avg_Exec = " << static_cast<int>(percentWaitExec) 
               << "%, Auto-Aborted = " << static_cast<int>(percentAutoAbort) << "%" << endl;
    
    // Clean up
    delete[] doneArray;
    outputFile.close();
    return true;
}

// ============================================================================
// SIMULATION MAIN LOOP
// ============================================================================

void MarsStation::RunSimulation() {
    if (mode == 'S') {
        cout << "Silent Mode" << endl;
        cout << "Simulation starts..." << endl;
    }
    
    // Main simulation loop
    while (!IsSimulationComplete()) {
        // Step 1: Process ready requests for today
        ProcessRequestsForToday();
        
        // Step 2: Move rovers from checkup (70% probability)
        MoveRoversFromCheckup();
        
        // Step 3: Process BACK missions -> DONE
        ProcessBackMissions();
        
        // Step 4: Advance missions through pipeline
        AdvanceOutAndExecMissions();
        
        // Step 5: Assign ready missions to rovers
        AssignMissions();
        
        // Check for polar missions auto-abort
        CheckPolarAutoAbort();
        
        // Step 6: Print daily status (Interactive mode only)
        if (mode == 'I') {
            PrintDailyStatus();
            WaitForUser();
        }
        
        // Step 7: Increment current day
        currentDay++;
    }
    
    totalSimulationDays = currentDay - 1;
    
    if (mode == 'S') {
        cout << "Simulation ends, Output file created" << endl;
    }
}

// ============================================================================
// DAILY OPERATIONS
// ============================================================================

void MarsStation::ProcessRequestsForToday() {
    // Process all requests ready today - POLYMORPHIC CALL
    LinkedQueue<request*> tempQueue;
    request* req;
    
    // Check all requests
    while (Requests.dequeue(req)) {
        if (req->getRequestDay() == currentDay) {
            // Polymorphic call - calls newRequest::Operate() or abortRequest::Operate()
            req->Operate();
            
            // Request processed, delete it (polymorphic deletion)
            delete req;
        } else {
            // Not ready today, put back in queue
            tempQueue.enqueue(req);
        }
    }
    
    // Restore non-processed requests
    while (tempQueue.dequeue(req)) {
        Requests.enqueue(req);
    }
}

void MarsStation::MoveRoversFromCheckup() {
    // Generate random number Y (1-100)
    int Y = (rand() % 100) + 1;
    
    // If Y < 70, move one rover from checkup to available
    if (Y < 70) {
        Rover* r;
        if (Checkup_Rovers.dequeue(r)) {
            // Check if checkup is complete
            if (r->getCheckupTimeRemaining() <= 1) {
                // Checkup complete, return to available list
                r->completeCheckup();
                
                // Add to appropriate available list based on type
                if (r->getType() == 'D') {
                    Available_DR.enqueue(r);
                } else if (r->getType() == 'P') {
                    Available_PR.enqueue(r);
                } else if (r->getType() == 'N') {
                    Available_NR.enqueue(r);
                }
            } else {
                // Decrement checkup time and put back
                r->decrementCheckupTime();
                Checkup_Rovers.enqueue(r);
            }
        }
    }
}

void MarsStation::ProcessBackMissions() {
    // Pick one mission from BACK list and move to DONE
    mission* m;
    if (BACK_missions.dequeue(m)) {
        // Update mission state to DONE
        m->setState('D');  // DONE state
        
        // Add to DONE list
        DONE_missions.push(m);
        
        // Get the rover assigned to this mission
        Rover* r = m->getAssignedRover();
        if (r != nullptr) {
            // Generate random number X (1-100)
            int X = (rand() % 100) + 1;
            
            // Increment missions completed by rover
            r->incrementMissionsCompleted();
            
            // Check if rover needs checkup (completed M missions)
            if (r->getMissionsCompleted() >= missionsBeforeCheckup) {
                // Rover needs checkup regardless of X
                r->startCheckup();
                Checkup_Rovers.enqueue(r);
            } else if (X < 20) {
                // 20% chance: Send to checkup
                r->startCheckup();
                Checkup_Rovers.enqueue(r);
            } else {
                // Return to appropriate available list
                if (r->getType() == 'D') {
                    Available_DR.enqueue(r);
                } else if (r->getType() == 'P') {
                    Available_PR.enqueue(r);
                } else if (r->getType() == 'N') {
                    Available_NR.enqueue(r);
                }
            }
        }
    }
}

void MarsStation::AdvanceOutAndExecMissions() {
    // Move 2 missions from EXEC to BACK
    for (int i = 0; i < 2; i++) {
        mission* m;
        if (EXEC_missions.dequeue(m)) {
            // Check if execution is complete
            if (m->getExecutionDaysRemaining() <= 1) {
                // Execution complete, move to BACK
                m->setState('B');  // BACK state
                m->setFinishDay(currentDay + CalculateTravelDays(m->getTLOC(), 
                                m->getAssignedRover()->getSpeed()));
                BACK_missions.enqueue(m, m->getFinishDay());
            } else {
                // Still executing, decrement time and put back
                m->decrementExecutionDays();
                EXEC_missions.enqueue(m, m->getExecutionDaysRemaining());

            }
        }
    }
    
    // Move 1 mission from OUT to EXEC
    mission* m;
    if (OUT_MissionsList.dequeue(m)) {
        // Check if travel to target is complete
        if (m->getTravelDaysRemaining() <= 1) {
            // Reached target, move to EXEC
            m->setState('E');  // EXEC state
            m->setExecutionDaysRemaining(m->getDuration());
            EXEC_missions.enqueue(m, m->getExecutionDaysRemaining());
        } else {
            // Still traveling, decrement time and put back
            m->decrementTravelDays();
            OUT_MissionsList.enqueue(m);
        }
    }
}

void MarsStation::AssignMissions() {
    // Keep trying to assign missions as long as we have available rovers
    // Priority: PM > DM > NM
    
    bool assignedAny = true;
    
    // Keep looping until no more assignments can be made
    while (assignedAny) {
        assignedAny = false;
        
        // Priority 1: Try to assign one Polar Mission
        mission* pm;
        if (RDY_PM.dequeue(pm)) {
            Rover* r = FindAvailableRover('P');
            if (r != nullptr) {
                AssignMissionToRover(pm, r);
                assignedAny = true;  // Successfully assigned, continue loop
            } else {
                // No rover available, put back
                RDY_PM.enqueue(pm);
            }
        }
        
        // Priority 2: Try to assign one Digging Mission
        mission* dm;
        if (RDY_DM.dequeue(dm)) {
            Rover* r = FindAvailableRover('D');
            if (r != nullptr) {
                AssignMissionToRover(dm, r);
                assignedAny = true;  // Successfully assigned, continue loop
            } else {
                // No rover available, put back
                RDY_DM.enqueue(dm);
            }
        }
        
        // Priority 3: Try to assign one Normal Mission
        mission* nm;
        if (RDY_NormalMissions.dequeue(nm)) {
            Rover* r = FindAvailableRover('N');
            if (r != nullptr) {
                AssignMissionToRover(nm, r);
                assignedAny = true;  // Successfully assigned, continue loop
            } else {
                // No rover available, put back
                RDY_NormalMissions.enqueue(nm);
            }
        }
    }
}

void MarsStation::CheckPolarAutoAbort() {
    // Check all polar missions in RDY_PM list
    // Auto-abort if waiting > 2 * duration
    LinkedQueue<mission*> tempQueue;
    mission* m;
    
    while (RDY_PM.dequeue(m)) {
        int waitDays = currentDay - m->getReadyDay();
        if (waitDays > 2 * m->getDuration()) {
            // Auto-abort this mission
            m->setState('A');  // Aborted
            Aborted_missions.enqueue(m);
            totalAutoAborted++;
        } else {
            // Keep in ready list
            tempQueue.enqueue(m);
        }
    }
    
    // Restore non-aborted missions
    while (tempQueue.dequeue(m)) {
        RDY_PM.enqueue(m);
    }
}

// ============================================================================
// HELPER FUNCTIONS
// ============================================================================

int MarsStation::CalculateTravelDays(int distance, int speed) const {
    // Calculate travel days, rounding up
    return (distance + speed - 1) / speed;  // Ceiling division
}

bool MarsStation::IsSimulationComplete() const {
    // Simulation is complete when all missions are DONE (except aborted)
    return (Requests.getCount() == 0 &&
            RDY_DM.getCount() == 0 &&
            RDY_NormalMissions.getCount() == 0 &&
            RDY_PM.getCount() == 0 &&
            OUT_MissionsList.getCount() == 0 &&
            EXEC_missions.getCount() == 0 &&
            BACK_missions.getCount() == 0);
}

Rover* MarsStation::FindAvailableRover(char missionType) {
    Rover* r = nullptr;
    
    if (missionType == 'P') {
        // Priority: PR > NR > DR
        if (Available_PR.dequeue(r)) {
            return r;
        } else if (Available_NR.dequeue(r)) {
            return r;
        } else if (Available_DR.dequeue(r)) {
            return r;
        }
    } else if (missionType == 'D') {
        // Only DR can do digging missions
        if (Available_DR.dequeue(r)) {
            return r;
        }
    } else if (missionType == 'N') {
        // Priority: NR > PR
        if (Available_NR.dequeue(r)) {
            return r;
        } else if (Available_PR.dequeue(r)) {
            return r;
        }
    }
    
    return nullptr;  // No available rover
}

void MarsStation::AssignMissionToRover(mission* m, Rover* r) {
    // Set launch day
    m->setLaunchDay(currentDay);
    
    // Calculate wait days
    m->setWaitDays(currentDay - m->getReadyDay());
    
    // Assign rover to mission
    m->assignRover(r);
    
    // Calculate travel days
    int travelDays = CalculateTravelDays(m->getTLOC(), r->getSpeed());
    m->setTravelDaysRemaining(travelDays);
    
    // Calculate turnaround days (WDays + 2*TravelDays + Duration)
    int turnaroundDays = m->getWaitDays() + (2 * travelDays) + m->getDuration();
    m->setTurnaroundDays(turnaroundDays);
    
    // Set mission state to OUT
    m->setState('O');  // OUT state
    
    // Add to OUT missions list
    OUT_MissionsList.enqueue(m);
}

// ============================================================================
// DISPLAY FUNCTIONS
// ============================================================================

void MarsStation::PrintDailyStatus() {
    cout << "\n========================================" << endl;
    cout << "Current Day: " << currentDay << endl;
    cout << "========================================" << endl;
    
    DisplayRequests();
    DisplayReadyMissions();
    DisplayAvailableRovers();
    DisplayOutMissions();
    DisplayExecMissions();
    DisplayBackMissions();
}

void MarsStation::DisplayRequests() const {
    cout << "\n================ Requests List ================" << endl;
    cout << Requests.getCount() << " requests remaining: ";
    
    // Show first 10 requests only
    int count = 0;
    LinkedQueue<request*> tempQueue = Requests;  // Copy for display
    request* r;
    
    while (tempQueue.dequeue(r) && count < 10) {
        cout << r << " ";
        count++;
    }
    
    if (Requests.getCount() > 10) {
        cout << "... and " << (Requests.getCount() - 10) << " more";
    }
    cout << endl;
}

void MarsStation::DisplayReadyMissions() const {
    cout << "\n================ Ready List(s) ================" << endl;
    cout << "NM: " << RDY_NormalMissions.getCount() << " missions" << endl;
    cout << "PM: " << RDY_PM.getCount() << " missions" << endl;
    cout << "DM: " << RDY_DM.getCount() << " missions" << endl;
}

void MarsStation::DisplayAvailableRovers() const {
    cout << "\n================ Available Rovers List(s) ================" << endl;
    cout << "NR: " << Available_NR.getCount() << " rovers" << endl;
    cout << "PR: " << Available_PR.getCount() << " rovers" << endl;
    cout << "DR: " << Available_DR.getCount() << " rovers" << endl;
}

void MarsStation::DisplayOutMissions() const {
    cout << "\n================ OUT List(s) ================" << endl;
    cout << OUT_MissionsList.getCount() << " Missions/Rovers" << endl;
}

void MarsStation::DisplayExecMissions() const {
    cout << "\n================ EXEC List(s) ================" << endl;
    cout << EXEC_missions.getCount() << " Missions/Rovers" << endl;
}

void MarsStation::DisplayBackMissions() const {
    cout << "\n================ BACK List(s) ================" << endl;
    cout << BACK_missions.getCount() << " Missions/Rovers" << endl;
}

void MarsStation::WaitForUser() const {
    cout << "\nPress Enter to continue to next day...";
    cin.ignore();
    cin.get();
}

// ============================================================================
// STATISTICS FUNCTIONS
// ============================================================================

void MarsStation::CalculateStatistics() {
    // Recalculate sums from DONE missions
    sumWaitDays = 0.0;
    sumExecutionDays = 0.0;
    sumTurnaroundDays = 0.0;
    
    ArrayStack<mission*> tempStack;
    mission* m;
    
    // Pop all and calculate sums
    while (DONE_missions.pop(m)) {
        sumWaitDays += m->getWaitDays();
        sumExecutionDays += m->getDuration();
        sumTurnaroundDays += m->getTurnaroundDays();
        tempStack.push(m);
    }
    
    // Restore missions to DONE stack
    while (tempStack.pop(m)) {
        DONE_missions.push(m);
    }
}

void MarsStation::DisplayFinalStatistics() const {
    cout << "\n========================================" << endl;
    cout << "SIMULATION COMPLETE" << endl;
    cout << "========================================" << endl;
    cout << "Total Simulation Days: " << totalSimulationDays << endl;
    cout << "Total Missions Completed: " << DONE_missions.getCount() << endl;
    cout << "Total Missions Aborted: " << Aborted_missions.getCount() << endl;
    cout << "Auto-Aborted Polar Missions: " << totalAutoAborted << endl;
}
