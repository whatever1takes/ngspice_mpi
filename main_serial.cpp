/*
 * Simple Single Thread NGSpice Test using Ngspice C++ wrapper
 * Demonstrates the usage of the Ngspice class to encapsulate shared library functionality
 */

#include <iostream>
#include <vector>
#include <string>
#include <exception>
#include <cstdio>  // Added for printf
#include <chrono>
#include <filesystem>
#include "Ngspice.hpp"

using namespace std;
using namespace Faraday;

int main()
{
    printf("TransmissionLines Batch Test\n");
    printf("========================================\n");

    try {
        // Get absolute path to TransmissionLines
        string current_path = std::filesystem::current_path();
        string dir_path = current_path + "/../TransmissionLines";

        vector<string> circuit_files;
        for (const auto& entry : std::filesystem::directory_iterator(dir_path)) {
            if (entry.is_regular_file()) {
                string filename = entry.path().filename().string();
                if (filename.size() >= 3 &&
                    (filename.substr(filename.size() - 3) == ".sp" ||
                     filename.substr(filename.size() - 4) == ".cir")) {
                    circuit_files.push_back(entry.path().string());
                }
            }
        }

        printf("Found %zu files\n", circuit_files.size());

        auto ngspice = Ngspice::instance();
        auto total_start = std::chrono::high_resolution_clock::now();

        int success_count = 0;
        double total_sim_time = 0.0;

        for (const auto& file : circuit_files) {
            string filename = std::filesystem::path(file).filename().string();
            printf("Testing: %s ... ", filename.c_str());

            auto start = std::chrono::high_resolution_clock::now();

            try {
                ngspice->init();
                if (ngspice->load_circuit_file(file) && ngspice->run()) {
                    auto end = std::chrono::high_resolution_clock::now();
                    double duration = std::chrono::duration<double>(end - start).count();
                    printf("OK (%.3fs)\n", duration);
                    total_sim_time += duration;
                    success_count++;
                } else {
                    printf("FAILED\n");
                }
            } catch (...) {
                printf("ERROR\n");
            }
        }

        auto total_end = std::chrono::high_resolution_clock::now();
        double total_time = std::chrono::duration<double>(total_end - total_start).count();

        printf("========================================\n");
        printf("SUMMARY:\n");
        printf("Total files: %zu\n", circuit_files.size());
        printf("Successful: %d\n", success_count);
        printf("Failed: %zu\n", circuit_files.size() - success_count);
        printf("Total time: %.3f seconds\n", total_time);
        printf("Simulation time: %.3f seconds\n", total_sim_time);
        printf("========================================\n");

    } catch (const std::exception& e) {
        printf("ERROR: %s\n", e.what());
        return 1;
    }

    return 0;
}