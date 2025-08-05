#include <iostream>
#include <cmath>
#include <omp.h>
using namespace std;

void multithreading(int N, int numthreads) {
    // We use the leibniz series to calculate pi 
    // The ith term of the leibniz series is 4 * (-1)^(i-1) * (1/(2i + 1))      [From i = 1]

    double pi = 0;

    auto start = omp_get_wtime();
    // this time the reduction is used to keep a private copy of 'pi'
    // then these copies get accumulated using the + sign
    // final total pi is returned after the parallel loop is done running
    omp_set_num_threads(numthreads);
    #pragma omp parallel for reduction(+:pi)
    for (int i=0; i<N; i++) {
        double term = 4.0 * pow(-1, i) / (2*i + 1);
        pi = pi + term;
    }
    auto end = omp_get_wtime();
    // this is to get to the 15th decimal after the floating point
    cout.precision(15);
    cout<<"Value of pi: "<<pi<<endl;
    cout<<"Time taken to find: "<<(end - start)*1000<< "ms" << endl;
}

int main()
{
    multithreading(200'000, 100);
    multithreading(200, 100);
    multithreading(20'000, 100);
    return 0;
}