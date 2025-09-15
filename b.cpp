#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <queue>
#include <cmath>
#include <chrono>
using namespace std;
typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<pair<int,int>> vp;
typedef pair<int,int> pi;
typedef priority_queue<int> maxHeap;
typedef priority_queue<int, vector<int>, greater<int>> minHeap;

vector<vector<int>> matriz1(3, vector<int>(3,1)), matriz2(3, vector<int>(3,2));
vector<pair<int,int>> sizes_matrices = {{3,3},{4,4},{5,5},{6,6},{7,7},{8,8},{12,12},{16, 16},{20,20,}, {25,25}, {30,30}, {35, 35}, {40, 40}, {50,50}, {75, 75}, {100,100}, {150, 150}, {200, 200}, {250, 250}};


int main() {
    int i,j,k,l;
    for(l = 0; l < sizes_matrices.size(); l++){
        matriz1 = vector<vector<int>>(sizes_matrices[l].first, vector<int>(sizes_matrices[l].second, 1));
        matriz2 = vector<vector<int>>(sizes_matrices[l].second, vector<int>(sizes_matrices[l].first, 2));
        if(matriz1[0].size() != matriz2.size()) {
            cout << "No se pueden multiplicar las matrices" << '\n';
            return 0;
        }
        vector<vector<int>> resultado(matriz1.size(), vector<int>(matriz2[0].size(),0));
        auto start = chrono::high_resolution_clock::now();
        for(i = 0; i < matriz1.size(); i++){
            for(j = 0; j < matriz2[0].size(); j++){
                for(k = 0; k < resultado[0].size(); k++){
                    resultado[i][j] += matriz1[i][k]*matriz2[k][j];
                }
            }
        }
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, std::milli> duration = end - start;
        cout << "Tiempo de ejecucion: " << duration.count() << " ms" << '\n';
    }
}