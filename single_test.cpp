/*
 * Single Circuit Test - for use by parallel runner
 * Tests one circuit file and returns timing info
 */

#include <iostream>
#include <string>
#include <chrono>
#include <exception>
#include <cstdio>
#include "Ngspice.hpp"

using namespace std;
using namespace Faraday;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <circuit_file>\n", argv[0]);
        return 1;
    }
    
    string circuit_file = argv[1];
    
    try {
        auto start = chrono::high_resolution_clock::now();
        
        auto ngspice = Ngspice::instance();
        ngspice->init();
        
        if (!ngspice->load_circuit_file(circuit_file)) {
            return 2; // Load failed
        }
        
        if (!ngspice->run()) {
            return 3; // Run failed
        }
        
        auto end = chrono::high_resolution_clock::now();
        double duration = chrono::duration<double>(end - start).count();
        
        // Print timing info to stdout for parent to capture
        printf("%.3f\n", duration);
        
        return 0; // Success
        
    } catch (...) {
        return 4; // Exception
    }
}
