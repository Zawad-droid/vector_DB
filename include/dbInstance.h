#ifndef DBINSTANCE_H
#define DBINSTANCE_H
#include <vector>

struct searchResult{
    int id;
    float score;
};

class dbInstance{
    std::vector<int> id;
    std::vector<std::vector<float>> data;
    public:
        void add(int num, const std::vector<float>&data);
        std::vector<searchResult> search(int k, const std::vector<float>&query);

};
#endif //DBINSTANCE_H