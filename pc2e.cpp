#include <iostream>
#include <vector>
#include <omp.h>
#include <fstream>
using namespace std;

void multithreading(int numlimit, int numthreads, const string& filepath) {

    vector<int> arr(numlimit);

    ifstream file(filepath);
    if (!file) {
        cerr << "The file could not be processed or does not exist\n";
        return;
    }
    else {
        for (int i = 0; i < numlimit; i++) {
            file >> arr[i];
        }
    }
    // set this before the parallel loop for correctness
    int largest = arr[0];


    double start = omp_get_wtime();
    // the reduction gives a separate largest var to each thread, then in the end it 
    // accumulates all largests and finds the max among them for the answer
    // this max is also stored in largest only
    omp_set_num_threads(numthreads);
    #pragma omp parallel for shared(arr) reduction(max:largest)
    for (int i = 1; i < numlimit; ++i) {
        {
            if (arr[i] > largest) {
                largest = arr[i];
            }
        }
    }
    double end = omp_get_wtime();

    cout << "Largest element is: " << largest << endl;
    cout << "Time taken to find: " << (end - start) * 1000 << "ms" << endl;
}

int main() {
    multithreading(100, 10, "arrfile2.txt");
    multithreading(100, 100, "arrfile2.txt");
    multithreading(10000, 10, "arrfile1.txt");
    multithreading(10000, 100, "arrfile1.txt");
    return 0;
}
