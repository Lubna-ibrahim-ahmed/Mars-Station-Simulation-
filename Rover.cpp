#include "Rover.h"

// ============================================================================
// Rover Base Class Implementation
// ============================================================================

Rover::Rover(int id, int spd, int m, int checkupDur)
    : ID(id), type('N'), speed(spd), missionsBeforeCheckup(m),
      checkupDuration(checkupDur), missionsCompleted(0),
      checkupTimeRemaining(0), inCheckup(false) {
}

Rover::~Rover() {
}

void Rover::print() const {
    cout << "Rover[ID:" << ID << ", Type:" << type << ", Speed:" << speed << "]";
}

// ============================================================================
// Normal Rover Implementation
// ============================================================================

NormalRover::NormalRover(int id, int spd, int m, int checkupDur)
    : Rover(id, spd, m, checkupDur) {
    type = 'N';
}

NormalRover::~NormalRover() {
}

void NormalRover::print() const {
    cout << "NormalRover[ID:" << ID << ", Missions:" << missionsCompleted << "/" << missionsBeforeCheckup << "]";
}

bool NormalRover::canExecuteMission(char missionType) const {
    // Normal rovers can only execute Normal missions
    return missionType == 'N';
}

string NormalRover::toString() const {
    ostringstream oss;
    oss << "[N" << ID;
    if (inCheckup) {
        oss << ",Checkup:" << checkupTimeRemaining;
    } else {
        oss << ",M:" << missionsCompleted;
    }
    oss << "]";
    return oss.str();
}

// ============================================================================
// Polar Rover Implementation
// ============================================================================

PolarRover::PolarRover(int id, int spd, int m, int checkupDur)
    : Rover(id, spd, m, checkupDur) {
    type = 'P';
}

PolarRover::~PolarRover() {
}

void PolarRover::print() const {
    cout << "PolarRover[ID:" << ID << ", Missions:" << missionsCompleted << "/" << missionsBeforeCheckup << "]";
}

bool PolarRover::canExecuteMission(char missionType) const {
    // Polar rovers can execute Polar missions and Normal missions
    return missionType == 'P' || missionType == 'N';
}

string PolarRover::toString() const {
    ostringstream oss;
    oss << "[P" << ID;
    if (inCheckup) {
        oss << ",Checkup:" << checkupTimeRemaining;
    } else {
        oss << ",M:" << missionsCompleted;
    }
    oss << "]";
    return oss.str();
}

// ============================================================================
// Digging Rover Implementation
// ============================================================================

DiggingRover::DiggingRover(int id, int spd, int m, int checkupDur)
    : Rover(id, spd, m, checkupDur) {
    type = 'D';
}

DiggingRover::~DiggingRover() {
}

void DiggingRover::print() const {
    cout << "DiggingRover[ID:" << ID << ", Missions:" << missionsCompleted << "/" << missionsBeforeCheckup << "]";
}

bool DiggingRover::canExecuteMission(char missionType) const {
    // Digging rovers can only execute Digging missions
    // But can be assigned to Polar missions if no other rover available
    return missionType == 'D' || missionType == 'P';
}

string DiggingRover::toString() const {
    ostringstream oss;
    oss << "[D" << ID;
    if (inCheckup) {
        oss << ",Checkup:" << checkupTimeRemaining;
    } else {
        oss << ",M:" << missionsCompleted;
    }
    oss << "]";
    return oss.str();
}
