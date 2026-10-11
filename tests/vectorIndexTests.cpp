#include <gtest/gtest.h>
#include <vectorIndex.h>
#include <algorithm>
#include <cmath>
#include <random>

TEST(VectorIndexTest, TopKZeroReturnsEmpty) {
    VectorIndex index(2);

    index.addVector(1, {1.0f, 0.0f});

    std::vector<SearchResult> results =
        index.searchTopK(0, {1.0f, 0.0f});

    EXPECT_TRUE(results.empty());
}

TEST(VectorIndexTest, EmptyIndexReturnsEmpty) {
    VectorIndex index(2);

    auto results = index.searchTopK(5, {1.0f, 0.0f});

    EXPECT_TRUE(results.empty());
}

TEST(VectorIndexTest, WrongQueryDimensionThrows) {
    VectorIndex index(2);

    EXPECT_THROW(
        index.searchTopK(1, {1.0f, 0.0f, 2.0f}),
        std::invalid_argument
    );
}

TEST(VectorIndexTest, TopKBiggerThanIndexReturnsAll) {
    VectorIndex index(2);

    index.addVector(1, {1.0f, 0.0f});
    index.addVector(2, {0.0f, 1.0f});

    auto results = index.searchTopK(10, {1.0f, 0.0f});

    EXPECT_EQ(results.size(), 2);
}

TEST(VectorIndexTest, ReturnsClosestVector) {
    VectorIndex index(2);

    index.addVector(1, {1.0f, 0.0f});
    index.addVector(2, {0.0f, 1.0f});

    auto results = index.searchTopK(1, {1.0f, 0.0f});

    ASSERT_EQ(results.size(), 1);
    EXPECT_EQ(results[0].vector_id, 1);
}

float cosineSimilarity(
    const std::vector<float>& a,
    const std::vector<float>& b
) {
    float dot_product = 0.0f;
    float magnitude_a = 0.0f;
    float magnitude_b = 0.0f;

    for(std::size_t i = 0; i < a.size(); i++) {
        dot_product += a[i] * b[i];
        magnitude_a += a[i] * a[i];
        magnitude_b += b[i] * b[i];
    }

    return dot_product /
        (std::sqrt(magnitude_a) * std::sqrt(magnitude_b));
}
std::vector<SearchResult> referenceTopK(
    const std::vector<int>& ids,
    const std::vector<std::vector<float>>& vectors,
    const std::vector<float>& query,
    std::size_t top_k
) {
    std::vector<SearchResult> results;

    for(std::size_t i = 0; i < vectors.size(); i++) {
        SearchResult result;

        result.vector_id = ids[i];
        result.similarity_score =
            cosineSimilarity(vectors[i], query);

        results.push_back(result);
    }

    std::sort(
        results.begin(),
        results.end(),
        [](const SearchResult& a, const SearchResult& b) {
            return a.similarity_score > b.similarity_score;
        }
    );

    if(results.size() > top_k) {
        results.resize(top_k);
    }

    return results;
}

TEST(VectorIndexTest, RandomizedSearchMatchesReference) {
    std::mt19937 generator(12345);
    std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);

    const std::size_t dimension = 8;
    const std::size_t number_of_vectors = 100;
    const std::size_t top_k = 10;

    for(std::size_t trial = 0; trial < 100; trial++) {
        VectorIndex index(dimension);

        std::vector<int> ids;
        std::vector<std::vector<float>> vectors;

        for(std::size_t i = 0; i < number_of_vectors; i++) {
            std::vector<float> embedding(dimension);

            for(std::size_t j = 0; j < dimension; j++) {
                embedding[j] = distribution(generator);
            }

            int id = static_cast<int>(i);

            ids.push_back(id);
            vectors.push_back(embedding);

            index.addVector(id, embedding);
        }

        std::vector<float> query(dimension);

        for(std::size_t i = 0; i < dimension; i++) {
            query[i] = distribution(generator);
        }

        std::vector<SearchResult> actual =
            index.searchTopK(top_k, query);

        std::vector<SearchResult> expected =
            referenceTopK(ids, vectors, query, top_k);

        ASSERT_EQ(actual.size(), expected.size());

        for(std::size_t i = 0; i < actual.size(); i++) {
            EXPECT_EQ(
                actual[i].vector_id,
                expected[i].vector_id
            );

            EXPECT_NEAR(
                actual[i].similarity_score,
                expected[i].similarity_score,
                0.00001f
            );
        }
    }
}