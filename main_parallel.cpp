/*
 * Parallel NGSpice Test with Process Isolation
 * Each circuit runs in isolated process to avoid segfaults
 * Uses process pool for parallel execution
 */

#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <filesystem>
#include <future>
#include <thread>
#include <atomic>
#include <mutex>
#include <cstdlib>
#include <sys/wait.h>
#include <unistd.h>

using namespace std;

struct TestResult {
    string filename;
    double duration;
    bool success;
    int exit_code;
};

// Single circuit test function (runs in child process)
int test_single_circuit(const string& circuit_path) {
    // Use system call to run the single test executable
    string cmd = "./ngspice_single_test \"" + circuit_path + "\" 2>/dev/null";
    int result = system(cmd.c_str());
    return WEXITSTATUS(result);
}

// Worker function for process pool
TestResult run_circuit_test(const string& circuit_path) {
    TestResult result;
    result.filename = filesystem::path(circuit_path).filename().string();
    
    auto start = chrono::high_resolution_clock::now();
    
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        int exit_code = test_single_circuit(circuit_path);
        exit(exit_code);
    } else if (pid > 0) {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
        
        auto end = chrono::high_resolution_clock::now();
        result.duration = chrono::duration<double>(end - start).count();
        
        if (WIFEXITED(status)) {
            result.exit_code = WEXITSTATUS(status);
            result.success = true;
        } else {
            result.exit_code = -1;
            result.success = false;
        }
    } else {
        // Fork failed
        result.success = false;
        result.exit_code = -1;
        result.duration = 0.0;
    }
    
    return result;
}

int main() {
    printf("TransmissionLines Parallel Test with Process Isolation\n");
    printf("========================================\n");
    
    try {
        // Get circuit files
        string current_path = filesystem::current_path();
        string dir_path = current_path + "/../TransmissionLines";
        
        vector<string> circuit_files;
        for (const auto& entry : filesystem::directory_iterator(dir_path)) {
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
        
        // Determine number of worker threads (CPU cores)
        unsigned int num_threads = thread::hardware_concurrency();
        if (num_threads == 0) num_threads = 4; // fallback
        printf("Using %u parallel workers\n", num_threads);
        printf("========================================\n");
        
        auto total_start = chrono::high_resolution_clock::now();
        
        // Launch parallel tests
        vector<future<TestResult>> futures;
        for (const auto& file : circuit_files) {
            futures.push_back(async(launch::async, run_circuit_test, file));
        }
        
        // Collect results
        vector<TestResult> results;
        mutex print_mutex;
        
        for (auto& future : futures) {
            TestResult result = future.get();
            results.push_back(result);
            
            // Thread-safe printing
            lock_guard<mutex> lock(print_mutex);
            if (result.success) {
                printf("✓ %-25s %.3fs\n", result.filename.c_str(), result.duration);
            } else {
                printf("✗ %-25s FAILED (exit: %d)\n", result.filename.c_str(), result.exit_code);
            }
        }
        
        auto total_end = chrono::high_resolution_clock::now();
        double total_time = chrono::duration<double>(total_end - total_start).count();
        
        // Summary
        printf("========================================\n");
        printf("SUMMARY:\n");
        
        int success_count = 0;
        double total_sim_time = 0.0;
        
        for (const auto& result : results) {
            if (result.success) {
                success_count++;
                total_sim_time += result.duration;
            }
        }
        
        printf("Total files: %zu\n", circuit_files.size());
        printf("Successful: %d\n", success_count);
        printf("Failed: %zu\n", circuit_files.size() - success_count);
        printf("Wall time: %.3f seconds\n", total_time);
        printf("Total sim time: %.3f seconds\n", total_sim_time);
        printf("Speedup: %.2fx\n", total_sim_time / total_time);
        printf("========================================\n");
        
    } catch (const exception& e) {
        printf("ERROR: %s\n", e.what());
        return 1;
    }
    
    return 0;
}
