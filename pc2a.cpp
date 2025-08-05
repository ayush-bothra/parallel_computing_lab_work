#include <iostream>
#include <omp.h>
using namespace std;

void showFork(int threads, bool print_threads)
{
    int nthreads = 0, tid;
    // volatile is used when something can be changed by multiple threads or hardware
    volatile int mask = 0;

    double start = omp_get_wtime();
    omp_set_num_threads(threads);
    #pragma omp parallel private(tid)
    {
        tid = omp_get_thread_num();

        // #pragma omp atomic
        if (print_threads)
        {
            #pragma omp critical
            {
                cout << "Hello World from thread " << tid << endl;
            }
        }
        
        #pragma omp barrier
        // all threads reach here and only then the number of threads is printed
        if (tid == 0) {
            nthreads = omp_get_num_threads();
            cout << "Number of threads: " << nthreads << endl;
        }
    }

    double end = omp_get_wtime();
    cout << "Elapsed time: " << (end - start) * 1000 << " ms" << endl;

}

int main() {
    cout << "For 10 threads: \n";
    showFork(10, true);
    cout << "For 50 threads: \n";
    showFork(50, false);
    cout << "For 100 threads: \n";
    showFork(100, false);
    return 0;
}
