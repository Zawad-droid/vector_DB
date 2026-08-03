#include "vectorIndex.h"

void VectorIndex::addVector(int vector_id, const std::vector<float>& embedding){
    vector_ids_.push_back(vector_id);
    stored_vectors_.push_back(embedding);
}
float VectorIndex::dotProduct(const std::vector<float>& first_vector, const std::vector<float>& second_vector){
    float result = 0.0f;
    for(std::size_t i = 0; i < first_vector.size(); i++){
        result += first_vector[i] * second_vector[i];
    }
    return result;
}
std::vector<SearchResult> VectorIndex::searchTopK(int top_k, const std::vector<float>& query_vector){
    std::vector<SearchResult>results;
    for(std::size_t i = 0; i < stored_vectors_.size(); i++){
        float score = dotProduct(stored_vectors_[i], query_vector);
        SearchResult search_result;
        search_result.similarity_score = score;
        search_result.vector_id = vector_ids_[i];
        results.push_back(search_result);
    }
    return results;
}
