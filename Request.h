#ifndef REQUEST_H
#define REQUEST_H

#include <iostream>
#include <sstream>
using namespace std;

// Forward declaration
class MarsStation;

// ============================================================================
// request Base Class (Abstract)
// ============================================================================
class request {
protected:
    int requestDay;      // Day when request should be processed
    int ID;              // Mission ID
    MarsStation* station;  // Pointer to station
    
public:
    // Constructor
    request(int day, int id) : requestDay(day), ID(id), station(nullptr) {}
    
    // Virtual destructor
    virtual ~request() {}
    
    // Getters
    int getRequestDay() const { return requestDay; }
    int getID() const { return ID; }
    
    // Setter for station pointer
    void setStation(MarsStation* st) { station = st; }
    
    // Pure virtual Operate() - MUST be implemented by derived classes
    virtual void Operate() = 0;
    
    // Virtual toString for printing
    virtual string toString() const = 0;
};

// Non-friend operator<< using public toString() method
inline ostream& operator<<(ostream& os, const request* r) {
    if (r == nullptr) {
        os << "null";
    } else {
        os << r->toString();
    }
    return os;
}

// ============================================================================
// newRequest Class (Derived) - For creating new missions
// ============================================================================
class newRequest : public request {
private:
    char missionType;    // 'N', 'D', or 'P'
    int duration;        // Mission duration
    int tloc;            // Target location

public:
    // Constructor
    newRequest(char missType, int day, int id, int dur, int loc)
        : request(day, id), missionType(missType), duration(dur), tloc(loc) {}
    
    // Destructor
    ~newRequest() {}
    
    // Getters
    char getMissionType() const { return missionType; }
    int getDuration() const { return duration; }
    int getTLOC() const { return tloc; }
    
    // Override Operate() - Creates mission and adds to appropriate list
    void Operate() override;
    
    // Override toString()
    string toString() const override {
        ostringstream oss;
        oss << "[R," << missionType << "," << requestDay << "," 
            << ID << "," << duration << "," << tloc << "]";
        return oss.str();
    }
};

// ============================================================================
// abortRequest Class (Derived) - For aborting missions
// ============================================================================
class abortRequest : public request {
private:
    int abortDay;        // Day when abort should be processed

public:
    // Constructor
    abortRequest(int day, int id)
        : request(day, id), abortDay(day) {}
    
    // Destructor
    ~abortRequest() {}
    
    // Getter
    int getAbortDay() const { return abortDay; }
    
    // Override Operate() - Aborts the requested mission
    void Operate() override;
    
    // Override toString()
    string toString() const override {
        ostringstream oss;
        oss << "[X," << abortDay << "," << ID << "]";
        return oss.str();
    }
};

#endif // REQUEST_H
