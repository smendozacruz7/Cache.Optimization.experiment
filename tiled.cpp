#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

int main() {
    const int N = 1024;
    const int BLOCK = 32;

    vector<vector<double>> A(N, vector<double>(N));
    vector<vector<double>> B(N, vector<double>(N));
    vector<vector<double>> C(N, vector<double>(N, 0));

    // Initialize matrices
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = 1.0;
            B[i][j] = 1.0;
        }
    }

    auto start = high_resolution_clock::now();

    // Tiled matrix multiplication
    for (int ii = 0; ii < N; ii += BLOCK) {
        for (int jj = 0; jj < N; jj += BLOCK) {
            for (int kk = 0; kk < N; kk += BLOCK) {
                for (int i = ii; i < min(ii + BLOCK, N); i++) {
                    for (int j = jj; j < min(jj + BLOCK, N); j++) {
                        for (int k = kk; k < min(kk + BLOCK, N); k++) {
                            C[i][j] += A[i][k] * B[k][j];
                        }
                    }
                }
            }
        }
    }

    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);

    cout << "Tiled Time: " << duration.count() << " ms" << endl;
    cout << "Check value: " << C[N - 1][N - 1] << endl;

    return 0;
}