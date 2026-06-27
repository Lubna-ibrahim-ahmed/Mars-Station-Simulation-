#ifndef MARS_STATION_H
#define MARS_STATION_H

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include "Mission.h"
#include "Rover.h"
#include "DerivedDS.h"
#include "LinkedQueue.h"
#include "priQueue.h"
#include "ArrayStack.h"

using namespace std;

// Forward declarations
class request;
class newRequest;
class abortRequest;

// ============================================================================
// MarsStation Class - Main Controller
// Per Appendix A: "MarsStation" not "MarsStation"
// ============================================================================
class MarsStation {
private:
    // ========== SIMULATION PARAMETERS ==========
    int currentDay;                          // Current simulation day
    int totalSimulationDays;                 // Days until all missions complete
    
    // Rover counts by type
    int numDiggingRovers;
    int numPolarRovers;
    int numNormalRovers;
    
    // Rover speeds by type (km/h)
    int speedDigging;
    int speedPolar;
    int speedNormal;
    
    // Checkup parameters
    int missionsBeforeCheckup;               // M: missions before checkup
    int checkupDurationDigging;              // CD: days for DR checkup
    int checkupDurationPolar;                // CP: days for PR checkup
    int checkupDurationNormal;               // CN: days for NR checkup
    
    // Simulation mode
    char mode;                               // 'I' for Interactive, 'S' for Silent
    
    // ========== MISSION DATA STRUCTURES (9 LISTS) ==========
    LinkedQueue<request*> Requests;              // All input requests
    LinkedQueue<mission*> RDY_DM;                // Ready digging missions
    RDY_NM RDY_NormalMissions;                   // Ready normal missions (derived - supports abort)
    LinkedQueue<mission*> RDY_PM;                // Ready polar missions
    OUT_missions OUT_MissionsList;               // Missions en route (derived - supports abort)
    priQueue<mission*> EXEC_missions;            // Missions being executed (priority by ED)
    priQueue<mission*> BACK_missions;            // Missions returning (priority by FDay)
    LinkedQueue<mission*> Aborted_missions;      // Aborted missions
    ArrayStack<mission*> DONE_missions;          // Completed missions
    
    // ========== ROVER DATA STRUCTURES (4 LISTS) ==========
    LinkedQueue<Rover*> Available_DR;            // Available Digging Rovers
    LinkedQueue<Rover*> Available_PR;            // Available Polar Rovers
    LinkedQueue<Rover*> Available_NR;            // Available Normal Rovers
    LinkedQueue<Rover*> Checkup_Rovers;          // Rovers in maintenance
    
    // ========== STATISTICS TRACKING ==========
    int totalMissions;
    int totalNormalMissions;
    int totalPolarMissions;
    int totalDiggingMissions;
    int totalAutoAborted;                        // Auto-aborted polar missions
    
    double sumWaitDays;
    double sumExecutionDays;
    double sumTurnaroundDays;

public:
    // ========== CONSTRUCTOR & DESTRUCTOR ==========
    MarsStation();
    ~MarsStation();
    
    // ========== FILE I/O FUNCTIONS ==========
    bool LoadInputFile(const string& filename);  // Load all data from input file
    bool GenerateOutputFile(const string& filename); // Generate final output file
    
    // ========== SIMULATION MAIN LOOP ==========
    void RunSimulation();                        // Main simulation loop
    
    // ========== DAILY OPERATIONS (Per Timestep) ==========
    void ProcessRequestsForToday();              // Step 1: Process ready requests
    void MoveRoversFromCheckup();                // Step 2: Move rovers from checkup (70% probability)
    void ProcessBackMissions();                  // Step 3: Process BACK missions -> DONE
    void AdvanceOutAndExecMissions();            // Step 4: Advance missions through pipeline
    void AssignMissions();                       // Step 5: Assign ready missions to rovers
    void CheckPolarAutoAbort();                  // Check for polar missions auto-abort
    void PrintDailyStatus();                     // Step 7: Print current status (Interactive mode)
    
    // ========== HELPER FUNCTIONS ==========
    int CalculateTravelDays(int distance, int speed) const;
    bool IsSimulationComplete() const;
    Rover* FindAvailableRover(char missionType); // Find appropriate rover for mission
    void AssignMissionToRover(mission* m, Rover* r);
    
    // ========== METHODS CALLED BY request::Operate() ==========
    // Per Appendix A requirements:
    void InsertMission(mission* m);              // Called by newRequest::Operate()
    void AbortMission(int missionID);            // Called by abortRequest::Operate()
    
    // ========== DISPLAY FUNCTIONS ==========
    void DisplayInteractiveHeader() const;
    void DisplayRequests() const;
    void DisplayReadyMissions() const;
    void DisplayAvailableRovers() const;
    void DisplayOutMissions() const;
    void DisplayExecMissions() const;
    void DisplayBackMissions() const;
    void WaitForUser() const;                    // Wait for Enter key
    
    // ========== STATISTICS FUNCTIONS ==========
    void CalculateStatistics();
    void DisplayFinalStatistics() const;
    
    // ========== UTILITY FUNCTIONS ==========
    int GetCurrentDay() const { return currentDay; }
    void SetMode(char m) { mode = m; }
    char GetMode() const { return mode; }
    
    // Getters for testing
    int GetTotalMissions() const { return totalMissions; }
    int GetTotalNormalMissions() const { return totalNormalMissions; }
    int GetTotalPolarMissions() const { return totalPolarMissions; }
    int GetTotalDiggingMissions() const { return totalDiggingMissions; }
};


#endif // MARS_STATION_H
