#include <iostream>
#include <vector>
#include <thread>
#include <numeric>
#include <chrono>

// Worker function: Each thread will run this function to sum its specific chunk of data.
/*void sum_chunk(const std::vector<int>& data, size_t start, size_t end, long long& partial_sum) {
    partial_sum = 0;
    for (size_t i = start; i < end; ++i) {
        partial_sum += data[i];
    }
}*/

void printThread(int num) {
    std::cout << "My thread number is: " << num << ".\n";
}

int main()
{
    // 1. Setup the data
   // const size_t num_elements = 100000000; // 100 million elements
   // std::vector<int> data(num_elements, 1); // Fill vector with 1s

    // 2. Determine how many threads to use
    // hardware_concurrency() returns the number of concurrent threads supported by the OS/hardware.
    const unsigned int num_threads = std::thread::hardware_concurrency();

    std::cout << "Starting parallel computation using " << num_threads << " threads...\n";

    //std::vector<long long> partial_sums(num_threads, 0);
    std::vector<std::thread> threads;

    // Calculate how many elements each thread will process
    //size_t chunk_size = num_elements / num_threads;

    //auto start_time = std::chrono::high_resolution_clock::now();

    // 3. Launch the threads (Fork)
    for (unsigned int i = 0; i < num_threads; ++i) {
        //size_t start_idx = i * chunk_size;

        // Ensure the last thread picks up any leftover elements if num_elements doesn't divide evenly
        //size_t end_idx = (i == num_threads - 1) ? num_elements : start_idx + chunk_size;

        // Create a thread and pass the function along with its arguments.
        // We use std::ref() to pass 'data' and 'partial_sums' by reference.
        threads.emplace_back(printThread, i);
    }

    // 4. Wait for all threads to finish (Join)
    for (auto& t : threads) {
        t.join(); // This blocks the main thread until thread 't' completes its execution
    }

    // 5. Combine the results
    /*long long total_sum = 0;
    for (long long sum : partial_sums) {
        total_sum += sum;
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end_time - start_time;

    // 6. Output the results
    std::cout << "Total Sum: " << total_sum << "\n";
    std::cout << "Time taken: " << duration.count() << " seconds\n";*/

	return 0;
}