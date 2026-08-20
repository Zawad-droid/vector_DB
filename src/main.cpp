#include <chrono>
#include <iostream>
#include <random>
#include <vector>

#include "vectorIndex.h"

int main() {
    // 1. Initialize the vector index and experiment variables
    const int dimensions = 1536;
    const int number_of_records = 1000;


    VectorIndex vector_index(dimensions);

    std::random_device random_device;
    std::mt19937 generator(random_device());
    std::uniform_real_distribution<float> distribution(0.0f, 1.0f);

    std::cout << "Generating and inserting "
              << number_of_records
              << " vectors...\n";

    // 2. Generate and insert random vectors
    for (int vector_id = 0; vector_id < number_of_records; vector_id++) {
        std::vector<float> embedding(dimensions);

        for (int dimension = 0; dimension < dimensions; dimension++) {
            embedding[dimension] = distribution(generator);
        }

        vector_index.addVector(vector_id, embedding);
    }

    // 3. Generate a random query vector
    std::cout << "Generating query vector...\n";

    std::vector<float> query_vector(dimensions);

    for (int dimension = 0; dimension < dimensions; dimension++) {
        query_vector[dimension] = distribution(generator);
    }

    // 4. Run and time the search
    std::cout << "Running brute-force search...\n";

    const auto start = std::chrono::high_resolution_clock::now();

    // top_k is currently ignored during Milestone 0.
    std::vector<SearchResult> results =
        vector_index.searchTopK(5, query_vector);

    const auto end = std::chrono::high_resolution_clock::now();

    const auto duration =
        std::chrono::duration_cast<std::chrono::microseconds>(
            end - start
        );

    // 5. Print the results
    std::cout << "Search took "
              << duration.count()
              << " microseconds.\n";

    std::cout << "Total results returned: "
              << results.size()
              << '\n';

    std::cout << "---\n";
    std::cout << "First 5 raw results (unsorted):\n";

    for (std::size_t i = 0; i < 5 && i < results.size(); i++) {
        std::cout << "ID: "
                  << results[i].vector_id
                  << " | Score: "
                  << results[i].similarity_score
                  << '\n';
    }

    return 0;
}