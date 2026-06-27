#ifndef ROVER_H
#define ROVER_H

#include <iostream>
#include <sstream>
using namespace std;

// ============================================================================
// Rover Base Class
// ============================================================================
class Rover {
protected:
    int ID;                          // Rover identifier
    char type;                       // 'N', 'P', or 'D'
    int speed;                       // Speed in km/h
    int missionsBeforeCheckup;       // M - missions before checkup required
    int checkupDuration;             // Days needed for checkup
    int missionsCompleted;           // Counter for missions completed
    int checkupTimeRemaining;        // Countdown during checkup
    bool inCheckup;                  // Is rover currently in checkup?

public:
    // Constructor
    Rover(int id, int spd, int m, int checkupDur);
    
    // Virtual destructor
    virtual ~Rover();
    
    // Getters
    int getID() const { return ID; }
    char getType() const { return type; }
    int getSpeed() const { return speed; }
    int getMissionsBeforeCheckup() const { return missionsBeforeCheckup; }
    int getCheckupDuration() const { return checkupDuration; }
    int getMissionsCompleted() const { return missionsCompleted; }
    int getCheckupTimeRemaining() const { return checkupTimeRemaining; }
    bool isInCheckup() const { return inCheckup; }
    
    // Setters and operations
    void incrementMissionsCompleted() { missionsCompleted++; }
    void resetMissionsCompleted() { missionsCompleted = 0; }
    void startCheckup() { 
        inCheckup = true; 
        checkupTimeRemaining = checkupDuration;
        resetMissionsCompleted();  // Reset counter after checkup starts
    }
    void completeCheckup() { 
        inCheckup = false; 
        checkupTimeRemaining = 0; 
    }
    void decrementCheckupTime() { 
        if (checkupTimeRemaining > 0) checkupTimeRemaining--; 
    }
    
    // Virtual functions
    virtual void print() const;
    virtual bool canExecuteMission(char missionType) const = 0;  // Pure virtual
    
    // Public method to get string representation (replaces friend operator<<)
    virtual string toString() const {
        ostringstream oss;
        oss << "[" << type << ID;
        if (inCheckup) {
            oss << ",Checkup:" << checkupTimeRemaining;
        } else {
            oss << ",Missions:" << missionsCompleted;
        }
        oss << "]";
        return oss.str();
    }
};

// Typedef for lowercase template compatibility
typedef Rover rover;

// Non-friend operator<< using public toString() method
inline ostream& operator<<(ostream& os, const Rover* r) {
    if (r == nullptr) {
        os << "null";
    } else {
        os << r->toString();
    }
    return os;
}

// ============================================================================
// Normal Rover Class
// ============================================================================
class NormalRover : public Rover {
public:
    NormalRover(int id, int spd, int m, int checkupDur);
    ~NormalRover();
    
    void print() const override;
    bool canExecuteMission(char missionType) const override;
    string toString() const override;
};

// ============================================================================
// Polar Rover Class
// ============================================================================
class PolarRover : public Rover {
public:
    PolarRover(int id, int spd, int m, int checkupDur);
    ~PolarRover();
    
    void print() const override;
    bool canExecuteMission(char missionType) const override;
    string toString() const override;
};

// ============================================================================
// Digging Rover Class
// ============================================================================
class DiggingRover : public Rover {
public:
    DiggingRover(int id, int spd, int m, int checkupDur);
    ~DiggingRover();
    
    void print() const override;
    bool canExecuteMission(char missionType) const override;
    string toString() const override;
};

#endif // ROVER_H
