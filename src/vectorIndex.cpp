#include "vectorIndex.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>

VectorIndex::VectorIndex(std::size_t dimension)
    : dimension_(dimension){
    if(dimension == 0){
        throw std::invalid_argument("Vector dimension must be greater than 0");
    }
}

std::vector<float> VectorIndex::normalizeVector(const std::vector<float>& vector){
    std::vector<float> normalizedVector;
    float sumSquare = 0.0f, magnitude = 0.0f;
    for(auto num : vector){
        sumSquare += num * num;
    }

    magnitude = std::sqrt(sumSquare);

    if(magnitude == 0.0f){
        throw std::invalid_argument(
            "cannot normalize zero vector"
        );
    }

    for(auto num : vector){
        normalizedVector.push_back(num / magnitude);
    }
    return normalizedVector;
}

void VectorIndex::addVector(int vector_id, const std::vector<float>& embedding){
    if(embedding.size() != dimension_){
        throw std::invalid_argument("Embedding dimension does not match index dimension");
    }
    std::vector<float> normalized_embedding = normalizeVector(embedding);
    vector_ids_.push_back(vector_id);
    stored_vectors_.push_back(normalized_embedding);
}

float VectorIndex::dotProduct(const std::vector<float>& first_vector, const std::vector<float>& second_vector){
    float result = 0.0f;
    for(std::size_t i = 0; i < first_vector.size(); i++){
        result += first_vector[i] * second_vector[i];
    }
    return result;
}

std::vector<SearchResult> VectorIndex::searchTopK(size_t top_k, const std::vector<float>& query_vector){
    if(top_k <= 0){
        return {};
    }
    if(query_vector.size() != dimension_){
        throw std::invalid_argument("Query dimension does not match index dimension");
    }
    std::vector<SearchResult>results;
    std::vector<float> normalized_query = normalizeVector(query_vector);
    for(std::size_t i = 0; i < stored_vectors_.size(); i++){
        float score = dotProduct(stored_vectors_[i], normalized_query);
        SearchResult search_result;
        search_result.similarity_score = score;
        search_result.vector_id = vector_ids_[i];
        results.push_back(search_result);
    }
    std::sort(results.begin(), results.end(),[](const SearchResult& a, const SearchResult& b){
        return a.similarity_score > b.similarity_score;
    });
    std::vector<SearchResult>top_results;
    if(top_k > stored_vectors_.size()){
        return results;
    }
    for(size_t i = 0; i < top_k; i++){
        top_results.push_back(results[i]);
    }
    return top_results;
}
