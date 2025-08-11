/*
 * Simple Single Thread NGSpice Test using Ngspice C++ wrapper
 * Demonstrates the usage of the Ngspice class to encapsulate shared library functionality
 */

#include <iostream>
#include <vector>
#include <string>
#include <exception>
#include <cstdio>  // Added for printf
#include "Ngspice.hpp"

using namespace std;
using namespace Faraday;

int main()
{
    printf("========================================\n");
    printf("Simple Single Thread NGSpice Test (C++)\n");
    printf("Using Ngspice C++ Wrapper Class\n");
    printf("========================================\n");
    
    try {
        // Get Ngspice instance (singleton pattern)
        printf("Getting NGSpice instance...\n");
        auto ngspice = Ngspice::instance();
        
        printf("NGSpice initialized successfully\n");
        printf("========================================\n");
        
        // Initialize ngspice (reset any previous state)
        printf("Initializing NGSpice state...\n");
        ngspice->init();
        
        // Load circuit file
        const string circuit_file = "../TransmissionLines/cpl_ibm1.sp";
        printf("Loading circuit: %s\n", circuit_file.c_str());
        printf("========================================\n");
        
        bool load_success = ngspice->load_circuit_file(circuit_file);
        if (!load_success) {
            fprintf(stderr, "ERROR: Failed to load circuit file\n");
            return 1;
        }
        
        // Run simulation
        bool run_success = ngspice->run();
        if (!run_success) {
            fprintf(stderr, "ERROR: Failed to run simulation\n");
            return 1;
        }
        
        printf("========================================\n");
        printf("Simulation completed successfully!\n");
        printf("========================================\n");
        
        
    } catch (const std::exception& e) {
        fprintf(stderr, "ERROR: %s\n", e.what());
        return 1;
    }
    
    return 0;
}