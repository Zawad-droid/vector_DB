#include <iostream>
#include <vector>
using namespace std;

float dotProduct(vector<float> a, vector<float> b){
    int res = 0;
    for(int i = 0; i < a.size(); i++){
        res += a[i] * b[i];
    }
    return res;
}
int main(){
    vector<float> a = {2, 3, 1};
    vector<float> b = {4, -1, 5};
    cout << dotProduct(a, b) << endl;
    return 0;
}