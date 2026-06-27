#include "Mission.h"
#include "Rover.h"

// ============================================================================
// Mission Base Class Implementation
// ============================================================================

Mission::Mission(int id, int rday, int dur, int tloc)
    : ID(id), type('N'), state('R'), readyDay(rday), launchDay(0),
      finishDay(0), duration(dur), targetLocation(tloc),
      waitDays(0), turnaroundDays(0), travelDaysRemaining(0),
      executionDaysRemaining(0), assignedRover(nullptr) {
}

Mission::~Mission() {
    // Don't delete assignedRover - we don't own it (SHARE, MOVE, Don't Copy)
}

void Mission::print() const {
    cout << "Mission[ID:" << ID << ", Type:" << type << ", State:" << state << "]";
}

// ============================================================================
// Normal Mission Implementation
// ============================================================================

NormalMission::NormalMission(int id, int rday, int dur, int tloc)
    : Mission(id, rday, dur, tloc) {
    type = 'N';
}

NormalMission::~NormalMission() {
}

void NormalMission::print() const {
    cout << "NormalMission[ID:" << ID << ", State:" << state << "]";
}

string NormalMission::toString() const {
    ostringstream oss;
    oss << "[N" << ID;
    if (state != 'R') {
        oss << ",S:" << state;
    }
    oss << "]";
    return oss.str();
}

// ============================================================================
// Polar Mission Implementation
// ============================================================================

PolarMission::PolarMission(int id, int rday, int dur, int tloc)
    : Mission(id, rday, dur, tloc) {
    type = 'P';
}

PolarMission::~PolarMission() {
}

void PolarMission::print() const {
    cout << "PolarMission[ID:" << ID << ", State:" << state << "]";
}

string PolarMission::toString() const {
    ostringstream oss;
    oss << "[P" << ID;
    if (state != 'R') {
        oss << ",S:" << state;
    }
    oss << "]";
    return oss.str();
}

// ============================================================================
// Digging Mission Implementation
// ============================================================================

DiggingMission::DiggingMission(int id, int rday, int dur, int tloc)
    : Mission(id, rday, dur, tloc) {
    type = 'D';
}

DiggingMission::~DiggingMission() {
}

void DiggingMission::print() const {
    cout << "DiggingMission[ID:" << ID << ", State:" << state << "]";
}

string DiggingMission::toString() const {
    ostringstream oss;
    oss << "[D" << ID;
    if (state != 'R') {
        oss << ",S:" << state;
    }
    oss << "]";
    return oss.str();
}
