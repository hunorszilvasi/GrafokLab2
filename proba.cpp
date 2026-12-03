#include <iostream>
using namespace std;
 
#define MAX 20
 
void bfs_NO(int n, int graf[MAX][MAX], int start) {
    int viz[MAX] = { 0 };
    int coada[MAX];      
    int p = 1, u = 1;
    coada[1] = start;
    viz[start] = 1;

    while (p <= u) {
        int v = coada[p++];
        cout << v << " ";
        for (int i = 1; i <= n; i++) {
            if (graf[v][i] && !viz[i]) {
                u++;
                coada[u] = i;
                viz[i] = 1;
            }
        }
    }
    cout << endl;
}
 
 
int main()
{
 
    int n = 7;
    int graf[MAX][MAX] = { 0 };
 
    graf[1][2] = graf[2][1] = 1;
    graf[1][5] = graf[5][1] = 1;
    graf[2][3] = graf[3][2] = 1;
    graf[3][7] = graf[7][3] = 1;
    graf[4][7] = graf[7][4] = 1;
    graf[5][6] = graf[6][5] = 1;
    graf[6][7] = graf[7][6] = 1;
 
    int start;
    cout << "Nod start: ";
    cin >> start;
    bfs_NO(n, graf, start);
}