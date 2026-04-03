#include <iostream>
#include <vector>
#include <chrono> 
#include <iomanip>

using namespace std;
using namespace std::chrono;

// 定义矩阵和数组

const int N = 10000;      
const int n = 100000000; 



// 平凡算法
void matrix_vector_col(const vector<double>& A, const vector<double>& x, vector<double>& y) {
    for (int j = 0; j < N; j++) {
        for (int i = 0; i < N; i++) {
            y[i] += A[i * N + j] * x[j];
        }
    }
}

// Cache优化算法
void matrix_vector_row(const vector<double>& A, const vector<double>& x, vector<double>& y) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            y[i] += A[i * N + j] * x[j];
        }
    }
}



// 平凡算法单路累加
double sum1(const vector<double>& data) {
    double total = 0;
    for (int i = 0; i < n; i++) {
        total += data[i];
    }
    return total;
}

// 优化算法二路链式累加
double sum2(const vector<double>& data) {
    double s1 = 0, s2 = 0;
    for (int i = 0; i < n; i += 2) {
        s1 += data[i];
        s2 += data[i + 1];
    }
    return s1 + s2;
}

int main() {
    // 初始化数据
    cout << "矩阵大小 " << N << "x" << N  << endl;
    vector<double> A(N * N, 1.0);
    vector<double> x(N, 2.0);
    vector<double> y(N, 0.0);
    vector<double> data(n, 1.1);

    
    cout << "\n矩阵向量乘法" << endl;
    
    auto start = high_resolution_clock::now();
    matrix_vector_col(A, x, y);
    auto end = high_resolution_clock::now();
    cout << "平凡算法 " << duration_cast<milliseconds>(end - start).count() << "ms" << endl;

    fill(y.begin(), y.end(), 0.0); // 
    start = high_resolution_clock::now();
    matrix_vector_row(A, x, y);
    end = high_resolution_clock::now();
    cout << "Cache优化算法: " << duration_cast<milliseconds>(end - start).count() << "ms" << endl;

  
    cout << "\n数组求和" << endl;

    start = high_resolution_clock::now();
    double res1 = sum1(data);
    end = high_resolution_clock::now();
    cout << "平凡算法: " << duration_cast<milliseconds>(end - start).count() << "ms 求和结果: " << res1 << endl;

    start = high_resolution_clock::now();
    double res2 = sum2(data);
    end = high_resolution_clock::now();
    cout << "优化算法 " << duration_cast<milliseconds>(end - start).count() << "ms 求和结果: " << res2 << endl;
    return 0;
}
