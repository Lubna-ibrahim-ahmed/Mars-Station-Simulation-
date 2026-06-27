#include <iostream>
#include <string>
#include "MarsStation.h"

using namespace std;

int main() {
    // Display program header
    cout << "========================================" << endl;
    cout << "  MARS SPACE EXPLORATION SIMULATION" << endl;
    cout << "   Data Structures & Algorithms Project" << endl;
    cout << "========================================" << endl;
    cout << endl;
    
    // Create MarsStation object
    MarsStation station;
    
    // Get input filename
    string inputFilename;
    cout << "Enter input filename: ";
    getline(cin, inputFilename);
    
    // Load input file
    if (!station.LoadInputFile(inputFilename)) {
        cerr << "Failed to load input file. Exiting..." << endl;
        return 1;
    }
    
    cout << "Input file loaded successfully!" << endl;
    cout << endl;
    
    // Select simulation mode
    char mode;
    cout << "Select simulation mode:" << endl;
    cout << "  [I] Interactive Mode - View each day's progress" << endl;
    cout << "  [S] Silent Mode - Run to completion" << endl;
    cout << "Enter mode (I/S): ";
    cin >> mode;
    cin.ignore();  // Clear newline
    
    // Validate and set mode
    if (mode != 'I' && mode != 'i' && mode != 'S' && mode != 's') {
        cout << "Invalid mode. Defaulting to Interactive Mode." << endl;
        mode = 'I';
    }
    
    // Convert to uppercase
    mode = toupper(mode);
    station.SetMode(mode);
    
    cout << endl;
    
    // Run simulation
    station.RunSimulation();
    
    // Display final statistics
    if (mode == 'I') {
        station.DisplayFinalStatistics();
    }
    
    // Generate output file
    string outputFilename;
    cout << "\nEnter output filename: ";
    getline(cin, outputFilename);
    
    if (station.GenerateOutputFile(outputFilename)) {
        cout << "Output file '" << outputFilename << "' generated successfully!" << endl;
    } else {
        cerr << "Failed to generate output file." << endl;
        return 1;
    }
    
    cout << "\nSimulation complete. Thank you!" << endl;
    
    return 0;
}
