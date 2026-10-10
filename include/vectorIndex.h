#ifndef VECTORINDEX_H
#define VECTORINDEX_H

#include <vector>
#include <cstddef>

struct SearchResult{
    int vector_id;
    float similarity_score;
};

class VectorIndex{
    private:
        std::vector<int> vector_ids_;
        std::vector<std::vector<float>> stored_vectors_;
        float dotProduct(const std::vector<float>& first_vector, const std::vector<float>& second_vector);
        std::vector<float> normalizeVector(const std::vector<float>& vector);
        std::size_t dimension_;
    public:
        VectorIndex(std::size_t dimension);
        void addVector(int vector_id, const std::vector<float>& embedding);
        std::vector<SearchResult> searchTopK(size_t top_k, const std::vector<float>& query_vector);

};
#endif //VECTORINDEX_H
