#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <queue>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
using namespace std;

const int MAX = 4;
const int MAX_CACHE = 2;
double A[MAX][MAX];
vector<int> X(MAX,1), Y(MAX,0);
unordered_map<int,unordered_set<double*>> cache_filas;

void insertar_cache(int i, int j, queue<int>& q, int& cache_misses) {
    auto itFila = cache_filas.find(i);
    bool filaExiste = (itFila != cache_filas.end());
    bool hit = filaExiste && (itFila -> second.find(&A[i][j])!= itFila -> second.end());

    if(!hit){
        if(!filaExiste && cache_filas.size() == MAX_CACHE){
            int fila_a_eliminar = q.front();
            q.pop();
            cache_filas.erase(fila_a_eliminar);
        }
        if(!filaExiste){
            q.push(i);
            for(int k = 0; k <MAX; k++){
                cache_filas[i].insert(&A[i][k]);
            }
        }
        cout << "Cache miss fila " << i << '\n';
        cache_misses++;
    }
    Y[i] += A[i][j]*X[j];
}


int main() {
    int i,j, k;
    int cache_misses = 0;
    queue<int> q;
    for(i = 0; i < MAX; i++){
        for(j = 0; j < MAX; j++){
            insertar_cache(i, j, q, cache_misses);
        }
    }

    cout << "Cache misses: " << cache_misses << '\n';
    cache_filas.clear();
    cache_misses = 0;
    while(!q.empty()) q.pop();
    for(j = 0; j < MAX; j++){
        for(i = 0; i < MAX; i++){
            insertar_cache(i, j, q, cache_misses);
        }
    }
    
    cout << "Cache misses: " << cache_misses << '\n';

}