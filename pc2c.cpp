#include <iostream>
#include <omp.h>
#include <vector>
#include <fstream>
using namespace std;

void multithreading(int m, int n, int p, int q, 
    const string& mat1path, const string& mat2path, 
    int numthreads, bool printresult) {

    vector<vector<int>> A(m, vector<int>(n, 0));
    vector<vector<int>> B(p, vector<int>(q, 0));
    vector<vector<int>> C(m, vector<int>(q, 0));

    cout<<"Entering first matrix row wise...\n";
    ifstream fileA(mat1path);
    if (!fileA) {
        cerr << "The file could not be processed or does not exist\n";
        return;
    }
    else {
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                fileA>>A[i][j];
            }
        }
    }
    

    cout<<"Entering second matrix row wise...\n";
    ifstream fileB(mat2path);
    if (!fileB) {
        cerr << "The file could not be processed or does not exist\n";
        return;
    }
    else {
        for (int i = 0; i < p; i++) {
            for (int j = 0; j < q; j++) {
                fileB>>B[i][j];
            }
        }
    }

    int i,j,k;
    auto start = omp_get_wtime();
    omp_set_num_threads(numthreads);
    #pragma omp parallel private(i,j,k) shared(A, B, C)
    {
        #pragma omp for schedule(static)
        for (i = 0; i < m; i++) {
            for (j = 0; j < q; j++) {
                for (k = 0; k < n; k++) {
                    C[i][j] = C[i][j] + A[i][k] * B[k][j];
                }
            }
        }
    }
    auto end = omp_get_wtime();
    if (printresult) {
        cout<<"Matrix result: "<<endl;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < q; j++) {
                cout<<C[i][j]<<" ";
            }
            cout<<endl;
        }
    }
    
    cout << "Elapsed time for matrix multiplication: " << (end - start) * 1000 << " ms" << endl;
}

int main() {
    multithreading(5,5,5,5,"matfile3.txt","matfile4.txt",10,true);
    multithreading(5,5,5,5,"matfile3.txt","matfile4.txt",25,true);
    multithreading(500,500,500,500,"matfile1.txt","matfile2.txt",50,false);
    multithreading(500,500,500,500,"matfile1.txt","matfile2.txt",100,false);
}