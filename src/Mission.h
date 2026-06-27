#ifndef MISSION_H
#define MISSION_H

#include <iostream>
#include <sstream>
using namespace std;

// Forward declaration - will include Rover.h in .cpp file
class Rover;

// ============================================================================
// Mission Base Class
// ============================================================================
class Mission {
protected:
    int ID;                          // Mission identifier
    char type;                       // 'N', 'P', or 'D'
    char state;                      // Current state: 'R', 'O', 'E', 'B', 'D', 'A'
    int readyDay;                    // RDay - when mission becomes ready
    int launchDay;                   // LDay - when assigned to rover
    int finishDay;                   // FDay - when mission completes
    int duration;                    // Mission execution duration (MDUR)
    int targetLocation;              // TLOC - distance to target (km)
    
    // Calculated values
    int waitDays;                    // WDays = LDay - RDay
    int turnaroundDays;              // TDays = WDays + 2*TravelDays + Duration
    int travelDaysRemaining;         // Countdown for OUT state
    int executionDaysRemaining;      // Countdown for EXEC state
    
    Rover* assignedRover;            // Pointer to assigned rover

public:
    // Constructor
    Mission(int id, int rday, int dur, int tloc);
    
    // Virtual destructor for polymorphism
    virtual ~Mission();
    
    // Getters
    int getID() const { return ID; }
    char getType() const { return type; }
    char getState() const { return state; }
    int getReadyDay() const { return readyDay; }
    int getLaunchDay() const { return launchDay; }
    int getFinishDay() const { return finishDay; }
    int getDuration() const { return duration; }
    int getTLOC() const { return targetLocation; }
    int getWaitDays() const { return waitDays; }
    int getTurnaroundDays() const { return turnaroundDays; }
    int getTravelDaysRemaining() const { return travelDaysRemaining; }
    int getExecutionDaysRemaining() const { return executionDaysRemaining; }
    Rover* getAssignedRover() const { return assignedRover; }
    
    // Setters
    void setState(char s) { state = s; }
    void setLaunchDay(int day) { launchDay = day; }
    void setFinishDay(int day) { finishDay = day; }
    void setWaitDays(int days) { waitDays = days; }
    void setTurnaroundDays(int days) { turnaroundDays = days; }
    void setTravelDaysRemaining(int days) { travelDaysRemaining = days; }
    void setExecutionDaysRemaining(int days) { executionDaysRemaining = days; }
    void assignRover(Rover* r) { assignedRover = r; }
    
    // Operations
    void decrementTravelDays() { if (travelDaysRemaining > 0) travelDaysRemaining--; }
    void decrementExecutionDays() { if (executionDaysRemaining > 0) executionDaysRemaining--; }
    
    // Virtual functions
    virtual void print() const;
    
    // Public method to get string representation (replaces friend operator<<)
    virtual string toString() const {
        ostringstream oss;
        oss << "[" << type << ID;
        if (state != 'R') {
            oss << ",S:" << state;
        }
        oss << "]";
        return oss.str();
    }
};

// Typedef for lowercase template compatibility
typedef Mission mission;

// Non-friend operator<< using public toString() method
inline ostream& operator<<(ostream& os, const Mission* m) {
    if (m == nullptr) {
        os << "null";
    } else {
        os << m->toString();
    }
    return os;
}

// ============================================================================
// Normal Mission Class
// ============================================================================
class NormalMission : public Mission {
public:
    NormalMission(int id, int rday, int dur, int tloc);
    ~NormalMission();
    
    void print() const override;
    string toString() const override;
};

// ============================================================================
// Polar Mission Class
// ============================================================================
class PolarMission : public Mission {
public:
    PolarMission(int id, int rday, int dur, int tloc);
    ~PolarMission();
    
    void print() const override;
    string toString() const override;
};

// ============================================================================
// Digging Mission Class
// ============================================================================
class DiggingMission : public Mission {
public:
    DiggingMission(int id, int rday, int dur, int tloc);
    ~DiggingMission();
    
    void print() const override;
    string toString() const override;
};

#endif // MISSION_H
