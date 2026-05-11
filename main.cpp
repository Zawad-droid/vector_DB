#include <iostream>
#include <vector>
#include <random>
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
    cout << dotProduct(a, b) << endl;
    return 0;
}