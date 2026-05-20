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
int main(){
    vector<float> a(1000000);
    vector<float> b(1000000);
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<float> dis(0.0, 1.0);
    for(int i = 0; i < 1000000; i++){
        a[i] = dis(gen);
    }
    for(int i = 0; i < 1000000; i++){
        b[i] = dis(gen);
    }
    auto start = chrono::high_resolution_clock::now();
    float res = dotProduct(a, b);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    cout << "Dot Product: " << res << endl;
    cout << "Duration: " << duration.count() << " microseconds" << endl;
    return 0;
}

class dbInstance{
    vector<int> id;
    vector<vector<float>> realData;
    public:
     void add(int num, const vector<float>& data){
        id.push_back(num);
        realData.push_back(data);
     }
};