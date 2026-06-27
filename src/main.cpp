#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <unordered_map>
using namespace std;

float dotProduct(const vector<float> &a, const vector<float> &b){
    float res = 0.0f;
    for(size_t i = 0; i < a.size(); i++){
        res += a[i] * b[i];
    }
    return res;
}

struct searchResult{
    int id;
    float score;
};

class dbInstance{
    vector<int> id;
    vector<vector<float>> realData;
    public:
     void add(int num, const vector<float>& data){
        id.push_back(num);
        realData.push_back(data);
     }
     vector<searchResult> search(int k, const vector<float>& qData){
        vector<searchResult> res;
        for(int i = 0; i < realData.size(); i++){
            float score = dotProduct(qData, realData[i]);
            res.push_back({id[i], score});
        }
        return res;
     }
};

int main(){
    // 1. Initialize the database and variables
    dbInstance db;
    int dimensions = 1536; 
    int num_records = 1000;

    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<float> dis(0.0, 1.0);

    cout << "Generating and inserting " << num_records << " vectors..." << endl;
    
    // 2. Load the database
    for(int i = 0; i < num_records; i++){
        vector<float> vec(dimensions);
        for(int j = 0; j < dimensions; j++){
            vec[j] = dis(gen);
        }
        db.add(i, vec);
    }

    // 3. Create a single query vector
    cout << "Generating query vector..." << endl;
    vector<float> query(dimensions);
    for(int j = 0; j < dimensions; j++){
        query[j] = dis(gen);
    }

    // 4. Run the search and time it
    cout << "Running brute-force search..." << endl;
    auto start = chrono::high_resolution_clock::now();
    
    // We pass 5 for 'k', though your current search function ignores it for now
    vector<searchResult> results = db.search(5, query); 
    
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

    // 5. Print the results
    cout << "Search took " << duration.count() << " microseconds." << endl;
    cout << "Total results returned: " << results.size() << endl;
    
    cout << "---" << endl;
    cout << "First 5 raw results (Unsorted):" << endl;
    for(int i = 0; i < 5 && i < results.size(); i++){
        cout << "ID: " << results[i].id << " | Score: " << results[i].score << endl;
    }

    return 0;
}
